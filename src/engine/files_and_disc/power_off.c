/* BOTH GAMES | engine > files and disc > power_off.c */
/* Turning the console off safely. When the player presses the console's power button while the game uses the hard disk
   (HDD), a waiting thread (a second line of work the console runs beside the game) closes the HDD's files, switches the
   expansion bay (the HDD's slot, run by the "dev9" driver) off, and then switches the console off. Without this the
   files on the HDD could be left half written. Start with ps2HddPowerOffSet. The numbers given to sceDevctl are Sony's
   request codes: 0x5003 close every file (PDIOC_CLOSEALL), 0x4402 switch the bay off (DDIOC_OFF), 0x4806 the HDD
   driver's own bay-off (HDIOC_DEV9OFF), 0x4807 ask the HDD's state (HDIOC_STATUS).

   How the games differ: File 2 first asks whether the HDD driver is loaded and how the HDD is, and switches the console
   off with a drive command (0x4323) where File 1 calls sceCdPowerOff.

   Games: Both games.
   Versions: Japanese. */
#include "sce.h"
#include "kernel.h"
#include "engine_movies_decls.h"

/* Used by the US and PAL code below only. */
void *scePowerOffHandler(void (*func)(void *), void *data);

void ps2HddPowerOffSet(void);
void PowerOffThread(void *arg);
void PowerOffHandler(void *sema);
extern char gPfsDevice[];       /* "pfs:" */
extern char gDev9xDevice[];       /* "dev9x:" */
extern char gDiscDevice[];       /* "cdrom0:" */
extern s32 gPowerOffStatus;
s32 sceCdPowerOff(s32 *status);
extern u8 gPowerOffStack[0x2000];    /* the thread's stack */
extern s32 gPowerOffSema;          /* its semaphore */
extern s32 gPowerOffThread;          /* the thread */
extern s32 _gp;
void *sceCdPOffCallback(void (*func)(void *), void *data);
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#define SET_POWER_OFF_HANDLER scePowerOffHandler
#else
#define SET_POWER_OFF_HANDLER sceCdPOffCallback
#endif

/* Sets up the safe power-off: makes the semaphore (a signal one thread waits on and another gives), starts
   PowerOffThread waiting on it, and asks the CD/DVD library to call PowerOffHandler when the power button is pressed.
   Runs once at start-up, when the HDD drivers are loaded (set_up_hdd_driver_stack).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
void ps2HddPowerOffSet(void) {
    struct SemaParam sp;
    struct ThreadParam tp;

    /* The semaphore starts with nothing given, so the thread waits. */
    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = 0;
    gPowerOffSema = CreateSema(&sp);
    /* The game's own thread drops to priority 2; the power-off thread gets 1, the higher, so it runs the moment it
       wakes. */
    ChangeThreadPriority(GetThreadId(), 2);
    tp.stackSize = 0x2000;
    tp.gpReg = &_gp;
    tp.entry = PowerOffThread;
    tp.stack = gPowerOffStack;
    tp.initPriority = 1;
    gPowerOffThread = CreateThread(&tp);
    StartThread(gPowerOffThread, (void *)gPowerOffSema);
    /* When the power button is pressed, the library calls PowerOffHandler, which wakes the thread. */
    SET_POWER_OFF_HANDLER(PowerOffHandler, (void *)gPowerOffSema);
}
#if defined(VERSION_F2) || defined(VERSION_F1_US)
extern char D_0023DF98[], D_0023DFA0[], D_0023DFB8[]; /* the texts "hdd", "hdd:" and "cdrom0:" */
extern s32 D_0024ADD4;         /* File 2: the power-off request's drive status */
#ifdef VERSION_F2_PAL
extern s32 gPowerOffRequested;
#endif

/* File 2's power-off thread. It waits until the power button is pressed, then stops the movie and its sound, closes the
   HDD's files (unless the HDD reports state 3, no HDD there), switches the expansion bay off and switches the console
   off. It never returns.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; File 1's USA releases only. */
