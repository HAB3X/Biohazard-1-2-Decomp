// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/iopheap.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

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


/* Binds the IOP heap server, retrying until it is registered; negative when the bind fails. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifInitIopHeap
int sceSifInitIopHeap(void) {
    int i;

    while (1) {
        if (sceSifBindRpc(&cd, IH_SERVER, 0) < 0) {
            return -1;
        }
        if (cd.serve != 0) {
            _bind = 0;
            break;
        }
        i = 0x100000;
        while (i--)
            ;
    }
    return 0;
}

void *sceSifAllocIopHeap(unsigned int size);

void *sceSifAllocSysMemory(int type, unsigned int size, void *addr);

int sceSifFreeSysMemory(void *addr);

int sceSifFreeIopHeap(void *addr);

int sceSifLoadIopHeap(const char *path, void *addr);

unsigned int sceSifQueryMemSize(void);

unsigned int sceSifQueryMaxFreeMemSize(void);

unsigned int sceSifQueryTotalFreeMemSize(void);

unsigned int sceSifQueryBlockTopAddress(void *addr);

unsigned int sceSifQueryBlockSize(void *addr);
