#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>

#define ERROR_INFO "An error has occurred\n"

//
// You should use the following functions to print information
// Do not modify these functions
//
void print_error_info() {
    printf(ERROR_INFO);
    fflush(stdout);
}

void print_path_info(int index, char *path) {
    printf("%d\t %s\n", index, path);
    fflush(stdout);
}

//TODO: before submit, modify the second %d to %s
void print_bg_info(int index, int pid, char *cmd) {
    printf("%d\t %d\t %s\n", index, pid, cmd);
    fflush(stdout);
}

void print_current_bg(int pid, char *cmd) {
    printf("Process %d %s: running in background\n", pid, cmd);
    fflush(stdout);
}

//

#define MAX_PATH_NUM 64
char* PATH[MAX_PATH_NUM];
int path_num = 0;

#define MAX_PROGRAM_NAME_LENGTH 64

struct bg_process{
    int pid;
    char name[MAX_PROGRAM_NAME_LENGTH];
};

#define MAX_BG_PROCESS_NUM 64
struct bg_process* BG[MAX_BG_PROCESS_NUM];
int bg_num = 0;


void remove_spaces(char* cmd){
    int last_space = strlen(cmd) - 1;//cmd[strlen(cmd)] is '\0'
    while(cmd[last_space] == ' '){
        last_space--;
    }
    int start = 0;
    while(cmd[start] == ' '){
        start++;
    }//meet first non space char
    char cmd_name[MAX_PROGRAM_NAME_LENGTH];
    for(int j = start; j <= last_space; j++){
        cmd_name[j - start] = cmd[j];
    }
    cmd_name[last_space - start + 1] = '\0';
    strcpy(cmd, cmd_name);
}

int illegal_operator(char s){
    if(s == '`' || s == '!' || s == '#' || s == '%' || s == '^'
        || s == '*' || s == '(' || s == ')' || s == '+' || s == '='
        || s == '{' || s == '}' || s == '[' || s == ']' || s == '\\' || s == ':'
        || s == '\"' || s == '\'' || s == '<' || s == ','|| s == '?')
    {
        //printf("error in illegal operator\n");
        return 1;
    }
    return 0;
}

