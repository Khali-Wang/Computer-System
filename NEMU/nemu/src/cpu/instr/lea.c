#include "cpu/instr.h"
/*
Put the implementations of `lea' instructions here.
*/
/*
static void instr_execute_2op(){
    opr_dest.val = opr_src.addr;
    operand_write(&opr_dest);
}
*/
//make_instr_impl_2op(lea,rm,r,v);

make_instr_func(lea_rm2r_v){
    int len = 1;
    OPERAND rm,r;
    rm.data_size = r.data_size = data_size;
    len += modrm_r_rm(eip + 1,&r, &rm);

    r.val = rm.addr;

    operand_write(&r);
    return len;
}
