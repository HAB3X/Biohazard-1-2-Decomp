// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > cdvd000.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libcdvd/cdvd000.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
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

/* Ends the program: hands the quit number (0 when all went well) on to the console's own Exit. The game's standard
   start-up and shut-down code (the C library) calls it when the program quits. In: `a0`, the quit number.
   Name: from Syphon Filter's decomp ("Thunk" there is a small go-between function).
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/CW_PS2Support/gcc_wrapper_2.c Newlib_SysExit_Thunk
void Newlib_SysExit_Thunk(int a0) {
    Exit(a0);
}

#ifdef VERSION_F2
int dpcmp(double a, double b);

/* Says whether two numbers with fractions differ. The game's code calls it for each "not equal" test on such numbers
   in their larger 8-byte form; dpcmp, the comparing routine, does the work. Out: 1 when they differ, 0 when equal.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: CVX src/ps2/veronica/prog/gcc_wrapper.c _dpfne
int _dpfne(double a, double b) {
    return dpcmp(a, b) != 0;
}
#endif

/* Runs when the disc drive reports that a read, a seek (moving the drive's reading head to a place on the disc) or
   another command has finished. This is the moment the game can know its data has arrived from the disc.
   In: `reason`, the number of the command that finished.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Runs every time a disc command ends.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c _sceCd_cd_callback
void _sceCd_cd_callback(void *reason)  {
    /* Step 1. Note which command finished. */
    sceCdCbfunc_num = *(int *)reason;
    sceCdCbfunc_number = sceCdCbfunc_num;
    /* Step 2. The "shut down" command (CD_FUNC_EXIT): clear the command number and the "a finish is being reported"
       mark (_sceCd_c_cb_sem). */
    if (sceCdCbfunc_num == CD_FUNC_EXIT) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
    } else {
        /* Step 3. Any other: free the read-and-seek lock (_sceCd_ncmd_semid) for the next command. If the game set a
           "disc finished" function, wake the helper job by its lock (cb_semid); otherwise clear the "busy" mark
           here. */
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
extern volatile int D_0023C494;   /* sceCdPoffCbfunc_num: the power-button function's pending mark */
extern char D_00219100[];   /* "sceCdCbfunc= %d sceCdCbfunc_num= %d\n" */
extern int my_thid;
extern struct ThreadParam my_th_info;
extern struct ThreadParam D_0023C4D0;   /* cb_tp: the callback thread's parameters */
int StartThread(int thread, void *arg);
void scePrintf(const char *format, ...);

/* The whole life of the disc library's helper job. It sleeps until a disc command finishes, then calls the game's
   "disc finished" function. Doing that from a job, and not from the code that runs the moment the disc unit
   reports in (which must be quick), lets the game's function take its time.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Runs from sceCdInitEeCB until the disc library shuts down; it wakes each time a disc command ends.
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
            D_0023C494 = 0;     /* no power-button call pending either */
            ExitDeleteThread();
        }
        /* Step 3. For developers: print which function is about to be called and for which command (the message's
           text is kept in the data, still named by its address). */
        if (SCE_CD_debug > 0) {
            scePrintf(D_00219100, sceCdCbfunc, sceCdCbfunc_number);
        }
        /* Step 4. If the game set a function and a command really finished, call it. Around the call, one processor
           setting is swapped for the game's own and back: the one the game's code uses to find its data (the
           game's value was saved when it set the function, in sceCdCallback). */
        if (sceCdCbfunc != 0 && sceCdCbfunc_number != 0) {
            /* match: (kept this way to rebuild the original exactly) written in machine code, because C has no way
               to set that processor setting (for programmers: the $gp register). */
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
   In: `cb_prio`, the job's priority (which job the processor runs first; a lower number goes first); `stack_addr`,
   `stack_size`, memory for the job's working notes, in bytes. Out: 1 when the job was started, 0 when only its
   priority was changed.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdInitEeCB
int sceCdInitEeCB(int cb_prio, void *stack_addr, int stack_size) {
    int ret = 1;

    /* Not running yet: fill in the job's description (stack size, start function, stack memory, priority) and start
       it. The calling job's own details are read from the system first, but nothing here uses them. The
       data-finding setting is left at 0, so the system fills it in. */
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

/* Makes the disc library's locks the first time any disc command runs. A lock (a semaphore: a counter the system
   keeps) stops two parts of the game talking to the drive at once. There is one for each kind of command (reads and
   seeks, short commands, and a third kind), each made free (count 1, at most 1), and one that the helper job sleeps
   on, made taken (count 0).
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Runs at the first disc command.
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

/* Shuts the disc library down: ends the helper job and deletes its four locks. sceCdInit calls it (seen in the
   disassembly; no C caller yet), so the library starts from a clean state when the game sets the drive up.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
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
    /* Step 3. With interruptions off (the processor's way of stopping other code breaking in), remove the power-button
       function. */
    enabled = DIntr();
    sceSifRemoveCmdHandler(CD_CMD_POWER_OFF);
    if (enabled) {
        EIntr();
    }
}

void _sceCd_Poff_Intr(void *packet, void *arg);

/* Registers the disc library's power-button function with the link to the second processor (which sees the button),
   so the game can be told when the player presses the console's power button. Out: 1.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   No caller found in the C code.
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
    /* Mark the short-command line as connected (_icmd_bind = 1), so later short commands know it is ready. */
    _icmd_bind = 1;
    return 1;
}

int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer);

/* Looks up a file on the disc by name and reports where on the disc it is and how big. The game does this before it
   reads any file.
   In: `fp`, where to put the answer; `name`, the file's path. Out: 1 when found, 0 when not. It looks on the disc's
   first layer.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdSearchFile
int sceCdSearchFile(sceCdlFILE *fp, const char *name)  {
    return sceCdLayerSearchFile(fp, name, 0);
}

int _sceCd_ncmd_prechk(int cmd);

/* Asks the drive whether a disc is in and ready, through the line used for reads and seeks (a seek moves the drive's
   head to a place on the disc). Out: the drive's answer (2 is ready, 6 is not ready), or 0 when the request could not
   be sent.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   sceCdRead, sceCdSeek and sceCdStandby ask it before each command; a 6 makes them refuse.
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
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   In: `mode`, 0 to wait, anything else to check. Out: when waiting, 0. When checking, 1 while the drive is still busy
   and 0 when it has finished.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdSync
int sceCdSync(int mode)  {
    /* Waiting form: look every 4,000 millionths of a second (4 milliseconds) until both the "a finish is being
       reported" mark is clear and the request to the second processor is done (sceSifCheckStatRpc gives 0). */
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

/* Waits for the drive's last short command (clock, tray, the drive's error number) to finish, or checks whether it
   has.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   In: `mode`, 0 to wait, anything else to check. Out: when waiting, 0. When checking, non-zero while the command is
   still running. _sceCd_scmd_prechk calls it before each short command (a quick request to the drive, such as
   reading its clock), and so do sceCdDiskReady_old and sceCdInit.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdSyncS
int sceCdSyncS(int mode)  {
    /* Waiting form: look every 4,000 millionths of a second (4 milliseconds) until the request to the second
       processor is done (sceSifCheckStatRpc gives 0). Checking form: give its answer straight back. */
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
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   No caller found in the C code.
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
