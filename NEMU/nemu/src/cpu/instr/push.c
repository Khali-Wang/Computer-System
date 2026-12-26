#include "cpu/instr.h"
#include<stdio.h>
/*
Put the implementations of `push' instructions here.
*/

static void instr_execute_1op(){
    //printf("push\n");
    operand_read(&opr_src);
    if(opr_src.data_size == 8){
        opr_src.val = sign_ext(opr_src.val,8);
    }
    OPERAND top;
    cpu.esp -= data_size / 8;
    top.addr = cpu.esp;
    top.type = OPR_MEM;
    top.sreg = SREG_SS;
    top.val = opr_src.val;
    top.data_size = data_size;
    operand_write(&top);
}
make_instr_impl_1op(push,r,v);//50 ~ 57
make_instr_impl_1op(push,i,b);//6a
make_instr_impl_1op(push,i,v);//68
make_instr_impl_1op(push,rm,v);//ff Group 6

make_instr_func(pusha){
    uint32_t ESP = cpu.esp;
    OPERAND top;
    top.type = OPR_MEM;
    top.data_size = 32;
    top.sreg = SREG_SS;
    for (int i = 0;i <= 7; i++){
        cpu.esp -= 4;
        top.addr = cpu.esp;
        if(i == 4){
            top.val = ESP;
        }
        else{
            top.val = cpu.gpr[i].val;
        }
        operand_write(&top);
    }
    return 1;
}
