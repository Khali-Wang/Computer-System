#include "cpu/cpu.h"

void set_CF_add(uint32_t result, uint32_t src, size_t data_size) {
	result = sign_ext(result & (0xFFFFFFFF >> (32 - data_size)), data_size);
	src = sign_ext(src & (0xFFFFFFFF >> (32 - data_size)), data_size);
	cpu.eflags.CF = result < src;
}

void set_ZF(uint32_t result, size_t data_size) {
	result = result & (0xFFFFFFFF >> (32 - data_size));
	cpu.eflags.ZF = (result == 0);
}

void set_SF(uint32_t result, size_t data_size) {
	result = sign_ext(result & (0xFFFFFFFF >> (32 - data_size)), data_size);
	cpu.eflags.SF = sign(result);
}

void set_PF(uint32_t result) {
    int cnt = 0;
    for(int i = 0; i < 8; i++){
        if(result & 1)cnt++;
        result >>= 1;
    }
    cpu.eflags.PF = (cnt % 2 == 0);
}

void set_OF_add(uint32_t result, uint32_t src, uint32_t dest, size_t data_size) {
	switch(data_size) {
		case 8:
			result = sign_ext(result & 0xFF, 8);
			src = sign_ext(src & 0xFF, 8);
			dest = sign_ext(dest & 0xFF, 8);
			break;
		case 16:
			result = sign_ext(result & 0xFFFF, 16);
			src = sign_ext(src & 0xFFFF, 16);
			dest = sign_ext(dest & 0xFFFF, 16);
			break;
		default: break;
	}
	if(sign(src) == sign(dest)) {
		if(sign(src) != sign(result))
			cpu.eflags.OF = 1;
		else
			cpu.eflags.OF = 0;
	} else {
		cpu.eflags.OF = 0;
	}
}


uint32_t alu_add(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_add(src, dest, data_size);
#else
    uint32_t res = dest + src;
    set_OF_add(res,src,dest,data_size);
    set_PF(res);
    set_SF(res,data_size);
    set_ZF(res,data_size);
    set_CF_add(res,src,data_size);
    return res & (0xFFFFFFFF >> (32 - data_size));
#endif
}

void set_CF_adc(uint32_t result, uint32_t src, size_t data_size) {
	result = sign_ext(result & (0xFFFFFFFF >> (32 - data_size)), data_size);
	src = sign_ext(src & (0xFFFFFFFF >> (32 - data_size)), data_size);
	if(cpu.eflags.CF == 1)
	    cpu.eflags.CF = result <= src;
	else
	    cpu.eflags.CF = result < src;
}


uint32_t alu_adc(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_adc(src, dest, data_size);
#else
    uint32_t res = dest + src + cpu.eflags.CF;
    set_OF_add(res,src,dest,data_size);
    set_PF(res);
    set_SF(res,data_size);
    set_ZF(res,data_size);
    set_CF_adc(res,src,data_size);
    return res & (0xFFFFFFFF >> (32 - data_size));
#endif
}

void set_CF_sub(uint32_t result, uint32_t dest, size_t data_size) {
	result = sign_ext(result & (0xFFFFFFFF >> (32 - data_size)), data_size);
	dest = sign_ext(dest & (0xFFFFFFFF >> (32 - data_size)), data_size);
	cpu.eflags.CF = result > dest;
}

void set_OF_sub(uint32_t result, uint32_t src, uint32_t dest, size_t data_size) {
	switch(data_size) {
		case 8:
			result = sign_ext(result & 0xFF, 8);
			src = sign_ext(src & 0xFF, 8);
			dest = sign_ext(dest & 0xFF, 8);
			break;
		case 16:
			result = sign_ext(result & 0xFFFF, 16);
			src = sign_ext(src & 0xFFFF, 16);
			dest = sign_ext(dest & 0xFFFF, 16);
			break;
		default: break;
	}
	if(sign(src) != sign(dest)) {
		if(sign(dest) != sign(result))//相当于正数＋正数或负数＋负数
			cpu.eflags.OF = 1;
		else
			cpu.eflags.OF = 0;
	} else {
		cpu.eflags.OF = 0;
	}
}

