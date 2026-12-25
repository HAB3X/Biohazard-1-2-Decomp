// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > libmc2_own_f2.c */
/* The small functions of File 2's memory card library (libmc2) and its Dbc socket table that no donor has: the
   table lookups and the wrappers around the sockets. Built as the library was, with the compiler of Syphon Filter's
   libmc2 and the later assembler (it fills the branch delay slots). Members are named by offset until their use is
   shown; the functions keep their address names.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "sdk/libmc2.h"
#include "sdk/libdbc/libdbc_rpc.h"

void func_00187F80();
s32 func_00181D30();
s32 sceDbcGetConnection();

/* Checks, without waiting, whether the card job that was started has finished. The game calls it every frame while a
   save or load runs, so the screen keeps moving. In: where to put the job's number and its result. Out: 1 finished, 0
   still running, -1 no job.
   The game's card code (mc_sync in card_jobs.c) calls it every frame while a card job runs.
   Name: Sony's, from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B5F48.c sceMc2CheckAsync
s32 sceMc2CheckAsync(s32 a, s32 b) {
    return func_00181D30(1, a, b);
}

/* Waits until the card job that was started has finished. File 2's copy of sceMc2WaitAsync. In: where to put the job's
   number and its result. Out: 1 finished, -1 no job.
   File 2's sceMc2End calls it when a job is still running as the library shuts down.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B5F48.c func_00181E00
s32 func_00181E00(s32 a, s32 b) {
    return func_00181D30(0, a, b);
}

/* Stores two numbers in the record of one of the two card connections. Card writes later pass them to the driver. What
   they stand for is not known. In: `i`, the connection; `a`, `b`. Out: 1.
   Looking at a card (func_001831D8) and formatting (func_00183570) call it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00187838(s32 i, s32 a, s32 b) {
    D_0027D048[i].unk1C = a;
    D_0027D048[i].unk20 = b;
    return 1;
}

/* Stores a card's measurements (page size, pages in an erase-block, page count) in the record of one of the two card
   connections. In: `i`, the connection; `p`, the measurements. Out: 1.
   _reset_problem_patch calls it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00187860(s32 i, DbcBlock *p) {
    D_0027D048[i].unk8 = *p;
    return 1;
}

/* Says whether one of the two card connection records is in use. In: `i`, 0 or 1. Out: 1 when in use; 0 when free or
   the number is out of range.
   _sceMcCoreDeleteSocket calls it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001886C0(u32 i) {
    if (i >= 2) {
        return 0;
    }
    return D_0027D048[i].used != 0;
}

/* Gives the controller-port connection that belongs to a card connection. In: `i`, the card connection. Out: its
   number, or -1 when the record is free.
   File 2's sceMc2CreateSocket calls it to give the game the new connection's number.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001887A0(s32 i) {
    if (D_0027D048[i].used == 0) {
        return -1;
    }
    return D_0027D048[i].socket;
}

/* Says whether a memory card is still plugged in. In: `i`, the card connection. Out: 1 when something is plugged in, 0
   when not.
   Nearly every card job checks with it first (looking at a card, formatting, wiping, listing, counting blocks).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00188530(s32 i) {
    return sceDbcGetConnection(D_0027D048[i].socket) != 3;
}

/* Finds a free card connection record. Out: 0 or 1, or -1 when both are in use.
   func_00187D40 and func_001885A0 (opening a connection) call it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00188568(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_0027D048[i].used == 0) {
            return i;
        }
    }
    return -1;
}

/* One of D_00278800's entries (0x2010 bytes). */
typedef struct Mc2Queue {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    char unk10[0x2000];
} Mc2Queue;

extern Mc2Queue D_00278800[2];

/* Marks both cards' "waiting to be written" stores as empty. File 2's copy of _sceMcpInit. Out: 1.
   File 2's sceMc2Init (func_00180848) calls it when the library starts.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00186AF8(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        D_00278800[i].unk0 = -1;
        D_00278800[i].unkC = 0;
    }
    return 1;
}

/* One memory card port of D_00216018 (0x184 bytes). */
typedef struct Mc2Port {
    char magic[0x1C];   /* 0x00: "Sony PS2 Memory Card Format" on a formatted card */
    char version[0xC];  /* 0x1C: "1.2.0.0": func_001831D8 reads the first two digits */
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50[32];
    u32 unkD0[32];
    u8 unk150;
    u8 unk151;
    u16 unk152;
    s32 unk154;
    s32 unk158;
    s32 unk15C;
    s32 unk160;
    s32 unk164;
    s32 unk168;
    s32 unk16C;
    s32 unk170;
    s32 unk174;
    s32 unk178;
    s32 unk17C;
    s32 unk180;
} Mc2Port;

Mc2Port D_00216018[2] = {0};

/* Reads a run of blocks (clusters) from a card. A block is several of the card's pages; this turns block numbers into
   page numbers. In: `port`, the card; `a1`, where to put the data; `a2`, the first block; `a3`, how many. Out: the
   read's result.
   The block table reader and writer (func_00182A70, _sceMcFatWriteFatData) and the block readers call it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00186DC8(s32 port, s32 a1, s32 a2, s32 a3) {
    u16 k = D_00216018[port].unk2A;

    return func_00188118(port, a1, a2 * k, k * a3);
}

/* Writes a run of blocks (clusters) to a card. A block is several of the card's pages; this turns block numbers into
   page numbers. In: `port`, the card; `a1`, the data; `a2`, the first block; `a3`, how many. Out: the write's result.
   Formatting, opening a connection, func_00186E48 and _sceMcFatFlushFatCache call it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00186E08(s32 port, s32 a1, s32 a2, s32 a3) {
    u16 k = D_00216018[port].unk2A;

    return func_00188138(port, a1, a2 * k, k * a3);
}

/* Writes out the blocks waiting in a card's "waiting to be written" store, if any, and marks the store empty. In: `i`,
   the card. Out: 1 when nothing was waiting; otherwise the write's result.
   The jobs that change files call it when they finish (create, write, delete, rename).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00186E48(s32 i) {
    s32 r = 1;

    if (D_00278800[i].unk0 != -1) {
        r = func_00186E08(i, (s32)D_00278800[i].unk10, D_00278800[i].unk0, D_00278800[i].unkC);
        D_00278800[i].unk0 = -1;
        D_00278800[i].unkC = 0;
    }
    return r;
}

/* Looks for a number in a card's list of 32. likely: the list is the card's bad blocks, so this says whether a block
   is bad. In: `port`, the card; `v`, the number. Out: 1 when it is in the list, 0 when not.
   Formatting (func_00183570) and func_00187418 call it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001873D0(s32 port, s32 v) {
    s32 i;
    Mc2Port *q = &D_00216018[port];

    for (i = 0; i < 32; i++) {
        if (q->unkD0[i] == v) {
            return 1;
        }
    }
    return 0;
}

/* Reads pages from a card, passing along the option number kept in the card connection's record. In: `i`, the card
   connection; `a1`, where to put the data; `a2`, the first page; `a3`, how many. Out: nothing.
   func_00186DC8 calls it for each run of blocks it reads.
   Games: File 2 only.
   Versions: Japanese. */
void func_00188118(s32 i, s32 a1, s32 a2, s32 a3) {
    func_00187F80(i, a1, a2, a3, D_0027D048[i].unk8.w[3]);
}

extern s32 D_0026DDC4;


s32 WaitSema();
void SyncDCache();
s32 DeleteSema();
void sceDbcDeleteSocket();

/* Waits for the card driver's answer to a read, and gives the answer area. Out: the answer area; its success mark is
   cleared when the answer is empty.
   func_00187F80 (reading pages) calls it.
   Games: File 2 only.
   Versions: Japanese. */
Mc2Reply *func_001876A8(void) {
    /* Sleep until the "data has arrived" function (sceMc2SifCallback, run when the driver's answer lands) wakes us,
       then refresh the processor's fast copy of the answer. */
    WaitSema(D_0026DDC4);
    SyncDCache(&D_0027F140, (char *)&D_0027F140 + 0x7F);
    if (D_0027F140.unk0 <= 0) {
        D_0027F140.unk8 = 0;
    }
    return &D_0027F140;
}

/* Shuts the lowest layer of the memory card library (File 2's copy): deletes its lock and closes both card
   connections. Out: 1.
   File 2's sceMc2End calls it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001877C0(void) {
    s32 i;

    if (D_0026DDC4 >= 0) {
        DeleteSema(D_0026DDC4);
    }
    for (i = 0; i < 2; i++) {
        if (D_0027D048[i].used != 0) {
            sceDbcDeleteSocket(D_0027D048[i].socket);
            D_0027D048[i].used = 0;
        }
    }
    return 1;
}


/* Resets what the library remembers about one card: nothing held in memory, the card still to be looked at, not known
   to be formatted, and the current folder back at the top ("/"). In: `i`, the card. Out: 1.
   File 2's sceMc2CreateSocket calls it for each new connection.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00182858(s32 i) {
    D_002772C8[i].unk800 = -1;
    D_002772C8[i].unk804 = -1;
    D_002772C8[i].unk894 = 0;
    D_002772C8[i].unk888 = 1;
    D_002772C8[i].unk88C = 0;
    D_002772C8[i].unk890 = 0;
    __builtin_memcpy(D_002772C8[i].cwd, D_00229F78, 2);
    return 1;
}

u32 func_00182B88();   /* (a, b, *err): reads a FAT entry */
s32 func_00182670();
s32 func_00182278();
s32 func_00182208();

/* Gives the block that follows a given block in a file's chain, with the "in use" mark (0x80000000) taken off. In: `a`,
   the card; `b`, the block; `err`, where to put an error code. Out: the next block. The end-of-chain mark is passed
   back as it is, with error 0x81010059. Listing a folder (func_00186208) calls it.
   Games: File 2 only.
   Versions: Japanese. */
u32 func_00182BD0(s32 a, s32 b, s32 *err) {
    u32 r;

    r = func_00182B88(a, b, err);
    if (*err != 0) {
        return 0;
    }
    if (r == 0xFFFFFFFF) {
        *err = 0x81010059;
        return r;
    }
    r &= 0x7FFFFFFF;
    return r;
}

