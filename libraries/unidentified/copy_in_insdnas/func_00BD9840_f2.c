// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > unidentified > copy in insdnas > func_00BD9840_f2.c */
/* insdnas: passes a public or private key object on to func_006D1928.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "ssl/netdnas_sslc.h"

extern void func_006D1928(EVP_PKEY *key);

/* Passes a public or private key record straight on to func_006D1928, in the disc check installer's copy of the
   encryption library. What that function does with it is not shown here.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BD9840.c func_00BD9840
void func_006C97D0(EVP_PKEY *key) {
    func_006D1928(key);
}
