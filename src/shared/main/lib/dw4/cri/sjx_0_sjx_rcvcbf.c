// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sj.h"
#include "dw4/string.h"
#include "dw4/cri/sndf.h"
#include "dw4/cri/dtx.h"
#include "dw4/cri/adxmsg.h"
#include "dw4/sony/sifdev.h"
#define SJX_MAX_SEND 128

extern struct SjxObj {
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

// src: DW4 src/cri/sjx.c sjx_rcvcbf
void sjx_rcvcbf(void *obj, void *buf, int size)  {
    SjxList *list = buf;
    SjxEntry *entry;
    SfdSj *sj;
    int n;
    int i;

    if (list == 0) {
        for (;;) {
        }
    }
    n = list->nentry;
    SJCRS_Lock();
    for (i = 0; i < n; i++) {
        entry = &list->entry[i];
        if (entry->busy == 0) {
            sj = ((SjxObj *)entry->sjx)->sj;
            sj->vtbl->putChunk(sj, entry->line, &entry->ck);
        }
    }
    SJCRS_Unlock();
}

/* sjx_rcvcbf for the IOP's list: every chunk goes back on line 1. */
void sjx_rcvcbf_iop(void *obj, void *buf, int size)  {
    SjxList *list = buf;
    SjxEntry *entry;
    SfdSj *sj;
    int n;
    int i;

    if (list == 0) {
        for (;;) {
        }
    }
    n = list->nentry;
    SJCRS_Lock();
    for (i = 0; i < n; i++) {
        entry = &list->entry[i];
        if (entry->busy == 0) {
            sj = ((SjxObj *)entry->sjx)->sj;
            sj->vtbl->putChunk(sj, 1, &entry->ck);
        }
    }
    SJCRS_Unlock();
}
