#include "cpu/instr.h"

static void instr_execute_2op()
{
	operand_read(&opr_src);
	opr_dest.val = opr_src.val;
	operand_write(&opr_dest);
}

make_instr_impl_2op(mov, r, rm, b)
make_instr_impl_2op(mov, r, rm, v)
make_instr_impl_2op(mov, rm, r, b)
make_instr_impl_2op(mov, rm, r, v)
make_instr_impl_2op(mov, i, rm, b)
make_instr_impl_2op(mov, i, rm, v)
make_instr_impl_2op(mov, i, r, b)
make_instr_impl_2op(mov, i, r, v)
make_instr_impl_2op(mov, a, o, b)
make_instr_impl_2op(mov, a, o, v)
make_instr_impl_2op(mov, o, a, b)
make_instr_impl_2op(mov, o, a, v)
/*
make_instr_func(mov_rm2s_8e){
    int len = 1;

    OPERAND rm, sreg;
    rm.data_size = sreg.data_size = 16;
    rm.type = OPR_MEM;
    len += modrm_r_rm(eip + 1, &sreg, &rm);//先当做寄存器，处理modrm字节
    operand_read(&rm);
    sreg.type = OPR_SREG;//改回段寄存器
    sreg.val = rm.val;
    operand_write(&sreg);

    return len;
}

make_instr_func(mov_r2c_20){
    int len = 1;

    OPERAND creg, r;
    r.data_size = creg.data_size = 32;
    r.type = OPR_REG;
    len += modrm_r_rm(eip + 1, &creg, &r);
    operand_read(&r);
    creg.type = OPR_CREG;
    creg.val = r.val;
    operand_write(&creg);

    return len;
}

make_instr_func(mov_c2r_22){
    int len = 1;

    OPERAND creg, r;
    r.data_size = creg.data_size = 32;
    len += modrm_r_rm(eip + 1, &r, &creg);
    creg.type = OPR_CREG;
    operand_read(&creg);
    r.type = OPR_REG;
    r.val = creg.val;
    operand_write(&r);

    return len;
}*/

make_instr_func(mov_rm2s_8e){
    int len = 1;
    OPERAND rm;
    rm.data_size = 16;
    len += modrm_rm(eip + 1, &rm);
    operand_read(&rm);
    cpu.segReg[3].val = rm.val;
    load_sreg(3);
    return len;
}

make_instr_func(mov_c2r_22){
    int len = 1;
    OPERAND r, rm;
    r.data_size = 32;
    rm.data_size = 32;
    len += modrm_r_rm(eip + 1, &r, &rm);

    rm.type = OPR_CREG;
    operand_read(&rm);
    r.val = rm.val;
    operand_write(&r);

    return len;
}

make_instr_func(mov_r2c_20){
    int len = 1;
    OPERAND r, rm;
    r.data_size = 32;
    rm.data_size = 32;
    len += modrm_r_rm(eip + 1, &r, &rm);

    operand_read(&rm);
    r.type = OPR_CREG;
    r.val = rm.val;
    operand_write(&r);

    return len;
}

make_instr_func(mov_zrm82r_v) {
	int len = 1;
	OPERAND r, rm;
	r.data_size = data_size;
	rm.data_size = 8;
	len += modrm_r_rm(eip + 1, &r, &rm);

	operand_read(&rm);
	r.val = rm.val;
	operand_write(&r);

	print_asm_2("mov", "", len, &rm, &r);
	return len;
}

make_instr_func(mov_zrm162r_l) {
        int len = 1;
        OPERAND r, rm;
        r.data_size = 32;
        rm.data_size = 16;
        len += modrm_r_rm(eip + 1, &r, &rm);

        operand_read(&rm);
        r.val = rm.val;
        operand_write(&r);
	print_asm_2("mov", "", len, &rm, &r);
        return len;
}

make_instr_func(mov_srm82r_v) {
        int len = 1;
        OPERAND r, rm;
        r.data_size = data_size;
        rm.data_size = 8;
        len += modrm_r_rm(eip + 1, &r, &rm);

	operand_read(&rm);
        r.val = sign_ext(rm.val, 8);
        operand_write(&r);
	print_asm_2("mov", "", len, &rm, &r);
        return len;
}

make_instr_func(mov_srm162r_l) {
        int len = 1;
        OPERAND r, rm;
        r.data_size = 32;
        rm.data_size = 16;
        len += modrm_r_rm(eip + 1, &r, &rm);
        operand_read(&rm);
        r.val = sign_ext(rm.val, 16);
        operand_write(&r);

	print_asm_2("mov", "", len, &rm, &r);
        return len;
}
