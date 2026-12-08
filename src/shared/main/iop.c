/* IOP modules: loading from disc, the HDD driver stack and the power-off thread. */
#include "sce.h"
#include "kernel.h"

extern char D_002238D0[];   /* "Can't load module %s" */

#ifdef VERSION_F2   /* File 2's names for the module paths and arguments */
#define D_002320F0 D_0023DF08
#define D_00232100 D_0023DF10
#define D_00232120 D_0023DF30
#define D_00232140 D_0023DF50
#define D_00232160 D_0023DF70
#define D_00217368 D_0021CC58
#define D_00217380 D_0021CC70
extern u8 D_0024ADD0;       /* File 2: the argument of its second hdd0: control */
#endif
extern s32 D_00239FE0;      /* hdd0: status (3: no HDD) */
extern s32 D_0023BBB4;      /* game data on the HDD: 0 no, 1 yes, 2 out of date */
extern char D_002320F0[];   /* "dev9" */
extern char D_00232100[];   /* "cdrom0:\IOP\MODULES\DEV9.IRX;1" */
extern char D_00232120[];   /* "...ATAD.IRX;1" */
extern char D_00232140[];   /* "...HDD.IRX;1" */
extern char D_00232160[];   /* "...PFS.IRX;1" */
extern char D_00232180[];   /* "hdd0:" */
extern char D_00217368[];   /* HDD.IRX args: "-o" "2" "-n" "3" */
extern char D_00217380[];   /* PFS.IRX args: "-m" "2" "-n" "24" "-o" "8" */
void start_power_off_thread(void);
void check_game_file_sizes(void);
void power_off_thread_body(void *arg);
void power_off_callback(void *sema);
extern char D_00232188[], D_00232190[], D_00232198[];
extern s32 D_0023BBC0;
void func_34A320(void);
s32 sceCdPowerOff(s32 *status);
extern u8 D_003069D0[0x2000];    /* the thread's stack */
extern s32 D_00239FE4;          /* its semaphore */
extern s32 D_00239FE8;          /* the thread */
extern s32 _gp;
void *sceCdPOffCallback(void (*func)(void *), void *data);

/* Load an IOP module from disc, retrying `tries` times (0: once, report failure). */
void load_iop_module_with_retry(char *path, s32 argLen, char *args, s32 tries) {
    s32 i;

    if (tries == 0) {
        if (sceSifLoadModule(path, argLen, args) < 0) {
            printf(D_002238D0, path);
        }
    } else {
        for (i = 0; i < tries; i++) {
            if (sceSifLoadModule(path, argLen, args) > 0) {
                return;
            }
        }
        printf(D_002238D0, path);
    }
}

/* Load and start an IOP module; -1 when the module ends right away (its device isn't there). */
s32 load_and_start_iop_module(char *path, s32 argLen, char *args) {
    s32 result;

    while (sceSifLoadStartModule(path, argLen, args, &result) < 0) {
    }
    return -(result == 1);
}

/* HDD setup: load the HDD driver stack and check for the game's data on the HDD. */
void set_up_hdd_driver_stack(void) {
    D_00239FE0 = 3;
    D_0023BBB4 = 0;
    if (sceSifSearchModuleByName(D_002320F0) < 0) {
        if (load_and_start_iop_module(D_00232100, 0, NULL) < 0) {
            return;
        }
    }
    if (load_and_start_iop_module(D_00232120, 0, NULL) < 0) {
        return;
    }
    if (load_and_start_iop_module(D_00232140, 10, D_00217368) < 0) {
        return;
    }
    if (load_and_start_iop_module(D_00232160, 16, D_00217380) < 0) {
        return;
    }
    start_power_off_thread();
    D_00239FE0 = sceDevctl(D_00232180, 0x4807, NULL, 0, NULL, 0);
#ifdef VERSION_F2
    sceDevctl(D_00232180, 0x4803, &D_0024ADD0, 1, NULL, 0);
#endif
    check_game_file_sizes();
}

/* Starts the thread that waits for the console's power-off (power_off_thread_body, woken through the semaphore by the
   CD/DVD library's power-off callback). */
void start_power_off_thread(void) {
    struct SemaParam sp;
    struct ThreadParam tp;

    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = 0;
    D_00239FE4 = CreateSema(&sp);
    ChangeThreadPriority(GetThreadId(), 2);
    tp.stackSize = 0x2000;
    tp.gpReg = &_gp;
    tp.entry = power_off_thread_body;
    tp.stack = D_003069D0;
    tp.initPriority = 1;
    D_00239FE8 = CreateThread(&tp);
    StartThread(D_00239FE8, (void *)D_00239FE4);
    sceCdPOffCallback(power_off_callback, (void *)D_00239FE4);
}

/* The power-off thread: once woken, sends devctls to pfs:, dev9x: and cdrom0: (the last two until they take)
   and switches the console off. */
#ifdef VERSION_F2
void func_34DA60(void);        /* GAME.BIN */
extern char D_0023DF98[], D_0023DFA0[], D_0023DFB8[];
extern s32 D_0024ADD4;         /* File 2: the power-off request's drive status */

/* File 2 powers the console down itself: the hard disk idle (or shut), then the expansion bay off. */
void power_off_thread_body(void *sema) {
    WaitSema((s32)sema);
    func_34DA60();
    if (sceSifSearchModuleByName(D_0023DF98) >= 0) {
        D_0024ADD4 = sceDevctl(D_0023DFA0, 0x4807, NULL, 0, NULL, 0);
        switch (D_0024ADD4) {
        case 3:
            while (sceDevctl(D_00232190, 0x4402, NULL, 0, NULL, 0) < 0) {
            }
            break;
        default:
            sceDevctl(D_00232188, 0x5003, NULL, 0, NULL, 0);
            while (sceDevctl(D_0023DFA0, 0x4806, NULL, 0, NULL, 0) < 0) {
            }
            break;
        }
    } else {
        while (sceDevctl(D_00232190, 0x4402, NULL, 0, NULL, 0) < 0) {
        }
    }
    while (sceDevctl(D_0023DFB8, 0x4328, NULL, 0, NULL, 0) < 0) {
    }
    while (sceDevctl(D_0023DFB8, 0x4323, NULL, 0, NULL, 0) < 0) {
    }
    for (;;) {
    }
}
#else
/* Thread body that waits for its semaphore, then checks the hard disk and network devices. */
void power_off_thread_body(void *sema) {
    WaitSema((s32)sema);
    func_34A320();
    sceDevctl(D_00232188, 0x5003, NULL, 0, NULL, 0);
    while (sceDevctl(D_00232190, 0x4402, NULL, 0, NULL, 0) < 0) {
    }
    while (sceDevctl(D_00232198, 0x4328, NULL, 0, NULL, 0) < 0) {
    }
    while (!sceCdPowerOff(&D_0023BBC0) || D_0023BBC0 != 0) {
    }
    for (;;) {
    }
}
#endif

/* The CD/DVD library's power-off callback: wakes the thread. */
void power_off_callback(void *sema) {
    iSignalSema((s32)sema);
}

/* Ends the power-off thread and its semaphore, and closes the HDD. */
void end_power_off_thread(void) {
    if (D_00239FE8 >= 0) {
        sceCdPOffCallback(NULL, NULL);
        TerminateThread(D_00239FE8);
        DeleteThread(D_00239FE8);
        DeleteSema(D_00239FE4);
        sceDevctl(D_00232188, 0x5003, NULL, 0, NULL, 0);
        while (sceDevctl(D_00232190, 0x4402, NULL, 0, NULL, 0) < 0) {
        }
    }
}