void PowerOffThread(void *sema) {
    WaitSema((s32)sema);
#ifdef VERSION_F2_PAL
    gPowerOffRequested = 1;
#else
    /* Woken: stop any movie and its sound. */
    Movie_StopAndSilence();
#endif
    /* With the HDD driver ("hdd") loaded, ask the HDD's state ("hdd:", 0x4807). State 3 (no HDD there) only needs the
       bay off; otherwise close every file first and let the HDD driver switch the bay off. Each "while" repeats the
       request until it works. */
    if (sceSifSearchModuleByName(D_0023DF98) >= 0) {
        D_0024ADD4 = sceDevctl(D_0023DFA0, 0x4807, NULL, 0, NULL, 0); /* D_0024ADD4 keeps the HDD's answer */
        switch (D_0024ADD4) {
        case 3:
            while (sceDevctl(gDev9xDevice, 0x4402, NULL, 0, NULL, 0) < 0) {
            }
            break;
        default:
            sceDevctl(gPfsDevice, 0x5003, NULL, 0, NULL, 0);
            while (sceDevctl(D_0023DFA0, 0x4806, NULL, 0, NULL, 0) < 0) {
            }
            break;
        }
    } else {
        /* No HDD driver: just switch the bay off. */
        while (sceDevctl(gDev9xDevice, 0x4402, NULL, 0, NULL, 0) < 0) {
        }
    }
    /* Then the drive ("cdrom0:"): 0x4328, Sony's "break" request that stops whatever the drive is reading (File 1 sends
       it too), then 0x4323, which switches the console off. */
    while (sceDevctl(D_0023DFB8, 0x4328, NULL, 0, NULL, 0) < 0) {
    }
    while (sceDevctl(D_0023DFB8, 0x4323, NULL, 0, NULL, 0) < 0) {
    }
    /* Wait here for the power to go. */
    for (;;) {
    }
}
#else
/* File 1's power-off thread. It waits until the power button is pressed, then stops the movie and its sound, closes the
   HDD's files, switches the expansion bay off and switches the console off. It never returns.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the USA releases. */
void PowerOffThread(void *sema) {
    WaitSema((s32)sema);
    /* Woken: stop any movie and its sound, close every file on the HDD, and switch the bay off (repeated until it
       works). */
    Movie_StopAndSilence();
    sceDevctl(gPfsDevice, 0x5003, NULL, 0, NULL, 0);
    while (sceDevctl(gDev9xDevice, 0x4402, NULL, 0, NULL, 0) < 0) {
    }
    /* The drive ("cdrom0:"): request 0x4328, Sony's "break" that stops whatever the drive is reading, then switch the
       console off; each is repeated until it works. */
    while (sceDevctl(gDiscDevice, 0x4328, NULL, 0, NULL, 0) < 0) {
    }
    while (!sceCdPowerOff(&gPowerOffStatus) || gPowerOffStatus != 0) {
    }
    /* Wait here for the power to go. */
    for (;;) {
    }
}
#endif

/* Wakes the power-off thread; the CD/DVD library calls it when the player presses the power button.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
void PowerOffHandler(void *sema) {
    iSignalSema((s32)sema);
}

/* Takes the safe power-off down again before the game leaves for the disc's network settings program
   (yn_scecom_reboot): stops the library's call, ends the thread and its semaphore, closes the HDD's files and
   switches the expansion bay off.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void end_power_off_thread(void) {
    if (gPowerOffThread >= 0) {
        sceCdPOffCallback(NULL, NULL);
        TerminateThread(gPowerOffThread);
        DeleteThread(gPowerOffThread);
        DeleteSema(gPowerOffSema);
        sceDevctl(gPfsDevice, 0x5003, NULL, 0, NULL, 0);
        while (sceDevctl(gDev9xDevice, 0x4402, NULL, 0, NULL, 0) < 0) {
        }
    }
}
