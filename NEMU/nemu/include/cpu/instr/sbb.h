#ifndef __INSTR_SBB_H__
#define __INSTR_SBB_H__
/*
Put the declarations of `sbb' instructions here.
*/
make_instr_func(sbb_i2a_b);//1c
make_instr_func(sbb_i2a_v);//1d
make_instr_func(sbb_i2rm_b);//80 grp1 3
make_instr_func(sbb_i2rm_v);//81 grp1 3
make_instr_func(sbb_i2rm_bv);//83 grp 3
make_instr_func(sbb_r2rm_b);//18
make_instr_func(sbb_r2rm_v);//19
make_instr_func(sbb_rm2r_b);//1a
make_instr_func(sbb_rm2r_v);//1b
#endif
