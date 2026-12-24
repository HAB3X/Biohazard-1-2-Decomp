// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > iopreset.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/iopreset.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/sifdev.h"
#include "sdk/libkernl.h"
#define SIF_REG_SMFLAG 4
#define SIF_STAT_SIFINIT 0x10000
#define SIF_STAT_BOOTEND 0x40000
#define RESET_ARG_MAX 80

int sceSifResetIop(const char *arg, int mode);

/* Says whether the second processor is up and its link to the main processor is working. Out: 1 when it is, 0 when
   not.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopreset.c sceSifIsAliveIop
int sceSifIsAliveIop(void)  {
    if (sceSifGetReg(SIF_REG_SMFLAG) & SIF_STAT_SIFINIT) {
        return 1;
    }
    return 0;
}

/* Checks whether the second processor has finished restarting. The game calls it in a loop after sceSifRebootIop. Out:
   1 when it has finished, 0 when it is still starting.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopreset.c sceSifSyncIop
int sceSifSyncIop(void)  {
    /* Not finished yet. */
    if (!(sceSifGetReg(SIF_REG_SMFLAG) & SIF_STAT_BOOTEND)) {
        return 0;
    }
    /* Finished: make the debug text output set itself up again, and call every registered "restarted" function so the
       libraries reconnect to their drivers. */
    sceResetttyinit();
    sceSifExecNotifyHandler(1, (void *)1);
    sceSifExecNotifyHandler(0, (void *)1);
    return 1;
}

extern char D_0021A820[];

extern char D_0021A830[];

/* Restarts the second processor with a fresh set of its system programs. The game does this once at start-up, so that
   the drivers on the game's disc replace the console's built-in ones. In: `arg`, the file of system programs to start
   from. Out: 1 when the restart was begun, 0 when the name is too long or the order could not be sent.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopreset.c sceSifRebootIop
int sceSifRebootIop(const char *arg)  {
    char param[RESET_ARG_MAX];
    const char *udnl = D_0021A820 /* "rom0:UDNL " */;
    const char *p;
    char *d;
    /* Step 1. Measure the name. With the fixed words in front it must fit the order's room. */
    for (p = arg; *p; p++);
    /* "rom0:UDNL ", arg and the terminator must fit the reset argument */
    if ((unsigned int)(p + 11 - arg) > RESET_ARG_MAX) {
        scePrintf(D_0021A830 /* "too long parameter '%s'\n" */, arg);
        return 0;
    }
    /* Step 2. Start the request link, then shut it down again, so the link is in a known state. */
    sceSifInitRpc(0);
    sceSifExitRpc();
    /* Step 3. Build the order: the fixed words "rom0:UDNL " and then the name. */
    d = param;
    while (*udnl) *d++ = *udnl++;
    while (*arg) *d++ = *arg++;
    *d = 0;
    /* Step 4. Send the order. */
    return sceSifResetIop(param, 0);
}
