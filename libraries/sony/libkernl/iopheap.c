// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > iopheap.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/iopheap.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/sifdev.h"
#define IH_ALLOC_HEAP 1
#define IH_FREE 2
#define IH_LOAD_HEAP 3
#define IH_ALLOC_SYSMEM 4
#define IH_QUERY_MEM_SIZE 5
#define IH_QUERY_MAX_FREE 6
#define IH_QUERY_TOTAL_FREE 7
#define IH_QUERY_BLOCK_TOP 8
#define IH_PATH_MAX 252

typedef struct {
    void *addr;
    char path[IH_PATH_MAX];
} IhLoadRequest;

extern int _bind;

extern sceSifClientData cd;

extern unsigned int rdata[16];

extern unsigned int sdata[16];

extern IhLoadRequest _lih_data;

/* Asks the IOP for a block of its own memory, for example to load sound data into. In: `size`. Out: the block's
   address on the IOP, or 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifAllocIopHeap
void *sceSifAllocIopHeap(unsigned int size)  {
    if (_bind < 0) {
        return 0;
    }
    sdata[0] = size;
    if (sceSifCallRpc(&cd, IH_ALLOC_HEAP, 0, sdata, 4, rdata, 4, 0, 0) < 0) {
        return 0;
    }
    return (void *)rdata[0];
}

/* Asks the IOP for a block of its memory at a chosen kind of place (lowest, highest or a given address). Out: the
   block's address, or 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifAllocSysMemory
void *sceSifAllocSysMemory(int type, unsigned int size, void *addr)  {
    if (_bind < 0) {
        return 0;
    }
    sdata[0] = size;
    sdata[1] = type;
    sdata[2] = (unsigned int)addr;
    if (sceSifCallRpc(&cd, IH_ALLOC_SYSMEM, 0, sdata, 12, rdata, 4, 0, 0) < 0) {
        return 0;
    }
    return (void *)rdata[0];
}

/* Gives a block of IOP memory back. Out: the IOP's result.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifFreeSysMemory
int sceSifFreeSysMemory(void *addr)  {
    if (_bind < 0) {
        return 0;
    }
    sdata[0] = (unsigned int)addr;
    if (sceSifCallRpc(&cd, IH_FREE, 0, sdata, 4, rdata, 4, 0, 0) < 0) {
        return -1;
    }
    return rdata[0];
}

/* Gives a block of IOP memory back (the same as sceSifFreeSysMemory).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifFreeIopHeap
int sceSifFreeIopHeap(void *addr)  {
    return sceSifFreeSysMemory(addr);
}

/* Has the IOP read a file straight into a block of its own memory. In: `path`, the file; `addr`, the block. Out: 0,
   or a negative error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifLoadIopHeap
int sceSifLoadIopHeap(const char *path, void *addr)  {
    int i;
    if (_bind < 0) {
        return 0;
    }
    for (i = 0; i < IH_PATH_MAX; i++) {
        if ((_lih_data.path[i] = path[i]) == 0) {
            break;
        }
    }
    if (i == IH_PATH_MAX) {
        i = IH_PATH_MAX - 1;
        _lih_data.path[IH_PATH_MAX - 1] = 0;
    }
    _lih_data.addr = addr;
    _lih_data.path[IH_PATH_MAX - 1] = 0;
    if (sceSifCallRpc(&cd, IH_LOAD_HEAP, 0, &_lih_data, i + 5, rdata, 4, 0, 0) < 0) {
        return -1;
    }
    return rdata[0];
}

/* Asks how much memory the IOP has in total.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifQueryMemSize
unsigned int sceSifQueryMemSize(void)  {
    if (_bind < 0) {
        return 0;
    }
    if (sceSifCallRpc(&cd, IH_QUERY_MEM_SIZE, 0, 0, 0, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}

/* Asks for the size of the biggest free block of IOP memory.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifQueryMaxFreeMemSize
unsigned int sceSifQueryMaxFreeMemSize(void)  {
    if (_bind < 0) {
        return 0;
    }
    if (sceSifCallRpc(&cd, IH_QUERY_MAX_FREE, 0, 0, 0, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}

/* Asks how much IOP memory is free in total.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifQueryTotalFreeMemSize
unsigned int sceSifQueryTotalFreeMemSize(void)  {
    if (_bind < 0) {
        return 0;
    }
    if (sceSifCallRpc(&cd, IH_QUERY_TOTAL_FREE, 0, 0, 0, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}

/* Asks for the start address of the IOP memory block that contains a given address.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifQueryBlockTopAddress
unsigned int sceSifQueryBlockTopAddress(void *addr)  {
    if (_bind < 0) {
        return 0;
    }
    sdata[0] = (unsigned int)addr;
    if (sceSifCallRpc(&cd, IH_QUERY_BLOCK_TOP, 0, sdata, 4, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}