/* Checks a file name before a card job uses it, and turns it into a full path. In: `a`, the card; `b`, the name; `c`,
   where the full path goes. Out: 0 when fine. 0x81010016 for a bad name. 0x8101005B when it is too long.
   Most file jobs call it first (create, write, read details, delete, change folder).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00184048(s32 a, s32 b, s32 c) {
    if (func_00182670(a, b) == 0 || func_00182278(c) == 0) {
        return 0x81010016;
    }
    return func_00182208(c) != 0 ? 0 : 0x8101005B;
}

extern s32 D_00216320;
extern char D_00229FD8[];

typedef struct Mc2SemaParam {
    s32 unk0;
    s32 maxCount;
    s32 initCount;
    s32 unkC;
    s32 unk10;
    s32 option;
} Mc2SemaParam;

s32 CreateSema();

/* Starts the lowest layer of the memory card library (File 2's copy of _sceMcCoreInit): makes its lock and gives both
   card slots the standard card measurements. Out: 1, or 0 when the lock could not be made.
   File 2's sceMc2Init (func_00180848) calls it when the library starts.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00187730(void) {
    Mc2SemaParam sp;
    s32 i;

    D_00216320 = 0;
    sp.maxCount = 0x7F;
    sp.option = (s32)D_00229FD8;
    sp.initCount = 0;
    D_0026DDC4 = CreateSema(&sp);
    if (D_0026DDC4 < 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        D_0027D048[i].used = 0;
        D_0027D048[i].unk8.w[0] = 0x200;
        D_0027D048[i].unk8.w[1] = 0x10;
        D_0027D048[i].unk8.w[2] = 0x4000;
    }
    return 1;
}

/* Counts how many blocks a file's chain has. In: `a`, the card; `b`, the chain's first block. Out: the count (0 for an
   empty file); 0x81019002 when the chain is broken; another error code from the card.
   Writing a file (func_001858D0) calls it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001830F0(s32 a, u32 b) {
    s32 err;
    s32 n;

    /* An empty file has no chain. */
    if (b == 0xFFFFFFFF) {
        return 0;
    }
    /* Count the first block, then follow the chain: each "in use" entry leads to the next block and adds one. The end
       mark finishes the count. An entry that is not "in use" is damage. */
    n = 1;
    /* Code note: written with jumps (goto), as only this form rebuilds the original's order. */
    goto test;
step:
    n++;
    b &= 0x7FFFFFFF;
test:
    b = func_00182B88(a, b, &err);
    if (err != 0) {
        return err;
    }
    if (b == 0xFFFFFFFF) {
        return n;
    }
    if ((s32)b < 0) {
        goto step;
    }
    return 0x81019002;
}

extern s32 D_00216010;
extern s32 D_0026B1AC;
extern s32 D_0026B1A4;

s32 func_00188758();
s32 WaitSema();
s32 SignalSema();
s32 func_00188530(s32 i);
s32 func_00186B50();
s32 func_00186B70();
s32 func_00187D40(s32 slot);

/* Starts card job number 100 on a card connection and returns at once. The worker (func_00181B18) has no job 100, so
   it does nothing with it. No code in File 2 calls it. In: `a`,
   the connection. Out: 0 when started. 0x81018001 library not started. 0x81018002 no such connection. 0x81010010
   another job is running.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00181018(s32 a) {
    /* Step 1. The library must be started and the connection must exist. */
    if (D_00216010 == 0) {
        return 0x81018001;
    }
    a = func_00188758(a);
    if (a < 0) {
        return 0x81018002;
    }
    /* Step 2. Take the lock on the job slot. A job already there: let go and refuse. */
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return 0x81010010;
    }
    /* Step 3. Write the job down, wake the worker, and let go of the lock. */
    D_0026AC80.unk0 = a;
    D_0026AC80.unk4 = 0x64;
    SignalSema(D_0026B1A4);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Checks that a card can be used right now. Most card jobs begin with it. In: `port`, the card.
   Out: 0 when usable. 0x81010013 nothing plugged in. 0x81019003 the card was changed and has not been looked at yet.
   0x8101002F not formatted.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00183FA0(s32 port) {
    /* Step 1. Something must be plugged in. */
    if (func_00188530(port) == 0) {
        return 0x81010013;
    }
    /* Step 2. The card must be the same one that was last looked at. */
    if (func_00186B50(port) == 0 || D_002772C8[port].unk888 == 1) {
        return 0x81019003;
    }
    /* Step 3. It must be formatted. */
    if (D_002772C8[port].unk88C == 0) {
        return 0x8101002F;
    }
    /* Step 4. It must still answer. Then refresh the driver's idea of the card. */
    if (func_00186B70(port) == 0) {
        return 0x81010013;
    }
    func_00187D40(port);
    return 0;
}


/* Waits for the card driver's answer, and picks the newer of the two answer areas. The driver writes its answers into
   two areas in turn, each with a running count. Out: the newer answer; when neither is new, the first area with its
   success mark cleared.
   Every card command waits through it (func_00188138, func_001878A0, func_00187A78, func_00187B78, func_00187C50,
   func_00187D40).
   Games: File 2 only.
   Versions: Japanese. */
Mc2Reply *func_001875D8(void) {
    Mc2Reply *a = &D_0027F140;
    Mc2Reply *b = (Mc2Reply *)((char *)&D_0027F140 + 0x80);

    /* Step 1. Sleep until the "driver has answered" function (sceMc2SifCallback) wakes us, then refresh the
       processor's fast copy of the answers. */
    D_00216320 = 0;
    WaitSema(D_0026DDC4);
    SyncDCache(a, (char *)a + 0xFF);
    /* Step 2. Take whichever area has the higher count. */
    if (D_00216320 < a->unk0 && b->unk0 < a->unk0) {
        D_00216320 = a->unk0;
        return a;
    }
    if (b->unk0 > D_00216320 && a->unk0 < b->unk0) {
        D_00216320 = b->unk0;
        return &D_0027F1C0;
    }
    /* Step 3. Neither is new: report failure. */
    a->unk8 = 0;
    return a;
}

s32 sceDbcSendData3();
void *memset();
void sceMc2SifCallback();

/* Sends the card driver its command 13 and gives the answer's result. What command 13 does is not shown here. In: `i`,
   the card connection. Out: the result, or 0 when nothing is plugged in.
   Looking at a card (func_001831D8) and finding a free block (func_00182D68) send it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00187B78(s32 i) {
    s32 req;

    /* Step 1. Nothing plugged in (connection state 3): give up. */
    if (sceDbcGetConnection(D_0027D048[i].socket) == 3) {
        return 0;
    }
    /* Step 2. Clear the request's spare words and the answer area (256 bytes), then send card command 13, trying
       until the controller-port layer takes it. */
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    D_00216324 = 0xD;
    while (sceDbcSendData3(D_0027D048[i].socket, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    /* Step 3. Wait for the driver's answer and pass back its result. */
    return func_001875D8()->unk8;
}

s32 func_00184320();
s32 func_00184918();

/* Card job 15: finds a folder by name and counts its free entry places with func_00184918 (File 2's
   _GetFreeEntrySize). In: `port`, the card; `name`. Out: the count, or an error code: 0x81010014 when the name is
   not a folder.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00186A30(s32 port, s32 name) {
    u32 info[0x80];
    u32 buf[0x20];
    s32 err;

    /* Step 1. The card must be usable. */
    err = func_00183FA0(port);
    if (err != 0) {
        return err;
    }
    /* Step 2. Check the name and turn it into a full path. */
    err = func_00184048(port, name, buf);
    if (err != 0) {
        return err;
    }
    /* Step 3. Find it on the card. It must be a folder. */
    err = func_00184320(port, buf, info, 0, 0);
    if (err != 0x81010011) {
        return err;
    }
    if (!(*(u16 *)info & 0x20)) {
        return 0x81010014;
    }
    /* Step 4. Count the free places, from the folder's first block and its number of entries. */
    {
        s32 r = func_00184918(port, info[4], info[1], &err);

        return err != 0 ? err : r;
    }
}

u32 strlen();
char *strcpy();