/*check whether operators occur legally*/
int operator_legal_check(char* input){
    char* tokens[1024];
    int i = -1;
    char *tok = strtok(input, " \n");
    while(tok != NULL){
        i++;
        tokens[i] = (char* )malloc(strlen(tok) + 1);
        strcpy(tokens[i], tok);
        tok = strtok(NULL, " \n");
    }//tokens from tokens[0] to tokens[i]
    int *Types = (int*)malloc((i + 1) * sizeof(int));//record types of tokens)
    for(int j = 0; j <= i; j++) Types[i] = 0;
    enum TYPES {N = 0, WORD, START_AND_END_WITH_OPERATOR, END_WITH_OPERATOR, START_WITH_OPERATOR};
    for(int j = 0; j <= i; j++){
        //printf("%s\n", tokens[j]);
        if(strlen(tokens[j]) == 1){// single operator
            if(illegal_operator(tokens[j][0])){
                return 0;
            }
            else if(tokens[j][0] == '&' || tokens[j][0] == '>' || tokens[j][0] == '|' || tokens[j][0] == ';')
            {
                Types[j] = START_AND_END_WITH_OPERATOR;
            }
            else{
                Types[j] = WORD;
            }
        }
        else{//strlen(tokens[j]) > 1,check every character
            for(int k = 0; k < strlen(tokens[j]); k++){
                if(illegal_operator(tokens[j][k])){
                    return 0;
                }
                else if(tokens[j][k] == '&' || tokens[j][k] == '>'
                        || tokens[j][k] == '|' || tokens[j][k] == ';'){
                    if(k == 0){
                        Types[j] = START_WITH_OPERATOR;
                    }
                    else if(k == strlen(tokens[j]) - 1){
                        if(tokens[j][k - 1] == '&' || tokens[j][k - 1] == '>'
                        || tokens[j][k - 1] == '|' || tokens[j][k - 1] == ';'){
                            return 0;
                        }
                        if(Types[j] == START_WITH_OPERATOR){
                            Types[j] = START_AND_END_WITH_OPERATOR;
                        }
                        else{
                            Types[j] = END_WITH_OPERATOR;
                        }
                    }
                    else{//legal operator in the middle, check character before(if before is a legal operator, return error)
                        if(tokens[j][k - 1] == '&' || tokens[j][k - 1] == '>'
                        || tokens[j][k - 1] == '|' || tokens[j][k - 1] == ';'){
                            return 0;
                        }
                    }
                }
            }
            if(Types[j] == 0)Types[j] = WORD;//tokens[j] doesn't contain operator
        }
    }

    //judge consisent operators like " & & " or "xxx& &xxx" or "xxx& &xxx& &xxx"
    for(int j = 0; j <= i; j++){
        //printf("Types[%d] == %d\n", j, Types[j]);
        if(j == 0){
            if(Types[j] == START_AND_END_WITH_OPERATOR || Types[j] == START_WITH_OPERATOR){
                return 0;//cmd start with an operator
            }
            else if(Types[j] == END_WITH_OPERATOR){
                if(Types[j + 1] == START_AND_END_WITH_OPERATOR || Types[j + 1] == START_WITH_OPERATOR){
                    return 0;//"xxx& &xxx"
                }
                if(j == i && tokens[j][strlen(tokens[j]) - 1] != '&' && tokens[j][strlen(tokens[j]) - 1] != ';'){//last cmd end with invaild operator
                    return 0;
                }
            }
        }
        else if(j == i){
            if((Types[j] == START_AND_END_WITH_OPERATOR || Types[j] == END_WITH_OPERATOR)
                && (tokens[j][strlen(tokens[j]) - 1] != '&' && tokens[j][strlen(tokens[j]) - 1] != ';')){//last cmd end with invaild operator
                return 0;
            }
        }
        else{//in the middle , check the following tokens
            if(Types[j] == WORD){
                ;
            }
            else if(Types[j] == START_WITH_OPERATOR){//check by last token
                ;
            }
            else if(Types[j] == END_WITH_OPERATOR){
                if(Types[j + 1] == START_AND_END_WITH_OPERATOR || Types[j + 1] == START_WITH_OPERATOR){
                    return 0;
                }
            }
            else{//start and end with operator
                if(Types[j + 1] == START_AND_END_WITH_OPERATOR || Types[j + 1] == START_WITH_OPERATOR){
                    //Note: ls & ; is an error
                    //printf("error happen when j == %d, types[j] == %d\n", j, Types[j]);
                    return 0;
                }
            }
        }
    }
    for(int j = 0; j <= i; j++){
        if(tokens[j] != NULL){
            free(tokens[j]);
        }
    }
    free(Types);
    return 1;
}

int path_executable_check(char *args[1024]){
    int find_cmd = 0;
    if(args[0][0] == '.' && args[0][1] == '/' //current path
    || args[0][0] == '/'){//given path
        find_cmd = 1;
    }
    else{
        for(int i = 0; i < path_num; i++){
            int length = strlen(PATH[i]) + MAX_PROGRAM_NAME_LENGTH;
            char* full_path = (char*)malloc(length);
            snprintf(full_path, length, "%s/%s", PATH[i], args[0]);
            //printf("full_path : %s\n", full_path);
            if(access(full_path, X_OK) == 0){
                find_cmd = 1;
                free(full_path);
                break;
            }
            free(full_path);
        }
    }
    return find_cmd;
}

