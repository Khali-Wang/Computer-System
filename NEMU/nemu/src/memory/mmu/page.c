#include "cpu/cpu.h"
#include "memory/memory.h"

// translate from linear address to physical address

paddr_t page_translate(laddr_t laddr)
{
#ifndef TLB_ENABLED
    uint32_t DIR = (laddr >> 22) & 0x3ff;
    uint32_t PAGE = (laddr >> 12) & 0x3ff;
    uint32_t OFFSET =  laddr & 0xfff;
    paddr_t pde_addr = (paddr_t)hw_mem + (cpu.cr3.pdbr << 12) + 4 * DIR;
    PDE* pde = (PDE*) pde_addr;
    //if(pde->present != 1)
        //printf("gdtr == %x \n cr3 == %x\n pde_addr == %x\n laddr = %x \n eip == %x\n",cpu.gdtr.base, cpu.cr3.val ,pde_addr, laddr, cpu.eip);
    assert(pde->present == 1);
    paddr_t pte_addr = (paddr_t)hw_mem + (pde->page_frame << 12) + 4 * PAGE;
    PTE* pte = (PTE*) pte_addr;
    //if(pte->present != 1)printf("\neip == %x\n",cpu.eip);
    assert(pte->present == 1);
    paddr_t res = (pte->page_frame << 12) + OFFSET;
    return res;
#else
	return tlb_read(laddr) | (laddr & PAGE_MASK);
#endif
}
