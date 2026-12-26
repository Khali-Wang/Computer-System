#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "fat32.h"

int main(){
    int mounted = fat_mount("fat32.img");
    assert(mounted == 0);
    //int fd = fat_open("/dir_2/people/example2.txt");
    int fd1 = fat_open("/DIR_1");
    assert(fd1 == -1);
    // char *buffer = (char *)malloc(4098 * sizeof(char));
    // int Read_Size = fat_pread(fd, buffer, 4096, 2);
    // printf("%d %s", Read_Size, buffer);

    char *buffer1= (char *)malloc(4098 * sizeof(char));
    int Read_Size = fat_pread(fd1, buffer1, 4096, 2);
    printf("%d %s", Read_Size, buffer1);
    // assert(strcmp(buffer, "he") == 0);
    struct FilesInfo* a = fat_readdir("DIR_2");
    if(a == NULL){
        printf("NULL a\n");
        return 0;
    }
    for(int i = 0; i < a->size; i++){
        printf("name: %s, size: %u\n",(char*) (a->files[i].DIR_Name), a->files[i].DIR_FileSize);
        //uint32_t DIR_FileSize;
    }
    fat_close(fd1);
    return 0;
}
