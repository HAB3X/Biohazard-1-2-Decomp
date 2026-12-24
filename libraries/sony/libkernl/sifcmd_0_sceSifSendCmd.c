// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifcmd_0_sceSifSendCmd.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifcmd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

unsigned int _sceSifSendCmd(unsigned int cid, int mode, void *packet, int size, void *src,
                                   void *dest, int len);

/* Sends a short message to the second processor, with an optional block of data. Ordinary form; _sceSifSendCmd does
   the work. Out: a ticket for the transfer, or 0 when it could not be sent.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifcmd.c sceSifSendCmd
unsigned int sceSifSendCmd(unsigned int cid, void *packet, int size, void *src, void *dest, int len)  {
    return _sceSifSendCmd(cid, 0, packet, size, src, dest, len);
}
