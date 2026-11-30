#ifndef FS_OS_H
#define FS_OS_H

#define BLOCK_SIZE 1024
#define TOTAL_BLOCKS 64
#define MAX_FILES 10

typedef struct Block
{
    unsigned char data[BLOCK_SIZE];
    int blockNumber;
} Block;

typedef struct FIB
{
    int fibID;
    char fileName[256];
    int fileSize;
    int blockCount;
    int *indexBlock;
} FIB;

typedef struct FreeBlockNode
{
    Block *block;
    struct FreeBlockNode *next;
} FreeBlockNode;

typedef struct VCB
{
    FreeBlockNode *freeHead;
    FreeBlockNode *freeTail;

    Block diskBlocks[TOTAL_BLOCKS];

    int fibIDs[MAX_FILES];
    int fibStatus[MAX_FILES];

    FIB files[MAX_FILES];

    int fileCount;
} VCB;

void initFS(void);
void createFile(const char *filename, int size);
void deleteFile(const char *filename);
void listFiles(void);

Block *allocateFreeBlock(void);
void returnFreeBlock(Block block);
void printFreeBlocks(void);

#endif