/* Starts the "change folder" card job (job 12) and returns at once. In: `a`, the connection; `path`, the folder;
   `arg`, where its full path goes. Out: 0 when started. 0x81018001 library not started. 0x81018002 no such connection.
   0x8101005B path of 128 characters or more. 0x81010010 another job is running.
   func_00182068 (File 2's sceMc2Chdir) calls it; no code in File 2 calls that.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00181710(s32 a, char *path, s32 arg) {
    s32 *sem;

    /* Step 1. The checks. */
    if (D_00216010 == 0) {
        return 0x81018001;
    }
    a = func_00188758(a);
    if (a < 0) {
        return 0x81018002;
    }
    if (strlen(path) >= 0x80) {
        return 0x8101005B;
    }
    /* Step 2. Take the lock on the job slot. A job already there: let go and refuse. */
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return 0x81010010;
    }
    /* Step 3. Write the job down, wake the worker, and let go of the lock. */
    D_0026AC80.unk0 = a;
    D_0026AC80.unk4 = 0xC;
    strcpy(D_0026AC80.unk41C, path);
    D_0026AC80.unkC = arg;
    /* Code note: the lock's address is taken on its own line, as only this form rebuilds the original's order. */
    sem = &D_0026B1A4;
    SignalSema(*sem);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Starts the "rename" card job (job 9) and returns at once. In: `a`, the connection; `path1`, the entry; `path2`, its
   new name. Out: 0 when started; the same error codes as the other job starters.
   func_00181FE8 (File 2's sceMc2Rename) calls it; no code in File 2 calls that.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00181910(s32 a, char *path1, char *path2) {
    /* Step 1. The checks. */
    if (D_00216010 == 0) {
        return 0x81018001;
    }
    a = func_00188758(a);
    if (a < 0) {
        return 0x81018002;
    }
    if (strlen(path1) >= 0x80 || strlen(path2) >= 0x80) {
        return 0x8101005B;
    }
    /* Step 2. Take the lock on the job slot. A job already there: let go and refuse. */
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return 0x81010010;
    }
    /* Step 3. Write the job down, wake the worker, and let go of the lock. */
    D_0026AC80.unk0 = a;
    D_0026AC80.unk4 = 9;
    strcpy(D_0026AC80.unk41C, path1);
    strcpy(D_0026AC80.unk49C, path2);
    SignalSema(D_0026B1A4);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Starts card job 15, counting a folder's free entry places (see func_00186A30), and returns at once. In: `a`, the
   connection; `path`, the folder. Out: 0 when started; the same error codes as the other job starters. File 2's
   sceMc2GetEntSpace (func_00182168, which waits for the answer) calls it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00181A30(s32 a, char *path) {
    /* Step 1. The checks. */
    if (D_00216010 == 0) {
        return 0x81018001;
    }
    a = func_00188758(a);
    if (a < 0) {
        return 0x81018002;
    }
    if (strlen(path) >= 0x80) {
        return 0x8101005B;
    }
    /* Step 2. Take the lock on the job slot. A job already there: let go and refuse. */
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return 0x81010010;
    }
    /* Step 3. Write the job down, wake the worker, and let go of the lock. */
    D_0026AC80.unk0 = a;
    D_0026AC80.unk4 = 0xF;
    strcpy(D_0026AC80.unk41C, path);
    SignalSema(D_0026B1A4);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Erases one erase-block of a memory card (card command 9). File 2's copy of _sceMcCoreBlockErase. In: `i`, the card
   connection; `a`, which block. Out: 1 when erased, 0 on failure.
   func_00183EA0 calls it, once for each erase-block, when a card's formatting is wiped.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00188400(s32 i, s32 a) {
    s32 req;

    /* Step 1. Nothing plugged in: give up. */
    if (sceDbcGetConnection(D_0027D048[i].socket) == 3) {
        return 0;
    }
    /* Step 2. Fill in the request: the card's measurements and the block's number. */
    D_0027D0C0.unk0 = 0;
    D_0027D0C0.unk4 = 1;
    D_0027D0C0.unk8 = D_0027D048[i].unk8.w[0];
    D_0027D0C0.unkC = D_0027D048[i].unk8.w[1];
    D_0027D0C0.unk10 = D_0027D048[i].unk8.w[2];
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    D_0027D0C0.unk1C = 0;
    D_0027D0C0.unk20 = a;
    /* Step 3. Send it, trying until it is taken, and wait for the driver to say it worked. */
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    SyncDCache(&D_0027F140, (char *)&D_0027F140 + 0xFF);
    D_00216324 = 9;
    while (sceDbcSendData3(D_0027D048[i].socket, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    return func_001875D8()->unk8 != 0;
}

/* Asks whether the card in a slot has been changed since last time (card command 12). File 2's copy of
   _sceMcCoreCheckNewCard. In: `i`, the card connection. Out: 1 for a new card, 0 for the same one or nothing plugged
   in.
   Most card jobs check with it (through func_00186B50 and func_00183FA0) that the card has not been swapped.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00187C50(s32 i) {
    s32 req;

    /* Step 1. Nothing plugged in (connection state 3): give up. */
    if (sceDbcGetConnection(D_0027D048[i].socket) == 3) {
        return 0;
    }
    /* Step 2. Clear the request's spare words and the answer area (256 bytes, written out of the processor's fast
       copy), then send card command 12, trying until the controller-port layer takes it. */
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    SyncDCache(&D_0027F140, (char *)&D_0027F140 + 0xFF);
    D_00216324 = 0xC;
    while (sceDbcSendData3(D_0027D048[i].socket, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    /* Step 3. Wait for the answer and read its yes-or-no. */
    return func_001875D8()->unk8 != 0;
}

/* Sends the card driver its command 4 with the card's measurements (page size, pages in an erase-block, page count) and
   gives the answer's result. What the driver does with command 4 is not known yet. In: `i`, the card connection. Out:
   the result, or 0 when nothing is plugged in. Most card jobs send it (through func_00186B70 and func_00183FA0) to
   check the card still answers before they start.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00187A78(s32 i) {
    s32 req;

    /* Step 1. Nothing plugged in (connection state 3): give up. */
    if (sceDbcGetConnection(D_0027D048[i].socket) == 3) {
        return 0;
    }
    /* Step 2. Put the card's three measurements in the request, clear its spare words and the answer area (256
       bytes), then send card command 4, trying until the controller-port layer takes it. */
    D_0027D0C0.unk8 = D_0027D048[i].unk8.w[0];
    D_0027D0C0.unkC = D_0027D048[i].unk8.w[1];
    D_0027D0C0.unk10 = D_0027D048[i].unk8.w[2];
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    D_00216324 = 4;
    while (sceDbcSendData3(D_0027D048[i].socket, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    /* Step 3. Wait for the driver's answer and pass back its result. */
    return func_001875D8()->unk8;
}

/* Reads the console's clock through the memory card driver (card command 10). File 2's copy of _sceMcCoreReadClock.
   In: `i`, the card connection; `out`, where to put the date and time. Out: non-zero when read, 0 when not.
   Formatting, creating a file, writing a file and changing a folder's settings call it to stamp the date.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00187E78(s32 i, Mc2Pair *out) {
    s32 req;
    Mc2Reply *r;

    /* Step 1. Nothing plugged in (connection state 3): give up. */
    if (sceDbcGetConnection(D_0027D048[i].socket) == 3) {
        return 0;
    }
    /* Step 2. Clear the request's spare words and the answer area (256 bytes), then send card command 10, trying
       until the controller-port layer takes it. */
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    D_00216324 = 0xA;
    while (sceDbcSendData3(D_0027D048[i].socket, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    /* Step 3. Wait for the answer. None: give up. Otherwise copy out the date and time. */
    r = func_001875D8();
    if (r->unk8 == 0) {
        return 0;
    }
    *out = r->unkC;
    return r->unk8;
}

/* Writes the data of the last write again, to other pages of the card (card command 11). File 2's copy of
   _sceMcCoreWriteSameData. In: `i`, the card connection; `sec`, the first page; `n`, how many. Out: `n` when written,
   0 on failure.
   No code in File 2 calls it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001882C8(s32 i, s32 sec, s32 n) {
    s32 req;

    /* Step 1. Nothing plugged in: give up. */
    if (sceDbcGetConnection(D_0027D048[i].socket) == 3) {
        return 0;
    }
    /* Step 2. Fill in the request: which pages, and the card's measurements. */
    D_0027D0C0.unk0 = sec;
    D_0027D0C0.unk4 = n;
    D_0027D0C0.unk8 = D_0027D048[i].unk8.w[0];
    D_0027D0C0.unkC = D_0027D048[i].unk8.w[1];
    D_0027D0C0.unk10 = D_0027D048[i].unk8.w[2];
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    D_0027D0C0.unk1C = 0;
    D_0027D0C0.unk20 = 0;
    D_0027D0C0.unk24 = D_0027D048[i].unk8.w[3];
    /* Step 3. Send it, trying until it is taken, and wait for the driver to say it worked. */
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    D_00216324 = 0xB;
    while (sceDbcSendData3(D_0027D048[i].socket, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    if (func_001875D8()->unk8 == 0) {
        return 0;
    }
    return n;
}

/* Asks a memory card for its measurements: page size, pages in an erase-block, and page count (card command 3). File
   2's copy of _sceMcCoreGetCardSpec. In: `i`, the card connection; `dst`, where to put them. Out: 1 when read, 0 when
   no card answers.
   Looking at a card calls it (through func_00186B30).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001878A0(s32 i, DbcBlock *dst) {
    s32 req;
    Mc2Reply *r;
    u8 *b;

    /* Step 1. Nothing plugged in: give up. */
    if (sceDbcGetConnection(D_0027D048[i].socket) == 3) {
        return 0;
    }
    /* Step 2. Build an empty request and clear the answer area. */
    req = 0x2080;
    D_0027D0C0.unk8 = 0;
    D_0027D0C0.unkC = 0;
    D_0027D0C0.unk10 = 0;
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    D_0027D0C0.unk1C = 0;
    D_0027D0C0.unk20 = 0;
    D_0027D0C0.unk24 = 0;
    memset(&D_0027F140, 0, 0x100);
    SyncDCache(&D_0027F140, (char *)&D_0027F140 + 0xFF);
    /* Step 3. Send it, trying until it is taken, and wait for the answer. */
    D_00216324 = 3;
    while (sceDbcSendData3(D_0027D048[i].socket, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    r = func_001875D8();
    if (r->unk8 == 0) {
        return 0;
    }
    /* Step 4. Read the three measurements out of the answer's bytes, keep them in the connection's record, and hand a
       copy back. */
    b = (u8 *)r;
    D_0027D048[i].unk8.w[0] = b[0xC] + (b[0xD] << 8);
    D_0027D048[i].unk8.w[1] = b[0xE] + (b[0xF] << 8);
    D_0027D048[i].unk8.w[2] = b[0x10] + (b[0x11] << 8) + (b[0x12] << 16) + (b[0x13] << 24);
    D_0027D048[i].unk8.w[3] = 1;
    *dst = D_0027D048[i].unk8;
    return 1;
}

s32 func_001828C0();
s32 func_001829E0();

/* Reads one entry of the card's "which block follows which" table (File 2's copy of _sceMcFatReadFatData). The table
   is read from the card a piece at a time, and the last piece is kept in memory. In: `slot`, the card; `n`, the entry;
   `err`, where to put an error code. Out: the entry's value.
   The card code calls it whenever it follows a file's chain of blocks or looks for free blocks.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00182A70(s32 slot, s32 n, s32 *err) {
    /* Step 1. Which piece of the table holds this entry, and where in the piece. */
    s32 lo = n % 256;
    s32 sec = func_001828C0(slot, n, err);

    if (*err != 0) {
        return 0;
    }
    /* Step 2. If a different piece is in memory, write that one back if it was changed, then read the right one. A
       failed read or write gives error 0x8101006F. */
    if (D_002772C8[slot].unk800 != sec) {
        if (func_001829E0(slot) == 0) {
            *err = 0x8101006F;
            return 0;
        }
        if (func_00186DC8(slot, (s32)D_002772C8[slot].unk400, sec, 1) == 0) {
            *err = 0x8101006F;
            return 0;
        }
        D_002772C8[slot].unk800 = sec;
    }
    /* Step 3. Take the entry from the piece in memory. */
    sec = D_002772C8[slot].unk400[lo];
    *err = 0;
    return sec;
}

/* A date and time of the card's format, copied whole (Syphon's libmc2 names the parts). */
typedef struct Mc2Date {
    u8 zero;
    u8 sec;
    u8 min;
    u8 hour;
    u8 day;
    u8 month;
    u16 year;
} Mc2Date;

/* A directory entry as the FAT code reads it (0x200 bytes). */
typedef struct Mc2Dirent {
    u16 mode;
    u16 unk2;
    s32 size;
    Mc2Date created;
    s32 unk10;
    s32 unk14;
    Mc2Date modified;
    char unk20[0x20];
    char name[0x20];
    u8 unk60;           /* a file with it set is not written (func_001858D0) */
    char unk61[0x19F];
} Mc2Dirent;

/* What the caller gets for a file: the dates, the size, the mode and the name. */
typedef struct Mc2Stat {
    Mc2Date created;
    Mc2Date modified;
    s32 size;
    u16 mode;
    u16 unk16;
    char name[0x20];
} Mc2Stat;

s32 func_00183FA0();
s32 func_00184048();
s32 func_00184320();

extern u32 D_0027C840[];

/* Looks over a card for erase-blocks that are not blank, from the second on, and lists up to 16 of them. A blank block
   reads as all ones. In: `port`, the card; `info`, its measurements; `out`, where the list goes. Out: 1.
   Formatting (func_00183570) calls it when the card has no list of bad blocks yet, so they are left out of use.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00187460(s32 port, DbcBlock *info, s32 *out) {
    u32 per;
    u32 *buf = D_0027C840;
    s32 clusters;
    s32 n;
    s32 i;
    s32 k;
    s32 used;
    s32 page;

    /* How many erase-blocks the card has. */
    clusters = info->w[2] / info->w[1];
    n = 0;
    /* For each block: read its first 2,048 bytes and look for any value other than all ones. A block with something in
       it goes on the list. Stop at 16. */
    for (i = 1; i < clusters; i++) {
        if (n >= 16) {
            return 1;
        }
        used = 0;
        page = i * info->w[1];
        per = 0x800u / info->w[0];
        func_00187F80(port, buf, page, per, 0);
        for (k = 0; k < (info->w[0] * per) >> 2; k++) {
            if (buf[k] != 0xFFFFFFFF) {
                used = 1;
                break;
            }
        }
        if (used > 0) {
            *out++ = i;
            n++;
        }
    }
    return 1;
}

/* Where the search for a free cluster starts: the first member of each 0x898-byte entry of the table at D_00277B58. */
typedef struct Mc2FreeCursor {
    s32 unk0;
    char unk4[0x894];
} Mc2FreeCursor;

extern Mc2FreeCursor D_00277B58[];

/* Finds a free block on a card, for a file that is growing. In: `port`, the card; `err`, where to put an error code.
   Out: the block's number; error 0x8101001C when the card is full.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/mc2fat/mc2fat.c _sceMcFatGetFreeClust
s32 func_00182D68(s32 port, s32 *err) {
    Mc2Port *card = &D_00216018[port];
    s32 i;

    *err = 0;
    /* Search the "which block follows which" table from where the last search stopped. An entry without the "in use"
       mark (0x80000000 added to it) is free. */
    while (1) {
        for (i = D_00277B58[port].unk0; i < card->unk170; i++) {
            s32 entry = func_00182A70(port, i, err);

            if (*err != 0) {
                return 0;
            }
            if (!(entry & 0x80000000)) {
                *err = 0;
                D_00277B58[port].unk0 = i;
                return i;
            }
        }
        /* Nothing found from there: go round once more from the start. Nothing again: the card is full. */
        if (D_00277B58[port].unk0 == 0) {
            break;
        }
        D_00277B58[port].unk0 = 0;
    }
    *err = 0x8101001C;
    return 0;
}

/* What func_001831D8 gives the caller about a card. */
typedef struct Mc2CardInfo {
    s32 type;       /* 2 for a memory card */
    s32 formatted;
    s32 free;       /* free clusters */
} Mc2CardInfo;

s32 func_00182F70(s32 port, Mc2Dirent *out, s32 cluster, s32 pos);
s32 func_00182E98(s32 port, s32 *err);
s32 func_00183180(s32 port, Mc2Port *card);
s32 func_00186B30(s32 port, s32 *spec);
s32 func_00186B90(s32 port);
s32 func_00187418(s32 port, s32 cluster);
s32 func_00187B78(s32 port);
s32 strncmp();
s32 strcmp();
extern char D_00229F60[];   /* "." */
extern char D_00229F68[];   /* ".." */
/* match: aligned, as the string literal the original used was (the copy below is made word by word) */
extern char D_00229F80[] __attribute__((aligned(4)));   /* "Sony PS2 Memory Card Format" */

/* Looks at the memory card in a slot (File 2's copy of _sceMcFatGetInfo). This is the worker behind "check the card"
   on the save screens.
   In: `port`, the card; `info`, where to put its kind, whether it is formatted and the free room (may be left out).
   Out: 0 when the card is in and formatted. 0x81019003 when a card was put in or changed since last time (the caller
   asks again). 0x8101002F not formatted. 0x81010013 nothing answers. 0x8101006F cannot be read. 0x81010086 format too
   old.
   Step map: (1) is something plugged in; (2) has the card changed; (3) if so, read its header and check it; (4)
   report; (5) tell the caller once about a change.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B7360.c _sceMcFatGetInfo
s32 func_001831D8(s32 port, Mc2CardInfo *info) {
    s32 spec[2];
    Mc2Dirent ent;
    s32 err;
    Mc2Port *card = &D_00216018[port];
    s32 type;
    s32 cluster, count, i, limit, n;

    /* Step 1. Nothing plugged in. */
    if (!func_00188530(port)) {
        return 0x81010013;
    }
    /* Start the answer as "no card". */
    if (info) {
        info->formatted = 0;
        info->type = 0;
        info->free = 0;
    }
    /* Step 2. Ask the card whether it has been changed since last time. A changed card must be looked at afresh. */
    type = func_00186B50(port);
    if (type == 0) {
        return 0x81010013;
    }
    if (type == 2) {
        func_00187B78(port);
        D_002772C8[port].unk888 = 1;
    }
    /* Step 3. A fresh look. Read the card's measurements, forget everything remembered about the old card, and read
       the card's header. */
    if (D_002772C8[port].unk888) {
        if (!func_00186B30(port, spec)) {
            return 0x8101006F;
        }
        if (spec[0] == 0) {
            return 0x8101006F;
        }
        D_002772C8[port].unk894 = 0;
        D_002772C8[port].unk800 = -1;
        D_002772C8[port].unk804 = -1;
        D_002772C8[port].unk890 = 0;
        __builtin_memcpy(D_002772C8[port].cwd, D_00229F78, 2);
        if (!func_00186B90(port)) {
            return 0x8101006F;
        }
        if (info) {
            info->type = 2;
        }
        /* The header must start with Sony's format words; if not, the card is not formatted. */
        if (strncmp(card->magic, D_00229F80, 0x1B)) {
            if (info) {
                info->formatted = 0;
            }
            return 0x8101002F;
        }
        /* The format version must be 1.1 or later. */
        n = (card->version[0] - '0') * 10;
        n += card->version[2] - '0';
        if (n < 11) {
            return 0x81010086;
        }
        /* Repair the header if an earlier, interrupted write left it half done; pass two of its numbers to the
           driver. */
        func_00183180(port, card);
        func_00187838(port, card->unk44, card->unk40);
        func_00187D40(port);
        /* Count the usable blocks, and note where the usable area ends. */
        cluster = card->unk34;
        limit = card->unk30 / 1000 * 1000 + 1;
        count = 0;
        for (i = 0; i < card->unk38; i++) {
            if (count == limit) {
                card->unk170 = cluster - card->unk34;
            }
            if (func_00187418(port, cluster) == 0) {
                count++;
            }
            cluster++;
        }
        /* The top folder must begin with its two standard entries, "." and "..". If not, treat the card as not
           formatted. */
        err = func_00182F70(port, &ent, card->unk3C, 0);
        if (err) {
            return err;
        }
        if (!(ent.mode & 0x8000)) {
            return 0x8101002F;
        }
        if (strcmp(ent.name, D_00229F60)) {
            return 0x8101002F;
        }
        err = func_00182F70(port, &ent, card->unk3C, 1);
        if (err) {
            return err;
        }
        if (!(ent.mode & 0x8000)) {
            return 0x8101002F;
        }
        if (strcmp(ent.name, D_00229F68)) {
            return 0x8101002F;
        }
        /* The card is formatted. */
        D_002772C8[port].unk88C = 1;
    }
    /* Step 4. Not formatted: say so. Otherwise count the free blocks and fill in the answer. */
    if (!D_002772C8[port].unk88C) {
        return 0x8101002F;
    }
    if (info) {
        n = func_00182E98(port, &err);
        if (err) {
            return err;
        }
        info->formatted = D_002772C8[port].unk88C;
        info->free = n;
        info->type = 2;
    }
    /* Step 5. The first answer after a change is "the card was changed"; the next call gives 0. */
    if (D_002772C8[port].unk888) {
        D_002772C8[port].unk888 = 0;
        return 0x81019003;
    }
    return 0;
}

char *func_00182508(char *str, char *delim);
s32 func_001840A8(s32 port, Mc2Dirent *out, s32 *pos, char *name, s32 cluster, s32 count);

/* Finds a file or folder on a memory card by its full path, walking down from the top folder one name at a time (File
   2's copy of _sceMcFatSearchFile).
   In: `port`, the card; `path`; `st`, where to put the entry found; `x`, `y`, where to put the folder that holds it
   and its place in that folder.
   Out: 0x81010011 when found. 0x81010002 when the last name does not exist (`st` then gets the folder it would be in).
   0x81019FFF when a folder on the way does not exist. 0x8101000D when a name on the way carries the hidden mark
   (0x2000; such entries may not be opened, and folder lists leave them out).
   0x81019002 when the card's top folder is damaged.
   Every file job calls it to find its file or folder (create, write, read details, list, change settings).
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B84E0.c _sceMcFatSearchFile
s32 func_00184320(s32 port, char *path, Mc2Dirent *st, s32 *x, s32 *y) {
    Mc2Dirent buf;
    Mc2Dirent dir;
    char name[0x20];
    s32 pos;
    Mc2Port *card = &D_00216018[port];
    char *p;
    s32 last;
    s32 r;

    /* Step 1. Read the top folder's first entry and check it is the standard ".". */
    last = 0;
    r = func_00182F70(port, &buf, card->unk3C, 0);
    if (r) {
        return r;
    }
    if (strlen(buf.name) >= 0x20) {
        return 0x81019002;
    }
    if (strcmp(buf.name, D_00229F60)) {
        return 0x81019002;
    }
    /* Step 2. The path is just "/": the answer is the top folder itself. */
    if (strcmp(path, D_00229F78) == 0) {
        *st = buf;
        return 0x81010011;
    }
    /* Step 3. Cut the path at each "/" and look each name up in the folder found so far. */
    p = func_00182508(path, D_00229F78);
    while (1) {
        strcpy(name, p);
        p = func_00182508(0, D_00229F78);
        if (p == 0) {
            last = 1;
        }
        dir = buf;
        r = func_001840A8(port, &buf, &pos, name, dir.unk10, dir.size);
        if (buf.mode & 0x2000) {
            return 0x8101000D;
        }
        if (last == 1) {
            break;
        }
        if (r) {
            if (r == 0x81010002) {
                return 0x81019FFF;
            }
            return r;
        }
    }
    /* Step 4. The last name was found: report it and where it is. */
    if (r == 0) {
        if (st) {
            *st = buf;
        }
        if (y) {
            *y = pos;
        }
        if (x) {
            *x = dir.unk10;
        }
        return 0x81010011;
    }
    /* The last name is not there: report the folder it would go in. */
    if (r == 0x81010002) {
        if (st) {
            *st = dir;
        }
        if (y) {
            *y = 0;
        }
        if (x) {
            *x = dir.unk10;
        }
        return 0x81010002;
    }
    return r;
}

s32 func_00184770();

extern Mc2Dirent D_00278400[];  /* the two-entry directory cluster buffer */
s32 func_00187390();
s32 func_001873B0();
s32 func_00182C38();

/* Puts a new entry into a folder on a memory card. It takes the first unused place; when the folder's blocks are all
   full it adds a block to the folder. Then it adds one to the entry count kept in the folder's own "." entry.
   In: `port`, the card; `entry`, the new entry; `cluster`, the folder's first block; `skip`, how many entries the
   folder has; `err`, where to put an error code. Out: the place the entry went to, or -1 with `err` set.
   func_00185138 calls it when the game makes a new save.
   @bug: when the folder has no "." entry, the path that adds a block returns 0x81019002 itself instead of -1 with
   `err` set, as the other path does.
   Code note: the update of the folder's count is written out twice (once where a free place is found, once after a
   new block), as only this form rebuilds the original.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B8C10.c _CreateEntry
s32 func_00184A48(s32 port, Mc2Dirent *entry, u32 cluster, s32 skip, s32 *err) {
    Mc2Dirent buf;
    Mc2Dirent parent;
    s32 count = 0;
    s32 root = cluster == 0;
    s32 i;
    u32 old;
    s32 r;
    Mc2Dirent *p;

    parent.unk10 = -1;
    /* Go through the folder block by block; a block holds two entries. */
    for (;;) {
        if (!func_00187390(port, D_00278400, cluster, 1)) {
            *err = 0x8101006F;
            return -1;
        }
        for (i = 0, p = D_00278400; i < 2; i++, p++, count++) {
            /* Remember the folder's "." entry when it goes past, since it says where the folder's own record is. */
            if (p->mode & 0x8000) {
                if (!strcmp(p->name, D_00229F60)) {
                    parent = *p;
                }
            }
            /* A place that is unused, or the first place past the folder's last entry: write the new entry there. */
            if (!(p->mode & 0x8000) || skip == 0) {
                *p = *entry;
                if (!func_001873B0(port, D_00278400, cluster, 1)) {
                    *err = 0x8101006F;
                    return -1;
                }
                /* When the entry went past the old end, add one to the folder's entry count. */
                if (skip == 0) {
                    if (parent.unk10 == -1) {
                        *err = 0x81019002;
                        return -1;
                    }
                    r = func_00182F70(port, &buf, parent.unk10, parent.unk14);
                    *err = r;
                    if (r) {
                        return -1;
                    }
                    buf.size++;
                    r = func_00184770(port, &buf, parent.unk10, parent.unk14);
                    *err = r;
                    if (r) {
                        return -1;
                    }
                }
                *err = 0;
                return count;
            }
            skip -= skip > 0;
        }
        /* A folder other than the top one may hold at most 20 entries. */
        if (!root && count >= 20) {
            *err = 0x81010017;
            return -1;
        }
        /* Move to the folder's next block. At the end of the chain, take a free block, link it on, write the new entry
           as its first, and add one to the folder's entry count. */
        old = cluster;
        cluster = func_00182B88(port, old, err);
        if (*err) {
            return -1;
        }
        if (cluster == -1) {
            cluster = func_00182D68(port, err);
            if (*err) {
                return -1;
            }
            func_00182C38(port, old, cluster | 0x80000000, err);
            if (*err) {
                return -1;
            }
            func_00182C38(port, cluster, -1, err);
            if (*err) {
                return -1;
            }
            p = D_00278400;
            *p++ = *entry;
            p->mode = 0;
            if (!func_001873B0(port, D_00278400, cluster, 1)) {
                *err = 0x8101006F;
                return -1;
            }
            if (parent.unk10 == -1) {
                return 0x81019002;
            }
            r = func_00182F70(port, &buf, parent.unk10, parent.unk14);
            *err = r;
            if (r) {
                return -1;
            }
            buf.size++;
            r = func_00184770(port, &buf, parent.unk10, parent.unk14);
            *err = r;
            if (r) {
                return -1;
            }
            *err = 0;
            return count;
        }
        cluster &= 0x7FFFFFFF;
    }
}

