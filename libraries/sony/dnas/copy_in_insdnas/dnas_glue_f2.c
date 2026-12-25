// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > sony > dnas > copy in insdnas > dnas_glue_f2.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
/* INSDNAS.BIN (File 2): small pieces around the DNAS library's IOP code; the same code as in netdnas's dnas_glue.c. */

#include "http/types_5.h"

extern s32 func_006B0DD8(s32 a);
extern s32 func_006D7380(s32 a);
extern s32 sceSifRebootIop(const char *img);
extern s32 func_006D8C80;   /* (data, though its name says function) how many users the shared lock below has */
extern s32 D_006E0A98;      /* the shared lock (a semaphore) */
extern s32 DeleteSema(s32 id);

/* Counts one user fewer of a shared lock in the disc check library, and deletes the lock when the last user is gone.
   Part of the disc check (DNAS, Sony's online check that the disc is genuine); the restart routine below
   (func_006D6A78) calls it after a restart of the second processor (the IOP, the chip that runs the drive and
   network). The count and the lock are still named by their addresses.
   Games: File 2 only.
   Versions: Japanese. */
void func_006B10B0(void) {
    func_006D8C80--;
    if (func_006D8C80 == 0) {
        DeleteSema(D_006E0A98);
    }
}

/* Restarts the second processor (the IOP) from a given file of system programs. It first calls a routine still named by
   its address (func_006B0DD8, likely the partner that counts a user in; below 0 stops here), restarts only when a
   second one (func_006D7380) gives 1 for the file, then lets the lock go (func_006B10B0 above). In: `img`, the
   file. Out: the restart's result, or 0 when it was not done.
   Part of the disc check (DNAS, Sony's test that the game disc is genuine before the console may go online) in
   File 2's install program; its start-up routine (still named func_006C97B8) calls it to restart the second
   processor with new system programs.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6A78(const char *img) {
    s32 r = 0;

    if (func_006B0DD8((s32)img) >= 0) {
        if (func_006D7380((s32)img) == 1) {
            r = sceSifRebootIop(img);
        }
        func_006B10B0();
    }
    return r;
}
