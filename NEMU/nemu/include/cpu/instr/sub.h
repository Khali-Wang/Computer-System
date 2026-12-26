#ifndef __INSTR_SUB_H__
#define __INSTR_SUB_H__
/*
Put the declarations of `sub' instructions here.
*/
make_instr_func(sub_i2a_b);//2c
make_instr_func(sub_i2a_v);//2d
make_instr_func(sub_i2rm_b);//80 grp1 5
make_instr_func(sub_i2rm_v);//81 grp1 5
make_instr_func(sub_i2rm_bv);//83 grp1 5
make_instr_func(sub_r2rm_b);//28
make_instr_func(sub_r2rm_v);//29
make_instr_func(sub_rm2r_b);//2a
make_instr_func(sub_rm2r_v);//2b
#endif
