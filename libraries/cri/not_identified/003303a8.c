// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > 003303a8.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/003303a8.c.
   The functions below compile to the same bytes as Outbreak's. The code uses Outbreak's names for them.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/criStm.h"

void * func_003A5148__as_memcpy(void *dst, const void *src, unsigned int n) __asm__("memcpy");
extern void toUpperStr(char *s);
extern char *getDevice(char *name);
extern int strlen(const char *s);

extern struct DEVENT { void *dev; char name[12]; };
extern struct DEVENT cvfs_devices[32];


/* Adds a device (a place files can be read from: the disc, or a developer's PC) to the list of 32 kept by CRI's file
   layer (CVFS, the part that opens and reads files for the ADX and movie libraries). Runs from cvFsAddDev, each time
   a device is added. In: `name`, its name (turned to capitals in place); `openfn`, the function
   that gives its table of file functions. Out: the table; also when the name is already listed, in which case nothing
   is added; 0 when the list is full.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/003303a8.c addDevice
void *addDevice(char *name, void *(*openfn)(void)) {
    void *d;
    char *dst;
    int i;

    toUpperStr(name);
    d = openfn();
    i = 0;
    if (getDevice(name) != 0) return d;
    for (; i < 32; i++) {
        if (cvfs_devices[i].name[0] == 0) break;
    }
    if (i == 32) return 0;
    cvfs_devices[i].dev = d;
    dst = cvfs_devices[i].name;
    /* Copy the name in, with its closing zero. func_003A5148__as_memcpy is the C library's memcpy ("copy these
       bytes"), named by God Hand's decomp after its own address for it. */
    func_003A5148__as_memcpy(dst, name, strlen(name) + 1);
    return d;
}