uint32_t alu_sub(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_sub(src, dest, data_size);
#else
    uint32_t res = dest - src;
    set_OF_sub(res,src,dest,data_size);
    set_PF(res);
    set_SF(res,data_size);
    set_ZF(res,data_size);
    set_CF_sub(res,dest,data_size);
    return res & (0xFFFFFFFF >> (32 - data_size));
#endif
}

void set_CF_sbb(uint32_t result, uint32_t dest, size_t data_size) {
	result = sign_ext(result & (0xFFFFFFFF >> (32 - data_size)), data_size);
	dest = sign_ext(dest & (0xFFFFFFFF >> (32 - data_size)), data_size);
	if(cpu.eflags.CF)
	    cpu.eflags.CF = result >= dest;
	else
	    cpu.eflags.CF = result > dest;
}

uint32_t alu_sbb(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_sbb(src, dest, data_size);
#else
	uint32_t res = dest - (src + cpu.eflags.CF);
    set_OF_sub(res,src,dest,data_size);
    set_PF(res);
    set_SF(res,data_size);
    set_ZF(res,data_size);
    set_CF_sbb(res,dest,data_size);
    return res & (0xFFFFFFFF >> (32 - data_size));
#endif
}

uint64_t alu_mul(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_mul(src, dest, data_size);
#else
    src =  src & (0xFFFFFFFF >> (32 - data_size));
    dest =  dest & (0xFFFFFFFF >> (32 - data_size));//防止传入的数高位不全为0
	uint64_t res =  (uint64_t)src * (uint64_t)dest;//若不转化为64位，乘法先算导致溢出
	if(data_size == 8){//res 存在AX中，结果不会超过16位，所以高（64-16）位都为0
	    if(res>>8 == 0)//res>>8即为AH
	        cpu.eflags.CF = cpu.eflags.OF = 0;
	    else
	        cpu.eflags.CF = cpu.eflags.OF = 1;
	}
	else if(data_size == 16){
	    if(res>>16 == 0)//i386手册:DX contain the high-order 16 bits of the product.
	        cpu.eflags.CF = cpu.eflags.OF = 0;
	    else
	        cpu.eflags.CF = cpu.eflags.OF = 1;
	}
	else{//32
	    if(res>>32 == 0)//i386手册:EDX contains the high-order 32 bits of the product.
	        cpu.eflags.CF = cpu.eflags.OF = 0;
	    else
	        cpu.eflags.CF = cpu.eflags.OF = 1;
	}
	return res;
#endif
}

int64_t alu_imul(int32_t src, int32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_imul(src, dest, data_size);
#else
    src =  sign_ext(src & (0xFFFFFFFF >> (32 - data_size)), data_size);
    dest =  sign_ext(dest & (0xFFFFFFFF >> (32 - data_size)), data_size);//防止传入的数高位不全为符号位
	int64_t res =  (int64_t)src * (int64_t)dest;//若不转化为64位，乘法先算导致溢出
	if(data_size == 8){
	    if(res>>8 == 0)
	        cpu.eflags.CF = cpu.eflags.OF = 0;
	    else
	        cpu.eflags.CF = cpu.eflags.OF = 1;
	}
	else if(data_size == 16){
	    if(res>>16 == 0)//DX contain the high-order 16 bits of the product.
	        cpu.eflags.CF = cpu.eflags.OF = 0;
	    else
	        cpu.eflags.CF = cpu.eflags.OF = 1;
	}
	else{//32
	    if(res>>32 == 0)//EDX contains the high-order 32 bits of the product.
	        cpu.eflags.CF = cpu.eflags.OF = 0;
	    else
	        cpu.eflags.CF = cpu.eflags.OF = 1;
	}
	return res;
#endif
}

