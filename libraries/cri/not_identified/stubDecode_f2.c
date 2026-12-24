// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > stubDecode_f2.c */
/* main: Sony and C runtime library code (medius).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define D_0048C49C D_001FED4C
#define D_0048C4A0 D_001FED50
#define NetISetBufferSize func_0012D730
#define stubDecode func_0012D728

/* Does nothing. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/medius/medius_7.c stubDecode
int stubDecode(void) {
    return 0;
}

extern int D_0048C49C;
extern int D_0048C4A0;

/* Stores a function and a value for func_0012D748 to call. Part of the ADX sound library's key handling. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/medius/medius_7.c NetISetBufferSize
int NetISetBufferSize(int a0, int a1) {
    D_0048C49C = a0;
    D_0048C4A0 = a1;
    return 0;
}
