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

u32 func_00182B88();
s32 func_00182670();
s32 func_00182278();
s32 func_00182208();

#ifdef NON_MATCHING /* 5 differ: the original keeps the result in a0 and the error word in v1 (registers swapped) */
/* The result of func_00182B88 with its top bit cleared; -1 sets the error 0x81010059, and an error already set
   gives 0. */
u32 func_00182BD0(s32 a, s32 b, s32 *err) {
    u32 r = func_00182B88(a, b);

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
