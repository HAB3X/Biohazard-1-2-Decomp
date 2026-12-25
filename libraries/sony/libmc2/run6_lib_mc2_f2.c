// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > run6_lib_mc2_f2.c */
/* The public calls of File 2's memory card library (libmc2), written from the disassembly. An asynchronous call
   hands one request to the card worker thread; the library takes one request at a time. Built as the rest of the
   library is (libmc2_own.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "sdk/libmc2.h"
#include "sdk/libdbc/libdbc_rpc.h"

/* Error codes the calls return. */
#define MC2_ERR_NOT_INITIALISED 0x81018001
#define MC2_ERR_BAD_PORT 0x81018002
#define MC2_ERR_BUSY 0x81010010
#define MC2_ERR_NO_RESOURCE 0x81018003
#define MC2_ERR_NO_THREAD 0x81018004
#define MC2_ERR_BAD_PARAMETER 0x81010016
#define MC2_ERR_NO_FREE_SOCKET 0x81010017
#define MC2_ERR_NAME_TOO_LONG 0x8101005B

/* The kernel's semaphore and thread parameters (include/kernel.h, which ee-gcc 2.9 cannot compile). */
typedef struct Mc2Sema {
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    u32 attr;
    char *option;
} Mc2Sema;

typedef struct Mc2Thread {
    s32 status;
    void (*entry)(void);
    void *stack;
    s32 stackSize;
    void *gpReg;
    s32 initPriority;
    s32 currentPriority;
    u32 attr;
    char *option;
    s32 unk24[15];
} Mc2Thread;

extern s32 D_00216010;     /* the library is initialised */
extern s32 D_0026B1A0[];   /* the worker thread, then its wake and done semaphores */
extern s32 D_0026B1AC;     /* the semaphore that guards the request */
extern char D_00229E80[]; /* the two semaphores' and the thread's names, then an error message */
extern char D_00229E98[];
extern char f2_D_00229EB0[];
extern char D_00229EC0[];
extern char D_00229ED8[];
extern char D_0026B1C0[]; /* the worker thread's stack */
extern char _gp[];

s32 CreateSema(Mc2Sema *param);
s32 CreateThread(Mc2Thread *param);
s32 StartThread(s32 id, void *arg);
void func_00181B18(void);
s32 func_001827F8(void);
s32 func_00186AF8(void);
s32 func_00187730(void);
s32 sceMc2End(void);
s32 WaitSema(s32 id);
s32 SignalSema(s32 id);
s32 DeleteSema(s32 id);
s32 TerminateThread(s32 id);
s32 DeleteThread(s32 id);
void scePrintf(const char *format, ...);
u32 strlen(const char *s);
char *strcpy(char *to, const char *from);
s32 func_00181E00(s32 a, s32 b);
s32 func_00182858(s32 socket);
s32 func_001877C0(void);
s32 func_001885A0(sceMc2SocketParam *param, void *work);
s32 func_001886F0(s32 socket);
s32 func_00188758(s32 port);
s32 func_001887A0(s32 socket);