// need to implement alu_mod before testing
uint32_t alu_div(uint64_t src, uint64_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_div(src, dest, data_size);
#else
    //src = src & (0xFFFFFFFFFFFFFFFF >> (64 - data_size));
    //dest = dest & (0xFFFFFFFFFFFFFFFF >> (64 - data_size));
    uint32_t res =  dest / src;
    return res;
#endif
}

// need to implement alu_imod before testing
int32_t alu_idiv(int64_t src, int64_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_idiv(src, dest, data_size);
#else
	int32_t res = dest / src;
	return res;
#endif
}

uint32_t alu_mod(uint64_t src, uint64_t dest)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_mod(src, dest);
#else
	uint32_t res = dest % src;
	return res;
#endif
}

int32_t alu_imod(int64_t src, int64_t dest)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_imod(src, dest);
#else
	int32_t res = dest % src;
	return res;
#endif
}

uint32_t alu_and(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_and(src, dest, data_size);
#else
	uint32_t res = src & dest;
	cpu.eflags.CF = cpu.eflags.OF = 0;
	set_PF(res);
    set_SF(res, data_size);
    set_ZF(res, data_size);
	return res & (0xFFFFFFFF >> (32 - data_size));
#endif
}

uint32_t alu_xor(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_xor(src, dest, data_size);
#else
	uint32_t res = src ^ dest;
	cpu.eflags.CF = cpu.eflags.OF = 0;
	set_PF(res);
    set_SF(res, data_size);
    set_ZF(res, data_size);
	return res & (0xFFFFFFFF >> (32 - data_size));
#endif
}

uint32_t alu_or(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_or(src, dest, data_size);
#else
	uint32_t res = src | dest;
	cpu.eflags.CF = cpu.eflags.OF = 0;
	set_PF(res);
    set_SF(res, data_size);
    set_ZF(res, data_size);
	return res & (0xFFFFFFFF >> (32 - data_size));
#endif
}

void set_OF_shl(uint32_t res,uint32_t data_size){
    cpu.eflags.OF = !(sign((res << (32 - data_size))) == cpu.eflags.CF);
}

uint32_t alu_shl(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_shl(src, dest, data_size);
#else
    uint32_t res = dest;
	while(src--){
	    cpu.eflags.CF = sign((res << (32 - data_size)));//注意操作数只有data_size位
	    res <<= 1;
	}
	set_PF(res);
    set_SF(res, data_size);
    set_ZF(res, data_size);
    set_OF_shl(res,data_size);
	return res & (0xFFFFFFFF >> (32 - data_size));
#endif
}

uint32_t alu_shr(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_shr(src, dest, data_size);
#else
	uint32_t res = dest & (0xFFFFFFFF >> (32 - data_size));//防止传入的数高位不全为0，导致移位补的不是0
	while(src--){
	    cpu.eflags.CF = 1 & res;
	    res >>= 1;
	}
	set_PF(res);
    set_SF(res, data_size);
    set_ZF(res, data_size);
    cpu.eflags.OF = sign(dest << (32 - data_size));
	return res & (0xFFFFFFFF >> (32 - data_size));
#endif
}

uint32_t alu_sar(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_sar(src, dest, data_size);
#else
	int32_t res = sign_ext(dest, data_size);//用int保证右移补进来的位仍为符号位
	while(src--){
	    cpu.eflags.CF = 1 & res;
	    res >>= 1;
	}
	set_PF(res);
    set_SF(res, data_size);
    set_ZF(res, data_size);
    cpu.eflags.OF = 0;
	return res & (0xFFFFFFFF >> (32 - data_size));
#endif
}

uint32_t alu_sal(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_sal(src, dest, data_size);
#else
	uint32_t res = dest;
	while(src--){
	    cpu.eflags.CF = sign((res << (32 - data_size)));
	    res <<= 1;
	}
	set_PF(res);
    set_SF(res, data_size);
    set_ZF(res, data_size);
    set_OF_shl(res,data_size);
	return res & (0xFFFFFFFF >> (32 - data_size));
#endif
}
