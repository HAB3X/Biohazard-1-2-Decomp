// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > cdvd000.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libcdvd/cdvd000.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#include "sdk/libcdvd.h"
#include "cri/string_2.h"
#define CD_CMD_POWER_OFF 0x80000012

int PowerOffCB(void);

extern int SCE_CD_debug;

extern int cb_thid;

extern volatile int cb_semid;

extern volatile int Init_seq;

extern volatile int _sceCd_ncmd_semid;

extern volatile int _sceCd_scmd_semid;

extern volatile int _sceCd_rcmd_semid;

extern volatile int _sceCd_c_cb_sem;

extern int _icmd_bind;

extern CdCallback sceCdCbfunc;

/* Ends the program. The standard C code the game is built with calls it when the game quits; it hands the quit
   number (0 when all went well) on to the console's own Exit. "Thunk": a small go-between function. In: `a0`, the
   quit number.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/CW_PS2Support/gcc_wrapper_2.c Newlib_SysExit_Thunk
void Newlib_SysExit_Thunk(int a0) {
    Exit(a0);
}

#ifdef VERSION_F2
int dpcmp(double a, double b);

/* Says whether two numbers with fractions differ. The code that turns C into the game's instructions calls it for
   each "not equal" test on such numbers (in their large, "double" form); dpcmp does the comparing. Out: 1 when they
   differ, 0 when equal.
   Games: File 2 only.
   Versions: Japanese. */
// src: CVX src/ps2/veronica/prog/gcc_wrapper.c _dpfne
int _dpfne(double a, double b) {
    return dpcmp(a, b) != 0;
}
#endif

/* Runs when the disc drive reports that a read, a seek or another command has finished. This is the moment the game
   can know its data has arrived from the disc.
   In: `reason`, the number of the command that finished.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c _sceCd_cd_callback
void _sceCd_cd_callback(void *reason)  {
    /* Step 1. Note which command finished. */
    sceCdCbfunc_num = *(int *)reason;
    sceCdCbfunc_number = sceCdCbfunc_num;
    /* Step 2. The "shut down" command: just clear the marks. */
    if (sceCdCbfunc_num == CD_FUNC_EXIT) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
    } else {
        /* Step 3. Any other: free the drive for the next command. If the game set a "disc finished" function, wake the
           helper job that calls it; otherwise clear the "busy" mark here. */
        iSignalSema(_sceCd_ncmd_semid);
        if (cb_thid != 0 && sceCdCbfunc != 0) {
            iSignalSema(cb_semid);
        } else {
            _sceCd_c_cb_sem = 0;
        }
        sceCdCbfunc_num = 0;
    }
}

extern void *D_0023C484;    /* sceCdCb_Gp: the $gp sceCdCallback recorded */
extern volatile int D_0023C494;   /* sceCdPoffCbfunc_num */
extern char D_00219100[];   /* "sceCdCbfunc= %d sceCdCbfunc_num= %d\n" */
extern int my_thid;
extern struct ThreadParam my_th_info;
extern struct ThreadParam D_0023C4D0;   /* cb_tp: the callback thread's parameters */
int StartThread(int thread, void *arg);
void scePrintf(const char *format, ...);

/* The whole life of the disc library's helper job. It sleeps until a disc command finishes, then calls the game's
   "disc finished" function. Doing that from a job, and not from the code that runs the moment the disc unit
   reports in (which must be quick), lets the game's function take its time.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c _sceCd_cbLoop
void _sceCd_cbLoop(void *arg) {
    void *gp;

    while (1) {
        /* Step 1. Sleep until _sceCd_cd_callback wakes us. */
        WaitSema(cb_semid);
        /* Step 2. Told to shut down: clear the marks and end this job. */
        if (sceCdCbfunc_num == -1) {
            _sceCd_c_cb_sem = 0;
            sceCdCbfunc_num = 0;
            cb_thid = 0;
            D_0023C494 = 0;     /* the job's other mark, not named yet */
            ExitDeleteThread();
        }
        /* Step 3. For developers: print which function is about to be called. */
        if (SCE_CD_debug > 0) {
            scePrintf(D_00219100, sceCdCbfunc, sceCdCbfunc_number);
        }
        /* Step 4. If the game set a function and a command really finished, call it. Around the call, the processor
           setting the game's code uses to find its data ($gp) is swapped for the game's own (D_0023C484), and back. */
        if (sceCdCbfunc != 0 && sceCdCbfunc_number != 0) {
            /* match: written as asm because C has no way to set $gp */
            __asm__ volatile("move %0, $28\n\tlw $28, %1" : "=&r"(gp) : "m"(D_0023C484));
            sceCdCbfunc(sceCdCbfunc_number);
            __asm__("move $28, %0" : : "r"(gp));
        }
        /* Step 5. The drive is no longer busy. */
        _sceCd_c_cb_sem = 0;
    }
}