/* Starts the memory card library (File 2's copy of sceMc2Init). The game calls it once at start-up, before any save or
   load. It makes the worker job that does the slow card work, so the game can keep drawing.
   In: `mode` is not used. Out: 0 when started. MC2_ERR_NO_RESOURCE when a lock or the lowest layer could not be made.
   MC2_ERR_NO_THREAD when the worker job could not be made.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00180848(s32 mode) {
    Mc2Thread thread;
    Mc2Sema sema;

    /* Step 1. Started already: shut it down first, then start afresh. */
    if (D_00216010 == 1) {
        sceMc2End();
    }
    /* Step 2. Make three locks: one that guards the job slot, one the worker sleeps on until a job is asked for, and
       one the asker sleeps on until the job is done. Any failure shuts everything down again. */
    D_0026B1A0[0] = -1;
    D_0026B1A0[1] = -1;
    D_0026B1A0[2] = -1;
    D_0026B1AC = -1;
    sema.option = D_00229E80;
    sema.initCount = 1;
    sema.maxCount = 0x7F;
    D_0026B1AC = CreateSema(&sema);
    if (D_0026B1AC < 0) {
        D_00216010 = 1;
        sceMc2End();
        return MC2_ERR_NO_RESOURCE;
    }
    sema.initCount = 0;
    sema.maxCount = 0x7F;
    sema.option = D_00229E98;
    D_0026B1A0[1] = CreateSema(&sema);
    if (D_0026B1A0[1] < 0) {
        D_00216010 = 1;
        sceMc2End();
        return MC2_ERR_NO_RESOURCE;
    }
    sema.maxCount = 0x7F;
    sema.option = f2_D_00229EB0;
    sema.initCount = 0;
    D_0026B1A0[2] = CreateSema(&sema);
    if (D_0026B1A0[2] < 0) {
        D_00216010 = 1;
        sceMc2End();
        return MC2_ERR_NO_RESOURCE;
    }
    /* Step 3. No job waiting. Describe the worker job and make it. */
    D_0026AC80.unk4 = 0;
    thread.entry = func_00181B18;
    thread.stack = D_0026B1C0;
    thread.stackSize = 0xC000;
    thread.gpReg = _gp;
    thread.option = D_00229EC0;
    thread.initPriority = 1;
    D_0026B1A0[0] = CreateThread(&thread);
    if (D_0026B1A0[0] < 0) {
        D_00216010 = 1;
        sceMc2End();
        return MC2_ERR_NO_THREAD;
    }
    /* Step 4. Start the three layers under the library, then start the worker and mark the library started. */
    if (func_00187730() == 0) {
        D_00216010 = 1;
        sceMc2End();
        return MC2_ERR_NO_RESOURCE;
    }
    func_00186AF8();
    func_001827F8();
    StartThread(D_0026B1A0[0], 0);
    D_00216010 = 1;
    return 0;
}

/* Shuts the memory card library down. If a card job is still running it first waits for it to finish. Out: 0 when
   done. 0x81018001 when it was not started.
   The game's card code (close_card_sockets) calls it when it closes the card library.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
s32 sceMc2End(void) {
    /* Step 1. Not started: refuse. A job still running: wait for it. */
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    if (D_0026AC80.unk4 != 0) {
        func_00181E00(0, 0);
    }
    /* Step 2. Stop and delete the worker job, then delete its two locks and the job slot's lock. */
    if (D_0026B1A0[0] >= 0) {
        if (TerminateThread(D_0026B1A0[0]) < 0) {
            scePrintf(D_00229ED8);
        }
        DeleteThread(D_0026B1A0[0]);
    }
    if (D_0026B1A0[1] >= 0) {
        DeleteSema(D_0026B1A0[1]);
    }
    if (D_0026B1A0[2] >= 0) {
        DeleteSema(D_0026B1A0[2]);
    }
    if (D_0026B1AC >= 0) {
        DeleteSema(D_0026B1AC);
    }
    /* Step 3. Shut the lowest layer and note the library as stopped. */
    func_001877C0();
    D_00216010 = 0;
    return 0;
}

/* Opens a connection to a memory card slot. The game needs one before it can look at or use the card there. In: the
   port and slot wanted, and memory for the card's data. Out: the connection's number, or an error code.
   The game's card start-up (MemcardInit) calls it for each slot.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
s32 sceMc2CreateSocket(sceMc2SocketParam *param, void *work) {
    s32 socket;

    /* Step 1. The library must be started. Only ports 2 and 3 (the two card slots) and slot 0 are allowed. */
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    if ((u32)(param->port - 2) >= 2 || param->slot != 0) {
        return MC2_ERR_BAD_PARAMETER;
    }
    /* Step 2. Open the connection. No free record: refuse. */
    socket = func_001885A0(param, work);
    if (socket < 0) {
        return MC2_ERR_NO_FREE_SOCKET;
    }
    /* Step 3. Forget anything remembered about that card, and pass back the connection's number. */
    func_00182858(socket);
    return func_001887A0(socket);
}

