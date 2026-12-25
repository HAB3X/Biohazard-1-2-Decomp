// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > filestub_0_scePowerOffHandler.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/filestub.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/sif.h"
#include "sdk/sifdev.h"
#include "sdk/libkernl.h"

#define FS_POWEROFF 27

typedef void (*scePowerOffFunc)(void *data);

typedef struct {
    scePowerOffFunc func;
    void *data;
} FsPowerOffData;

extern FsPowerOffData _sif_FsPoff_Data;

extern void *sceCbPoff_Gp;

extern int _fs_init;

int _sceFsWaitS(int cmd);

void _sceFsSigSema(void);

/* Sets the function to run when the player presses the console's power button, so the game can finish saving or close
   files first. In: `func`, the function; `data`, a value handed to it. Out: the function that was set before.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c scePowerOffHandler
scePowerOffFunc scePowerOffHandler(scePowerOffFunc func, void *data)  {
    FsPowerOffData *poff = &_sif_FsPoff_Data;
    scePowerOffFunc old;
    int enabled;
    /* Step 1. Take the library's lock and start the library on first use. */
    _sceFsWaitS(FS_POWEROFF);
    if (_fs_init == 0) {
        sceFsInit();
    }
    /* Step 2. With interruptions off, swap in the new function and value, and save the caller's gp register (the base
       its code uses to find its small data) for the call. */
    enabled = DIntr();
    old = _sif_FsPoff_Data.func;
    poff->data = data;
    _sif_FsPoff_Data.func = func;
    /* Save the caller's gp value. match: (for programmers) written by hand, as only that keeps the store where the
       game has it. */
    __asm__("sw $28,%0" : : "m"(sceCbPoff_Gp));
    /* Step 3. Allow interruptions again and let go of the lock. */
    if (enabled) {
        EIntr();
    }
    _sceFsSigSema();
    return old;
}
