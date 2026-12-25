// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > not identified > 0032f938.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0032f938.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/criStm.h"
#include "sdk/sync.h"
#include "cri/globals_2.h"

/* Says whether the code is running inside an interruption (a short job the hardware starts in the middle of the
   program, such as at each new TV picture, while further interruptions are held off) rather than in the ordinary flow
   of the program. Some steps may only be used outside one. Out: 1 inside an interruption, 0 otherwise.
   No C file in the tree calls it.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/0032f938.c QueryIntrContext
unsigned int QueryIntrContext(void)  {
    unsigned int status;
    /* Read the processor's status word. Its lowest bit (1) is "interruptions allowed": off inside one. */
    GH_MFC0_STATUS(status);
    return !(status & 1);
}
