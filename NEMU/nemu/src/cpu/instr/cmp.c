#include "cpu/instr.h"
/*
Put the implementations of `cmp' instructions here.
*/
static void instr_execute_2op(){
    operand_read(&opr_src);
	operand_read(&opr_dest);
	opr_dest.val = sign_ext(opr_dest.val, opr_dest.data_size);
	opr_src.val = sign_ext(opr_src.val,opr_src.data_size);//手册第287页要求对减数进行符号拓展
	alu_sub(opr_src.val, opr_dest.val, data_size);
}

//根据手册实现下列函数
make_instr_impl_2op(cmp,i,rm,bv);//83 Group1 7
make_instr_impl_2op(cmp,i,a,b);//3c
make_instr_impl_2op(cmp,i,a,v);//3d
make_instr_impl_2op(cmp,i,rm,b);//80 Group1 7
make_instr_impl_2op(cmp,i,rm,v);//81 Group1 7
make_instr_impl_2op(cmp,r,rm,b);//38
make_instr_impl_2op(cmp,r,rm,v);//39
make_instr_impl_2op(cmp,rm,r,b);//3A
make_instr_impl_2op(cmp,rm,r,v);//3B
