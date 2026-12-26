#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <fcntl.h>
#include <unistd.h>
#include <assert.h>
#include <sys/mman.h>
#include "fat32.h"

#define EOF_OF_FAT32 0xffffff8

struct Fat32BPB *hdr; // 指向 BPB 的数据
int mounted = -1; // 是否已挂载成功

// 挂载磁盘镜像
int fat_mount(const char *path) {
    // 只读模式打开磁盘镜像
    int fd = open(path, O_RDWR);
    if (fd < 0){
        // 打开失败
        return -1;
    }
    // 获取磁盘镜像的大小
    off_t size = lseek(fd, 0, SEEK_END);
    if (size == -1){
        // 获取失败
        return -1;
    }
    // 将磁盘镜像映射到内存
    hdr = (struct Fat32BPB *)mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0);
    if (hdr == (void *)-1){
        // 映射失败
        return -1;
    }
    // 关闭文件
    close(fd);

    assert(hdr->Signature_word == 0xaa55); // MBR 的最后两个字节应该是 0x55 和 0xaa
    assert((hdr->BPB_TotSec32 * hdr->BPB_BytsPerSec) == size / hdr->BPB_BytsPerSec / hdr->BPB_SecPerTrk * hdr->BPB_BytsPerSec * hdr->BPB_SecPerTrk); // 不相等表明文件的 FAT32 文件系统参数可能不正确

    // 打印 BPB 的部分信息
    printf("Some of the information about BPB is as follows\n");
    printf("OEM-ID \"%s\", \n", hdr->BS_oemName);
    printf("sectors/cluster %d, \n", hdr->BPB_SecPerClus);
    printf("bytes/sector %d, \n", hdr->BPB_BytsPerSec);
    printf("sectors %d, \n", hdr->BPB_TotSec32);
    printf("sectors/FAT %d, \n", hdr->BPB_FATSz32);
    printf("FATs %d, \n", hdr->BPB_NumFATs);
    printf("reserved sectors %d, \n", hdr->BPB_RsvdSecCnt);

    // 挂载成功
    mounted = 0;
    return 0;
}

typedef struct ofte_t { // open file table entry
    // fd is index of ofte_t
    // char path[64]; // path name
    int use; // whether this entry is used.
    int clu_id; // first clu_id
    int file_size; // filesize to prevent
} ofte_t;

typedef struct oft_t{
    ofte_t table[128]; // open file table
    int used_cnt; // num of used
} oft_t;

oft_t OFT;
// usage:
// OFT.table[fd] to get ofte
// OFT.used_cnt to get num of opening files

int get_an_unused_ofte(){
    for(int i = 0; i < 128; i++){
        if(OFT.table[i].use == 0){
            OFT.table[i].use = 1; // set to use
            OFT.used_cnt++;
            return i;
        }
    }
    return -1;
}

void free_ofte(int i){
    OFT.table[i].use = 0; // set to use
    OFT.used_cnt--;
}


//####### String Helper Functions ##########
//used for transform path str to uppercase
void toUpperCase(char *str) {
    while (*str) {
        if (*str >= 'a' && *str <= 'z') {
            *str = *str - ('a' - 'A'); // transform to upper
        }
        str++;
    }
}

//translate token to fat fs's format name
void trans_tok_to_fat(char* tok, char* ret){
    for(int i = 0; i < 11; i++){
        ret[i] = ' ';
    }
    ret[11] = '\0';

    for(int i = 0; i < strlen(tok); i++){
        if(tok[i] == '.'){
            int s = 8;
            for(int j = i + 1; j < strlen(tok); j++){
                ret[s++] = tok[j];
            }
            break;
        }
        else{
            ret[i] = tok[i];
        }
    }
}

//get file names in dir entry
void get_filename(struct DirEntry* entry, char* buffer){
    //printf("file name :%s\n", (char*)(entry->DIR_Name));
    int i = 0;
    for(i = 0; i < 11; i++){
        buffer[i] = entry->DIR_Name[i];
    }
    buffer[11] = '\0';
}


int is_not_dir(char* tok){
    for(int i = 8; i <= 10; i++){
        if(tok[i] != ' ') return 1;
    }
    return 0;
}


//####### FAT cluster Helper Functions ##########
// get next cluster id from fat
uint32_t read_next_from_FAT(int n){
    //pass reserved region, followed is FAT1
    uint32_t fat_offset = hdr->BPB_RsvdSecCnt * hdr->BPB_BytsPerSec;
    //calculate FAT1's start addr, fat32 's fat entry is 4 Bytes
    uint32_t* fat_addr = (uint32_t*) ((uint8_t*) hdr + fat_offset);
    return fat_addr[n];
}

