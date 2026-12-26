#ifndef __INSTR_PUSH_H__
#define __INSTR_PUSH_H__
/*
Put the declarations of `push' instructions here.
*/
make_instr_func(push_r_v);//50 ~ 57
make_instr_func(push_i_b);//6a
make_instr_func(push_i_v);//68
make_instr_func(push_rm_v);//ff Group5 6

make_instr_func(pusha);
#endif
