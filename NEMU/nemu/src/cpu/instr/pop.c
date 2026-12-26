#include "cpu/instr.h"
/*
Put the implementations of `pop' instructions here.
*/

static void instr_execute_1op(){
    OPERAND top;
    top.type = OPR_MEM;
    top.addr = cpu.esp;
    top.sreg = SREG_SS;
    top.data_size = data_size;
    operand_read(&top);

    opr_src.val = top.val;

    operand_write(&opr_src);

    cpu.esp += data_size / 8;
}
make_instr_impl_1op(pop,r,v);


make_instr_func(popa){
    OPERAND top;
    top.type = OPR_MEM;
    top.sreg = SREG_SS;
    top.data_size = 32;

    for (int i = 7; i >= 0; i--){
        top.addr = cpu.esp;
        operand_read(&top);
        if(i != 4){
            cpu.gpr[i].val = top.val;
        }
        cpu.esp += 4;
    }
    return 1;
}