//get first sector of nth cluster
void* trans_clus_to_sec(int n){
    uint32_t first_data_sec = hdr->BPB_RsvdSecCnt + (hdr->BPB_NumFATs * hdr->BPB_FATSz32);
    uint32_t first_sec_of_clus = ((n - 2) * hdr->BPB_SecPerClus) + first_data_sec;
    return ((uint8_t *)hdr) + first_sec_of_clus * hdr->BPB_BytsPerSec;
}


//####### TODO Functions ##########
// 打开文件
int fat_open(const char *path) {
    // TODO
    if(mounted == -1){ // mount error
        return -1;
    }
    int get = get_an_unused_ofte();
    if(get == -1) return -1; // 128 files are opening

    //init oft by path, bind fd with cluster id

    if(path == NULL || path[0] != '/') {
        free_ofte(get);
        return -1;
    }
    char Path[128];
    strcpy(Path, path);
    toUpperCase(Path);// will cmp with name in fs

    //separate Path by /
    char* toks[32]; //used for store toks
    for(int i = 0; i < 32; i++){
        toks[i] = (char*)malloc(sizeof(char) * 16);
    }

    char* tok = strtok(Path, "/");
    int num_of_tok = 0;
    while(tok != NULL){
        //printf("%dth tok in tokening: %s with len %lu\n", num_of_tok, tok, strlen(tok));
        strcpy(toks[num_of_tok++], tok);
        tok = strtok(NULL, "/");
    }

    //use BPB_RootClus to get RootClus ID
    uint32_t cid = hdr->BPB_RootClus;
    //calculate num of dir entry in a cluster
    int num_of_de_in_clus = (hdr->BPB_BytsPerSec * hdr->BPB_SecPerClus) / sizeof(struct DirEntry);

    int find = 0;
    for(int len = -1; len < num_of_tok; len++){ //len = -1: root dir, find every tok in a loop
        for(int i = 0; i < num_of_de_in_clus; i++){ // read dirs in clus
            //read content in cid dir
            struct DirEntry* entry = (struct DirEntry*)trans_clus_to_sec(cid) + i;
            if(entry->DIR_Name[0] == 0x00 || entry->DIR_Name[0] == 0xe5 || entry->DIR_Attr & HIDDEN){ //free or hidden
                continue;
            }

            char name[16]; // a name of fat format
            get_filename(entry, name);

            if(len == num_of_tok - 1){ //last, open it
                //OFT.table[get].clu_id = cid;
                break;
            }
            else{
                char f[12];
                trans_tok_to_fat(toks[len + 1], f);
                //printf("strlen tok == %lu\n", strlen(toks[len + 1]));
                if(strcmp(name, f) == 0){ //find name, calculate clusid of it
                    cid = entry->DIR_FstClusLO | (entry->DIR_FstClusHI << 16);
                    // /DIR/EXAM1.txt num_of_tok == 2, len = 0(process DIR, find name and size in DIR's entry)
                    OFT.table[get].clu_id = cid;
                    OFT.table[get].file_size = entry->DIR_FileSize;
                    if(len == num_of_tok - 2 && !is_not_dir(name)){
                        free_ofte(get);
                        return -1; //can't open a dir
                    }
                    find = 1;
                    break;
                }
                //printf("%dth name readed from %d's cluster: %s\n", i, cid, name);
            }

        }
        if(find == 1){
            find = 0;
        }
        else{
            cid = read_next_from_FAT(cid);
        }
        //printf("%u: cid\n", cid);
        if(cid == EOF_OF_FAT32 && len + 1 < num_of_tok){
            //can not find this token
            //printf("EOF in readdir\n");
            free_ofte(get);
            return -1;
        }
    }

    for(int i = 0; i < 32; i++){
        free(toks[i]);
    }

    return get;
}

// 关闭文件
int fat_close(int fd) {
    // TODO
    if(mounted  == -1){ // mount error
        return -1;
    }
    if(OFT.table[fd].use == 0){ // not used
        return -1;
    }
    OFT.table[fd].use = 0; // set to unused
    OFT.used_cnt--;
    //printf("%d %d", OFT.used_cnt, OFT.table[0].use);
    return 0;
}

