// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* The small functions of File 2's memory card library (libmc2) and its Dbc socket table that no donor has: the
   table lookups and the wrappers around the sockets. Built as the library was, with the compiler of Syphon Filter's
   libmc2 and the later assembler (it fills the branch delay slots). Members are named by offset until their use is
   shown; the functions keep their address names. */

typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;

/* A 16-byte block, copied whole. */
typedef struct DbcBlock {
    s32 w[4];
} DbcBlock;

/* One Dbc socket slot of D_0027D048 (two of them, 0x24 bytes each). */
typedef struct DbcSocket {
    s32 used;       /* 0x00: the slot is taken */
    s32 unk4;       /* 0x04: the socket handle */
    DbcBlock unk8;  /* 0x08 */
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} DbcSocket;

extern DbcSocket D_0027D048[2];

void func_00187F80();
s32 func_00181D30();
s32 sceDbcGetConnection();

s32 func_00181E00(s32 a, s32 b) {
    return func_00181D30(0, a, b);
}

s32 func_00187838(s32 i, s32 a, s32 b) {
    D_0027D048[i].unk1C = a;
    D_0027D048[i].unk20 = b;
    return 1;
}

s32 func_00187860(s32 i, DbcBlock *p) {
    D_0027D048[i].unk8 = *p;
    return 1;
}

s32 func_001886C0(u32 i) {
    if (i >= 2) {
        return 0;
    }
    return D_0027D048[i].used != 0;
}

s32 func_001887A0(s32 i) {
    if (D_0027D048[i].used == 0) {
        return -1;
    }
    return D_0027D048[i].unk4;
}

s32 func_00188530(s32 i) {
    return sceDbcGetConnection(D_0027D048[i].unk4) != 3;
}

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

/* Marks the two entries of D_00278800 unused. */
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
    char unk0[0x2A];
    u16 unk2A;
    char unk2C[0xA4];
    s32 unkD0[32];
    char unk150[0x34];
} Mc2Port;

extern Mc2Port D_00216018[];

/* func_00188118 and func_00188138 are called here before their definitions, so as functions returning int. */
s32 func_00186DC8(s32 port, s32 a1, s32 a2, s32 a3) {
    u16 k = D_00216018[port].unk2A;

    return func_00188118(port, a1, a2 * k, k * a3);
}

s32 func_00186E08(s32 port, s32 a1, s32 a2, s32 a3) {
    u16 k = D_00216018[port].unk2A;

    return func_00188138(port, a1, a2 * k, k * a3);
}

s32 func_00186E48(s32 i) {
    s32 r = 1;

    if (D_00278800[i].unk0 != -1) {
        r = func_00186E08(i, (s32)D_00278800[i].unk10, D_00278800[i].unk0, D_00278800[i].unkC);
        D_00278800[i].unk0 = -1;
        D_00278800[i].unkC = 0;
    }
    return r;
}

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

/* Calls func_00187F80 with the 0x14 member of slot i as the fifth argument. */
void func_00188118(s32 i, s32 a1, s32 a2, s32 a3) {
    func_00187F80(i, a1, a2, a3, D_0027D048[i].unk8.w[3]);
}

extern s32 D_0026DDC4;

