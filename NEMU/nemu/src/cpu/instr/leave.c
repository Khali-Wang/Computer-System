#include "cpu/instr.h"

/*
Put the implementations of `leave' instructions here.
*/


make_instr_func(leave){
    OPERAND top;
    cpu.esp = cpu.ebp;//movl %ebp %esp
    top.addr = cpu.esp;

    top.data_size = data_size;
    top.type = OPR_MEM;
    top.sreg = SREG_SS;
    operand_read(&top);

    cpu.ebp = top.val & (0xffffffff >> (32 - data_size));
    cpu.esp += data_size / 8;
    return 1;
}