// 读取普通文件内容
int fat_pread(int fd, void *buffer, int count, int offset) {
    // TODO
    if(mounted == -1){ // mount error
        return -1;
    }
    if(OFT.table[fd].use == 0) return -1; // not opening
    if(count == 0 || offset > OFT.table[fd].file_size) return 0;

    //fd -> cluster -> sector -> content
    int realcnt = 0; // real read len

    int cid =  OFT.table[fd].clu_id;
    //printf("fd : %d , clu_id == %d\n", fd, cid);

    uint32_t clus_size = hdr->BPB_SecPerClus * hdr->BPB_BytsPerSec;

    for(; cid < EOF_OF_FAT32; cid = read_next_from_FAT(cid)){
        uint8_t* read_ptr = (uint8_t*)trans_clus_to_sec(cid);
        if(cid == OFT.table[fd].clu_id){ //first cid, calculate cid
            read_ptr += offset;
        }
        while(count != 0){
            *(((uint8_t*)buffer) + realcnt) = *read_ptr;
            //printf("read_ptr == %d\n", *read_ptr);
            read_ptr++;
            realcnt++;
            count--;
            if(realcnt % clus_size == 0){
                read_ptr = 0;
                break; // to get next cluster
            }
            if(realcnt + offset == OFT.table[fd].file_size) {
                //printf("reading EOF!\n");
                break;
            }
        }
        if(count == 0 || realcnt + offset == OFT.table[fd].file_size){
            //finish reading
            *(((uint8_t*)buffer) + realcnt) = '\0';
            break;
        }
    }

    return realcnt;
}

// 读取目录文件内容 (目录项)
struct FilesInfo* fat_readdir(const char *path) {
    // TODO
    if(mounted == -1){ // mount error
        return NULL;
    }

    if(path == NULL || path[0] != '/') return NULL;
    char Path[128];
    strcpy(Path, path);
    toUpperCase(Path);// will cmp with name in fs

    //separate Path by /
    char* toks[32]; //used for store toks
    for(int i = 0; i < 32; i++){
        toks[i] = (char*)malloc(sizeof(char) * 16);
    }

    char* tok = strtok(Path, "/");
    int num_of_tok = 0;
    while(tok != NULL){
        //printf("%dth tok in tokening: %s with len %lu\n", num_of_tok, tok, strlen(tok));
        strcpy(toks[num_of_tok++], tok);
        tok = strtok(NULL, "/");
    }

    struct FilesInfo* ret = (struct FilesInfo*)malloc(sizeof(struct FilesInfo));

    if(ret == NULL) return NULL;
    //init ret struct
    ret->size = 0;
    ret->files = (struct FileInfo*)malloc(sizeof(struct FileInfo) * 128); // assume max file num is 128

    //use BPB_RootClus to get RootClus ID
    uint32_t cid = hdr->BPB_RootClus;
    //calculate num of dir entry in a cluster
    int num_of_de_in_clus = (hdr->BPB_BytsPerSec * hdr->BPB_SecPerClus) / sizeof(struct DirEntry);

    int find = 0;
    for(int len = -1; len < num_of_tok; len++){ //len = -1: root dir
        for(int i = 0; i < num_of_de_in_clus; i++){
            //read content in cid dir
            struct DirEntry* entry = (struct DirEntry*)trans_clus_to_sec(cid) + i;
            if(entry->DIR_Name[0] == 0x00 || entry->DIR_Name[0] == 0xe5 || entry->DIR_Attr & HIDDEN){ //free or hidden
                continue;
            }

            char name[16];
            get_filename(entry, name);


            if(len == num_of_tok - 1){ //last, fill infos into ret
                ret->files[ret->size].DIR_FileSize = entry->DIR_FileSize;
                for(int j = 0; j < 11; j++){
                    ret->files[ret->size].DIR_Name[j] = entry->DIR_Name[j];
                }
                ret->size++;
                //printf("read a entry\n");
            }

            else{
                char f[12];
                trans_tok_to_fat(toks[len + 1], f);
                //printf("strlen tok == %lu\n", strlen(toks[len + 1]));
                if(strcmp(name, f) == 0){ //find name, calculate clusid of it
                    if(is_not_dir(name)){
                        return NULL;
                    }
                    cid = entry->DIR_FstClusLO | (entry->DIR_FstClusHI << 16);
                    find = 1;
                    break;
                }
                //printf("%dth name readed from %d's cluster: %s\n", i, cid, name);
            }

        }
        if(find == 1){
            find = 0;
        }
        else{
            cid = read_next_from_FAT(cid);
        }
        //printf("%u: cid\n", cid);
        if(cid == EOF_OF_FAT32 && len + 1 < num_of_tok){
            //can not find this token
            //printf("EOF in readdir\n");
            return NULL;
        }
    }

    for(int i = 0; i < 32; i++){
        free(toks[i]);
    }

    return ret;
}
