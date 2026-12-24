// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjrmt.c */
/* CRI remote joints (SJRMT): stream joints that live on the IOP, used from the EE by remote calls.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjrmt.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sj.h"
#include "cri/dtx.h"

enum SjRmtRpc {
    SJRMT_RPC_RBF_CREATE = 32,
    SJRMT_RPC_MEM_CREATE = 33,
    SJRMT_RPC_UNI_CREATE = 34,
    SJRMT_RPC_DESTROY = 35,
    SJRMT_RPC_GET_UUID = 36,
    SJRMT_RPC_RESET = 37,
    SJRMT_RPC_GET_CHUNK = 38,
    SJRMT_RPC_UNGET_CHUNK = 39,
    SJRMT_RPC_PUT_CHUNK = 40,
    SJRMT_RPC_GET_NUM_DATA = 41,
    SJRMT_RPC_IS_GET_CHUNK = 42
};

extern int sjrmt_uuid[4];
extern int sjrmt_sbuf[64];
extern int sjrmt_rbuf[64];
extern char *volatile sjrmt_build;
extern int sjrmt_init_cnt;

/* Asks the second processor to make a ring pipe in its own memory, and gives its name for it. (A "stream joint", here
   called a pipe, is how CRI's library hands sound and movie data from one part to the next: one part puts data in,
   another takes it out.) In: `buf`, `bsize`, `xsize`, the pipe's memory there, its size and the size of its spare
   tail.
   Games: Both games; File 2 also has its own copy in func_001407B0_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJRBF_CreateRmt
void *SJRBF_CreateRmt(int buf, int bsize, int xsize) {
    sjrmt_sbuf[0] = buf;
    sjrmt_sbuf[1] = bsize;
    sjrmt_sbuf[2] = xsize;
    DTX_CallUrpc(SJRMT_RPC_RBF_CREATE, sjrmt_sbuf, 3, sjrmt_rbuf, 1);
    return (void *)sjrmt_rbuf[0];
}

/* Asks the second processor to make a fixed-memory pipe over a block of data in its own memory, and gives its name for
   it. In: `buf`, where the block starts there; `bsize`, its size in bytes. The request sends these 2 numbers and gets
   1 back: the pipe.
   Games: Both games; File 2 also has its own copy in func_00140808_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJMEM_CreateRmt
void *SJMEM_CreateRmt(int buf, int bsize) {
    sjrmt_sbuf[0] = buf;
    sjrmt_sbuf[1] = bsize;
    DTX_CallUrpc(SJRMT_RPC_MEM_CREATE, sjrmt_sbuf, 2, sjrmt_rbuf, 1);
    return (void *)sjrmt_rbuf[0];
}

/* Asks the second processor to make a list pipe in its own memory, and gives its name for it. In: `mode`, how
   stretches are joined; `work`, `wksize`, the memory there for chain links.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJUNI_CreateRmt
void *SJUNI_CreateRmt(int mode, int work, int wksize) {
    sjrmt_sbuf[0] = mode;
    sjrmt_sbuf[1] = work;
    sjrmt_sbuf[2] = wksize;
    DTX_CallUrpc(SJRMT_RPC_UNI_CREATE, sjrmt_sbuf, 3, sjrmt_rbuf, 1);
    return (void *)sjrmt_rbuf[0];
}

/* Asks the second processor to end one of its pipes.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJRMT_Destroy
void SJRMT_Destroy(void *sjrmt) {
    sjrmt_sbuf[0] = (int)sjrmt;
    DTX_CallUrpc(SJRMT_RPC_DESTROY, sjrmt_sbuf, 1, 0, 0);
}

/* Asks the second processor which kind one of its pipes is, and gives the four-number mark. The answer is kept in one
   shared place, overwritten by the next call.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJRMT_GetUuid
int *SJRMT_GetUuid(void *sjrmt) {
    sjrmt_sbuf[0] = (int)sjrmt;
    DTX_CallUrpc(SJRMT_RPC_GET_UUID, sjrmt_sbuf, 1, sjrmt_rbuf, 4);
    sjrmt_uuid[0] = sjrmt_rbuf[0];
    sjrmt_uuid[1] = sjrmt_rbuf[1];
    sjrmt_uuid[2] = sjrmt_rbuf[2];
    sjrmt_uuid[3] = sjrmt_rbuf[3];
    return sjrmt_uuid;
}

/* Asks the second processor to empty one of its pipes.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJRMT_Reset
void SJRMT_Reset(void *sjrmt) {
    sjrmt_sbuf[0] = (int)sjrmt;
    DTX_CallUrpc(SJRMT_RPC_RESET, sjrmt_sbuf, 1, 0, 0);
}

/* Asks the second processor for the next stretch on a line of one of its pipes. In: `line`; `nbyte`, the most wanted;
   `ck`, where to put the stretch's address (in the second processor's memory) and length.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJRMT_GetChunk
void SJRMT_GetChunk(void *sjrmt, int line, int nbyte, SfdSjChunk *ck) {
    sjrmt_sbuf[0] = (int)sjrmt;
    sjrmt_sbuf[1] = line;
    sjrmt_sbuf[2] = nbyte;
    DTX_CallUrpc(SJRMT_RPC_GET_CHUNK, sjrmt_sbuf, 3, sjrmt_rbuf, 2);
    ck->data = (char *)sjrmt_rbuf[0];
    ck->len = sjrmt_rbuf[1];
}

/* Asks the second processor to put a stretch back on the line of its pipe that it was taken from.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJRMT_UngetChunk
void SJRMT_UngetChunk(void *sjrmt, int line, SfdSjChunk *ck) {
    char *data = ck->data;

    sjrmt_sbuf[0] = (int)sjrmt;
    sjrmt_sbuf[1] = line;
    sjrmt_sbuf[2] = (int)data;
    sjrmt_sbuf[3] = ck->len;
    DTX_CallUrpc(SJRMT_RPC_UNGET_CHUNK, sjrmt_sbuf, 4, 0, 0);
}

/* Asks the second processor to put a stretch onto a line of one of its pipes.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJRMT_PutChunk
int SJRMT_PutChunk(void *sjrmt, int line, SfdSjChunk *ck) {
    char *data = ck->data;

    sjrmt_sbuf[0] = (int)sjrmt;
    sjrmt_sbuf[1] = line;
    sjrmt_sbuf[2] = (int)data;
    sjrmt_sbuf[3] = ck->len;
    return DTX_CallUrpc(SJRMT_RPC_PUT_CHUNK, sjrmt_sbuf, 4, 0, 0);
}

/* Asks the second processor how many bytes a line of one of its pipes holds.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJRMT_GetNumData
int SJRMT_GetNumData(void *sjrmt, int line) {
    sjrmt_sbuf[0] = (int)sjrmt;
    sjrmt_sbuf[1] = line;
    DTX_CallUrpc(SJRMT_RPC_GET_NUM_DATA, sjrmt_sbuf, 2, sjrmt_rbuf, 1);
    return sjrmt_rbuf[0];
}

/* Asks the second processor whether a stretch of a given size could be taken from a line of one of its pipes. In:
   `nbyte`, the size; `rbyte`, where to put how much is there. Out: 1 when it could.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJRMT_IsGetChunk
int SJRMT_IsGetChunk(void *sjrmt, int line, int nbyte, int *rbyte) {
    sjrmt_sbuf[0] = (int)sjrmt;
    sjrmt_sbuf[1] = line;
    sjrmt_sbuf[2] = nbyte;
    DTX_CallUrpc(SJRMT_RPC_IS_GET_CHUNK, sjrmt_sbuf, 3, sjrmt_rbuf, 1);
    *rbyte = sjrmt_rbuf[1];
    return sjrmt_rbuf[0];
}

/* Starts the calls to pipes on the second processor. The first caller starts the message links they travel over; later
   callers are only counted.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJRMT_Init
void SJRMT_Init(void) {
    sjrmt_build; /* match: a read of the volatile pointer to the version text. */
    if (sjrmt_init_cnt == 0) {
        DTX_Init();
    }
    sjrmt_init_cnt++;
}

/* Counts one user of the calls to remote pipes out; the last one shuts the message links down.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJRMT_Finish
void SJRMT_Finish(void) {
    if (--sjrmt_init_cnt == 0) {
        DTX_Finish();
    }
}