/* Sets a folder's "last changed" date to a given time. Called after anything in the folder is changed. In: `port`, the
   card; `pos`, the folder's first block; `clock`, the console clock's reading. Out: 0, or an error code.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00184F18(s32 port, s32 pos, u8 *clock) {
    Mc2Dirent ent;
    Mc2Dirent dot;
    s32 r;
    s32 year;

    /* Step 1. Read the folder's "." entry, which says where the folder's own record is, and read that record. */
    r = func_00182F70(port, &dot, pos, 0);
    if (r != 0) {
        return r;
    }
    if (strcmp(dot.name, D_00229F60) != 0) {
        return 0x81019002;
    }
    r = func_00182F70(port, &ent, dot.unk10, dot.unk14);
    if (r != 0) {
        return r;
    }
    /* Step 2. Turn the clock's coded numbers into ordinary ones (years count from 2000) and store them as the date. */
    year = (clock[7] >> 4) * 10 + (clock[7] & 0xF);
    ent.modified.year = year + 2000;
    ent.modified.month = (clock[6] >> 4) * 10 + (clock[6] & 0xF);
    ent.modified.day = (clock[5] >> 4) * 10 + (clock[5] & 0xF);
    ent.modified.hour = (clock[3] >> 4) * 10 + (clock[3] & 0xF);
    ent.modified.min = (clock[2] >> 4) * 10 + (clock[2] & 0xF);
    ent.modified.sec = (clock[1] >> 4) * 10 + (clock[1] & 0xF);
    /* Step 3. Write the record back. */
    return func_00184770(port, &ent, dot.unk10, dot.unk14);
}

