// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 00325360.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00325360.c.
   The functions below compile to the same bytes as Outbreak's. The code uses Outbreak's names for them.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define sfd_ReleaseHn SFXZ_Destroy
#define sfxalp_ReleaseHn SFXA_Destroy
#include "cri/MpvHandle.h"
#include "cri/eeKernel_3.h"

extern void sfxalp_ReleaseHn(int a0);

extern int sfx_libwork;

/* Frees a picture converter (SFX, the part that turns decoded movie pictures into the colours the screen wants), with
   its two helper records, and counts one converter fewer. The helpers are SFXZ, the depth-picture part (its record is
   kept 36 bytes into the converter's record), and SFXA, the see-through part (kept 48 bytes in); the code calls their
   "destroy" functions by the donor's names, which the #define lines at the top swap for SFXZ_Destroy and
   SFXA_Destroy. Runs when the game removes its movie player after a movie (MWSFSFX_Destroy), and when making a
   converter fails part-way (SFX_Create).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/00325360.c SFX_Destroy
void SFX_Destroy(int a0)  {
    int s0;
    int arg;
    if (!a0) return;
    arg = *(int *)(a0 + 0x24);
    s0 = *(int *)(a0 + 0x30);
    *(int *)a0 = 0;
    sfd_ReleaseHn(arg);
    sfxalp_ReleaseHn(s0);
    sfx_libwork = sfx_libwork - 1;
}
