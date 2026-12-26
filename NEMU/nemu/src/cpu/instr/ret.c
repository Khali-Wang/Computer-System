#include "cpu/instr.h"
/*
Put the implementations of `ret' instructions here.
*/

make_instr_func(ret){
    OPERAND top;
    top.type = OPR_MEM;
    top.data_size = data_size;
    top.addr = cpu.esp;
    top.sreg = SREG_SS;
    operand_read(&top);
    if(data_size == 32){
        cpu.eip = top.val;
        cpu.esp += 4;
    }
    else if(data_size == 16){
        cpu.eip = top.val & 0x0000ffff;
        cpu.esp += 2;
    }
    return 0;
}

make_instr_func(ret_imm16){
    OPERAND top, imm16;
    top.type = OPR_MEM;
    top.data_size = data_size;
    top.addr = cpu.esp;
    imm16.type = OPR_IMM;
    imm16.data_size = 16;
    imm16.addr = eip + 1;
    operand_read(&top);
    operand_read(&imm16);
    if(data_size == 32){
        cpu.eip = top.val;
        cpu.esp += 4;
    }
    else if(data_size == 16){
        cpu.eip = top.val & 0x0000ffff;
        cpu.esp += 2;
    }
    cpu.esp += imm16.val;
    return 0;
}