s32 func_00186E48();

/* Changes a folder's mode (its on-off settings, such as "may not be copied") and sets its "last changed" date to now.
   Card job 13. In: `port`, the card; `path`, the folder; `mode`, the new settings. Out: 0 when done. 0x81010014 when
   the path is not a folder. 0x8101006F on a card error. The card worker (func_00181B18) runs it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00186728(s32 port, char *path, u16 mode) {
    char full[0x80];
    Mc2Dirent ent;
    u8 clock[8];
    s32 pos;
    s32 flag;
    s32 r;
    s32 year;

    /* Step 1. The card must be usable; check the name and find the entry. It must be a folder. */
    r = func_00183FA0(port);
    if (r != 0) {
        return r;
    }
    r = func_00184048(port, path, full);
    if (r != 0) {
        return r;
    }
    r = func_00184320(port, full, &ent, &pos, &flag);
    if (r != 0x81010011) {
        return r;
    }
    if (!(ent.mode & 0x20)) {
        return 0x81010014;
    }
    /* Step 2. Swap in the settings that may be changed, leaving the others. */
    ent.mode = (ent.mode & 0xE7F0) | (mode & 0x180F);
    /* Step 3. Read the console's clock and store it as the "last changed" date. */
    func_00187E78(port, (Mc2Pair *)clock);
    year = (clock[7] >> 4) * 10 + (clock[7] & 0xF);
    ent.modified.year = year + 2000;
    ent.modified.month = (clock[6] >> 4) * 10 + (clock[6] & 0xF);
    ent.modified.day = (clock[5] >> 4) * 10 + (clock[5] & 0xF);
    ent.modified.hour = (clock[3] >> 4) * 10 + (clock[3] & 0xF);
    ent.modified.min = (clock[2] >> 4) * 10 + (clock[2] & 0xF);
    ent.modified.sec = (clock[1] >> 4) * 10 + (clock[1] & 0xF);
    /* Step 4. Write the entry back, then write everything held in memory to the card. */
    r = func_00184770(port, &ent, pos, flag);
    if (r != 0) {
        return r;
    }
    return func_00186E48(port) != 0 ? 0 : 0x8101006F;
}

/* Reads one entry's details from a memory card: name, dates, size and mode. Card job 14. In: `port`, the card; `path`;
   `out`, where to put them. Out: 0 when found, or an error code.
   The card worker (func_00181B18) runs it for job 14, when the save screens check that a save exists.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00185048(s32 port, char *path, Mc2Stat *out) {
    Mc2Dirent ent;
    char unused[0x20]; /* code note: 32 bytes the original keeps here and never uses */
    char full[0x80];
    s32 err;
    s32 r;

    /* Step 1. The card must be usable; check the name. */
    err = func_00183FA0(port);
    if (err != 0) {
        return err;
    }
    err = func_00184048(port, path, full);
    if (err != 0) {
        return err;
    }
    /* Step 2. Find the entry. */
    r = func_00184320(port, full, &ent, 0, 0);
    if (r == 0x81010011) {
        r = 0;
    }
    err = r;
    /* Step 3. Copy its details out. */
    if (out != 0 && err == 0) {
        strcpy(out->name, ent.name);
        out->created = ent.created;
        out->modified = ent.modified;
        out->size = ent.size;
        out->mode = ent.mode;
    }
    return err;
}


