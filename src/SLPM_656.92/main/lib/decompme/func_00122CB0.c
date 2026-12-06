// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/vJ0yf): vJ0yf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define ADXB_SetAhxInSj notify_optional_AHX_plugin_of_outer_input_stream_replacement
#define ahxsetsjifunc D_001F1D28

typedef int s32;

typedef s32 ptrdiff_t;

typedef unsigned char Uint8;

typedef char Sint8;

typedef unsigned short Uint16;

typedef signed short Sint16;

typedef unsigned int Uint32;

typedef signed int Sint32;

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

int* sceCdCallback(void (*func)(int));

int* sceCdPOffCallback(void (*func)(void*), void* addr);

typedef struct {
               Sint16 unk0;
               Sint16 unk2;
               Sint16 unk4;
               Sint16 unk6;
} ADXPD_OBJ_SUB;

typedef struct {
               Sint32 used;
               Sint32 unk4;
               Sint32 mode;
               Sint32 stat;
               Sint32 num_blk;
               Sint32 unk14;
               Sint32 unk18;
               Sint32 unk1C;
               Sint32 unk20;
               Sint32 unk24;
               ADXPD_OBJ_SUB unk28;
               Sint16 unk30;
               Sint16 unk32;
               Sint16 unk34;
               Sint16 unk36;
               Sint16 unk38;
               Sint16 unk3A;
} ADXPD_OBJ;

typedef ADXPD_OBJ* ADXPD;

typedef struct {
    char pad0[0x10];
} ADX_UNK;

typedef struct {
               Sint32 unk0;
               Sint32 unk4;
               Sint32 unk8;
               Sint32 unkC;
               Sint32 unk10;
               void* unk14;
               Sint32 unk18;
               Sint32 unk1C;
               Sint32 unk20;
               Sint32 unk24;
               Sint32 unk28;
} ADXB_UNK;

typedef struct {
               Sint16 unk0;
               Sint16 unk2;
               Sint32 stat;
               ADXPD adxpd;
               Sint8 encoding_type;
               Sint8 sample_bitdepth;
               Sint8 channel_count;
               Sint8 block_size;
               Sint32 samples_per_block;
               Sint32 sample_rate;
               Sint32 total_samples;
               Sint16 unk1C;
               char pad1E[2];
               Sint32 unk20;
               Sint16 unk24;
               Sint16 unk26;
               Sint32 unk28;
               Sint32 unk2C;
               Sint32 unk30;
               Sint32 unk34;
               Sint32 unk38;
               void* unk3C;
               Sint32 unk40;
               Sint32 unk44;
               ADXB_UNK unk48;
               Sint32 unk74;
               void* (*get_wr)(void*, ptrdiff_t*, Sint32*, Sint32*);
               void* object;
               void (*add_wr)(void*, Sint32, Sint32);
               Sint32 unk84;
               Sint32 unk88;
               Sint32 unk8C;
               Sint32 dec_num_sample;
               Sint32 dec_data_len;
               Sint16 format;
               Sint16 unk9A;
               Sint16 unk9C;
               Sint16 unk9E;
               Sint16 unkA0;
               Sint16 unkA2;
               Sint16 unkA4;
               Sint16 unkA6;
               Sint16 unkA8;
               Sint16 unkAA;
               Sint16 unkAC;
               Sint16 unkAE;
               Sint32 unkB0;
               Sint32 ahx_dec_samples;
               Sint32 ahx_dec_frames;
               Sint32 unkBC;
               Sint32 ac3_dec_samples;
               Sint32 ac3_dec_frames;
               Sint32 unkC8;
               ADX_UNK unkCC;
               Sint16 unkDC;
               Sint16 unkDE[2];
               char padE2[2];
               Sint32 unkE4;
               char padE8[8];
} ADXB_OBJ;

typedef ADXB_OBJ* ADXB;

void ADXB_SetAhxInSj(ADXB adxb, SJ sj);

void ADXB_EntryGetWrFunc(ADXB adxb, void* (*get_wr)(void*, ptrdiff_t*, Sint32*, Sint32*), void* object);

extern void (*ahxsetsjifunc)(Sint32, SJ);

// src: DECOMPME vJ0yf.c ADXB_SetAhxInSj
void ADXB_SetAhxInSj(ADXB adxb, SJ sj)  {
    if (adxb->unkB0 != 0) {
        ahxsetsjifunc(adxb->unkB0, sj);
    }
}
