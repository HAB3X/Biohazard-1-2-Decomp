// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifSetup.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_0027C328.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
typedef struct { char pad[0x24]; void* serve; char pad2[0x14]; } Cd27C328;
extern Cd27C328 netcnfif_driver;
#include "sdk/libnetcnfif.h"
extern int ginit; /* 1 once the library is connected to the driver */
extern int sceSifBindRpc(Cd27C328* cd, unsigned int id, int mode);
extern int sceSifCheckStatRpc(Cd27C328* cd);

/* Connects to the network settings driver on the second processor (the IOP), so requests can be sent to it. Only the
   first call does anything. Out: 0 when connected, -1 when the request link failed.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_0027C328.c sceNetcnfifSetup
int sceNetcnfifSetup(void) {
    int i;
    if (ginit) return 0;
    /* Ask for the driver's service and wait for the reply. `serve` stays empty while the driver is not up yet: then
       run about 65,536 rounds of four do-nothing instructions ("nop") as a short pause, and ask again. */
    while (1) {
        if (sceSifBindRpc(&netcnfif_driver, NETCNFIF_SERVICE, 1) < 0) return -1;
        while (sceSifCheckStatRpc(&netcnfif_driver));
        if (netcnfif_driver.serve != 0) break;
        i = 0x10000;
        do { i--; __asm__ volatile ("nop"); __asm__ volatile ("nop"); __asm__ volatile ("nop"); __asm__ volatile ("nop"); } while (i != -1);
    }
    ginit = 1;
    return 0;
}
