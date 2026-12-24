// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > _sceFs_Rcv_Intr.c */
/* Sony's file I/O library (fileio): the SIF command handler that takes the IOP's file replies.
   From God Hand's decomp (god-hand-decomp, MIT licence: Copyright (c) 2026 Lucas Picoli and the god-hand-decomp
   contributors; LICENSES/borrowed-godhand.txt): src/cod/003b3ab8.c, with Outbreak's names.
   Games: Both games. Versions: Japanese. */

/* A SIF command packet's header. */
typedef struct {
    unsigned int psize : 8;
    unsigned int dsize : 24;
    unsigned int dest;
    int fcode;
    unsigned int opt;
} FsCmdHdr;

/* The read reply after the 0x14-byte header: the unaligned head and tail byte counts, the caller's buffers and the
   bytes. */
typedef struct {
    int ssize;
    int esize;
    char *sbuf;
    char *ebuf;
    char sbuffer[64];
    char ebuffer[64];
} sceFsReadData;
typedef char sceFsReadData_size_check[sizeof(sceFsReadData) == 0x90 ? 1 : -1];

#define SCEFS_CMD_READ    2
#define SCEFS_CMD_DREAD   11
#define SCEFS_CMD_GETSTAT 12
#define UNCACHED(p) ((char *)((unsigned int)(p) | 0x20000000))

extern int _fs_rcv_bufdbl;          /* nonzero: the replies are double-buffered */
extern int ee_retbuf_sel;           /* the reply buffer being read */
extern char _rcv_data_cmd[][0x440]; /* the reply buffers */
extern volatile int _sceFs_q[32];   /* request semaphores, shared with the threads that wait on them */
void *memcpy(void *, const void *, unsigned int);
int iSignalSema(int);

/* _sceFs_Rcv_Intr: the handler of SIF command 0x80000011 (sceFsInit registers it). Picks the reply buffer (the
   packet's opt when the replies are double-buffered), copies the result to the caller when the semaphore is not
   negative, then by command: a read copies the unaligned head and tail bytes to the cached and uncached buffers,
   11 copies 0x144 bytes when the result is positive, 12 copies 0x40 bytes, 23/25/26 copy a length-prefixed reply
   of at most 0x400 bytes. A negative semaphore is a request slot, freed in _sceFs_q; otherwise the semaphore is
   signalled.
   Both games. */
// src: GODHAND src/cod/003b3ab8.c _sceFs_Rcv_Intr
/* match: the reply words are copied with memcpy (the original reads each with an lwl/lwr pair), the two sizes are
   tested before their loops as well, and _sceFs_q is volatile (the waiting threads change it).
   Games: Both games.
   Versions: Japanese. */
void _sceFs_Rcv_Intr(void *pkt, void *data) {
    FsCmdHdr *hdr = pkt;
    int sema;
    int cmd;
    int *result;
    unsigned int resultSize;
    char *dst;
    unsigned int len;
    char *rcv;
    sceFsReadData *rd;
    char *buf;
    char *ubuf;
    int i;

    ee_retbuf_sel = (_fs_rcv_bufdbl != 0) ? hdr->opt : 0;
    rcv = UNCACHED(_rcv_data_cmd[ee_retbuf_sel]);
    __builtin_memcpy(&sema, rcv, sizeof(sema));
    __builtin_memcpy(&cmd, rcv + 4, sizeof(cmd));
    __builtin_memcpy(&result, rcv + 8, sizeof(result));
    __builtin_memcpy(&resultSize, rcv + 0xC, sizeof(resultSize));
    if (sema >= 0) {
        memcpy(result, rcv + 0x10, resultSize);
    }
    switch (cmd) {
    case SCEFS_CMD_READ:
        rd = (sceFsReadData *)(rcv + 0x14);
        if (rd->ssize > 0) {
            buf = rd->sbuf;
            ubuf = UNCACHED(buf);
            for (i = 0; i < rd->ssize; i++) {
                buf[i] = ubuf[i] = rd->sbuffer[i];
            }
        }
        if (rd->esize > 0) {
            buf = rd->ebuf;
            ubuf = UNCACHED(buf);
            for (i = 0; i < rd->esize; i++) {
                buf[i] = ubuf[i] = rd->ebuffer[i];
            }
        }
        break;
    case SCEFS_CMD_DREAD:
        if (*result > 0) {
            __builtin_memcpy(&dst, rcv + 0x14, sizeof(dst));
            __builtin_memcpy(dst, rcv + 0x18, 0x144);
        }
        break;
    case SCEFS_CMD_GETSTAT:
        __builtin_memcpy(&dst, rcv + 0x14, sizeof(dst));
        __builtin_memcpy(dst, rcv + 0x18, 0x40);
        break;
    case 23:    /* the three commands with a length-prefixed reply */
    case 25:
    case 26:
        __builtin_memcpy(&dst, rcv + 0x14, sizeof(dst));
        __builtin_memcpy(&len, rcv + 0x18, sizeof(len));
        if (len > 0x400) {
            len = 0x400;
        }
        memcpy(dst, rcv + 0x1C, len);
        break;
    }
    if (sema < 0) {
        sema = -sema;
        for (i = 0; i < 32; i++) {
            if (_sceFs_q[i] == sema) {
                _sceFs_q[i] = -1;
                break;
            }
        }
    } else {
        iSignalSema(sema);
    }
}
