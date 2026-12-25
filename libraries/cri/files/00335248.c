// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > 00335248.c */
/* CRI file system device names.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_003DA4A0 htci_prefix
#define D_00454BB0 D_0021EF80
#define func_003A57C4 strcpy

#include "cri/criFs.h"

extern void *memcpy(void *dst, const void *src, unsigned int n);

/* Sets the device name put in front of file names on the developer's computer. No name puts back the usual "host:".
   `D_003DA4A0` (htci_prefix, by the #define above) is where the name is kept, `D_00454BB0` holds the usual text
   "host:" (6 bytes with its end mark), and `func_003A57C4` is strcpy, which copies a text. htCiGetInterface and
   htCiGetRootDir call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/00335248.c setDevName (God Hand's name for the same code)
void htCiSetAccessName(const char *dev) {
    if (dev == 0) {
        memcpy(D_003DA4A0, D_00454BB0, 6);
        return;
    }
    func_003A57C4(D_003DA4A0, dev);
}