/*execute exit, cd, paths, bg*/
int execute_builtin_cmd(char* args[1024], int argc){
    // argc: args[1] to args[argc] are arguments for cmd arg[0]
    //printf("execute_builtin_cmd!: %s\n", args[0]);
    char* cmd_name = args[0];
    if(strcmp(cmd_name, "exit") == 0){
        exit(0);
    }
    else if(strcmp(cmd_name, "cd") == 0){
        if(args[1] == NULL){
            return 0;//error : 0 argument for cd
        }
        else{// args[1]!=NULL
            if(args[2] != NULL){
                return 0;//error : too many arguments for cd
            }
            else{
                if(chdir(args[1]) != 0){
                    return 0;
                }
            }
        }
    }
    else if(strcmp(cmd_name, "paths") == 0){
        if(args[1] == NULL){//0 arguments
            //printf("print paths!\n");
            for(int i = 0; i < path_num; i++){
                print_path_info(i + 1, PATH[i]);// i + 1 is index, index start from 1
            }
        }
        else{//more arguments, change PATH
            for(int i = 0; i < MAX_PATH_NUM; i++){
                //clear PATH
                //printf("clear %dth PATH\n", i);
                if(PATH[i] != NULL){
                    free(PATH[i]);
                }
                PATH[i] = NULL;
            }
            //printf("clear PATH done\n");
            path_num = 0;//clear path_num
            for(int i = 1; i <= argc; i++){
                PATH[i - 1] = (char*)malloc(128);
                strcpy(PATH[i - 1], args[i]);
                path_num++;
            }
        }
    }
    else if(strcmp(cmd_name, "bg") == 0){
        //print all bg_process in BG
        for(int i = 0; i < bg_num; i++){
            print_bg_info(i + 1, BG[i]->pid, BG[i]->name);
        }
    }
    return 1;
}


