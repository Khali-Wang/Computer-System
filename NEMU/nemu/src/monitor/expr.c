#include "nemu.h"
#include "cpu/reg.h"
#include "memory/memory.h"

#include <stdlib.h>


#include <sys/types.h>
#include <regex.h>

extern CPU_STATE cpu;
extern uint8_t hw_mem[];
extern uint32_t vaddr_read(vaddr_t vaddr, uint8_t sreg, size_t len);
extern uint32_t paddr_read(vaddr_t vaddr, size_t len);
extern uint32_t look_up_symtab(char *sym, bool * success);

enum
{
	NOTYPE = 256,
	EQ,// ==
	NEQ,//!=
	NUM,//number
	REG,//register
	SYMB,//symbol
    HEXNUM,//hex number
    MINUS,// - (1)
    DEREF//*(pointer)
	/* TODO: Add more token types */

};

static struct rule
{
	char *regex;
	int token_type;
} rules[] = {

	/* TODO: Add more rules.
	 * Pay attention to the precedence level of different rules.
	 */

	{" +", NOTYPE}, // white space
	{"\\+", '+'},
	{"\\*", '*'},
	{"-",   '-'},
	{"/",   '/'},
	{"0[xX][0-9a-fA-F]+", HEXNUM},
	{"[0-9]+" ,NUM},
	{"%e[abcd]x",REG},
	{"%e[bsi]p",REG},
	{"==",EQ},
	{"!=",NEQ},
	{"\\(",'('},
	{"\\)",')'},
	{"[_a-zA-Z0-9]+",SYMB},
	{"&&", '&'},
	{"\\|\\|", '|'},
	{"!",'!'}
};

#define NR_REGEX (sizeof(rules) / sizeof(rules[0]))

static regex_t re[NR_REGEX];

/* Rules are used for more times.
 * Therefore we compile them only once before any usage.
 */
void init_regex()
{
	int i;
	char error_msg[128];
	int ret;

	for (i = 0; i < NR_REGEX; i++)
	{
		ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
		if (ret != 0)
		{
			regerror(ret, &re[i], error_msg, 128);
			assert(ret != 0);
		}
	}
}

typedef struct token
{
	int type;
	char str[32];
} Token;

Token tokens[32];
int nr_token;

static bool make_token(char *e)
{
    //printf("%s\n",e);
	int position = 0;
	int i;
	regmatch_t pmatch;

	nr_token = 0;

	while (e[position] != '\0')
	{
		/* Try all rules one by one. */
		for (i = 0; i < NR_REGEX; i++)
		{
			if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0)
			{
				char *substr_start = e + position;
				int substr_len = pmatch.rm_eo;

				printf("match regex[%d] at position %d with len %d: %.*s\n", i, position, substr_len, substr_len, substr_start);
				position += substr_len;

				/* TODO: Now a new token is recognized with rules[i].
				 * Add codes to perform some actions with this token.
				 */

				switch (rules[i].token_type)
				{
				case NOTYPE:
				    break;
				case NUM: case HEXNUM: case SYMB: case REG:
				    tokens[nr_token].type = rules[i].token_type;
				    memcpy(&tokens[nr_token].str, substr_start, substr_len);
				    tokens[nr_token].str[substr_len] = '\0';
				    nr_token++;
				    break;
				default:
					tokens[nr_token].type = rules[i].token_type;
					nr_token++;
				}
				break;
			}
		}

		if (i == NR_REGEX)
		{
			printf("no match at position %d\n%s\n%*.s^\n", position, e, position, "");
			return false;
		}
	}

	return true;
}

bool check_parentheses(int p, int q){
    if(tokens[p].type != '(' || tokens[q].type != ')'){
        return false;
    }
    int cnt = 0;
    for(int i = p + 1; i <= q - 1; i++){//一对括号内部
        if(tokens[i].type == '('){
            cnt++;
        }
        else if(tokens[i].type == ')'){
            if(cnt != 1) return false;//()交替出现
            cnt--;
        }
    }
    if(cnt != 0){
        return false;
    }
    return 1;
}

