// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > iopheap_2_f2.c */
/* Sony's kernel library (libkernl): the memory of the sound processor.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/sony/libkernl/iopheap.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "sdk/sif.h"
#define IH_QUERY_MEM_SIZE 5
#define IH_QUERY_MAX_FREE 6
#define IH_QUERY_TOTAL_FREE 7
#define IH_QUERY_BLOCK_TOP 8

extern int _bind;
extern sceSifClientData cd;
extern unsigned int rdata[16];
extern unsigned int sdata[16];

/* Asks how much memory the second processor has in all. Out: the size in bytes; 0 when the memory service is not
   connected; 0xFFFFFFFF when the request could not be sent.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Asks for the size of the biggest free block of the second processor's memory. The game checks it before loading
   sound data. Out: the size in bytes; 0 when not connected; 0xFFFFFFFF when the request could not be sent.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Asks how much of the second processor's memory is free in all. Out: the size in bytes; 0 when not connected;
   0xFFFFFFFF when the request could not be sent.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Asks where the block of the second processor's memory that holds a given address starts. In: `addr`. Out: the start
   address; 0 when not connected; 0xFFFFFFFF when the request could not be sent.
   Games: File 2 only.
   Versions: Japanese. */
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
