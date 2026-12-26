#include "memory/mmu/cache.h"
#include "memory/memory.h"

#ifdef CACHE_ENABLED

CacheLine Cache[1024];

extern uint8_t hw_mem[];
extern uint32_t hw_mem_read(paddr_t paddr, size_t len);
extern void hw_mem_write(paddr_t paddr, size_t len, uint32_t data);

// init the cache
void init_cache()
{
	// implement me in PA 3-1
	for(int i = 0; i < 1024; i++){
	    Cache[i].valid_bit = 0;
        Cache[i].tag = 0;
	}
}

// write data to cache
void cache_write(paddr_t paddr, size_t len, uint32_t data)
{
	// implement me in PA 3-1
	uint32_t addr_in_block = paddr & 0x3f;
	uint32_t group_number = (paddr >> 6) & 0x7f;
	uint32_t tag = (paddr >> 13) & 0x7ffff;

    for(int i = 0; i < 8; i++){
        if(Cache[group_number * 8 + i].tag == tag
        && Cache[group_number * 8 + i].valid_bit){//HIT
            if(addr_in_block + len <= 64){
                memcpy(&Cache[group_number * 8 + i].data[addr_in_block], &data, len);
                //hw_mem_write(paddr, len, data);
                break;
            }
            else {
                uint32_t left = 64 - addr_in_block;
                uint32_t right = len - left;
                paddr_t next = paddr + left;
                cache_write(paddr, left, data);
                cache_write(next, right, data >> (left * 8));
                //hw_mem_write(paddr, len, data);
                break;
            }
        }
    }

    hw_mem_write(paddr, len, data);

	return;
}

// read data from cache
uint32_t cache_read(paddr_t paddr, size_t len)
{
	// implement me in PA 3-1
	uint32_t addr_in_block = paddr & 0x3f;
	uint32_t group_number = (paddr >> 6) & 0x7f;
	uint32_t tag = (paddr >> 13) & 0x7ffff;

	uint32_t data = 0;

	int i = 0; bool flag = 0;
	for(i = 0; i < 8; i++){
	    if(Cache[group_number * 8 + i].tag == tag
        && Cache[group_number * 8 + i].valid_bit){//HIT
            if(addr_in_block + len <= 64){
                memcpy(&data, &(Cache[group_number * 8 + i].data[addr_in_block]), len);
                break;
            }
            else {
                uint32_t left = 64 - addr_in_block;
                uint32_t right = len - left;
                paddr_t next = paddr + left;
                uint32_t data_left = 0; data_left = cache_read(paddr, left);
                uint32_t data_right = 0; data_right = cache_read(next, right);
                data_right = data_right << (left * 8);
                data = data_left + data_right;
                break;
            }
        }
        if(i == 7) flag = 1;
	}
	if(flag && (i == 8)){
	    if(len + addr_in_block <= 64){
            int j = 0; bool f = 0;
            for(j = 0; j < 8; j++){
                if (Cache[group_number * 8 + j].valid_bit == 0){
                    Cache[group_number * 8 + j].valid_bit = 1;
                    Cache[group_number * 8 + j].tag = tag;
                    memcpy(Cache[group_number * 8 + j].data,
                        hw_mem + paddr - addr_in_block, 64);//把整个块拷贝过来
                    data = cache_read(paddr,len);
                    break;
                }
                if(j == 7) f = 1;
            }
            if((j == 8) && f){//随机选取一个组中块修改
                int random_idx = paddr % 8;//不调用库函数减少运行时间
                Cache[group_number * 8 + random_idx].valid_bit = 1;
                Cache[group_number * 8 + random_idx].tag = tag;
                memcpy(Cache[group_number * 8 + random_idx].data,
                    hw_mem + paddr - addr_in_block, 64);//把整个块拷贝过来
                data = cache_read(paddr, len);
            }
            //data = cache_read(paddr, len);
        }
	    //以上修改paddr所在块,以下处理跨块读MISS
	    else{
	        //MISS， 直接写入paddr所在块
	        int j = 0; bool f = 0;
	        for(j = 0; j < 8; j++){
                    if (Cache[group_number * 8 + j].valid_bit == 0){
                        Cache[group_number * 8 + j].valid_bit = 1;
                        Cache[group_number * 8 + j].tag = tag;
                        memcpy(Cache[group_number * 8 + j].data,
                            hw_mem + paddr - addr_in_block, 64);//把整个块拷贝过来
                        //printf("here:%d\n",j);
                        break;
                    }
                    if(j == 7) f = 1;
                }
            if((j == 8) && f){//随机选取一个组中块修改
                int random_idx = paddr % 8;//不调用库函数减少运行时间
                Cache[group_number * 8 + random_idx].valid_bit = 1;
                Cache[group_number * 8 + random_idx].tag = tag;
                memcpy(Cache[group_number * 8 + random_idx].data,
                    hw_mem + paddr - addr_in_block, 64);//把整个块拷贝过来
	        }
	        uint32_t data_left = cache_read(paddr, 64 - addr_in_block);
	        uint32_t data_right = 0;
	        //printf("data_left : %x",data_left);
	       //另外一半
            if(group_number == 0x7f){
                tag++; group_number = 0;
            }
            else{
                group_number++;
            }
            int i = 0; f = 0;
            for(i = 0; i < 8; i++){
                if(Cache[group_number * 8 + i].tag == tag
                    && Cache[group_number * 8 + i].valid_bit){//HIT
                    memcpy(Cache[group_number * 8 + i].data,
                        hw_mem + paddr + 64 - addr_in_block, 64);
                    break;
                }
                if(i == 7) f = 1;
            }
            if(f == 1){
                int j = 0; bool f = 0;
                for(j = 0; j < 8; j++){
                    if (Cache[group_number * 8 + j].valid_bit == 0){
                        Cache[group_number * 8 + j].valid_bit = 1;
                        Cache[group_number * 8 + j].tag = tag;
                        memcpy(Cache[group_number * 8 + j].data,
                            hw_mem + paddr + 64 - addr_in_block, 64);//把整个块拷贝过来
                        break;
                    }
                    if(j == 7) f = 1;
                }
                if((j == 8) && f){//随机选取一个组中块修改
                    int random_idx = paddr % 8;//不调用库函数减少运行时间
                    Cache[group_number * 8 + random_idx].valid_bit = 1;
                    Cache[group_number * 8 + random_idx].tag = tag;
                    memcpy(Cache[group_number * 8 + random_idx].data,
                        hw_mem + paddr + 64 - addr_in_block, 64);//把整个块拷贝过来
	            }
	            data_right = cache_read(paddr + 64 - addr_in_block, len - 64 + addr_in_block);
	            data_right = data_right << ((64 - addr_in_block) * 8);
	            //if(hw_mem_read(paddr,len)==5)printf("%x %x\n",data_left,data_right);
	            //data = data_left + data_right;
            }
            data = data_left + data_right;
	    }
	}
	/*uint32_t res = hw_mem_read(paddr, len);
	if(len == 1) data = data & 0xff;
	else if(len == 2) data = data & 0xffff;
	if(res != data){
	    printf("res = %x data = %x paddr = %x,len = %x,addr = %x,grp = %x,tag = %x\n",
	            res,    data,       paddr,    len,   addr_in_block,  group_number,   tag);

	                for(int i=127 * 8 ;i < 1024;i++){
	                    printf("%d %x %x %x\n",Cache[i].valid_bit,Cache[i].tag,Cache[i].data[62],Cache[i].data[63]);
	                }

	}*/
	assert(data == hw_mem_read(paddr, len));
	return data;
}


#endif
