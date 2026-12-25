// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > iopheap.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/iopheap.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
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

/* Asks the second processor for a block of its own memory. The game uses such blocks for data that side needs, such as
   sound. In: `size`, in bytes. Out: the block's address on that side, or 0 when there is none or the memory service is
   not connected.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifAllocIopHeap
void *sceSifAllocIopHeap(unsigned int size)  {
    /* The memory service must be connected first (sceSifInitIopHeap). */
    if (_bind < 0) {
        return 0;
    }
    /* Send the size and wait for the address. */
    sdata[0] = size;
    if (sceSifCallRpc(&cd, IH_ALLOC_HEAP, 0, sdata, 4, rdata, 4, 0, 0) < 0) {
        return 0;
    }
    return (void *)rdata[0];
}

/* Asks the second processor for a block of its memory at a chosen kind of place. In: `type`, lowest free place,
   highest, or a given address; `size`; `addr`, the address for the third kind. Out: the block's address, or 0.
   Name: Sony's, from Monster Hunter's symbol list.
   No code in either game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifAllocSysMemory
void *sceSifAllocSysMemory(int type, unsigned int size, void *addr)  {
    /* The memory service must be connected first. */
    if (_bind < 0) {
        return 0;
    }
    /* Send the three values and wait for the address. */
    sdata[0] = size;
    sdata[1] = type;
    sdata[2] = (unsigned int)addr;
    if (sceSifCallRpc(&cd, IH_ALLOC_SYSMEM, 0, sdata, 12, rdata, 4, 0, 0) < 0) {
        return 0;
    }
    return (void *)rdata[0];
}

/* Gives a block of the second processor's memory back. In: `addr`, the block. Out: that side's answer; 0 when the
   memory service is not connected; -1 when the request could not be sent.
   Name: Sony's, from Monster Hunter's symbol list.
   Only sceSifFreeIopHeap calls it.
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

/* Gives a block of the second processor's memory back. The same as sceSifFreeSysMemory.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   The sound and film libraries (PS2RNA_Finish, SJX_Finish) call it when they shut down, and the start-up code
   (reset_iop_and_init_usb) calls it after loading the USB drivers.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifFreeIopHeap
int sceSifFreeIopHeap(void *addr)  {
    return sceSifFreeSysMemory(addr);
}

/* Has the second processor read a file straight into a block of its own memory, without the data passing through the
   main processor. In: `path`, the file; `addr`, the block. Out: that side's answer (0 is success); -1 when the request
   could not be sent; also 0 when the memory service is not connected yet, so 0 alone does not prove the file was
   read.
   Name: Sony's, from Monster Hunter's symbol list.
   No code in either game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifLoadIopHeap
int sceSifLoadIopHeap(const char *path, void *addr)  {
    int i;
    /* The memory service must be connected first. */
    if (_bind < 0) {
        return 0;
    }
    /* Step 1. Copy the file name into the request, cut to the room there is. */
    for (i = 0; i < IH_PATH_MAX; i++) {
        if ((_lih_data.path[i] = path[i]) == 0) {
            break;
        }
    }
    if (i == IH_PATH_MAX) {
        i = IH_PATH_MAX - 1;
        _lih_data.path[IH_PATH_MAX - 1] = 0;
    }
    /* Step 2. Add the block's address, send, and wait for the answer. */
    _lih_data.addr = addr;
    _lih_data.path[IH_PATH_MAX - 1] = 0;
    if (sceSifCallRpc(&cd, IH_LOAD_HEAP, 0, &_lih_data, i + 5, rdata, 4, 0, 0) < 0) {
        return -1;
    }
    return rdata[0];
}

/* Asks how much memory the second processor has in all. Out: the size in bytes; 0 when the memory service is not
   connected; the largest number (0xFFFFFFFF), as an error, when the request could not be sent.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   No code in either game calls it.
   Games: Both games; File 2 also has its own copy in iopheap_2_f2.c.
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

/* Asks for the size of the biggest free block of the second processor's memory. The game checks it before loading
   sound data. Out: the size in bytes; 0 when not connected; 0xFFFFFFFF when the request could not be sent.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games; File 2 also has its own copy in iopheap_2_f2.c.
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

/* Asks how much of the second processor's memory is free in all. Out: the size in bytes; 0 when not connected; the
   largest number (0xFFFFFFFF), as an error, when the request could not be sent.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   No code in either game calls it.
   Games: Both games; File 2 also has its own copy in iopheap_2_f2.c.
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

/* Asks where the block of the second processor's memory that holds a given address starts. In: `addr`. Out: the start
   address; 0 when not connected; the largest number (0xFFFFFFFF), as an error, when the request could not be sent.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   No code in either game calls it.
   Games: Both games; File 2 also has its own copy in iopheap_2_f2.c.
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
