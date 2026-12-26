#ifndef __INSTR_MUL_H__
#define __INSTR_MUL_H__

make_instr_func(mul_rm2a_b);
make_instr_func(mul_rm2a_v);

make_instr_func(imul_rm2r_v);//0f af
make_instr_func(imul_rm2a_b);//f6 grp3 5
make_instr_func(imul_rm2a_v);//f7 grp3 5
make_instr_func(imul_irm2r_v);//69
make_instr_func(imul_i8rm2r_v);//6b

#endif
