// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/Pt3cn): Pt3cn.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define ADXB_SetAc3InSj func_00122B00
#define ADXB_SetAhxInSj notify_optional_AHX_plugin_of_outer_input_stream_replacement

typedef unsigned char Uint8;

typedef char Sint8;

typedef unsigned short Uint16;

typedef signed short Sint16;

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
    char pad0[0x3C];
} ADXPD_OBJ;

typedef ADXPD_OBJ *ADXPD;

typedef struct {
    char pad0[0x10];
} ADXB_UNK_1;

typedef struct {
               Sint16 unk0;
               char pad2[2];
               Sint32 unk4;
               ADXPD adxpd;
               char padC[2];
               Sint8 unkE;
               char padF[5];
               Sint32 unk14;
               Sint32 unk18;
               char pad1C[0x1C];
               Sint32 unk38;
               Sint32 unk3C;
               Sint32 unk40;
               Sint32 unk44;
               char pad48[0x30];
               Sint32 (*get_wr)(void *, Sint32 *, Sint32 *, Sint32 *);
               void *object;
               Sint32 unk80;
               Sint32 unk84;
               Sint32 unk88;
               Sint32 unk8C;
               char pad90[8];
               Sint16 unk98;
               Sint16 unk9A;
               char pad9C[0x12];
               Sint32 unkB0;
               char padB4[8];
               Sint32 unkBC;
               char padC0[8];
               Sint32 unkC8;
               ADXB_UNK_1 adxb_unk_1;
               Sint16 unkDC;
               Sint16 unkDE;
               Sint16 unkE0;
               char padE2[2];
               Sint32 unkE4;
               char padE8[8];
} ADXB_OBJ;

typedef ADXB_OBJ *ADXB;

typedef struct {
    Sint8 used;
    Sint8 state;
    Sint8 maxnch;
    Sint8 unk3;
    ADXB adxb;
    SJ unk8;
    SJ sjo[2];
    Char8 pad14[8];
    SJCK chunks[2];
    Sint32 unk2C;
    Sint32 unk30;
    Sint32 unk34;
    Sint32 unk38;
    Sint32 unk3C;
    Sint32 unk40;
    Sint32 unk44;
    Sint32 unk48;
    Sint32 unk4C;
    Sint32 unk50;
    Sint32 unk54;
    Char8 pad58[64];
    Sint32 unk98;
    Sint32 lnkflg;
} ADXSJD_OBJ;

typedef ADXSJD_OBJ *ADXSJD;

void ADXB_EntryGetWrFunc(ADXB adxb, Sint32 (*get_wr)(void *, Sint32 *, Sint32 *, Sint32 *), void *object);

void ADXB_SetAhxInSj(ADXB adxb, void* p);

void ADXB_SetAc3InSj(ADXB adxb, void* p);

void ADXSJD_SetInSj(ADXSJD sjd, SJ sj);

// src: DECOMPME Pt3cn.c ADXSJD_SetInSj
void ADXSJD_SetInSj(ADXSJD_OBJ* sjd, SJ_OBJ* sj)  {
    sjd->unk8 = sj;
    ADXB_SetAhxInSj(sjd->adxb, sj);
    ADXB_SetAc3InSj(sjd->adxb, sj);
}
