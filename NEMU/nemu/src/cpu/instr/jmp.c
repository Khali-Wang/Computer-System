#include "cpu/instr.h"

make_instr_func(jmp_near)
{
        OPERAND rel;
        rel.type = OPR_IMM;
        rel.sreg = SREG_CS;
        rel.data_size = data_size;
        rel.addr = eip + 1;

        operand_read(&rel);

        int offset = sign_ext(rel.val, data_size);
        // thank Ting Xu from CS'17 for finding this bug
        print_asm_1("jmp", "", 1 + data_size / 8, &rel);

        cpu.eip += offset;

        return 1 + data_size / 8;
}


make_instr_func(jmp_short){
    OPERAND rel8;
    rel8.type = OPR_IMM;
    rel8.addr = eip + 1;
    rel8.data_size = 8;
    rel8.sreg = SREG_CS;
    operand_read(&rel8);

    cpu.eip += sign_ext(rel8.val, 8);

    return 2; // 1 + rel.data_size / 8;
}

make_instr_func(jmp_near_indirect_ff4){
    OPERAND rm;

    rm.type = OPR_MEM;
    rm.data_size = data_size;
    int len =  1;
    len += modrm_rm(eip + 1, &rm);
    operand_read(&rm);

    if(data_size == 16){
        cpu.eip = rm.val & 0x0000ffff;
    }
    else if(data_size == 32){
        cpu.eip = rm.val;
    }
    return 0;
}


make_instr_func(jmp_ea){//装载CS段寄存器
    OPERAND m;

    m.data_size = data_size;
    m.type = OPR_IMM;
    m.sreg = SREG_CS;
    m.addr = eip + 1;
    operand_read(&m);

    cpu.eip = m.val;

    if(data_size == 16){
        m.addr += 2;
    }
    else{
        m.addr += 4;
    }
    m.type = OPR_IMM;
    m.sreg = SREG_CS;
    m.data_size = 16;
    operand_read(&m);

    cpu.segReg[1].val = m.val;
    load_sreg(1);//初始化invisible part
    return 0;
}
