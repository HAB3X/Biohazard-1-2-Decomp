// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > adx > ADXB_ExecOneAc3_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/vJ0yf): vJ0yf.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; the decoder (unpacker) turns
   packed sound data back into sound values; AHX and AC-3 are two other ways of packing sound (AHX mostly for speech,
   AC-3 for surround sound).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef int Sint32;

/* the ADX decoder, up to the member used here */
typedef struct {
    /* 0x00 */ char pad0[0xBC];
    /* 0xBC */ Sint32 unkBC; /* the AC-3 decoder, 0 without one */
} ADXB_OBJ;

typedef ADXB_OBJ *ADXB;

extern void (*ac3execfunc)();

/* Does one round of unpacking Dolby Digital sound, through the AC-3 function the game stored, when this unpacker has an
   AC-3 part (unkBC, the AC-3 part's handle, is not empty). ADXB_ExecHndl runs it on each round of the sound library's
   work while an AC-3 sound plays.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME vJ0yf.c ADXB_ExecOneAc3
void ADXB_ExecOneAc3(ADXB adxb)  {
    if (adxb->unkBC != 0) {
        ac3execfunc();
    }
}
