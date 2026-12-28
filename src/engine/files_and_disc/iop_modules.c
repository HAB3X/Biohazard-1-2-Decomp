/* BOTH GAMES | engine > files and disc > iop_modules.c */
/* Loading driver programs from the disc. The PlayStation 2 has a second, smaller processor (the "IOP") that runs the
   small programs ("modules", files ending .IRX) that work the disc drive, the memory cards, the network adaptor and
   the hard disk. The game loads each one from the disc before it uses that device.
   Games: Both games.
   Versions: Japanese. */
#include "sce.h"
#include "kernel.h"
#include "engine_files_and_disc_decls.h"

extern char gCantLoadModuleMsg[];   /* "Can't load module %s" */

#ifdef VERSION_F2   /* File 2's names for the module paths and arguments */
extern u8 gHddIdleTime;       /* File 2: how long the hard disk waits, unused, before it spins down */
#endif

extern s32 gHddStatus;      /* the HDD's status: 0 ready, 1 not formatted, 2 unusable, 3 none */
extern s32 gHddPartitionState;      /* the game's partition: 0 none, 1 ready, 2 out of date (a file differs) */
extern char gDev9Name[];   /* "dev9" */
extern char gDev9IrxPath[];   /* "cdrom0:\IOP\MODULES\DEV9.IRX;1" */
extern char gAtadIrxPath[];   /* "...ATAD.IRX;1" */
extern char gHddIrxPath[];   /* "...HDD.IRX;1" */
extern char gPfsIrxPath[];   /* "...PFS.IRX;1" */
extern char gHddDevice[];   /* "hdd0:" */
extern char gHddIrxArgs[];   /* HDD.IRX args: "-o" "2" "-n" "3" */
extern char gPfsIrxArgs[];   /* PFS.IRX args: "-m" "2" "-n" "24" "-o" "8" */

/* flPS2IopModuleLoad: loads one driver program from the disc, trying again if it fails (flPS2: Capcom's PS2 hardware
   code; Iop: second processor (IOP)).

   The player sees nothing; a device simply works afterwards. The game runs it while starting up, once for each
   driver.
   In: path, the file's place on the disc; argLen and args, the length and text of the settings handed to the
   driver; tries, how many times to try (0: try once).
   Out: nothing. When every try fails it writes "Can't load module" and the file's name to the developers' log and
   carries on.
   Name: from Monster Hunter 1's symbols.

   Games: Both games.
   Versions: Japanese. */
void flPS2IopModuleLoad(char *path, s32 argLen, char *args, s32 tries) {
    s32 i;

    if (tries == 0) {
        /* One try. A result below 0 is a failure. */
        if (sceSifLoadModule(path, argLen, args) < 0) {
            printf(gCantLoadModuleMsg, path);
        }
    } else {
        /* Up to `tries` tries; stop at the first that works (a result above 0). */
        for (i = 0; i < tries; i++) {
            if (sceSifLoadModule(path, argLen, args) > 0) {
                return;
            }
        }
        printf(gCantLoadModuleMsg, path);
    }
}

/* set_up_hdd_driver_stack: gets the PlayStation 2's hard disk ready, if the console has one.

   What the player sees: nothing here. Later, the game offers to load from the hard disk (the "HDD", an add-on drive
   the game can be copied to for shorter loading) only if this found one with the game on it.
   When the game runs it: once, while starting up.
   How it works: the hard disk needs four driver programs, loaded in this order because each builds on the one
   before (a "stack"): DEV9 (the expansion bay the drive sits in), ATAD (the drive itself), HDD (the drive's
   sections) and PFS (the files in a section). If one will not start, there is no usable hard disk and it stops.
   In: nothing.
   Out: nothing directly. It leaves two answers for the rest of the game: gHddStatus, the drive's state (0 ready,
   1 not formatted: never prepared for use, 2 unusable, 3 none) and gHddPartitionState, the game on the drive (0 not
   on it, 1 on it, 2 on it but a file is out of date).

   File 2 also sets how long the drive waits before it spins down.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_up_hdd_driver_stack(void) {
    /* Until proven otherwise: no hard disk, and the game is not on it. */
    gHddStatus = 3;
    gHddPartitionState = 0;
    /* DEV9 may be loaded already (the network adaptor uses it too): load it only if it is not. */
    if (sceSifSearchModuleByName(gDev9Name) < 0) {
        if (load_and_start_iop_module(gDev9IrxPath, 0, NULL) < 0) {
            return;
        }
    }
#ifdef VERSION_F2_PAL   /* no hard disk support: only the expansion bay, for the network adapter */
    ps2HddPowerOffSet();
#else
    if (load_and_start_iop_module(gAtadIrxPath, 0, NULL) < 0) {
        return;
    }
    /* The numbers 10 and 16 are the lengths of the settings texts (gHddIrxArgs, gPfsIrxArgs above). */
    if (load_and_start_iop_module(gHddIrxPath, 10, gHddIrxArgs) < 0) {
        return;
    }
    if (load_and_start_iop_module(gPfsIrxPath, 16, gPfsIrxArgs) < 0) {
        return;
    }
    /* From now on, pressing the console's power button closes the hard disk's files before the power goes. */
    ps2HddPowerOffSet();
    /* Ask the drive how it is (Sony's request HDIOC_STATUS, number 0x4807) and keep the answer. */
    gHddStatus = sceDevctl(gHddDevice, 0x4807, NULL, 0, NULL, 0);
#ifdef VERSION_F2
    /* File 2 only: Sony's request HDIOC_IDLE (number 0x4803) sets how long the drive waits, unused, before it spins
       down (gHddIdleTime). */
    sceDevctl(gHddDevice, 0x4803, &gHddIdleTime, 1, NULL, 0);
#endif
    /* Look for the game's files on the drive and compare their sizes; this sets gHddPartitionState. */
    check_game_file_sizes();
#endif
}

/* load_and_start_iop_module: loads one driver program from the disc and starts it, for the hard disk set-up above (iop:
   second processor (IOP)).

   In: path, the file's place on the disc; argLen and args, the length and text of the settings handed to it.
   Out: 0 when the driver is running. -1 when it started and gave up at once, which is what a driver does when its
   device is not there (no hard disk fitted).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 load_and_start_iop_module(char *path, s32 argLen, char *args) {
    s32 result;     /* what the driver itself answered when started: 1 is "I am not staying" */

    /* Try until the load works. There is no limit: with a disc that cannot be read, the game waits here for good. */
    while (sceSifLoadStartModule(path, argLen, args, &result) < 0) {
    }
    /* The driver said "not staying" (1): answer -1. Otherwise: answer 0. */
    return -(result == 1);
}
