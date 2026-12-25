// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjrmt.c */
/* CRI remote pipes (SJRMT): pipes that live on the second processor (the IOP, which plays the sound), used from the
   main processor (the EE) by remote calls: a message asking the second processor to run one of its functions and send
   the answer back. Every call here sends its values in sjrmt_sbuf, through DTX_CallUrpc, and reads the answer from
   sjrmt_rbuf.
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

extern int sjrmt_uuid[4];          /* the last kind mark SJRMT_GetUuid fetched */
extern int sjrmt_sbuf[64];         /* the values sent with a call (64 words) */
extern int sjrmt_rbuf[64];         /* the answer of a call (64 words) */
extern char *volatile sjrmt_build; /* the library's version text */
extern int sjrmt_init_cnt;

/* Asks the second processor to make a ring pipe in its own memory, and gives back that pipe's number there. (A pipe
   is CRI's queue: one part puts data in, another takes it out; a ring pipe goes round its memory again and again.)
   In: `buf`, `bsize`, `xsize`: the pipe's memory there, its size and the size of its spare tail, in bytes. The call
   (number 32) sends these 3 values and gets 1 back. No caller found.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJRBF_CreateRmt
void *SJRBF_CreateRmt(int buf, int bsize, int xsize) {
    sjrmt_sbuf[0] = buf;
    sjrmt_sbuf[1] = bsize;
    sjrmt_sbuf[2] = xsize;
    DTX_CallUrpc(SJRMT_RPC_RBF_CREATE, sjrmt_sbuf, 3, sjrmt_rbuf, 1);
    return (void *)sjrmt_rbuf[0];
}

/* Asks the second processor to make a fixed-memory pipe over a block of data in its own memory, and gives back that
   pipe's number there. In: `buf`, where the block starts there; `bsize`, its size in bytes. The call (number 33)
   sends these 2 values and gets 1 back. No caller found.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJMEM_CreateRmt
void *SJMEM_CreateRmt(int buf, int bsize) {
    sjrmt_sbuf[0] = buf;
    sjrmt_sbuf[1] = bsize;
    DTX_CallUrpc(SJRMT_RPC_MEM_CREATE, sjrmt_sbuf, 2, sjrmt_rbuf, 1);
    return (void *)sjrmt_rbuf[0];
}

/* Asks the second processor to make a list pipe in its own memory, and gives back that pipe's number there. In:
   `mode`, 1 to join stretches that touch in memory, 0 to keep them apart (as SJUNI_Create); `work`, `wksize`, the
   memory there for chain links (16 bytes each). The call (number 34) sends 3 values and gets 1 back. The sound output
   (ps2rna.c) makes one per sound channel, in join mode.
   Name: CRI's, from Monster Hunter's symbol list.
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

/* Asks the second processor to end one of its pipes (call 35, no answer). The sound output (ps2rna.c) calls it when
   it lets a channel go.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJRMT_Destroy
void SJRMT_Destroy(void *sjrmt) {
    sjrmt_sbuf[0] = (int)sjrmt;
    DTX_CallUrpc(SJRMT_RPC_DESTROY, sjrmt_sbuf, 1, 0, 0);
}

/* Asks the second processor which kind one of its pipes is, and gives the kind mark: a fixed 16-byte number (a UUID)
   in four words (call 36, 4 answers). The answer is kept in one shared place (sjrmt_uuid), overwritten by the next
   call. No caller found.
   Name: CRI's, from Monster Hunter's symbol list.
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

/* Asks the second processor to empty one of its pipes (call 37, no answer). No caller found.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJRMT_Reset
void SJRMT_Reset(void *sjrmt) {
    sjrmt_sbuf[0] = (int)sjrmt;
    DTX_CallUrpc(SJRMT_RPC_RESET, sjrmt_sbuf, 1, 0, 0);
}

/* Asks the second processor for the next stretch on a line of one of its pipes (call 38, 2 answers). In: `line`, the
   line (0: free space, 1: data); `nbyte`, the most bytes wanted; `ck`, where to put the stretch's place in the second
   processor's memory and its length in bytes. No caller found.
   Name: CRI's, from Monster Hunter's symbol list.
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

/* Asks the second processor to put a stretch back at the front of a line of one of its pipes, as if it had not been
   taken (call 39, no answer). In: `line`; `ck`, the stretch. No caller found.
   Name: CRI's, from Monster Hunter's symbol list.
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

/* Asks the second processor to put a stretch onto the end of a line of one of its pipes (call 40, no answer). In:
   `line`; `ck`, the stretch. Out: DTX_CallUrpc's answer. No caller found.
   Name: CRI's, from Monster Hunter's symbol list.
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

/* Asks the second processor how many bytes a line of one of its pipes holds (call 41, 1 answer). In: `line` (0: free
   space, 1: data). Out: the bytes. The sound code (adxrna.c) asks it how much sound waits on the second processor,
   and the sound status display shows it.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJRMT_GetNumData
int SJRMT_GetNumData(void *sjrmt, int line) {
    sjrmt_sbuf[0] = (int)sjrmt;
    sjrmt_sbuf[1] = line;
    DTX_CallUrpc(SJRMT_RPC_GET_NUM_DATA, sjrmt_sbuf, 2, sjrmt_rbuf, 1);
    return sjrmt_rbuf[0];
}

/* Asks the second processor whether a stretch of a given size could be taken from a line of one of its pipes (call
   42). In: `line`; `nbyte`, the size in bytes; `rbyte`, where to put how much is there. Out: 1 when it could. It asks
   for 1 answer but reads 2 (the second is the size): the library's code does this. No caller found.
   Name: CRI's, from Monster Hunter's symbol list.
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

/* Starts the calls to pipes on the second processor. The first caller starts the message links they travel over
   (DTX_Init); later callers are only counted. PS2RNA_Init calls it when the sound output starts.
   match: (for programmers) the first line only reads the version text's pointer (it is marked volatile, so the read
   stays); it does nothing else, but the game's code has that read.
   Name: CRI's, from Monster Hunter's symbol list.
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

/* Counts one user of the remote pipes out; the last one shuts the message links down (DTX_Finish). The sound output
   calls it when it shuts down.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrmt.c SJRMT_Finish
void SJRMT_Finish(void) {
    if (--sjrmt_init_cnt == 0) {
        DTX_Finish();
    }
}
