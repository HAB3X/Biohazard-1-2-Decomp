// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/vJ0yf): vJ0yf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef int s32;

typedef s32 ptrdiff_t;

typedef char Sint8;

typedef signed short Sint16;

typedef signed int Sint32;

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

void ADXB_ExecOneAc3(ADXB adxb);

void ADXB_EntryGetWrFunc(ADXB adxb, void* (*get_wr)(void*, ptrdiff_t*, Sint32*, Sint32*), void* object);

extern void (*ac3execfunc)();

// src: DECOMPME vJ0yf.c ADXB_ExecOneAc3
void ADXB_ExecOneAc3(ADXB adxb)  {
    if (adxb->unkBC != 0) {
        ac3execfunc();
    }
}
