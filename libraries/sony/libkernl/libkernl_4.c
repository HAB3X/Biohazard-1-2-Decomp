// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > libkernl_4.c */
/* main: Sony and C runtime library code (libkernl).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libgcc/types_7.h"

int Deci2Call(int cmd, void* arg);
#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1)))

#undef Deci2Call

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1)))

#undef Deci2Call

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (a1)))

#undef Deci2Call

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1)))

#undef Deci2Call

extern int Deci2Call(int cmd, void* arg);

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1)))

#undef Deci2Call

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1)))

#undef Deci2Call

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1)))

#undef Deci2Call

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (a1)))

/* Takes a channel of the developer's debugging cable for one user at a time. It sends the console's debugging
   request 8 ("lock"). In: `a`, the channel. No code in either game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in deci2_2_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/libkernl/libkernl_4.c sceDeci2ExLock
void sceDeci2ExLock(int a) { int r[4]; r[0] = a; Deci2Call(-8, r); }
#undef Deci2Call

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1)))

/* Lets go of a channel taken with sceDeci2ExLock. It sends the console's debugging request 9 ("unlock"). In: `a`,
   the channel.
   No code in either game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in deci2_2_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/libkernl/libkernl_4.c sceDeci2ExUnLock
void sceDeci2ExUnLock(int a) {
    int params[1];
    params[0] = a;
    Deci2Call(-9, params);
}
#undef Deci2Call

#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (a1)))

#undef Deci2Call
