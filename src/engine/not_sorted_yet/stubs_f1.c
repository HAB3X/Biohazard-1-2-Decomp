/* FILE 1 ONLY | engine > not sorted yet > stubs_f1.c */
/* File 1's own small functions (no File 2 twin): ones returning a constant.
   Games: File 1 only.
   Versions: Japanese. */
#include "common.h"

/* return_one_stub: always answers 1. It is a leftover: some part of the game asks a question whose answer became
   fixed. Nothing in the code worked out so far calls it, so which part it belonged to is not known.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 return_one_stub(void) {
    return 1;
}