/* Starts the disc library's helper job (see _sceCd_cbLoop), or changes its priority when it is already running. The
   game calls it once at start-up if it wants a "disc finished" function.
   In: `cb_prio`, the job's priority; `stack_addr`, `stack_size`, memory for the job. Out: 1 when the job was started,
   0 when only its priority was changed.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdInitEeCB
int sceCdInitEeCB(int cb_prio, void *stack_addr, int stack_size) {
    int ret = 1;

    /* Not running yet: describe the job and start it. (The game's own job's details are read into my_th_info, but
       nothing here uses them.) A gpReg of 0 leaves the job's data-finding setting to the system. */
    if (cb_thid == 0) {
        my_thid = GetThreadId();
        ReferThreadStatus(my_thid, &my_th_info);
        D_0023C4D0.stackSize = stack_size;
        D_0023C4D0.entry = _sceCd_cbLoop;
        D_0023C4D0.stack = stack_addr;
        D_0023C4D0.gpReg = 0;
        D_0023C4D0.initPriority = cb_prio;
        cb_thid = CreateThread(&D_0023C4D0);
        StartThread(cb_thid, 0);
    } else {
        /* Already running: only change its priority. */
        ChangeThreadPriority(cb_thid, cb_prio);
        ret = 0;
    }
    return ret;
}

/* Makes the disc library's locks the first time any disc command runs. There is one lock for each kind of command, so
   two parts of the game cannot talk to the drive at once, and one that the helper job sleeps on.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c cmd_sem_init
void cmd_sem_init(void)  {
    struct SemaParam sema;

    if (_sceCd_ncmd_semid == -1 || _sceCd_scmd_semid == -1 || _sceCd_rcmd_semid == -1) {
        sema.option = 0;
        sema.initCount = 1;
        sema.maxCount = 1;
        _sceCd_ncmd_semid = CreateSema(&sema);
        _sceCd_scmd_semid = CreateSema(&sema);
        _sceCd_rcmd_semid = CreateSema(&sema);
        sema.initCount = 0;
        cb_semid = CreateSema(&sema);
        _sceCd_c_cb_sem = 0;
    }
}

/* Shuts the disc library down when the program ends.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c cdvd_exit
void cdvd_exit(void)  {
    int enabled;

    /* Step 1. Tell the helper job to end, and wake it so it does. */
    if (cb_thid != 0) {
        sceCdCbfunc_num = -1;
        SignalSema(cb_semid);
    }
    /* Step 2. Delete the four locks. */
    DeleteSema(_sceCd_ncmd_semid);
    DeleteSema(_sceCd_scmd_semid);
    DeleteSema(_sceCd_rcmd_semid);
    DeleteSema(cb_semid);
    /* Step 3. With interruptions off, remove the power-button function. */
    enabled = DIntr();
    sceSifRemoveCmdHandler(CD_CMD_POWER_OFF);
    if (enabled) {
        EIntr();
    }
}

void _sceCd_Poff_Intr(void *packet, void *arg);

/* Registers the disc library's power-button function with the message link, so the game can be told when the player
   presses the console's power button. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c PowerOffCB
int PowerOffCB(void)  {
    int enabled;

    /* A mark is held while the function is being registered, so it is not called halfway. */
    Init_seq = 1;
    enabled = DIntr();
    sceSifAddCmdHandler(CD_CMD_POWER_OFF, _sceCd_Poff_Intr, 0);
    if (enabled) {
        EIntr();
    }
    Init_seq = 0;
    /* Mark the short-command line as connected. */
    _icmd_bind = 1;
    return 1;
}

int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer);

