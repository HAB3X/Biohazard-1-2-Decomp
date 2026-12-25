// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > unidentified > copy in insdnas > func_00BD9840_f2.c */
/* insdnas: passes a public or private key object on to func_006D1928.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "ssl/netdnas_sslc.h"

extern void func_006D1928(EVP_PKEY *key);

/* Passes a key record (a secret or shareable number used to lock and unlock data) straight on to func_006D1928. It is
   in the encryption library copy of the disc check installer (insdnas: the program that sets up the online disc check,
   DNAS, Sony's check that the disc is genuine before the game goes online). What func_006D1928 does with the key is
   not shown here; its own name and func_006D1928's are still their places in memory.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BD9840.c func_00BD9840
void func_006C97D0(EVP_PKEY *key) {
    func_006D1928(key);
}