/* Closes a memory card connection. In: `port`, its number. Out: 0 when closed. 0x81018001 library not started.
   0x81010010 a card job is running. 0x81018002 no such connection.
   The game's card code (close_card_sockets) calls it when it closes its card connections.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
s32 sceMc2DeleteSocket(s32 port) {
    s32 socket = func_00188758(port);

    if (socket < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    if (D_0026AC80.unk4 != 0) {
        return MC2_ERR_BUSY;
    }
    return func_001886F0(socket) != 0 ? 0 : MC2_ERR_BAD_PORT;
}

/* Finds the connection already open on a port and slot, and makes it usable for memory card work. In: `port`, `slot`.
   Out: the connection's number. 0x81018001 library not started. 0x81010010 a card job is running.
   0x81018002 nothing open there.
   The network settings code (create_mc2_socket) calls it.
   Name: Sony's, from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
s32 sceMc2SearchSocket(s32 port, s32 slot) {
    DbcSocketParam query; /* only the port and slot are set */
    s32 found;

    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    if (D_0026AC80.unk4 != 0) {
        return MC2_ERR_BUSY;
    }
    WaitSema(D_0026B1AC);
    query.port = port;
    query.slot = slot;
    found = sceDbcSearchPortSpecific(&query);
    if (found < 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BAD_PORT;
    }
    SignalSema(D_0026B1AC);
    return found;
}

/* Starts the job of formatting a memory card (job 3) and returns at once. sceMc2CheckAsync says when it is done. In:
   `port`, the card connection. Out: 0 when started. MC2_ERR_NOT_INITIALISED, MC2_ERR_BAD_PORT or MC2_ERR_BUSY when it
   could not start.
   The game's card code (mc_format in card_jobs.c) calls it when the player formats a card.
   Name: Sony's, from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
s32 sceMc2FormatAsync(s32 port) {
    /* Step 1. The library must be started and the connection must exist. */
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the connection's own record number */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    /* Step 2. Take the lock on the job slot. A job already there: let go and refuse. */
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    /* Step 3. Write the job down, wake the worker, and let go of the lock. */
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 3;
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Starts the job of wiping a memory card's formatting (job 4) and returns at once. In: `port`, the card connection.
   Out: 0 when started. MC2_ERR_NOT_INITIALISED, MC2_ERR_BAD_PORT or MC2_ERR_BUSY when it could not start.
   The game's card code (mc_unformat in card_jobs.c) calls it.
   Name: Sony's, from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
