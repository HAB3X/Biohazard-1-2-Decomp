// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > stubDecode_f2.c */
/* main: Sony and C runtime library code (medius).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define D_0048C49C D_001F1F40
#define D_0048C4A0 D_001F1F44
#define NetISetBufferSize func_00124188
#define stubDecode func_00124180

/* Does nothing and answers 0. By its place in the program this is the sound library's ADXKEY_NopFunc; the name here
   is a guess from another game.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/medius/medius_7.c stubDecode
int stubDecode(void) {
    return 0;
}

extern int D_0048C49C;
extern int D_0048C4A0;

/* Stores the sound key part's error function and the value handed to it. Out: 0. By its place in the program this is
   ADXKEY_EntryErrFunc; the name here is a guess from another game and does not fit.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/medius/medius_7.c NetISetBufferSize
int NetISetBufferSize(int a0, int a1) {
    D_0048C49C = a0;
    D_0048C4A0 = a1;
    return 0;
}
