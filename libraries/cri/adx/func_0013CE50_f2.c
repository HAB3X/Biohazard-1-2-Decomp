// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > adx > func_0013CE50_f2.c */
/* CRI LSC stream lists: a stream's file name.
   From a matched decomp.me scratch (decomp.me/scratch/tfuGw).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define NULL 0

typedef char Sint8;
typedef signed int Sint32;
typedef char Char8;
typedef struct SJ_OBJ *SJ;
typedef struct ADXSTM_OBJ *ADXSTM;

typedef struct {
    Sint32 unk0;
    const Char8 *unk4;
    Sint32 unk8;
    Sint32 unkC;
    Sint32 unk10;
    Sint32 unk14;
    Sint32 unk18;
    Sint32 unk1C;
} LSC_UNK_0;

typedef struct {
    Sint8 used;
    Sint8 unk1;
    Sint8 unk2;
    Sint8 unk3;
    Sint32 unk4;
    SJ sj;
    Sint32 unkC;
    Sint32 unk10;
    Sint32 unk14;
    Sint32 unk18;
    Sint32 unk1C;
    Sint32 unk20;
    Sint32 unk24;
    ADXSTM unk28;
    Sint32 unk2C;
    char pad30[4];
    Sint32 unk34;
    LSC_UNK_0 unk38[16];
} LSC_OBJ;

typedef LSC_OBJ *LSC;

extern char D_0021EFE8[];
extern char D_0021F058[];

void LSC_CallErrFunc(const Char8 *format, ...);

/* Gives the file name of the entry with a given number in a file queue. `unk38` is the queue's 16 entries; each entry's
   `unk0` is its number and `unk4` its file name. Out: the name; 0 with an error report when the queue is missing or has
   no such entry. The movie player's file queue (MWSFLSC_GetStmFname) calls it.
   Name: from a Capcom game's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME tfuGw.c LSC_GetStmFname
const Char8* LSC_GetStmFname(LSC lsc, Sint32 stm_id) {
    Sint32 i;

    if (lsc == NULL) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return NULL;
    }

    for (i = 0; i < 16; i++) {
        if (lsc->unk38[i].unk0 == stm_id) {
            break;
        }
    }

    if (i == 16) {
        LSC_CallErrFunc(D_0021F058 /* "E0012: Can not find stream ID =%d\n" */, stm_id);
        return NULL;
    }

    return lsc->unk38[i].unk4;
}
