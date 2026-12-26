#include "cpu/intr.h"
#include "cpu/instr.h"
#include "memory/memory.h"

void raise_intr(uint8_t intr_no)
{
#ifdef IA32_INTR
	OPERAND top;
	top.data_size = 32;
	top.sreg = SREG_SS;
	top.type = OPR_MEM;

	cpu.esp -= 4;
	top.addr = cpu.esp;
	top.val = cpu.eflags.val;
	operand_write(&top);

	cpu.esp -= 4;
	top.addr = cpu.esp;
	top.val = cpu.cs.val;
	operand_write(&top);

	cpu.esp -= 4;
	top.addr = cpu.esp;
	top.val = cpu.eip;
	operand_write(&top);

	GateDesc* gdsc =(GateDesc*)((uint8_t*)hw_mem + page_translate(cpu.idtr.base + 8 * intr_no));
	uint32_t addr = (gdsc -> offset_31_16 << 16) + gdsc -> offset_15_0;
	uint32_t Cs = gdsc -> selector;

	if(gdsc -> type == 0xe){
	    cpu.eflags.IF = 0;
	}

	cpu.cs.val = Cs;
	cpu.eip = addr;

#endif
}


void raise_sw_intr(uint8_t intr_no)
{
	// return address is the next instruction
	cpu.eip += 2;
	raise_intr(intr_no);
}
