#ifndef __INSTR_TEST_H__
#define __INSTR_TEST_H__
/*
Put the declarations of `test' instructions here.
*/
make_instr_func(test_i2a_b);//a8
make_instr_func(test_i2a_v);//a9
make_instr_func(test_i2rm_b);//f6 grp3 0
make_instr_func(test_i2rm_v);//f7 grp3 0
make_instr_func(test_r2rm_b);//84
make_instr_func(test_r2rm_v);//85
#endif
