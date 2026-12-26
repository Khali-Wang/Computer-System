#include "cpu/instr.h"
/*
Put the implementations of `lidt' instructions here.
*/
#ifdef IA32_INTR
make_instr_func(lidt){
    //printf("\nlidt addr == %x\n",cpu.eip);
    int len = 1;

    OPERAND m;
    m.type = OPR_MEM;
    m.data_size = 16;

    len += modrm_rm(eip + 1, &m);
    operand_read(&m);
    cpu.idtr.limit = m.val;

    m.data_size = 32;
    m.addr += 2;
    operand_read(&m);
    cpu.idtr.base = m.val;

    return len;
}
#endif
