// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjx_0_sjx_sndcbf.c */
/* CRI joint exchange between the EE and the IOP (SJX): what goes to the other side.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define SJX_MAX_OBJ 32
#define SJX_MAX_SEND 128
#include "cri/sj.h"

struct SjxObj {
    signed char used;
    unsigned short cnt;
    SfdSj *sj;
    void *sjrmt;
    int line;
    int iopsjx;
};

typedef struct SjxEntry {
    signed char busy;
    signed char line;
    unsigned short cnt;
    void *sjx;
    SfdSjChunk ck;
} SjxEntry;

typedef struct SjxList {
    int nentry;
    int reserved[3];
    SjxEntry entry[SJX_MAX_SEND];
} SjxList;

extern SjxObj sjx_obj[SJX_MAX_OBJ];

/* Fills in the next message to the second processor: a list of every stretch waiting on every linked line, up to 128,
   each with the other side's name for the link, its line and its sequence number.
   Name: CRI's, from Monster Hunter's symbol list. The message link calls it each time it sends a message (SJX_Init
   registers it).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjx.c sjx_sndcbf
void sjx_sndcbf(void *obj, void *buf, int size) {
    SjxList *list = buf;
    SjxObj *sjx;
    SjxEntry *entry;
    SfdSjChunk ck;
    int n;
    int i;

    entry = list->entry;
    n = 0;
    SJCRS_Lock();
    sjx = sjx_obj;
    for (i = 0; i < SJX_MAX_OBJ; i++, sjx++) {
        if (sjx->used != 1) {
            continue;
        }
        for (;;) {
            if (n == SJX_MAX_SEND) {
                goto full;
            }
            sjx->sj->vtbl->getChunk(sjx->sj, sjx->line, 0x7fffffff, &ck);
            if (ck.len == 0) {
                break;
            }
            entry[n].busy = 0;
            /* Code note: the link's other-side name is stored before the line number, the order the original program
               uses. */
            entry[n].sjx = (void *)sjx->iopsjx;
            entry[n].line = sjx->line;
            entry[n].ck = ck;
            entry[n].cnt = sjx->cnt;
            n++;
        }
    }
full:
    SJCRS_Unlock();
    list->nentry = n;
}