s32 func_00182628();
s32 func_00184918();
s32 func_00182388();
char *strrchr();
void *memcpy();

/* Turns a value from the console's clock into an ordinary number. In that form the tens digit and the units digit
   each take one half of a byte, so the byte programmers write 0x59 is 59. The card code calls it when it stamps a
   save with the date (creating, writing and formatting).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static __inline__ s32 bcd_to_int(u32 v) {
    s32 tens = (v >> 4) * 10;

    return tens + (v & 0xF);
}

/* Creates a file or a folder on a memory card. This is the worker behind making a new save.
   In: `port`, the card; `path`; `mode`, the entry's mode, its on-off settings (0 for an ordinary file: the default
   0x8417 is then used).
   Out: 0 when created. 0x81019004 when a folder is asked for inside another folder (the card allows one level).
   0x81010017 when the folder already holds 20 entries. 0x8101001C when the card is full. 0x8101006F on a card error.
   0x81010011 when the name already exists.
   Step map: (1) checks; (2) is there room; (3) for a folder, take a block; (4) build the entry with today's date and
   put it in its folder; (5) for a folder, write its "." and ".." entries; (6) update the parent's date and write
   everything out.
   The card worker (func_00181B18) runs it for the "create a file" and "make a folder" jobs.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/mc2fat/mc2fat.c _sceMcFatCreateFile
s32 func_00185138(s32 port, char *path, s32 mode) {
    Mc2Dirent parent;
    Mc2Dirent ent;
    char full[0x80];
    u8 rtc[8];
    s32 err;
    s32 root;
    s32 count;
    s32 free;
    s32 cl;
    s32 dir;
    s32 index;
    Mc2Dirent *p;

    /* Step 1. The card must be usable; check the name. */
    err = func_00183FA0(port);
    if (err) {
        return err;
    }
    err = func_00184048(port, path, full);
    if (err) {
        return err;
    }
    /* A folder may only be made in the top folder. */
    mode = mode ? mode : 0x8417;
    if ((mode & 0x20) && func_00182628(full) >= 2) {
        return 0x81019004;
    }
    dir = mode & 0x20;
    root = func_00182628(full) == 1;
    /* The name must not exist yet; the search then reports the folder it would go in. */
    err = func_00184320(port, full, &parent, 0, 0);
    if (err != 0x81010002) {
        return err;
    }
    //! @bug `count` is read here before it is assigned
    if (!root && parent.size - count >= 20) {
        return 0x81010017;
    }
    /* Step 2. Count the free blocks, and whether the parent folder still has an unused place. A folder needs two
       blocks' worth, a file one. */
    free = func_00182E98(port, &err);
    if (err) {
        return err;
    }
    count = func_00184918(port, parent.unk10, parent.size, &err);
    if (err) {
        return err;
    }
    {
        s32 required = dir ? 2 : 1;

        if (count > 0) {
            free++;
        }
        if (free < required) {
            return 0x8101001C;
        }
    }
    /* Step 3. For a folder, take a free block and mark it as the end of its own chain. */
    if (mode & 0x20) {
        cl = func_00182D68(port, &err);
        if (err) {
            return err;
        }
        func_00182C38(port, cl, -1, &err);
        if (err) {
            return err;
        }
    }
    /* Step 4. Read the clock and build the entry: mode, first block, size, the two dates and the name. Put it in the
       parent folder. */
    func_00187E78(port, rtc);
    memset(&ent, 0, 0x200);
    ent.mode = mode;
    ent.unk10 = dir ? cl : -1;
    ent.size = dir ? 2 : 0;
    ent.created.year = bcd_to_int(rtc[7]) + 2000;
    ent.created.month = bcd_to_int(rtc[6]);
    ent.created.day = bcd_to_int(rtc[5]);
    ent.created.hour = bcd_to_int(rtc[3]);
    ent.created.min = bcd_to_int(rtc[2]);
    ent.created.sec = bcd_to_int(rtc[1]);
    ent.unk2 = 0;
    ent.created.zero = 0;
    ent.unk14 = 0;
    ent.modified = ent.created;
    *(s32 *)ent.unk20 = 0;
    __builtin_memcpy(ent.name, strrchr(full, '/') + 1, 32);
    index = func_00184A48(port, &ent, parent.unk10, parent.size, &err);
    if (index < 0) {
        return err;
    }
    /* Step 5. For a folder, build its first two entries, "." and "..", and write them to its block. */
    if (mode & 0x20) {
        p = D_00278400;
        memset(p, 0, 0x200);
        p->mode = 0x8427;
        p->created.year = bcd_to_int(rtc[7]) + 2000;
        p->created.month = bcd_to_int(rtc[6]);
        p->created.day = bcd_to_int(rtc[5]);
        p->created.hour = bcd_to_int(rtc[3]);
        p->created.min = bcd_to_int(rtc[2]);
        p->created.sec = bcd_to_int(rtc[1]);
        p->unk14 = index;
        p->size = 0;
        p->unk2 = 0;
        p->unk10 = 0;
        p->modified = p->created;
        __builtin_memcpy(p->name, D_00229F60, 2);
        p++;
        memset(p, 0, 0x200);
        p->mode = 0x8427;
        p->created.year = bcd_to_int(rtc[7]) + 2000;
        p->created.month = bcd_to_int(rtc[6]);
        p->created.day = bcd_to_int(rtc[5]);
        p->created.hour = bcd_to_int(rtc[3]);
        p->created.min = bcd_to_int(rtc[2]);
        p->created.sec = bcd_to_int(rtc[1]);
        p->size = 0;
        p->unk2 = 0;
        p->created.zero = 0;
        p->unk10 = 0;
        p->unk14 = 0;
        p->modified = p->created;
        *(s32 *)p->unk20 = 0;
        __builtin_memcpy(p->name, D_00229F68, 3);
        if (!func_001873B0(port, D_00278400, ent.unk10, 1)) {
            return 0x8101006F;
        }
    }
    /* Step 6. Set the parent folder's date, and write the table and the data held in memory to the card. */
    err = func_00184F18(port, parent.unk10, rtc);
    if (err) {
        return err;
    }
    if (!func_001829E0(port)) {
        return 0x8101006F;
    }
    if (func_00186E48(port) == 0) {
        return 0x8101006F;
    }
    return err;
}

/* Writes data into a file on a memory card. This is the worker behind saving the game.
   In: `port`, the card; `path`, the file; `data`, the bytes; `off`, where in the file to start; `len`, how many bytes.
   Out: `len` when written. 0x8101000D when the file may not be written. 0x81010002 when the path is a folder.
   0x81010016 when the start is past the file's end. 0x8101001C when the card is full. 0x81019002 when the entry is
   damaged. 0x8101006F on a card error.
   Step map: (1) checks; (2) is there room for the new blocks; (3) an empty file gets its first block; (4) write block
   by block, adding blocks at the chain's end; (5) set the size and dates and write everything out.
   The card worker (func_00181B18) runs it for the "write a file" job.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/mc2fat/mc2fat.c _sceMcFatWriteFile
s32 func_001858D0(s32 port, char *path, char *data, s32 off, s32 len) {
    Mc2Dirent st;
    char full[0x80];
    u8 rtc[8];
    s32 parent;
    s32 index;
    s32 err;
    s32 io;
    s32 total;
    s32 position;
    s32 n;
    u32 cl;
    u32 old;
    s32 need;
    s32 have;
    char *p;
    u32 cache;   /* where in memory the block being written is gathered */

    /* Step 1. The card must be usable; check the name and find the file. */
    err = func_00183FA0(port);
    if (err) {
        return err;
    }
    err = func_00184048(port, path, full);
    if (err) {
        return err;
    }
    err = func_00184320(port, full, &st, &parent, &index);
    if (err != 0x81010011) {
        return err;
    }
    /* The entry must be a plain, writable file, and the start must lie inside it. */
    if (st.unk60) {
        return 0x81019002;
    }
    {
        s32 type = st.mode & 0xF000;

        if (type != 0x8000 && type != 0xA000) {
            return 0x81019002;
        }
    }
    {
        s32 kind = st.mode & 0xF00;

        if (kind != 0x400 && kind != 0) {
            return 0x81019002;
        }
    }
    if (!(st.mode & 2)) {
        return 0x8101000D;
    }
    if (st.mode & 0x20) {
        return 0x81010002;
    }
    if (st.size < off) {
        return 0x81010016;
    }
    /* Step 2. How many blocks the file needs after the write, and how many it has. If more are needed, there must be
       that many free. */
    need = (off + len + 0x3FF) / 0x400;
    have = func_001830F0(port, st.unk10);
    if (have < 0) {
        return have;
    }
    if (have < need) {
        s32 space = func_00182E98(port, &err);

        if (err) {
            return err;
        }
        if (space < need - have) {
            return 0x8101001C;
        }
    }
    /* Step 3. A file with no block yet: take a free one, set the date, write the entry back and write everything
       out. */
    if (st.unk10 == 0xFFFFFFFF) {
        cl = func_00182D68(port, &err);
        if (err) {
            return err;
        }
        func_00182C38(port, cl, -1, &err);
        if (err) {
            return err;
        }
        func_00187E78(port, rtc);
        st.unk10 = cl;
        //! @bug `position` is read here before it is first assigned
        if (st.size < position) {
            st.size = position;
        }
        st.modified.year = bcd_to_int(rtc[7]) + 2000;
        st.modified.month = bcd_to_int(rtc[6]);
        st.modified.day = bcd_to_int(rtc[5]);
        st.modified.hour = bcd_to_int(rtc[3]);
        st.modified.min = bcd_to_int(rtc[2]);
        st.modified.sec = bcd_to_int(rtc[1]);
        err = func_00184770(port, &st, parent, index);
        if (err) {
            return err;
        }
        io = func_001829E0(port);
        if (!io) {
            return 0x8101006F;
        }
        io = func_00186E48(port);
        if (!io) {
            return 0x8101006F;
        }
    }
    /* Step 4. Walk the file's chain. Blocks before the start point are skipped. A block that is only partly
       overwritten is read first, so the rest of it is kept. Copy the data in and write the block. */
    total = len;
    cl = st.unk10;
    cache = (u32)D_00278400;
    p = data;
    position = off;
    while (1) {
        if (off < 0x400) {
            if (off > 0 || (off + len < 0x400 && position < st.size)) {
                io = func_00187390(port, D_00278400, cl, 1);
                if (!io) {
                    return 0x8101006F;
                }
            }
            if (0x400 - off >= len) {
                /* code note: written in the original's order of adding */
                memcpy((void *)(off + cache), p, len);
                io = func_001873B0(port, cache, cl, 1);
                if (!io) {
                    return 0x8101006F;
                }
                position += len;
                break;
            }
            memcpy((void *)(off + cache), p, 0x400 - off);
            io = func_001873B0(port, cache, cl, 1);
            if (!io) {
                return 0x8101006F;
            }
            position += 0x400 - off;
            p += 0x400 - off;
            len -= 0x400 - off;
            off = 0;
        }
        /* Move to the next block. At the end of the chain, take a free block and link it on. */
        old = cl;
        cl = func_00182B88(port, old, &io);
        if (io) {
            return io;
        }
        if (cl == -1) {
            cl = func_00182D68(port, &err);
            if (err) {
                return err;
            }
            func_00182C38(port, cl, -1, &err);
            if (err) {
                return err;
            }
            func_00182C38(port, old, cl | 0x80000000, &err);
            if (err) {
                return err;
            }
        }
        off = off ? off - 0x400 : off;
        cl &= 0x7FFFFFFF;
    }
    /* Step 5. Read the clock; raise the file's size if it grew; mark it as changed; set its date. */
    func_00187E78(port, rtc);
    if (st.size < position) {
        st.size = position;
    }
    st.mode |= 0x80;
    st.modified.year = bcd_to_int(rtc[7]) + 2000;
    st.modified.month = bcd_to_int(rtc[6]);
    st.modified.day = bcd_to_int(rtc[5]);
    st.modified.hour = bcd_to_int(rtc[3]);
    st.modified.min = bcd_to_int(rtc[2]);
    st.modified.sec = bcd_to_int(rtc[1]);
    /* Write the entry back, set the folder's date, and write the table and the data held in memory to the card. */
    err = func_00184770(port, &st, parent, index);
    if (err) {
        return err;
    }
    err = func_00184F18(port, parent, rtc);
    if (err) {
        return err;
    }
    io = func_001829E0(port);
    if (!io) {
        return 0x8101006F;
    }
    io = func_00186E48(port);
    return io ? total : 0x8101006F;
}

