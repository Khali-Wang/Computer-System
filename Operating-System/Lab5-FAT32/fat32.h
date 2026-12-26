#ifndef FAT_H_
#define FAT_H_

#include <stdint.h>

// FAT32 文件系统中 BPB 的各个数据，具体含义请参照 FAT 规范
struct Fat32BPB {
    uint8_t BS_jmpBoot[3]; // a Jump instruction to boot code.
    uint8_t BS_oemName[8]; // record OEM name represents who formats the volume
    uint16_t BPB_BytsPerSec; // Count of bytes per sector
    uint8_t BPB_SecPerClus; // Number of sectors per allocation unit
    uint16_t BPB_RsvdSecCnt; // Number of reserved sectors in the reserved region
    uint8_t BPB_NumFATs; // The count of file allocation tables (FATs) on the volume
    uint16_t BPB_rootEntCnt; // For FAT32 volumes, this field must be set to 0
    uint16_t BPB_totSec16; // For FAT32 volumes, this field must be 0.
    uint8_t BPB_media; // 0xF8 is the standard value for “fixed” (nonremovable) media. For removable media, 0xF0 is frequently used.
    uint16_t BPB_FATSz16; // On FAT32 volumes this field must be 0
    uint16_t BPB_SecPerTrk; // Sectors per track for interrupt 0x13.
    uint16_t BPB_NumHeads; // Number of heads for interrupt 0x13
    uint32_t BPB_HiddSec; // Count of hidden sectors preceding the partition that contains this FAT volume
    uint32_t BPB_TotSec32; // count of sectors on the volume. For FAT32 volumes, this field must be non-zero.
    uint32_t BPB_FATSz32; // sectors occupied by one FAT.
    uint16_t BPB_ExtFlags; // flags bits
    uint16_t BPB_FSVer; // Must be set to 0x0.
    uint32_t BPB_RootClus; // the cluster number of the first cluster of the root directory
    uint16_t BPB_FSInfo; // Usually 1.
    uint16_t BPB_bkBootSec; // Set to 0 or 6.
    uint8_t BPB_reserved[12]; // Reserved. Must be set to 0x0.
    uint8_t BS_DrvNum; // Interrupt 0x13 drive number
    uint8_t BS_Reserved1; // Reserved
    uint8_t BS_BootSig; // Extended boot signature.
    uint32_t BS_VolID; // volume id
    uint8_t BS_VolLab[11]; // Volume label
    uint8_t BS_FileSysTye[8]; //Set to the string:"FAT32"
    uint8_t  __padding_1[420];
    uint16_t Signature_word; // Set to 0x55 (at byte offset 510) and 0xAA (at byteoffset 511)
} __attribute__((packed));

// 目录项 (短文件名)
struct DirEntry { // 32 Bytes struct
    uint8_t DIR_Name[11]; // short name, 11 Bytes
    uint8_t DIR_Attr; // attribute, see enum below
    uint8_t DIR_NTRes; // Reserved. 0
    uint8_t DIR_CrtTimeTenth; // Component of the file creation time
    uint16_t DIR_CrtTime; // Creation time
    uint16_t DIR_CrtDate; // Creation date
    uint16_t DIR_LstAccDate; // last access date
    uint16_t DIR_FstClusHI; // high word
    uint16_t DIR_WrtTime; // Last modification (write) time
    uint16_t DIR_WrtDate; // Last modification (write) date
    uint16_t DIR_FstClusLO; // low word
    uint32_t DIR_FileSize; // size
} __attribute__((packed));

// 目录项的属性，即 DIR_Attr 字段
enum DirEntryAttributes {
    READ_ONLY       = 0x01,
    HIDDEN          = 0x02,
    SYSTEM          = 0x04,
    VOLUME_ID       = 0x08,
    DIRECTORY       = 0x10,
    ARCHIVE         = 0x20,
    LONG_NAME       = 0x0F,
    LONG_NAME_MASK  = 0x3F,
};

// 用于存储文件名及文件大小
struct FileInfo {
    uint8_t DIR_Name[11];
    uint32_t DIR_FileSize;
};

// 用于存储一个目录文件中包含的所有文件的文件名及文件大小
struct FilesInfo {
    struct FileInfo *files;
    int size;
};

// 你应当在 fat.c 中实现以下函数 (fat_mount 已实现)
extern int fat_mount(const char *path);
extern int fat_open(const char *path);
extern int fat_close(int fd);
extern int fat_pread(int fd, void *buffer, int count, int offset);
extern struct FilesInfo* fat_readdir(const char *path);

#endif
