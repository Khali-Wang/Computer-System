#include "nemu.h"
#include "cpu/cpu.h"
#include "memory/memory.h"
#include "device/mm_io.h"
#include <memory.h>
#include <stdio.h>

uint8_t hw_mem[MEM_SIZE_B];

uint32_t hw_mem_read(paddr_t paddr, size_t len)
{
	uint32_t ret = 0;
	memcpy(&ret, hw_mem + paddr, len);
	return ret;
}

void hw_mem_write(paddr_t paddr, size_t len, uint32_t data)
{
	memcpy(hw_mem + paddr, &data, len);
}

uint32_t paddr_read(paddr_t paddr, size_t len)
{
	uint32_t ret = 0;
#ifdef HAS_DEVICE_VGA
    int ismm = is_mmio(paddr);
    if(ismm != -1){
        return mmio_read(paddr, len, ismm);
    }
#endif

#ifdef CACHE_ENABLED
    ret = cache_read(paddr, len);
#else
    //printf("hw_mem_read! %x\n",paddr);
	ret = hw_mem_read(paddr, len);
#endif
	return ret;
}

void paddr_write(paddr_t paddr, size_t len, uint32_t data)
{
#ifdef HAS_DEVICE_VGA
    int ismm = is_mmio(paddr);
    if(ismm != -1){
        return mmio_write(paddr, len, data, ismm);
    }
#endif
#ifdef CACHE_ENABLED
    cache_write(paddr, len, data);
#else
	hw_mem_write(paddr, len, data);
#endif
}

uint32_t laddr_read(laddr_t laddr, size_t len)
{
#ifdef IA32_PAGE
    paddr_t paddr = laddr;
    //printf("cr0.pe == %x, cr0.pg == %x\n",cpu.cr0.pe, cpu.cr0.pg);
    if(cpu.cr0.pe == 1 && cpu.cr0.pg == 1){
        uint32_t p1 = laddr >> 12, p2 = (laddr + len - 1) >> 12;
        if(p1 != p2){//两部分在不同的页中
	        uint32_t left = ((p1 + 1) << 12) - laddr;//下一页的开始地址 - laddr
	        uint32_t low = paddr_read(page_translate(laddr), left);
	        uint32_t high = paddr_read(page_translate(((p1 + 1) << 12)), len - left);
	        return (high << (8 * left)) + low;//小端方式
	    }
	    else{
	        paddr = page_translate(laddr);
	        //printf("laddr = %x,paddr = %x\n ",laddr,paddr);
	        return paddr_read(paddr, len);
	    }
    }
    else return paddr_read(paddr, len);
#else
	return paddr_read(laddr, len);
#endif
}

void laddr_write(laddr_t laddr, size_t len, uint32_t data)
{
#ifdef IA32_PAGE
    paddr_t paddr = laddr;
    //printf("cr0.pg == %x\n",cpu.cr0.pg);
    if(cpu.cr0.pe == 1 && cpu.cr0.pg == 1){
        //laddr = page_translate(laddr);
        uint32_t p1 = laddr >> 12, p2 = (laddr + len - 1) >> 12;
        if(p1 != p2){
	        uint32_t left = ((p1 + 1) << 12) - laddr;
	        uint32_t low = data & (0xFFFFFFFF >> (32 - 8 * left));//分两部分写入不同的页，高32 - 8 * left的位清零
	        uint32_t high = data >> (32 - 8 * left);
	        paddr_write(page_translate(laddr), left, low);
	        paddr_write(page_translate((((laddr >> 12) + 1) << 12)), len - left, high);
	    }
	    else{
	        paddr = page_translate(laddr);
	       // printf("laddr = %x,paddr = %x\n ",laddr,paddr);
	        paddr_write(paddr, len, data);
	    }
    }
    else {//printf("laddr = %x,paddr = %x\n ",laddr,paddr);
    paddr_write(paddr, len, data);}
#else
	paddr_write(laddr, len, data);
#endif
}


uint32_t vaddr_read(vaddr_t vaddr, uint8_t sreg, size_t len)
{
	assert(len == 1 || len == 2 || len == 4);
#ifdef IA32_SEG
    laddr_t laddr = vaddr;
    if(cpu.cr0.pe == 1){
        laddr = segment_translate(vaddr, sreg);
    }
    return laddr_read(laddr, len);
#else
	return laddr_read(vaddr, len);
#endif
}

void vaddr_write(vaddr_t vaddr, uint8_t sreg, size_t len, uint32_t data)
{
	assert(len == 1 || len == 2 || len == 4);
#ifdef IA32_SEG
    laddr_t laddr = vaddr;
    if(cpu.cr0.pe == 1){
        laddr = segment_translate(vaddr, sreg);
    }
    laddr_write(laddr, len, data);
#else
	laddr_write(vaddr, len, data);
#endif
}

void init_mem()
{
	// clear the memory on initiation
	memset(hw_mem, 0, MEM_SIZE_B);
#ifdef CACHE_ENABLED
    init_cache();
#endif
#ifdef TLB_ENABLED
	make_all_tlb();
	init_all_tlb();
#endif
}

uint32_t instr_fetch(vaddr_t vaddr, size_t len)
{
	assert(len == 1 || len == 2 || len == 4);
	return vaddr_read(vaddr, SREG_CS, len);
}

uint8_t *get_mem_addr()
{
	return hw_mem;
}
