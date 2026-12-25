// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002D9D28.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002D9D28.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
void func_001C48E8__as_memset(void *, int, int) __asm__("memset");
#include "sdk/libnetcnfif.h"
extern NetcnfifRequest buf;
int sceNetcnfifSetup(void);
void func_001C48E8__as_memset(void *, int, int);


/* Gets the network settings library ready for a new request: connects to the settings driver on the console's second
   processor (the IOP) if that is not done yet (sceNetcnfifSetup), then wipes the 0x310-byte (784-byte) request area
   to zeros. Every request sender calls it first. Out: sceNetcnfifSetup's answer. Name: from Monster Hunter's symbol
   table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sceNetcnfifInit.c sceNetcnfifInit
int sceNetcnfifInit(void) {
    int result = sceNetcnfifSetup();

    func_001C48E8__as_memset(&buf, 0, sizeof(NetcnfifRequest));
    return result;
}