typedef struct Mc2Reply {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Mc2Reply;

extern Mc2Reply D_0027F140;

s32 WaitSema();
void SyncDCache();
s32 DeleteSema();
void sceDbcDeleteSocket();

/* Waits for the reply buffer's semaphore, makes the buffer visible from memory and returns it; an empty reply clears
   its 8 member. */
Mc2Reply *func_001876A8(void) {
    WaitSema(D_0026DDC4);
    SyncDCache(&D_0027F140, (char *)&D_0027F140 + 0x7F);
    if (D_0027F140.unk0 <= 0) {
        D_0027F140.unk8 = 0;
    }
    return &D_0027F140;
}

s32 func_001877C0(void) {
    s32 i;

    if (D_0026DDC4 >= 0) {
        DeleteSema(D_0026DDC4);
    }
    for (i = 0; i < 2; i++) {
        if (D_0027D048[i].used != 0) {
            sceDbcDeleteSocket(D_0027D048[i].unk4);
            D_0027D048[i].used = 0;
        }
    }
    return 1;
}

/* A two-byte tag copied whole. */
typedef struct Mc2Tag {
    char c[2];
} Mc2Tag;

/* One of D_002772C8's 0x898-byte entries; the members are set to the values of a new one. */
typedef struct Mc2Slot {
    char unk0[0x800];
    s32 unk800;
    s32 unk804;
    Mc2Tag unk808;
    char unk80A[0x7E];
    s32 unk888;
    s32 unk88C;
    s32 unk890;
    s32 unk894;
} Mc2Slot;

extern Mc2Slot D_002772C8[];
extern Mc2Tag D_00229F78;

s32 func_00182858(s32 i) {
    D_002772C8[i].unk800 = -1;
    D_002772C8[i].unk804 = -1;
    D_002772C8[i].unk894 = 0;
    D_002772C8[i].unk888 = 1;
    D_002772C8[i].unk88C = 0;
    D_002772C8[i].unk890 = 0;
    /* match: the tag's address is formed from the table's start and the slot's offset */
    *(Mc2Tag *)((char *)&D_002772C8[0].unk808 + i * 0x898) = D_00229F78;
    return 1;
}

u32 func_00182B88();   /* (a, b, *err): reads a FAT entry */
s32 func_00182670();
s32 func_00182278();
s32 func_00182208();

#ifdef NON_MATCHING /* 5 differ: the original keeps the result in a0 and the error word in v1 (registers swapped) */
/* The result of func_00182B88 with its top bit cleared; -1 sets the error 0x81010059, and an error already set
   gives 0. */
u32 func_00182BD0(s32 a, s32 b, s32 *err) {
    u32 r = func_00182B88(a, b, err);

    if (*err != 0) {
        return 0;
    }
    if (r == 0xFFFFFFFF) {
        *err = 0x81010059;
        return 0xFFFFFFFF;
    }
    return r & 0x7FFFFFFF;
}
#endif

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

/* Creates the semaphore D_0026DDC4 and sets up the two Dbc socket slots; 0 when the semaphore can't be made. */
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

#ifdef NON_MATCHING /* 8 differ: the original returns the error word through a register copy in the loop's first test */
/* Follows the FAT chain that starts at entry b and counts its entries; an error from func_00182B88 is returned
   as it is, a chain entry without the top bit (and not the end mark) is the error 0x81019002. */
s32 func_001830F0(s32 a, u32 b) {
    s32 err;
    s32 n;
    u32 r;

    if (b == 0xFFFFFFFF) {
        return 0;
    }
    n = 1;
    for (;;) {
        r = func_00182B88(a, b, &err);
        if (err != 0) {
            return err;
        }
        if (r == 0xFFFFFFFF) {
            return n;
        }
        if ((s32)r >= 0) {
            return 0x81019002;
        }
        n++;
        b = r & 0x7FFFFFFF;
    }
}
#endif

extern s32 D_00216010;
extern s32 D_0026B1AC;
extern s32 D_0026B1A4;

typedef struct Mc2Request {
    s32 unk0;
    s32 unk4;
} Mc2Request;

extern Mc2Request D_0026AC80;

s32 func_00188758();
s32 WaitSema();
s32 SignalSema();
s32 func_00188530(s32 i);
s32 func_00186B50();
s32 func_00186B70();
void func_00187D40();

/* Queues one request: returns 0 once it is stored and the worker's semaphore signalled, or an error word. */
s32 func_00181018(s32 a) {
    if (D_00216010 == 0) {
        return 0x81018001;
    }
    a = func_00188758(a);
    if (a < 0) {
        return 0x81018002;
    }
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return 0x81010010;
    }
    D_0026AC80.unk0 = a;
    D_0026AC80.unk4 = 0x64;
    SignalSema(D_0026B1A4);
    SignalSema(D_0026B1AC);
    return 0;
}

s32 func_00183FA0(s32 port) {
    if (func_00188530(port) == 0) {
        return 0x81010013;
    }
    if (func_00186B50(port) == 0 || D_002772C8[port].unk888 == 1) {
        return 0x81019003;
    }
    if (D_002772C8[port].unk88C == 0) {
        return 0x8101002F;
    }
    if (func_00186B70(port) == 0) {
        return 0x81010013;
    }
    func_00187D40(port);
    return 0;
}

extern Mc2Reply D_0027F1C0;
extern s32 D_00216324;
typedef struct Mc2Send {
    s32 unk0[5];
    s32 unk14;
    s32 unk18;
} Mc2Send;

extern Mc2Send D_0027D0C0;

/* Picks the newer of the two reply buffers (D_0027F140 and the one 0x80 bytes after it) once the semaphore says a
   reply is in; D_00216320 holds the last count taken. Gives the first buffer, with its 8 member cleared, when
   neither is newer. */
Mc2Reply *func_001875D8(void) {
    Mc2Reply *a = &D_0027F140;
    Mc2Reply *b = (Mc2Reply *)((char *)&D_0027F140 + 0x80);

    D_00216320 = 0;
    WaitSema(D_0026DDC4);
    SyncDCache(a, (char *)a + 0xFF);
    if (D_00216320 < a->unk0 && b->unk0 < a->unk0) {
        D_00216320 = a->unk0;
        return a;
    }
    if (b->unk0 > D_00216320 && a->unk0 < b->unk0) {
        D_00216320 = b->unk0;
        return &D_0027F1C0;
    }
    a->unk8 = 0;
    return a;
}

s32 sceDbcSendData3();
void *memset();
void sceMc2SifCallback();

#ifdef NON_MATCHING /* 8 differ: the original keeps the request block's address and the table's in saved registers */
/* Sends the reply request to the socket of slot i and returns the 8 member of the reply; 0 when the socket's
   connection is not up (3). */
s32 func_00187B78(s32 i) {
    s32 *h = &D_0027D048[i].unk4;
    s32 req;

    if (sceDbcGetConnection(*h) == 3) {
        return 0;
    }
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    D_00216324 = 0xD;
    do {
    } while (sceDbcSendData3(*h, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1);
    return func_001875D8()->unk8;
}
#endif

s32 func_00184320();
s32 func_00184918();

/* Runs the four steps of a read in turn (check the port, look the file up, read its entry, load the data); each
   step's error word stops it. 0x81010011 from the entry read means more data follows. */
s32 func_00186A30(s32 port, s32 name) {
    u32 info[0x80];
    u32 buf[0x20];
    s32 err;

    err = func_00183FA0(port);
    if (err != 0) {
        return err;
    }
    err = func_00184048(port, name, buf);
    if (err != 0) {
        return err;
    }
    err = func_00184320(port, buf, info, 0, 0);
    if (err != 0x81010011) {
        return err;
    }
    if (!(*(u16 *)info & 0x20)) {
        return 0x81010014;
    }
    {
        s32 r = func_00184918(port, info[4], info[1], &err);

        return err != 0 ? err : r;
    }
}