/* One directory entry as func_00186208 hands it out (0x38 bytes). */
typedef struct Mc2DirOut {
    Mc2Date created;
    Mc2Date modified;
    s32 size;
    u16 mode;
    u16 pad;
    char name[0x20];
} Mc2DirOut;

/* Lists the entries of a folder on a memory card whose names fit a pattern (File 2's copy of _sceMcFatGetDir). This is
   the worker behind the save screens' list of saves.
   In: `port`, the card; `path`, the folder and a pattern; `skip`, how many matching entries to pass over; `max`, the
   most to return (0 to count only); `out`, where the list goes; `count`, where to put how many were found.
   Out: 0 when listed. 0x81010013 nothing plugged in. 0x8101006F the card has not been looked at and found formatted
   yet. 0x81010016 bad path.
   0x81010014 not a folder. 0x81019002 the folder is damaged.
   The card worker (func_00181B18) runs it for the "list a folder" job.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BA220.c _sceMcFatGetDir
s32 func_00186208(s32 port, char *path, s32 skip, s32 max, Mc2DirOut *out, s32 *count) {
    char buf[0x80];
    char dir[0x80];
    char pat[0x40];
    Mc2Dirent ent;
    Mc2Dirent st;
    s32 err;
    s32 done = 0;
    s32 root;
    s32 n;
    s32 i;
    u32 cl;

    /* Step 1. The card must be plugged in and already looked at and found formatted. */
    if (!func_00188530(port)) {
        return 0x81010013;
    }
    if (D_002772C8[port].unk88C == 0) {
        return 0x8101006F;
    }
    /* Step 2. Turn the path into a full one and split it into the folder and the pattern after the last "/". */
    if (!func_00182670(port, path, buf) || !strcmp(buf, D_00229F78)) {
        return 0x81010016;
    }
    strcpy(dir, buf);
    *strrchr(dir, '/') = 0;
    strcpy(pat, &dir[strlen(dir) + 1]);
    /* Step 3. Find the folder (the top folder when the folder part is empty). It must be a folder. */
    if (strlen(dir) == 0) {
        err = func_00184320(port, D_00229F78, &st, 0, 0);
        root = 1;
        if (err != 0x81010011) {
            return err;
        }
    } else {
        err = func_00184320(port, dir, &st, 0, 0);
        root = 0;
        if (err != 0x81010011) {
            return err;
        }
    }
    if (!(st.mode & 0x20)) {
        return 0x81010014;
    }
    /* Step 4. Its first two entries must be the standard "." and "..", and it must hold at least those two. */
    err = func_00182F70(port, &ent, st.unk10, 0);
    if (err) {
        if (err == 0x81010002) {
            err = 0x81019002;
        }
        return err;
    }
    if (!(ent.mode & 0x8000) || strcmp(ent.name, D_00229F60)) {
        return 0x81019002;
    }
    err = func_00182F70(port, &ent, st.unk10, 1);
    if (err) {
        if (err == 0x81010002) {
            err = 0x81019002;
        }
        return err;
    }
    if (!(ent.mode & 0x8000) || strcmp(ent.name, D_00229F68)) {
        return 0x81019002;
    }
    if (st.size < 2) {
        return 0x81019002;
    }
    /* Step 5. Nothing beyond the entries to pass over: none found. */
    n = 0;
    if (skip >= st.size) {
        if (count) {
            *count = 0;
        }
        return 0;
    }
    cl = st.unk10;
    /* Step 6. In the top folder, leave out "." and ".." by starting at its second block. */
    if (root) {
        st.size -= 2;
        if (st.size == 0) {
            if (count) {
                *count = 0;
            }
            return 0;
        }
        cl = func_00182BD0(port, cl, &err);
        if (err == 0x81010059) {
            return 0x81019002;
        }
        if (err) {
            return err;
        }
    }
    /* Step 7. Walk the folder's chain of blocks, two entries to a block. Each entry that is in use, not hidden (no
       hidden mark, 0x2000) and
       fits the pattern is passed over (while `skip` lasts) or copied to the list and counted. Stop at the most asked
       for, at the folder's last entry, or at the chain's end. */
    while (!done && st.size) {
        if (!func_00187390(port, D_00278400, cl, 1)) {
            return 0x8101006F;
        }
        for (i = 0; i < 2; i++) {
            ent = D_00278400[i];
            ent.name[0x1F] = 0;
            if (ent.mode & 0x8000) {
                if (!(ent.mode & 0x2000)) {
                    if (func_00182388(ent.name, pat) == 1) {
                        if (skip == 0) {
                            if (out && max > 0) {
                                out->created = ent.created;
                                out->modified = ent.modified;
                                out->size = ent.size;
                                out->mode = ent.mode;
                                strcpy(out->name, ent.name);
                                if (!strcmp(ent.name, D_00229F60)) {
                                    out->mode = st.mode;
                                }
                                strcmp(ent.name, D_00229F68); /* the original compares with ".." and ignores it */
                                out++;
                            }
                            n++;
                            if (max > 0 && n >= max) {
                                done = 1;
                                break;
                            }
                        } else {
                            skip--;
                        }
                    }
                }
            }
            if (--st.size == 0) {
                done = 1;
                break;
            }
        }
        if (done == 1) {
            break;
        }
        cl = func_00182BD0(port, cl, &err);
        if (err == 0x81010059) {
            return 0x81019002;
        }
        if (err) {
            return err;
        }
    }
    /* Step 8. Report the count. */
    if (count) {
        *count = n;
    }
    return 0;
}


s32 scePrintf();

/* "** PANIC!\n" */
extern char f2_D_00229FF0[];

/* Tells the card driver the card's measurements (card command 6). File 2's copy of _sceMcCoreWriteBack. In: `i`, the
   card connection. Out: the driver's answer; 0 when nothing is plugged in or the measurements are not known.
   func_00183FA0 (the check before most jobs), looking at a card and counting blocks call it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00187D40(s32 i) {
    s32 req;

    /* Step 1. Nothing plugged in: give up. Measurements not read yet: print a message for developers and give up. */
    if (sceDbcGetConnection(D_0027D048[i].socket) == 3) {
        return 0;
    }
    if (D_0027D048[i].unk8.w[0] == 0 || D_0027D048[i].unk8.w[1] == 0) {
        scePrintf(f2_D_00229FF0);
        return 0;
    }
    /* Step 2. Fill in the request from the connection's record. */
    D_0027D0C0.unk8 = D_0027D048[i].unk8.w[0];
    D_0027D0C0.unkC = D_0027D048[i].unk8.w[1];
    D_0027D0C0.unk10 = D_0027D048[i].unk8.w[2];
    D_0027D0C0.unk14 = D_0027D048[i].unk20;
    D_0027D0C0.unk18 = D_0027D048[i].unk1C;
    D_0027D0C0.unk24 = D_0027D048[i].unk8.w[3];
    /* Step 3. Send it, trying until it is taken, and wait for the answer. */
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    D_00216324 = 6;
    while (sceDbcSendData3(D_0027D048[i].socket, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    return func_001875D8()->unk8;
}

/* The socket's name, "MC2SOCKET" with its end mark, copied whole. */
typedef struct Mc2SockName {
    u16 h[5];
} Mc2SockName;

extern Mc2SockName f2_D_0022A030;

s32 func_00188568();

/* Opens a connection to a memory card slot through the controller-port layer (File 2's copy of
   _sceMcCoreCreateSocket). In: `in`, the port and slot, and the caller's options; `work` is not used. Out: which of the two connection records
   was used, or -1.
   File 2's sceMc2CreateSocket calls it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001885A0(const sceMc2SocketParam *in, void *work) {
    DbcSocketParam s;
    s32 i;
    s32 h;

    /* Step 1. Find a free connection record. */
    i = func_00188568();
    if (i < 0) {
        return -1;
    }
    /* Step 2. Describe the connection to the controller-port layer, named "MC2SOCKET", and open it. */
    s.flag = in->flag;
    s.port = in->port;
    s.slot = in->slot;
    s.number = in->number;
    *(Mc2SockName *)&s.name = f2_D_0022A030;
    s.type = DBC_TYPE_MEMCARD;
    s.flag |= 1;
    memset(&D_0027F140, 0, 0x100);
    h = sceDbcCreateSocket(&s, &D_0027F140, (char *)&D_0027F140 + 0x80);
    D_0027D048[i].socket = h;
    if (h < 0) {
        return -1;
    }
    /* Step 3. Mark the record in use and give it the standard card measurements. */
    D_0027D048[i].used = 1;
    D_0027D048[i].unk1C = 0;
    D_0027D048[i].unk20 = 0;
    D_0027D048[i].unk8.w[0] = 0x200;
    D_0027D048[i].unk8.w[1] = 0x10;
    D_0027D048[i].unk8.w[2] = 0x4000;
    return i;
}