uint32_t eval(int p, int q, bool* success){
    //printf("eval = %d\n",tokens[p].type);
    if(p > q) {
        /* Bad expression */
        *success = 0;
        return 0;
    }
    else if(p == q) {
        /* Single token.
         * For now this token should be a number.
         * Return the value of the number.
         */
        if(tokens[p].type == NUM){
            uint32_t len = strlen(tokens[p].str);
            uint32_t res = 0;
            for(int i = 0; i < len; i++){
                res = res * 10 + tokens[p].str[i] - '0';
            }
            //printf("%u\n",res);
            return res;
        }
        else if(tokens[p].type == HEXNUM){
            uint32_t len = strlen(tokens[p].str);
            uint32_t res = 0;
            for(int i = 2; i < len; i++){//以0x开头
                int last = tokens[p].str[i];
                switch(last){
                    case 'a': case 'A':last = 10; break;
                    case 'b': case 'B':last = 11; break;
                    case 'c': case 'C':last = 12; break;
                    case 'd': case 'D':last = 13; break;
                    case 'e': case 'E':last = 14; break;
                    case 'f': case 'F':last = 15; break;
                    default : last -= '0';break;
                }
                res = res * 16 + last;
            }
            return res;
        }
        else if(tokens[p].type == REG){
            uint32_t res = 0;
            if(strcmp(tokens[p].str,"%eax") == 0){
                res = cpu.eax;
                printf("%%eax == %x == ",res);
            }
            else if(strcmp(tokens[p].str,"%ebx") == 0){
                res = cpu.ebx;
                printf("%%ebx == %x == ",res);
            }
            else if(strcmp(tokens[p].str,"%ecx") == 0){
                res = cpu.ecx;
                printf("%%ecx == %x == ",res);
            }
            else if(strcmp(tokens[p].str,"%edx") == 0){
                res = cpu.edx;
                printf("%%edx == %x == ",res);
            }
            else if(strcmp(tokens[p].str,"%ebp") == 0){
                res = cpu.ebp;
                printf("%%ebx == %x == ",res);
            }
            else if(strcmp(tokens[p].str,"%esp") == 0){
                res = cpu.esp;
                printf("%%esp == %x == ",res);
            }
            else if(strcmp(tokens[p].str,"%eip") == 0){
                res = cpu.eip;
                printf("%%eip == %x == ",res);
            }
            return res;
        }
        else if(tokens[p].type == SYMB){
            uint32_t addr = look_up_symtab(tokens[p].str, success);
            printf("%s at 0x%x\n",tokens[p].str, addr);
            return addr;
        }
    }
    else if(tokens[p].type == '!' || tokens[p].type == MINUS || tokens[p].type == DEREF){
        //单目表达式
        if(tokens[p].type == '!') return !eval(p + 1, q, success);
            else if(tokens[p].type == MINUS) return -eval(p + 1, q, success);
            else if(tokens[p].type == DEREF) {
                uint32_t addr = eval(p + 1, q, success);
                printf("addr == %x\n",addr);
                uint32_t res = vaddr_read(addr, 0, 1);
                printf("res == %x\n",res);
                return res;
        }
    }
    else if(check_parentheses(p, q) == true) {
        /* The expression is surrounded by a matched pair of parentheses.
         * If that is the case, just throw away the parentheses.
         */
        return eval(p + 1, q - 1, success);
    }
    else {
        //双目表达式，找dominate op position
        // * /:4  +-:3 == !=:2 && ||:1
        /*处理特殊情况：-(1 + 1)   */
        /*if((tokens[p].type == '!' || tokens[p].type == MINUS || tokens[p].type == DEREF) && check_parentheses(p + 1, q)){
            if(tokens[p].type == '!') return !eval(p + 2, q - 1, success);
            else if(tokens[p].type == MINUS) return -eval(p + 2, q - 1, success);
            else if(tokens[p].type == DEREF) {
                uint32_t addr = eval(p + 2, q - 1, success);
                printf("addr == %x\n",addr);
                uint32_t res = vaddr_read(addr, 0, 1);
                printf("res == %x\n",res);
                return res;
            }
        }*/
        int op = 0;
        int pair_cnt = 0;//记录括号
        int minn = 5,curr = 0;
        for(int i = p; i <= q; i++){
            if(pair_cnt){//在括号里面
                continue;
            }
            if(tokens[i].type == '('){
                pair_cnt++;
                continue;
            }
            else if(tokens[i].type == ')'){
                pair_cnt--;
                continue;
            }
            else if(tokens[i].type == '*' || tokens[i].type == '/'){
                curr = 4;
            }
            else if(tokens[i].type == '+' || tokens[i].type == '-'){
                curr = 3;
            }
            else if(tokens[i].type == EQ || tokens[i].type == NEQ){
                curr = 2;
            }
            else if(tokens[i].type == '&' || tokens[i].type == '|'){
                curr = 1;
            }
            else{
                continue;
            }
            if(curr <= minn){
                minn = curr;
                op = i;
            }
        }

        //printf("%d %d %d\n",p,q,op);
        uint32_t val1 = eval(p, op - 1, success);
        uint32_t val2 = eval(op + 1, q, success);

        int op_type = tokens[op].type;
        //printf("%c\n",op_type);
        switch(op_type) {
            case '+': return val1 + val2;
            case '-': return val1 - val2;
            case '*': return val1 * val2;
            case '/': return val1 / val2;
            case '&': return val1 && val2;
            case '|': return val1 || val2;
            case EQ: return val1 == val2;
            case NEQ: return val1 != val2;
            default: printf("AssertionError: optype = %d\n",op_type);
        }
    }
    return 0;
}


uint32_t expr(char *e, bool *success)
{

	if (!make_token(e))
	{
		*success = false;
		return 0;
	}
    for(int i = 0; i < nr_token; i++){
        if(tokens[i].type == '-'){
            if(i == 0) tokens[0].type = MINUS;
            else if
                (tokens[i - 1].type == '+'
                ||tokens[i - 1].type == '-'
                ||tokens[i - 1].type == '*'
                ||tokens[i - 1].type == '/'
                ||tokens[i - 1].type == '('
                ||tokens[i - 1].type == MINUS
                ||tokens[i - 1].type == '&'
                ||tokens[i - 1].type == '|'
                ||tokens[i - 1].type == '!'
                ||tokens[i - 1].type == EQ
                ||tokens[i - 1].type == NEQ
                ){
                    tokens[i].type = MINUS;
                }
        }
        else if(tokens[i].type == '*'){
            if(i == 0) tokens[0].type = DEREF;
            else if
                (tokens[i - 1].type == '+'
                ||tokens[i - 1].type == '-'
                ||tokens[i - 1].type == '*'
                ||tokens[i - 1].type == '/'
                ||tokens[i - 1].type == '('
                ||tokens[i - 1].type == MINUS
                ||tokens[i - 1].type == '&'
                ||tokens[i - 1].type == '|'
                ||tokens[i - 1].type == '!'
                ||tokens[i - 1].type == EQ
                ||tokens[i - 1].type == NEQ
                ){
                    tokens[i].type = DEREF;
                }
        }
    }
	*success = 1;
	return eval(0, nr_token - 1, success);
}
