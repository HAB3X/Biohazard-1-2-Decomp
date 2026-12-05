// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/tfuGw): tfuGw.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define D_0055D978 D_0021EFE8
#define LSC_GetStmFname func_0013CE50
#define NULL 0

typedef char s8;

typedef int s32;

typedef unsigned char Uint8;

typedef char Sint8;

typedef unsigned short Uint16;

typedef unsigned int Uint32;

typedef signed int Sint32;

typedef char Char8;

typedef struct _UUID {
    Uint32 Data1;
    Uint16 Data2;
    Uint16 Data3;
    Uint8 Data4[8];
} UUID;

typedef struct {
 Sint8 *data;
 Sint32 len;
} SJCK;

typedef struct {
 struct _sj_vtbl *vtbl;
} SJ_OBJ;

typedef SJ_OBJ *SJ;

typedef struct _sj_vtbl {
 void (*QueryInterface)();
 void (*AddRef)();
 void (*Release)();
 void (*Destroy)(SJ sj);
 UUID *(*GetUuid)(SJ sj);
 void (*Reset)(SJ sj);
 void (*GetChunk)(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck);
 void (*UngetChunk)(SJ sj, Sint32 id, SJCK *ck);
 void (*PutChunk)(SJ sj, Sint32 id, SJCK *ck);
 Sint32 (*GetNumData)(SJ sj, Sint32 id);
 Sint32 (*IsGetChunk)(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte);
 void (*EntryErrFunc)(SJ sj,
     void (*func)(void *obj, Sint32 ecode), void *obj);
} SJ_IF;

typedef struct {
    Sint8 unk0;
    Sint8 stat;
    Sint8 read_flg;
    Sint8 unk3;
    SJ sj;
    Sint32 cvfs;
    Sint32 unkC;
    Sint32 file_len;
    Sint32 file_sct;
    Sint32 unk18;
    Sint32 unk1C;
    Sint32 unk20;
    SJCK unk24;
    Sint32 req_rd_size;
    Sint32 eos;
    Uint32 unk34;
    void (*eos_callback)(void *);
    void *eos_callback_context;
    Sint32 unk40;
    Sint8 pause;
    Sint8 unk45;
    Sint8 unk46;
    Sint8 unk47;
    Sint8 unk48;
    Sint8 unk49;
    char pad4A[6];
    const Char8 *fname;
    void *dir;
    Sint32 cur_ofst;
    Uint32 unk5C;
} ADXSTM_OBJ;

typedef ADXSTM_OBJ *ADXSTM;

typedef struct {
    Sint32 unk0;
    Sint32 unk4;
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

void ADXSTM_EntryEosFunc(ADXSTM stm, void (*func)(void *), void *context);

void LSC_CallErrFunc(const Char8 *format, ...);

extern ;

const Char8* LSC_GetStmFname(LSC lsc, s32 arg1);

extern s8 D_0055D978[];

extern char D_0021F058[];

// src: DECOMPME tfuGw.c LSC_GetStmFname
const Char8* LSC_GetStmFname(LSC lsc, Sint32 stm_id)  {
    Sint32 i;

    if (lsc == NULL) {
        LSC_CallErrFunc(D_0055D978);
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