s32 func_00186E08();
s32 func_00186CA8();
s32 strcat();
extern char D_00229FA0[];
extern char f2_D_00229FB0[];

/* Formats a memory card (File 2's copy of _sceMcFatFormat): wipes its contents and lays down an empty file system.
   This is the worker behind "format" on the save screens.
   In: `port`, the card. Out: 0 when formatted (or the "card changed" answer turned into 0). 0x81010013 nothing plugged
   in. 0x8101006F card error. 0x81019001 the card has too many bad blocks to use.
   Step map: (1) forget the old card and read its measurements; (2) find its bad blocks; (3) write a new header; (4)
   lay out the "which block follows which" table; (5) mark every usable block free; (6) make the top folder; (7) write
   everything out and look at the card afresh.
   The card worker (func_00181B18) runs it for the "format" job.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00183570(s32 port) {
    DbcBlock info;
    u8 rtc[8];
    /* Code note: 16 bytes the original keeps here and never uses, so the C keeps an unused space too. */
    s32 pad[4];
    s32 err;
    Mc2Port *sb = &D_00216018[port];
    Mc2Dirent *ent;
    s32 i, j, k, r, cl, fat_clusters, ifc_clusters, limit, block_clusters, n;

    /* Step 1. Something must be plugged in. Forget everything remembered about the card, read its measurements and its
       old header. */
    if (!func_00188530(port)) {
        return 0x81010013;
    }
    D_002772C8[port].unk894 = 0;
    D_002772C8[port].unk800 = -1;
    D_002772C8[port].unk804 = -1;
    D_002772C8[port].unk890 = 0;
    __builtin_memcpy(D_002772C8[port].cwd, D_00229F78, 2);
    if (!func_00186B30(port, info.w)) {
        return 0x8101006F;
    }
    if (!func_00186B90(port)) {
        return 0x8101006F;
    }
    /* Step 2. A card that was never formatted has no list of bad blocks: scan it and make one. */
    if (strncmp(sb->magic, D_00229F80, 0x1B)) {
        for (i = 0; i < 32; i++) {
            sb->unkD0[i] = -1;
        }
        if (!func_00187460(port, &info, sb->unkD0)) {
            return 0x8101006F;
        }
    }
    /* Step 3. Start a new header (the card's first page, which names the format and says where everything is): the
       format's name and version; the page size; how many pages make a 1,024-byte block; pages in an erase-block;
       0xFF00, a fixed value; how many blocks the card holds; the card kind (2) and its switches (0x2B), fixed values
       of this format; the block size (1,024 bytes); table entries in a block (256); and empty settings (-1 is
       "none"). */
    memset(sb, 0, 0x28);
    __builtin_memcpy(sb->magic, D_00229F80, 28);
    strcat(sb->magic, D_00229FA0);
    sb->unk28 = info.w[0];
    sb->unk2A = 0x400 / info.w[0];
    sb->unk2C = info.w[1];
    sb->unk2E = 0xFF00;
    sb->unk30 = info.w[2] / sb->unk2A;
    sb->unk150 = 2;
    sb->unk151 = 0x2B;
    sb->unk154 = 0x400;
    sb->unk158 = 0x100;
    sb->unk3C = 0;
    sb->unk48 = 0;
    sb->unk4C = 0;
    sb->unk170 = 0;
    sb->unk15C = sb->unk2C / sb->unk2A;
    sb->unk164 = 0;
    sb->unk168 = 0;
    sb->unk16C = 0;
    sb->unk174 = -1;
    sb->unk178 = -1;
    sb->unk17C = -1;
    sb->unk180 = -1;
    /* The last two good erase-blocks are kept back as spares for safe writing. */
    sb->unk40 = info.w[2] / info.w[1] - 1;
    while (func_001873D0(port, sb->unk40)) {
        sb->unk40--;
    }
    sb->unk44 = sb->unk40 - 1;
    while ((r = func_001873D0(port, sb->unk44))) {
        sb->unk44--;
    }
    func_00187838(port, sb->unk44, sb->unk40);
    /* Step 4. Work out how many blocks the table needs, and how many blocks are needed to list where the table's
       blocks are. Give each a good block, skipping bad ones, and write empty table blocks. */
    fat_clusters = (sb->unk30 * 4 - 1) / 1024 + 1;
    block_clusters = info.w[1] * info.w[0] / 1024;
    ifc_clusters = (fat_clusters * 4 - 1) / 1024 + 1;
    if (ifc_clusters > 32) {
        ifc_clusters = 32;
        fat_clusters = 0x2000;
    }
    cl = block_clusters;
    memset(sb->unk50, 0, 0x80);
    for (i = 0; i < ifc_clusters; i++) {
        do {
            r = func_00187418(port, cl);
            if (r == 1) {
                cl++;
            }
        } while (r);
        sb->unk50[i] = cl++;
    }
    k = 0;
    j = 0;
    for (i = 0; i < 256; i++) {
        D_002772C8[port].unk0[i] = -1;
    }
    for (i = 0; i < 256; i++) {
        D_002772C8[port].unk400[i] = -1;
    }
    for (i = fat_clusters - 1; i >= 0; i--) {
        while (func_00187418(port, cl)) {
            cl++;
        }
        if (!func_00186E08(port, D_002772C8[port].unk400, cl, 1)) {
            return 0x8101006F;
        }
        D_002772C8[port].unk0[j++] = cl;
        if (j >= 0x100 || i == 0) {
            if (!func_00186E08(port, D_002772C8[port].unk0, sb->unk50[k++], 1)) {
                return 0x8101006F;
            }
            for (j = 0; j < 256; j++) {
                D_002772C8[port].unk0[j] = -1;
            }
            j = 0;
        }
        cl++;
    }
    /* Step 5. Everything after the table is the area for files. Mark each good block there "free" and each bad one
       "bad". If too few are good, give up. */
    sb->unk34 = cl;
    n = 0;
    sb->unk38 = sb->unk44 * sb->unk2C / sb->unk2A - cl;
    limit = sb->unk30 / 1000 * 1000 + 1;
    for (i = 0; i < sb->unk38; i++, cl++) {
        if (n == limit) {
            sb->unk170 = cl - sb->unk34;
        }
        if (func_00187418(port, cl) == 1) {
            func_00182C38(port, i, -3, &err);
            if (err) {
                return err;
            }
        } else {
            if (n == 0) {
                sb->unk34 = cl;
            }
            func_00182C38(port, i, 0x7FFFFFFF, &err);
            if (err) {
                return err;
            }
            n++;
        }
    }
    if (n < limit) {
        return 0x81019001;
    }
    sb->unk38 = sb->unk44 * sb->unk2C / sb->unk2A - sb->unk34;
    /* The first free block must be block 0; it becomes the top folder. */
    cl = func_00182D68(port, &err);
    if (err) {
        return err;
    }
    if (cl) {
        scePrintf(f2_D_00229FB0, cl);
        return 0x81019001;
    }
    /* Step 6. Read the clock and build the top folder's two entries, "." and "..", with today's date. Write them to
       block 0 and mark block 0 as the end of its chain. */
    func_00187E78(port, rtc);
    ent = D_00278400;
    memset(ent, 0, 0x200);
    ent->mode = 0x8427;
    ent->size = 2;
    ent->created.year = bcd_to_int(rtc[7]) + 2000;
    ent->created.month = bcd_to_int(rtc[6]);
    ent->created.day = bcd_to_int(rtc[5]);
    ent->created.hour = bcd_to_int(rtc[3]);
    ent->created.min = bcd_to_int(rtc[2]);
    ent->created.sec = bcd_to_int(rtc[1]);
    ent->unk2 = 0;
    ent->created.zero = 0;
    ent->unk10 = 0;
    ent->unk14 = 0;
    ent->modified = ent->created;
    *(s32 *)ent->unk20 = 0;
    __builtin_memcpy(ent->name, D_00229F60, 2);
    ent++;
    memset(ent, 0, 0x200);
    ent->mode = 0xA426;
    ent->created.year = bcd_to_int(rtc[7]) + 2000;
    ent->created.month = bcd_to_int(rtc[6]);
    ent->created.day = bcd_to_int(rtc[5]);
    ent->created.hour = bcd_to_int(rtc[3]);
    ent->created.min = bcd_to_int(rtc[2]);
    ent->created.sec = bcd_to_int(rtc[1]);
    ent->size = 0;
    ent->unk2 = 0;
    ent->created.zero = 0;
    ent->unk10 = 0;
    ent->unk14 = 0;
    ent->modified = ent->created;
    *(s32 *)ent->unk20 = 0;
    __builtin_memcpy(ent->name, D_00229F68, 3);
    r = func_001873B0(port, D_00278400, 0, 1);
    if (!r) {
        return 0x8101006F;
    }
    func_00182C38(port, 0, -1, &err);
    if (err) {
        return err;
    }
    /* Step 7. Write the data, the table and the header to the card. Then look at the card as if it had just been put
       in. */
    if (!func_00186E48(port)) {
        return 0x8101006F;
    }
    if (!func_001829E0(port)) {
        return 0x8101006F;
    }
    if (!func_00186CA8(port)) {
        return 0x8101006F;
    }
    D_002772C8[port].unk888 = 1;
    err = func_001831D8(port, 0);
    if (err == 0x81019003) {
        err = 0;
    }
    return err;
}
