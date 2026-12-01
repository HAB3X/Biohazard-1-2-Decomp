// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/iopheap.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define sceSifQueryBlockTopAddress func_0011B938
#define sceSifQueryMaxFreeMemSize func_0011B858
#define sceSifQueryMemSize func_0011B7E8
#define sceSifQueryTotalFreeMemSize func_0011B8C8
#include "dw4/sony/sif.h"
#include "dw4/sony/sifdev.h"

#define IH_ALLOC_HEAP 1
#define IH_FREE 2
#define IH_LOAD_HEAP 3
#define IH_ALLOC_SYSMEM 4
#define IH_QUERY_MEM_SIZE 5
#define IH_QUERY_MAX_FREE 6
#define IH_QUERY_TOTAL_FREE 7
#define IH_QUERY_BLOCK_TOP 8
#define IH_QUERY_BLOCK_SIZE 9

#define IH_PATH_MAX 252

typedef struct {
    void *addr;
    char path[IH_PATH_MAX];
} IhLoadRequest;

#define IH_SERVER 0x80000003

extern int _bind;
extern sceSifClientData cd;
extern unsigned int rdata[16];
extern unsigned int sdata[16];
extern IhLoadRequest _lih_data;

int sceSifInitIopHeap(void);


void *sceSifAllocIopHeap(unsigned int size);


void *sceSifAllocSysMemory(int type, unsigned int size, void *addr);


int sceSifFreeSysMemory(void *addr);


int sceSifFreeIopHeap(void *addr);


int sceSifLoadIopHeap(const char *path, void *addr);


// src: DW4 src/sony/libkernl/iopheap.c sceSifQueryMemSize
unsigned int sceSifQueryMemSize(void) {
    if (_bind < 0) {
        return 0;
    }
    if (sceSifCallRpc(&cd, IH_QUERY_MEM_SIZE, 0, 0, 0, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}


// src: DW4 src/sony/libkernl/iopheap.c sceSifQueryMaxFreeMemSize
unsigned int sceSifQueryMaxFreeMemSize(void) {
    if (_bind < 0) {
        return 0;
    }
    if (sceSifCallRpc(&cd, IH_QUERY_MAX_FREE, 0, 0, 0, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}


// src: DW4 src/sony/libkernl/iopheap.c sceSifQueryTotalFreeMemSize
unsigned int sceSifQueryTotalFreeMemSize(void) {
    if (_bind < 0) {
        return 0;
    }
    if (sceSifCallRpc(&cd, IH_QUERY_TOTAL_FREE, 0, 0, 0, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}


// src: DW4 src/sony/libkernl/iopheap.c sceSifQueryBlockTopAddress
unsigned int sceSifQueryBlockTopAddress(void *addr) {
    if (_bind < 0) {
        return 0;
    }
    sdata[0] = (unsigned int)addr;
    if (sceSifCallRpc(&cd, IH_QUERY_BLOCK_TOP, 0, sdata, 4, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}

unsigned int sceSifQueryBlockSize(void *addr);
