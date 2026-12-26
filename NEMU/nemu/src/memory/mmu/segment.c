#include "cpu/cpu.h"
#include "memory/memory.h"

// return the linear address from the virtual address and segment selector
uint32_t segment_translate(uint32_t offset, uint8_t sreg)
{

	uint32_t res = cpu.segReg[sreg].base + offset;
	return res;
}

// load the invisible part of a segment register
void load_sreg(uint8_t sreg)
{

	uint32_t addr = (uint32_t)hw_mem + cpu.gdtr.base + 8 * cpu.segReg[sreg].index;//把线性地址当做物理地址，在引入分页后需不需要修改?
	SegDesc* descriptor = (SegDesc*) addr;
	assert(descriptor -> granularity == 1);
	cpu.segReg[sreg].base = descriptor -> base_15_0 + (descriptor -> base_23_16 << 16) + (descriptor -> base_31_24 << 24);
	assert(cpu.segReg[sreg].base == 0);
	cpu.segReg[sreg].limit = descriptor -> limit_15_0 + (descriptor -> limit_19_16 << 16);
	assert(cpu.segReg[sreg].limit == 0xfffff);
	cpu.segReg[sreg].type = descriptor -> type + (descriptor -> segment_type << 4);
	cpu.segReg[sreg].privilege_level = descriptor -> privilege_level;
	cpu.segReg[sreg].soft_use = descriptor -> soft_use;
}