/* Looks up a file on the disc by name and reports where on the disc it is and how big. The game does this before it
   reads any file.
   In: `fp`, where to put the answer; `name`, the file's path. Out: 1 when found, 0 when not. It looks on the disc's
   first layer.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdSearchFile
int sceCdSearchFile(sceCdlFILE *fp, const char *name)  {
    return sceCdLayerSearchFile(fp, name, 0);
}

int _sceCd_ncmd_prechk(int cmd);

/* Asks the drive whether a disc is in and ready, through the line used for reads and seeks. Out: the drive's answer (2
   is ready, 6 is not ready), or 0 when the request could not be sent.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdNcmdDiskReady
int sceCdNcmdDiskReady(void)  {
    int ret;

    /* Step 1. Take the lock for reads and seeks and make sure the drive is free. */
    if (_sceCd_ncmd_prechk(CD_PRECHK_NCMD_DISK_READY) == 0) {
        return 0;
    }
    /* Step 2. Ask and wait. On failure let go of the lock. */
    if (sceSifCallRpc(&_sceCd_cd_ncmd, CD_NCMD_DISK_READY, 0, 0, 0, _sceCd_ncmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    /* Step 3. Read the answer straight from memory (UNCACHED_WORD skips the processor's copy, which may be old) and
       let go of the lock. */
    ret = UNCACHED_WORD(_sceCd_ncmdrdata);
    SignalSema(_sceCd_ncmd_semid);
    return ret;
}

extern char D_002191D8[];

/* Waits for the last read or seek to finish, or checks whether it has. The game calls it after sceCdRead to know when
   its data has arrived.
   In: `mode`, 0 to wait, anything else to check. Out: when waiting, 0. When checking, 1 while the drive is still busy
   and 0 when it has finished.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdSync
int sceCdSync(int mode)  {
    /* Waiting form: look every 4,000 millionths of a second until both the "a finish is being reported" mark is clear
       and the request to the second processor (sceSifCheckStatRpc) is done. */
    if (mode == 0) {
        if (SCE_CD_debug > 0) {
            scePrintf(D_002191D8 /* "N cmd wait\n" */);
        }
        while (_sceCd_c_cb_sem || sceSifCheckStatRpc(&_sceCd_cd_ncmd.rpcd)) {
            DelayThread(4000);
        }
        return 0;
    }
    /* Checking form: one look. */
    if (_sceCd_c_cb_sem || sceSifCheckStatRpc(&_sceCd_cd_ncmd.rpcd)) {
        return 1;
    }
    return 0;
}

extern char D_002191E8[];

/* Waits for the drive's last short command (clock, tray, error number) to finish, or checks whether it has.
   In: `mode`, 0 to wait, anything else to check. Out: when waiting, 0. When checking, non-zero while the command is
   still running.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdSyncS
int sceCdSyncS(int mode)  {
    /* Waiting form: look every 4,000 millionths of a second until the command is done. */
    if (mode == 0) {
        if (SCE_CD_debug > 0) {
            scePrintf(D_002191E8 /* "S cmd wait\n" */);
        }
        while (sceSifCheckStatRpc(&_sceCd_cd_scmd.rpcd)) {
            DelayThread(4000);
        }
        return 0;
    }
    return sceSifCheckStatRpc(&_sceCd_cd_scmd.rpcd);
}

/* Hands another Sony library one of the disc library's inner parts, picked by a code number: the lock, the send area,
   the answer area or the connection, for the line that carries reads and seeks (a seek moves the drive's head to a
   place on the disc; codes 0x8001 to 0x8004) or for the line of short commands (0x8011 to 0x8014).
   In: `cmd`, the code; `result`, where to put the part (0 for an unknown code). Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c _sceCdSC
int _sceCdSC(int cmd, int *result)  {
    *result = cmd == 0x8001 ? _sceCd_ncmd_semid
            : cmd == 0x8003 ? (int)_sceCd_ncmdrdata
            : cmd == 0x8002 ? (int)_sceCd_ncmdsdata
            : cmd == 0x8004 ? (int)&_sceCd_cd_ncmd
            : cmd == 0x8011 ? _sceCd_scmd_semid
            : cmd == 0x8013 ? (int)_sceCd_scmdrdata
            : cmd == 0x8012 ? (int)_sceCd_scmdsdata
            : cmd == 0x8014 ? (int)&_sceCd_cd_scmd
            : 0;
    return 1;
}

extern volatile int sceCdCbfunc_num;

extern volatile int sceCdCbfunc_number;

int _sceCd_ncmdrdata[24] __attribute__((aligned(64))) = {0};

int _sceCd_ncmdsdata[1024] __attribute__((aligned(128))) = {0};

extern sceSifClientData _sceCd_cd_ncmd;

extern int _sceCd_scmdrdata[264];

extern int _sceCd_scmdsdata[258];

extern sceSifClientData _sceCd_cd_scmd;
