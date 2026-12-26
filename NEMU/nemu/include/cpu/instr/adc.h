#ifndef __INSTR_ADC_H__
#define __INSTR_ADC_H__
/*
Put the declarations of `adc' instructions here.
*/
make_instr_func(adc_i2a_b);//14
make_instr_func(adc_i2a_v);//15
make_instr_func(adc_i2rm_b);//80 grp1 2
make_instr_func(adc_i2rm_v);//81 grp1 2
make_instr_func(adc_i2rm_bv);//83 grp 2
make_instr_func(adc_r2rm_b);//10
make_instr_func(adc_r2rm_v);//11
make_instr_func(adc_rm2r_b);//12
make_instr_func(adc_rm2r_v);//13
#endif
