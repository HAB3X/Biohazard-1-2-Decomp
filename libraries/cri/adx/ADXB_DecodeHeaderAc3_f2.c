// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > adx > ADXB_DecodeHeaderAc3_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/vJ0yf): vJ0yf.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   header is the short description at the front of a sound file (its rate, channels, loop points and so on); the decoder
   (unpacker) turns packed sound data back into sound values; AHX and AC-3 are two other ways of packing sound (AHX
   mostly for speech, AC-3 for surround sound).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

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
    void* (*get_wr)(void*, Sint32*, Sint32*, Sint32*);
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

/* Sets a sound unpacker up for Dolby Digital (AC-3) sound, which has no header of CRI's to read: 16-bit sound at
   48,000 values a second, with no known length. (The "unpacker", ADXB, is the part of CRI's sound library that turns
   packed sound data into plain sound values; 16-bit: each value takes 16 bits, a number from 0 to 65,535.)
   ADXB_DecodeHeader runs it when a sound starts playing and turns out to be AC-3. Out: 1, or 0 when this unpacker has
   no AC-3 part.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME vJ0yf.c ADXB_DecodeHeaderAc3
Sint32 ADXB_DecodeHeaderAc3(ADXB adxb, void* arg1, Sint32 arg2)  {
    /* Step 1. No AC-3 part (unkBC, its handle, is empty): nothing to set up. */
    if (adxb->unkBC == 0) {
        return 0;
    }

    /* Step 2. unk88 and unk2, whose uses are not known yet, become 0 and 1. The sound's layout: one channel (mono),
       16 bits a value, no known length (the largest number), blocks of 0x7F (127) bytes that give 0x600 (1,536) values
       each, format 15 (AC-3). */
    adxb->unk88 = 0;
    adxb->unk2 = 1;
    adxb->channel_count = 1;
    adxb->sample_bitdepth = 0x10;
    adxb->total_samples = 0x7FFFFFFF;
    adxb->block_size = 0x7F;
    adxb->samples_per_block = 0x600;
    adxb->format = 0xF;
    /* Step 3. The same layout again in the decoding step's own record (unk48), with three more values copied in from
       unk3C, unk40 and unk44. */
    adxb->unk48.unk8 = 1;
    adxb->unk48.unkC = 0x7F;
    adxb->unk48.unk10 = 0x600;
    adxb->unk48.unk14 = adxb->unk3C;
    adxb->unk48.unk18 = adxb->unk40;
    adxb->unk48.unk1C = adxb->unk44;
    /* Step 4. unk8C and unk1C to unk34 (uses not known yet) become 0, and the sound plays at 48,000 values a
       second. */
    adxb->unk8C = 0;
    adxb->unk1C = 0;
    adxb->unk24 = 0;
    adxb->unk26 = 0;
    adxb->unk20 = 0;
    adxb->unk28 = 0;
    adxb->unk2C = 0;
    adxb->unk30 = 0;
    adxb->unk34 = 0;
    adxb->sample_rate = 48000;
    return 1;
}
