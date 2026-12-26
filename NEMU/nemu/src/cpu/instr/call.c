#include "cpu/instr.h"
/*
Put the implementations of `call' instructions here.
*/

make_instr_func(call_e8){
    OPERAND rel, top;
    rel.addr = eip + 1;
    rel.type = OPR_IMM;
    rel.data_size = data_size;
    rel.sreg = SREG_CS;
    operand_read(&rel);

    top.type = OPR_MEM;
    top.data_size = data_size;
    cpu.eip += 1 + data_size / 8;//下一条指令的地址
    top.sreg = SREG_SS;
    top.val = cpu.eip;

    //rel.val = sign_ext(rel.val, rel.data_size);
    if(data_size == 16){
        cpu.esp -= 2;
        top.addr = cpu.esp;
        operand_write(&top);
        //接下来按手册修改eip
        cpu.eip = (cpu.eip + rel.val) & 0x0000ffff;
    }
    else if(data_size == 32){
        cpu.esp -= 4;
        top.addr = cpu.esp;
        operand_write(&top);
        //eip
        cpu.eip += rel.val;
    }
    return 0;
}

make_instr_func(call_ff_3){
    int len = 1;
    OPERAND m,top;
    m.type = OPR_MEM;
    m.data_size = data_size;
    len += modrm_rm(eip + 1,&m);
    operand_read(&m);
    if(data_size == 16){
        cpu.esp -= 2;
        top.val = cpu.eip + len;
        m.val = m.val & 0x0000ffff;
    }
    else{
        cpu.esp -= 4;
        top.val =  cpu.eip + len;
    }
    top.addr = cpu.esp;
    top.type = OPR_MEM;
    top.sreg = SREG_SS;
    top.data_size = data_size;
    operand_write(&top);
    cpu.eip = m.val;
    return 0;
}
