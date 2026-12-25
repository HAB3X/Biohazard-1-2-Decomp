// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 1 ONLY | libraries > cri > system > DTR_Create_f1.c */
/* CRI DTR: data transfers between two stream joints (SJ).
   From a matched decomp.me scratch (decomp.me/scratch/Vw9SM).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define NULL 0
#define DTR_MAX_OBJ 32

typedef char Sint8;
typedef signed int Sint32;

typedef struct {
 Sint8 *data;
 Sint32 len;
} SJCK;

typedef struct SJ_OBJ *SJ;

typedef struct {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
} sceSifDmaData;

typedef struct {
    /* 0x00 */ Sint8 used;
    /* 0x01 */ Sint8 stat;
    /* 0x02 */ Sint8 transfer;
    /* 0x04 */ SJ sjs;
    /* 0x08 */ SJ sjd;
    /* 0x0C */ SJCK cks;
    /* 0x14 */ SJCK ckd;
    /* 0x1C */ sceSifDmaData dma_data;
    /* 0x2C */ Sint32 dmaid;
    /* 0x30 */ Sint32 srclin;
    /* 0x34 */ Sint32 dstlin;
    /* 0x38 */ Sint32 unit;
    /* 0x3C */ Sint32 total;
} DTR_OBJ;

typedef DTR_OBJ* DTR;

extern DTR_OBJ dtr_obj[DTR_MAX_OBJ];
extern char D_0021E588[];

void SJCRS_Lock(void);
void SJCRS_Unlock(void);
void scePrintf(const char *fmt, ...);

/* Makes a "transfer": a worker that carries sound data from the main processor's memory to the second processor, which
   plays the sound. (This is part of CRI's sound and movie library; the game's music and voices go through it.) In:
   `sj`, the pipe the data comes from; `sjd`, the pipe on the second processor's side it goes to. Out: the transfer,
   or 0 when all 32 records are in use.
   Name: CRI's, from Monster Hunter's symbol list.
   The sound output (PS2RNA_Create) makes one per sound channel when the game sets up its sound.
   Games: File 1 only.
   Versions: Japanese. */
// src: DECOMPME Vw9SM.c DTR_Create
DTR DTR_Create(SJ sj, SJ sjd) {
    DTR dtr;
    Sint32 i;

    SJCRS_Lock();

    /* Step 1. With the library's lock held, find a transfer record that is not in use. */
    for (i = 0; i < DTR_MAX_OBJ; i++) {
        dtr = &dtr_obj[i];

        if (dtr->used == 0) {
            break;
        }
    }

    /* Step 2. None free: say so on the developers' console. */
    if (i == DTR_MAX_OBJ) {
        scePrintf(D_0021E588 /* "i:%d DTR_MAX_OBJ:%d\n" */, i, DTR_MAX_OBJ);
        dtr = NULL;
    } else {
        /* Step 3. Clear the record and set it up: the two pipes, copies in whole blocks of 64 bytes (0x40), data
           taken from the source's line 1 (data) into the destination's line 0 (free room), not copying yet. */
        memset(dtr, 0, sizeof(DTR_OBJ));
        dtr->stat = 0;
        dtr->unit = 0x40;
        dtr->sjs = sj;
        dtr->sjd = sjd;
        dtr->transfer = 0;
        dtr->srclin = 1;
        dtr->used = 1;
        dtr->dstlin = 0;
    }

    SJCRS_Unlock();
    return dtr;
}