s32 sceMc2UnformatAsync(s32 port) {
    /* Step 1. The library must be started and the connection must exist. */
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the connection's own record number */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    /* Step 2. Take the lock on the job slot. A job already there: let go and refuse. */
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    /* Step 3. Write the job down, wake the worker, and let go of the lock. */
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 4;
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Starts the job of asking a memory card about itself: whether one is in, its kind, whether it is formatted and how
   much room is free. It returns at once; sceMc2CheckAsync says when the answer is in. Out: 0 when the job was started,
   or an error code.
   The game's card code (mc_check_card in card_jobs.c) calls it whenever it looks at a card.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
s32 sceMc2GetInfoAsync(s32 port, s32 info) {
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the connection's own record number */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    /* Take the lock on the job slot. A job already there: let go and refuse. */
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    /* Write the job down (job 2, with where the answer goes), wake the worker, and let go of the lock. */
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 2;
    D_0026AC80.unkC = info;
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Starts the job of looking up one file's details on a memory card: name, dates, size (job 14). The save screens use
   it to check that a save exists. It returns at once. In: `port`, the card connection; `name`, the file; `entry`,
   where the details go. Out: 0 when started; MC2_ERR_NAME_TOO_LONG for a name of 128 characters or more; the other
   MC2_ERR_ codes as sceMc2FormatAsync.
   The game's card code (mc_check_file in card_jobs.c) calls it.
   Name: Sony's, from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
s32 sceMc2SearchFileAsync(s32 port, const char *name, s32 entry) {
    char unused[0x200]; /* code note: 512 bytes the original keeps here and never uses */
    /* Step 1. The checks. */
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the connection's own record number */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (strlen(name) >= 0x80) {
        return MC2_ERR_NAME_TOO_LONG;
    }
    /* Step 2. Take the lock on the job slot. A job already there: let go and refuse. */
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    /* Step 3. Write the job down, wake the worker, and let go of the lock. */
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 0xE;
    strcpy(D_0026AC80.unk41C, name);
    D_0026AC80.unkC = entry;
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Starts the job of reading from a file on a memory card (job 5): this is how a save is loaded. It returns at once;
   sceMc2CheckAsync says when the data is in. In: `port`, the card connection; `name`, the file; `buffer`, where the
   data goes; `offset`, where in the file to start; `size`, how many bytes. Out: 0 when started, or an MC2_ERR_ code.
   The game's card code (mc_read_file in card_jobs.c) calls it when a save is loaded.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
s32 sceMc2ReadFileAsync(s32 port, const char *name, s32 buffer, s32 offset, s32 size) {
    /* Step 1. The checks. */
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the connection's own record number */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (strlen(name) >= 0x80) {
        return MC2_ERR_NAME_TOO_LONG;
    }
    /* Step 2. Take the lock on the job slot. A job already there: let go and refuse. */
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    /* Step 3. Write the job down, wake the worker, and let go of the lock. */
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 5;
    strcpy(D_0026AC80.unk41C, name);
    D_0026AC80.unkC = buffer;
    D_0026AC80.unk10 = offset;
    D_0026AC80.unk14 = size;
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Starts the job of writing to a file on a memory card (job 6): this is how the game is saved. It returns at once;
   sceMc2CheckAsync says when it is done. In: `port`, the card connection; `name`, the file; `buffer`, the data;
   `offset`, where in the file to start; `size`, how many bytes. Out: 0 when started, or an MC2_ERR_ code.
   The game's card code (mc_write_file in card_jobs.c) calls it when the game is saved.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
s32 sceMc2WriteFileAsync(s32 port, const char *name, s32 buffer, s32 offset, s32 size) {
    /* Step 1. The checks. */
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the connection's own record number */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (strlen(name) >= 0x80) {
        return MC2_ERR_NAME_TOO_LONG;
    }
    /* Step 2. Take the lock on the job slot. A job already there: let go and refuse. */
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    /* Step 3. Write the job down, wake the worker, and let go of the lock. */
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 6;
    strcpy(D_0026AC80.unk41C, name);
    D_0026AC80.unkC = buffer;
    D_0026AC80.unk10 = offset;
    D_0026AC80.unk14 = size;
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Starts the job of creating an empty file on a memory card (job 7) and returns at once. In: `port`, the card
   connection; `name`, the file. Out: 0 when started, or an MC2_ERR_ code.
   The game's card code (mc_create_file in card_jobs.c) calls it.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
s32 sceMc2CreateFileAsync(s32 port, const char *name) {
    /* Step 1. The checks. */
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the connection's own record number */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (strlen(name) >= 0x80) {
        return MC2_ERR_NAME_TOO_LONG;
    }
    /* Step 2. Take the lock on the job slot. A job already there: let go and refuse. */
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    /* Step 3. Write the job down, with the mode (on-off settings) of an ordinary file, wake the worker, and let go of
       the lock. */
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 7;
    strcpy(D_0026AC80.unk41C, name);
    D_0026AC80.unkC = 0x8417; /* the new file's mode */
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Starts the job of deleting a file from a memory card (job 8) and returns at once. In: `port`, the card connection;
   `name`, the file. Out: 0 when started, or an MC2_ERR_ code.
   The game's card code (mc_delete_file and mc_delete_dir in card_jobs.c) calls it.
   Name: Sony's, from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
s32 sceMc2DeleteAsync(s32 port, const char *name) {
    /* Step 1. The checks. */
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the connection's own record number */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (strlen(name) >= 0x80) {
        return MC2_ERR_NAME_TOO_LONG;
    }
    /* Step 2. Take the lock on the job slot. A job already there: let go and refuse. */
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    /* Step 3. Write the job down, wake the worker, and let go of the lock. */
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 8;
    strcpy(D_0026AC80.unk41C, name);
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Starts the job of listing the files in a folder of the memory card (job 10). The save screens use it to find the
   game's saves. It returns at once. In: `port`, the card connection; `name`, the folder and a name pattern; `offset`,
   how many entries to skip; `count`, the most to list; `entries`, where the list goes; `found`, where to put how many
   were found. Out: 0 when started, or an error code.
   The game's card code (mc_get_dir and mc_delete_dir in card_jobs.c) calls it.
   Name: Sony's, from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
s32 sceMc2GetDirAsync(s32 port, const char *name, s32 offset, s32 count, s32 entries, s32 found) {
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the connection's own record number */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    /* A name of 128 characters or more is refused. */
    if (strlen(name) >= 0x80) {
        return MC2_ERR_NAME_TOO_LONG;
    }
    /* Take the lock on the job slot. A job already there: let go and refuse. */
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    /* Write the job down with all its inputs, wake the worker, and let go of the lock. */
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 0xA;
    strcpy(D_0026AC80.unk41C, name);
    D_0026AC80.unkC = offset;
    D_0026AC80.unk10 = count;
    D_0026AC80.unk14 = entries;
    D_0026AC80.unk18 = found;
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Starts the job of making a folder on a memory card (job 11) and returns at once. Each game keeps its saves in a
   folder of its own. In: `port`, the card connection; `name`, the folder. Out: 0 when started, or an MC2_ERR_ code.
   The game's card code (mc_mkdir in card_jobs.c) calls it when it makes the game's save folder.
   Name: Sony's, from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
s32 sceMc2MkdirAsync(s32 port, const char *name) {
    /* Step 1. The checks. */
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the connection's own record number */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (strlen(name) >= 0x80) {
        return MC2_ERR_NAME_TOO_LONG;
    }
    /* Step 2. Take the lock on the job slot. A job already there: let go and refuse. */
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    /* Step 3. Write the job down, with the mode (on-off settings) of a folder, wake the worker, and let go of the
       lock. */
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 0xB;
    strcpy(D_0026AC80.unk41C, name);
    D_0026AC80.unkC = 0x8427; /* the new folder's settings */
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Starts the job of changing an entry's mode (its on-off settings, such as "may not be copied") on a memory card (job
   13) and returns at once. In: `port`, the card connection; `name`, the entry; `mode`, the new settings. Out: 0 when
   started, or an MC2_ERR_ code.
   The game's card code (mc_mkdir in card_jobs.c) calls it after it makes the save folder.
   Name: Sony's, from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
s32 sceMc2ChmodAsync(s32 port, const char *name, u16 mode) {
    /* Step 1. The checks. */
    if (D_00216010 == 0) {
        return MC2_ERR_NOT_INITIALISED;
    }
    port = func_00188758(port); /* from here on, the connection's own record number */
    if (port < 0) {
        return MC2_ERR_BAD_PORT;
    }
    if (strlen(name) >= 0x80) {
        return MC2_ERR_NAME_TOO_LONG;
    }
    /* Step 2. Take the lock on the job slot. A job already there: let go and refuse. */
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return MC2_ERR_BUSY;
    }
    /* Step 3. Write the job down, wake the worker, and let go of the lock. */
    D_0026AC80.unk0 = port;
    D_0026AC80.unk4 = 0xD;
    strcpy(D_0026AC80.unk41C, name);
    D_0026AC80.unkC = mode;
    SignalSema(D_0026B1A0[1]);
    SignalSema(D_0026B1AC);
    return 0;
}
