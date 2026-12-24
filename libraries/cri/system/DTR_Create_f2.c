// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > system > DTR_Create_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/Vw9SM): Vw9SM.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define NULL 0

typedef signed char Sint8;
typedef int Sint32;

typedef struct SJ_OBJ *SJ;

typedef struct {
    Sint8 *data;
    Sint32 len;
} SJCK;

typedef struct {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
} sceSifDmaData;

/* one transfer of sound data from an EE stream joint to the IOP */
typedef struct {
    /* 0x00 */ Sint8 unk0;
    /* 0x01 */ Sint8 unk1;
    /* 0x02 */ Sint8 unk2;
    /* 0x04 */ SJ unk4;
    /* 0x08 */ SJ unk8;
    /* 0x0C */ SJCK unkC;
    /* 0x14 */ SJCK unk14;
    /* 0x1C */ sceSifDmaData dma_data;
    /* 0x2C */ Sint32 unk2C;
    /* 0x30 */ Sint32 unk30;
    /* 0x34 */ Sint32 unk34;
    /* 0x38 */ Sint32 unk38;
    /* 0x3C */ Sint32 unk3C;
} DTR_OBJ;

typedef DTR_OBJ* DTR;

void SJCRS_Lock(void);
void SJCRS_Unlock(void);
void scePrintf(const char *fmt, ...);
void *memset(void *dst, int value, unsigned int size);

#define DTR_MAX_OBJ 32

extern DTR_OBJ dtr_obj[DTR_MAX_OBJ];

extern char D_0021E588[];

/* Makes a "transfer": a worker that carries sound data from the main processor's memory to the second processor, which
   plays the sound. (This is part of CRI's sound and movie library; the game's music and voices go through it.) In:
   `sj`, the pipe the data comes from; `arg1`, the pipe on the second processor's side it goes to. Out: the transfer,
   or 0 when all 32 are in use.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME Vw9SM.c DTR_Create
DTR DTR_Create(SJ sj, SJ arg1)  {
    DTR dtr;
    Sint32 i;

    SJCRS_Lock();

    /* Step 1. With the library's lock held, find a transfer record that is not in use. */
    for (i = 0; i < DTR_MAX_OBJ; i++) {
        dtr = &dtr_obj[i];

        if (dtr->unk0 == 0) {
            break;
        }
    }

    /* Step 2. None free: say so on the developers' console. */
    if (i == DTR_MAX_OBJ) {
        scePrintf(D_0021E588 /* "i:%d DTR_MAX_OBJ:%d\n" */, i, DTR_MAX_OBJ);
        dtr = NULL;
    } else {
        /* Step 3. Clear the record and set it up: the two pipes, blocks of 64 bytes, not copying yet. */
        memset(dtr, 0, sizeof(DTR_OBJ));
        dtr->unk1 = 0;
        dtr->unk38 = 0x40;
        dtr->unk4 = sj;
        dtr->unk8 = arg1;
        dtr->unk2 = 0;
        dtr->unk30 = 1;
        dtr->unk0 = 1;
        dtr->unk34 = 0;
    }

    SJCRS_Unlock();
    return dtr;
}
