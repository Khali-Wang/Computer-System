#include "cpu/instr.h"
/*
Put the implementations of `iret' instructions here.
*/

make_instr_func(iret){
    OPERAND top;
    top.data_size = 32;
    top.sreg = SREG_SS;
    top.type = OPR_MEM;
    top.addr = cpu.esp;

    operand_read(&top);
    cpu.eip = top.val;
    cpu.esp += 4;

    top.data_size = 16;
    top.addr = cpu.esp;
    operand_read(&top);
    cpu.cs.val = top.val & 0xffff;
    cpu.esp += 4;

    top.data_size = 32;
    top.addr = cpu.esp;
    operand_read(&top);
    cpu.eflags.val = top.val;
    cpu.esp += 4;

    return 0;
}