/*execute a simple cmd which doesn't contain ">" "|" "&"*/
int execute_simple_cmd(char* cmd, int _bg, int _redirect, char* _redirect_file_name){
    char Cmd[1024];
    strcpy(Cmd, cmd);
    char* args[1024];
    int i = -1;
    char *tok = strtok(Cmd, " \n");
    while(tok != NULL){
        i++;
        args[i] = (char* )malloc(strlen(tok) + 1);
        strcpy(args[i], tok);
        tok = strtok(NULL, " \n");
    }
    args[i + 1] = NULL; //0 to i, i + 1 args, arg[0] is cmd_name

    if(strcmp(args[0], "exit") == 0 || strcmp(args[0], "cd") == 0
    || strcmp(args[0], "paths") == 0 || strcmp(args[0], "bg") == 0){
        return execute_builtin_cmd(args, i);//return, ignore following code(execvp to call other program)
    }

    //check every PATH to find programs
    int find_cmd = 0;
    if(args[0][0] == '.' && args[0][1] == '/' //current path
    || args[0][0] == '/'){//given path
        find_cmd = 1;
    }
    else{
        for(int i = 0; i < path_num; i++){
            int length = strlen(PATH[i]) + MAX_PROGRAM_NAME_LENGTH;
            char* full_path = (char*)malloc(length);
            snprintf(full_path, length, "%s/%s", PATH[i], args[0]);
            //printf("full_path : %s\n", full_path);
            if(access(full_path, X_OK) == 0){
                find_cmd = 1;
                strcpy(args[0], full_path);
                free(full_path);
                break;
            }
            free(full_path);
        }
    }
    //printf("program %s's access: %d\n", args[0], find_cmd);
    if(find_cmd){//exec cmd args[0]
        pid_t child_pid;
        child_pid = fork();
        if(child_pid < 0){
            return 0; //return error to caller
        }
        else if (child_pid == 0){//child
            if(_redirect){
                remove_spaces(_redirect_file_name);
                int fd = open(_redirect_file_name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                dup2(fd, STDOUT_FILENO);
                dup2(fd, STDERR_FILENO);
            }
            if(execvp(args[0], args) == -1){
                //handle error, exit 10 to parent;
                //exit(10);
                if(_redirect){
                //redirect, handle error differently
                    remove_spaces(_redirect_file_name);
                    int f = open(_redirect_file_name, O_CREAT | O_WRONLY | O_APPEND, 0644);
                    write(f, ERROR_INFO, strlen(ERROR_INFO));
                    exit(0);
                }
                exit(10);
            }
        }
        else {//parent, judge _bg
            if(!_bg){
                int status;
                pid_t child = wait(&status);
                if (child == -1) {
                    return 0;
                }
                if(WIFEXITED(status)){// check whether child exit normally
                    int exit_status = WEXITSTATUS(status); //get exit value of child
                    if(exit_status != 0){
                        return 0;
                    }
                }
                else {
                    return 0;
                }
            }
            else{//_bg == true
                BG[bg_num] = (struct bg_process*)malloc(sizeof(struct bg_process));
                BG[bg_num]->pid = child_pid;
                //remove spaces at the head & tail of cmd
                int last_space = strlen(cmd) - 1;//cmd[strlen(cmd)] is '\0'
                while(cmd[last_space] == ' '){
                    last_space--;
                }
                int start = 0;
                while(cmd[start] == ' '){
                    start++;
                }//meet first non space char
                char cmd_name[MAX_PROGRAM_NAME_LENGTH];
                for(int j = start; j <= last_space; j++){
                    cmd_name[j - start] = cmd[j];
                }
                cmd_name[last_space - start + 1] = '\0';
                //after remove spaces at the head & tail of cmd
                strcpy(BG[bg_num]->name, cmd_name);
                bg_num++;
                print_current_bg(child_pid, cmd_name);
            }
        }
    }
    else{ // can't find args[0] in PATH
        if(_redirect){
            //redirect, handle error differently
            remove_spaces(_redirect_file_name);
            int f = open(_redirect_file_name, O_CREAT | O_WRONLY | O_APPEND, 0644);
            write(f, ERROR_INFO, strlen(ERROR_INFO));
            return 1;
        }
        return 0;
    }
    return 1;
}


int execute_pipe_cmd(char* cmd, int _bg, int _redirect, char* _redirect_file_name){
    //split cmd by "|", construct pipe
    char Cmd[1024];
    strcpy(Cmd, cmd);
    char* cmds[1024];
    int i = -1;
    char *tok = strtok(Cmd, "|\n");
    while(tok != NULL){
        i++;
        cmds[i] = (char* )malloc(strlen(tok) + 1);
        strcpy(cmds[i], tok);
        tok = strtok(NULL, "|\n");
    }
    cmds[i + 1] = NULL;
    if(i == 0){// 0 '|' operator, execute a simple cmd
        return execute_simple_cmd(cmd, _bg, _redirect, _redirect_file_name);
    }
    else{ // handle consisent pipes without calling other function
        //construct i pipes, ith pipe uses fd[i * 2] as read_end, fd[i * 2 + 1]as write_end
        int fd[i * 2];
        for(int j = 0; j < i; j++){
            if(pipe(fd + 2 * j) == -1){
                return 0;
            }
        }

        for(int j = 0; j < i + 1; j++){//i + 1 child process
            //printf("j at Line 437:%d\n",j);
            pid_t pid = fork();
            if(pid == -1){
                return 0;
            }
            else if(pid == 0){//child
                //printf("j at Line 442: %d\n", j);
                if(j != 0){//not the first
                    dup2(fd[2 * (j - 1)], STDIN_FILENO);
                }
                if(j != i){
                    dup2(fd[2 * j + 1], STDOUT_FILENO);
                }
                if(j == i){//notice redirect
                    if(_redirect){
                        remove_spaces(_redirect_file_name);
                        int fp = open(_redirect_file_name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                        dup2(fp, STDOUT_FILENO);
                        dup2(fp, STDERR_FILENO);
                    }
                }
                for(int k = 0; k < 2 * i; k++){
                    close(fd[k]);
                }
                char cmd_name[MAX_PROGRAM_NAME_LENGTH];
                strcpy(cmd_name, cmds[j]);
                //printf("cmd_name at Line 462:%s\n",cmd_name);
                char* args[1024];
                int k = -1;
                char *tok = strtok(cmd_name, " \n");
                while(tok != NULL){
                    k++;
                    args[k] = (char* )malloc(strlen(tok) + 1);
                    strcpy(args[k], tok);
                    tok = strtok(NULL, " \n");
                }
                args[k + 1] = NULL;
                if(path_executable_check(args) == 0){
                    exit(10);
                }
                execvp(args[0], args);
                exit(10);
            }
        }

        for(int j = 0; j < 2 * i; j++){
            close(fd[j]);
        }



        int error_happend = 0;
        for(int j = 0; j <= i; j++){
            //TODO: catch children's exit value
            if(!_bg){
                int status;
                pid_t child = wait(&status);
                if (child == -1) {
                    error_happend = 1;
                }
                if(WIFEXITED(status)){// check whether child exit normally
                    int exit_status = WEXITSTATUS(status); //get exit value of child
                    if(exit_status != 0){
                        error_happend = 1;
                    }
                }
                else {
                    error_happend = 1;
                }
            }
            else{//_bg == true
                BG[bg_num] = (struct bg_process*)malloc(sizeof(struct bg_process));
                BG[bg_num]->pid = 1;
                //remove spaces at the head & tail of cmd
                int last_space = strlen(cmd) - 1;//cmd[strlen(cmd)] is '\0'
                while(cmd[last_space] == ' '){
                    last_space--;
                }
                int start = 0;
                while(cmd[start] == ' '){
                    start++;
                }//meet first non space char
                char cmd_name[MAX_PROGRAM_NAME_LENGTH];
                for(int j = start; j <= last_space; j++){
                    cmd_name[j - start] = cmd[j];
                }
                cmd_name[last_space - start + 1] = '\0';
                //after remove spaces at the head & tail of cmd
                strcpy(BG[bg_num]->name, cmd_name);
                bg_num++;
                print_current_bg(1, cmd_name);
            }
        }
        if(error_happend){
            if(_redirect){
                //redirect, handle error differently
                remove_spaces(_redirect_file_name);
                int f = open(_redirect_file_name, O_CREAT | O_WRONLY | O_APPEND, 0644);
                write(f, ERROR_INFO, strlen(ERROR_INFO));
                return 1;
            }
            return 0;
        }
    }
    return 1;
}


int execute_redirection_cmd(char* cmd, int _bg){
    // split cmd by ">", cmd > filename
    char Cmd[1024];
    strcpy(Cmd, cmd);
    char* cmds[1024];
    int i = -1;
    char *tok = strtok(Cmd, ">\n");
    while(tok != NULL){
        i++;
        cmds[i] = (char* )malloc(strlen(tok) + 1);
        strcpy(cmds[i], tok);
        tok = strtok(NULL, ">\n");
    }
    cmds[i + 1] = NULL;
    if(i >= 2){ // i + 1 cmds, reject cmd > file1 > file2
        return 0;
    }
    else if(i == 1){// cmds[0] > cmds[1]
        return execute_pipe_cmd(cmds[0], _bg, 1, cmds[1]);
    }
    else if(i == 0){//no > exists
        return execute_pipe_cmd(cmds[0], _bg, 0, "");
    }
    return 0;
}

/*process SIGCHLD*/
void sigchld_handler(int signo) {
    pid_t pid;
    int status;
    // Wait for all dead processes
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        //printf("%d\n", pid);
        int del = -1;
        for(int i = 0; i < bg_num; i++){
            if(pid == BG[i]->pid){
                del = i;
            }
        }
        if(del == -1){
            print_error_info();
        }
        else{
            for(int i = del; i <= bg_num - 2; i++){//(del to bg_num - 2) copy (del + 1 to bg_num - 1)
                BG[i]->pid = BG[i + 1]->pid;
                strcpy(BG[i]->name, BG[i + 1]->name);
            }
            free(BG[bg_num - 1]);
            bg_num--;
        }
    }
}


int execute_bg_cmd(char* cmd){
    return execute_redirection_cmd(cmd, 1);
}

int execute_not_bg_cmd(char* cmd){
    return execute_redirection_cmd(cmd, 0);
}


/*execute a cmd sent by main, cmd doesn't contain ';'*/
int execute_cmd(char* cmd){
    //separate cmd by '&' to decide which cmd should be executed bg
    char Cmd[1024];
    strcpy(Cmd, cmd);
    char* cmds[1024];
    int i = -1;
    char *tok = strtok(Cmd, "&\n");
    while(tok != NULL){
        i++;
        cmds[i] = (char* )malloc(strlen(tok) + 1);
        strcpy(cmds[i], tok);
        tok = strtok(NULL, "&\n");
    }
    cmds[i + 1] = NULL;
    // the last cmd may be bg or not bg: ls & ls &(bg) || ls & ls(not bg), so check whether (num of cmds == num of '&')
    int cnt_of_ampersand = 0;
    for (int j = 0; j < strlen(cmd); j++){
        if(cmd[j] == '&'){
            cnt_of_ampersand++;
        }
    }
    if(cnt_of_ampersand == 0){
        //the case of cnt == i == 0, no &
        return execute_not_bg_cmd(cmds[0]);
    }
    else if(cnt_of_ampersand == i + 1){//0 to i all i + 1 cmds, every cmd should be (bg)
        for(int j = 0; j <= i; j++){
            if(execute_bg_cmd(cmds[j]) == 0){
                for(int j = 0; j <= i; j++){
                    if(cmds[j] != NULL){
                        free(cmds[j]);
                    }
                }
                return 0;
            }
        }
    }
    else if(cnt_of_ampersand == i){//the last cmd should be (not bg)
        for(int j = 0; j < i; j++){//j < i
            if(execute_bg_cmd(cmds[j]) == 0){
                for(int j = 0; j <= i; j++){
                    if(cmds[j] != NULL){
                        free(cmds[j]);
                    }
                }
                return 0;
            }
        }
        if(execute_not_bg_cmd(cmds[i]) == 0){
            for(int j = 0; j <= i; j++){
                if(cmds[j] != NULL){
                    free(cmds[j]);
                }
            }
            return 0;
        }
    }
    else{//never reach here
        for(int j = 0; j <= i; j++){
            if(cmds[j] != NULL){
                free(cmds[j]);
            }
        }
        return 0;
    }
    for(int j = 0; j <= i; j++){
        if(cmds[j] != NULL){
            free(cmds[j]);
        }
    }
    return 1;
}

int main() {
    //init PATH as {"/bin"}
    PATH[0] = (char*)malloc(8);
    strcpy(PATH[0], "/bin");
    path_num = 1;
    //init a sigchld_handler to handle sigchld
    signal(SIGCHLD, sigchld_handler);
    //mainloop
    while(1) {
        printf("esh > ");
        fflush(stdout);
        // TODO
        // Show your intelligence

        //accept user's input
        char* input = (char*) malloc(1024 * sizeof(char));
        size_t len = 0;
        if(getline(&input, &len, stdin) == -1){
            //read EOF, return -1, exit esh
            break;
        }
        if(strcmp("exit\n", input) == 0){
            exit(0);
        }
        //check operator
        char* check_string = (char*) malloc(1024 * sizeof(char));
        strcpy(check_string, input);
        if(operator_legal_check(check_string) == 0){ //check whether operators are legal
            //printf("illegal operator\n");
            print_error_info();
            continue;
        }
        free(check_string);
        // based on priority of operator, we should split input in following sequence:
        // 1. ;
        // 2. & the cmd should be execute bg
        // 3. > cmd > filename: "ls | wc > 1.txt"
        // 4. | use pipe to pass output
        // separate cmds by ;
        char* cmd_string = (char*) malloc(1024 * sizeof(char));
        strcpy(cmd_string, input);
        char* cmds[1024];
        char *cmd = strtok(cmd_string, ";\n");
        int i = -1;
        while(cmd != NULL){
            i++;
            cmds[i] = (char* )malloc(strlen(cmd) + 1);
            strcpy(cmds[i], cmd);
            cmd = strtok(NULL, ";\n");
        }

        // execute every single cmd which doesn't contain ';'
        for(int j = 0; j <= i; j++){
            //printf("%s\n",cmds[j]);
            if(execute_cmd(cmds[j]) == 0){
                print_error_info();
            }
        }

        //free resources
        free(cmd_string);
        for(int j = 0; j <= i; j++){
            if(cmds[j] != NULL){
                free(cmds[j]);
            }
        }
        free(input);
    }

}
