/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"
#include "model.h"
#include "object.h"
#include "syssave.h"

typedef struct {
    s16 a, b, c, d;
} Angles4;

/* A name and its value; by stage, a list of them (f2_D_00359CD0, -1 ends). */
typedef struct {
    char *name;
    u8 value;
} NameValue;

typedef struct {
    s32 stage;
    NameValue *list;
} StageNames;

extern StageNames f2_D_00359CD0[];
extern u16 D_003137BA[];
extern char D_0035F820[];
extern char D_0035F840[];
extern char D_0035F850[];
extern u8 D_0030A530[];
void *memset(void *p, s32 c, u32 n);
char *strcpy(char *d, const char *s);
s32 strcmp(const char *a, const char *b);
s32 sprintf(char *s, const char *fmt, ...);
void func_001ADA60(s32 a, s32 b, char *name, s32 c);
void func_001C28B0(s32 n);
void func_00346CD0(s16 *ang, const f32 *from, const f32 *to);

extern s32 D_0024B044;
s32 clr_eft_work();
s32 func_001AEC40(s32 *);
s32 func_001B3920();
extern s32 func_00341AF0[];
extern s32 func_00344CB0[];
s32 func_00345480();
s32 func_003478E0();
s32 func_003478F0();
void func_0034DBC0(s32 n);
s32 func_0034DCB0(s32);
s32 func_1D30E0();

void func_00344AE0(void);
void func_00344BC0(void);
void func_00344C40(void);
void func_0034DC50(s32 arg0);

extern u8 D_00389696[];
extern u8 D_00308076[];

/* The value of name in the stage's list, -1 when it isn't there. */
s32 func_00344A20(char *name) {
    char buf[0x100];
    StageNames *s;
    NameValue *e;

    for (s = f2_D_00359CD0, e = NULL; s->stage >= 0; s++) {
        if (s->stage == D_003137BA[0]) {
            e = s->list;
            break;
        }
    }
    if (e == NULL) {
        return -1;
    }
    for (; e->name != NULL; e++) {
        strcpy(buf, e->name);
        if (strcmp(buf, name) == 0) {
            return e->value;
        }
    }
    return -1;
}

void func_00344AE0(void) {
    func_1D30E0();
}

void func_00344BC0(void) {
    clr_eft_work();
    func_003478E0();
    func_003478F0();
    func_001AEC40(func_00344CB0);
    func_001B3920();
    func_00345480();
}

void func_00344C40(void) {
    clr_eft_work();
    func_003478E0();
    func_003478F0();
    func_001AEC40(func_00341AF0);
    func_001B3920();
}

/* The angles from a to b (while both are active). */
/* The angles from a to b (while both are active). */
void func_0034A060(DrawObjFull *a, DrawObjFull *b, s16 *ang) {
    Angles4 out;

    if (a != NULL && b != NULL && a->active != 0 && b->active != 0) {
        func_00346CD0((s16 *)&out, a->unk38, b->unk38);
        *(Angles4 *)ang = out;
    }
}

extern u8 D_003137B2[];
extern s8 D_0048BF60[];
extern s8 D_004912A1[];
extern s32 D_0024B000;
extern f32 D_003134D0[3];
void func_0034A8B0(void *obj);

/* An object queued with the position it was queued at. */
typedef struct {
    void *obj;
    f32 pos[3];
} QueuedObj;

extern QueuedObj D_00541470[0x10];

/* Updates obj (func_0034A8B0) and queues it at D_003134D0's position; 0 when off or the queue is full. */
s32 func_0034AB30(void *obj) {
    if (D_003137B2[0] != 0) {
        return 0;
    }
    if (D_0048BF60[0] == 4) {
        if (D_004912A1[0] == 0 || D_004912A1[0] == 1) {
            return 0;
        }
    }
    func_0034A8B0(obj);
    if ((u32)D_0024B000 < 0x10) {
        D_00541470[D_0024B000].obj = obj;
        D_00541470[D_0024B000].pos[0] = D_003134D0[0];
        D_00541470[D_0024B000].pos[1] = D_003134D0[1];
        D_00541470[D_0024B000].pos[2] = D_003134D0[2];
        D_0024B000++;
        return 1;
    }
    return 0;
}

/* Plays movie n's sound (n 8 while D_0024B044 is set): D_0035F820's name for 8, else one from its letter. */
void func_0034DBC0(s32 n) {
    char letter[8];
    char name[0x100];
    char *path;

    if (D_0024B044 != 0) {
        n = 8;
    }
    if (n == 8) {
        strcpy(name, D_0035F820);
        path = name;
    } else {
        letter[0] = n + 'a';
        letter[1] = 0;
        sprintf(name, D_0035F840, D_0035F850, letter);
        path = name;
    }
    func_001ADA60(0, 0, path, 0);
    func_001C28B0(n);
}

void func_0034DC50(s32 arg0) {
    if (arg0 == 9) {
        D_0024B044 = 1;
    } else {
        D_0024B044 = 0;
    }
    if (arg0 != 0) {
        func_0034DBC0(arg0 - 1);
    }
    func_0034DCB0(arg0);
}

/* Whether n is one of 0x15, 0x16, 0x17, 0x1B, 0x1D and 0x1E. */
/* Whether n is one of 0x15, 0x16, 0x17, 0x1B, 0x1D and 0x1E. */
s32 func_0034E530(s32 n) {
    return n == 0x15 ? 1 : n == 0x16 ? 1 : n == 0x17 ? 1 : n == 0x1B ? 1 : n == 0x1D ? 1 : n == 0x1E;
}

/* Whether o is the character id names: model (id & 0xFFF) - 1, or without one the kind (id >> 12). */
/* Whether o is the character id names: model (id & 0xFFF) - 1, or without one, the kind (id >> 12). */
s32 func_00351260(DrawObjFull *o, u16 id) {
    u8 kind = (id & 0xF000) >> 12;
    s32 n = id & 0xFFF;
    u16 held;

    if (n == 0) {
        if (o->unkBB4 == 0 && o->unkB98 == kind) {
            return 1;
        }
    } else if ((held = o->unkBB4) != 0 && held == n) {
        return 1;
    }
    return 0;
}

/* Clears D_0030A530's 0x7800 bytes. */
void func_00351EF0(void) {
    memset(D_0030A530, 0, 0x7800);
}

/* 1 unless D_00389696 is set, stage 5 is chosen and player 1's hits there sum to exactly 1. */
s32 func_0034FD70(void) {
    s32 i;
    s32 sum;

    if (D_00389696[0] == 0) {
        return 1;
    }
    if (D_00308076[0] != 5) {
        return 1;
    }
    for (sum = 0, i = 0; i < 4; i++) {
        sum += D_00301D60.player[1].stage[D_00308076[0]].hits[i];
    }
    return sum != 1;
}

/* Player's hits per 100 shots over the sixteen stages (0 without shots). */
s8 func_00350660(u8 player) {
    s32 shots;
    s8 rate;
    s32 hits;
    s32 i;
    s32 j;

    rate = 0;
    hits = 0;
    shots = 0;
    for (i = 0; i < 0x10; i++) {
        for (j = 0; j < 4; j++) {
            shots += D_00301D60.player[player].stage[i].shots[j];
            hits += D_00301D60.player[player].stage[i].hits[j];
        }
    }
    if (shots != 0) {
        rate = hits * 100 / shots;
    }
    return rate;
}

/* The player's shots over the sixteen stages, with a halfword counter. */
static inline u32 ShotsShort(u8 player) {
    u32 shots = 0;
    s16 i;
    s16 j;

    for (i = 0; i < 0x10; i++) {
        for (j = 0; j < 4; j++) {
            shots += D_00301D60.player[player].stage[i].shots[j];
        }
    }
    return shots;
}

/* The player's eight unk900 tallies as percentages into out[1..7]; out[0] gets what is left of 100.
   All stay 0 without shots. */
void func_00350770(u8 player, u8 *out) {
    u32 total;
    s16 rest;
    s16 i;
    SystemSave *save = &D_00301D60;

    memset(out, 0, 8);
    if (ShotsShort(player) != 0) {
        total = 0;
        for (i = 0; i < 8; i++) {
            total += save->player[player].unk900[i];
        }
        rest = 100;
        if (total != 0) {
            for (i = 1; i < 8; i++) {
                out[i] = save->player[player].unk900[i] * 100 / total;
                rest -= out[i];
            }
            rest = PERCENT(rest);
        }
        out[0] = rest;
    }
}

/* The player's nine unk948 counts as percentages of their sum; what the rounding leaves of 100 goes
   to one of them. */
void func_00350920(u8 player, u8 *out) {
    s32 total = 0;
    s32 i;
    SystemSave *save = &D_00301D60;
    u8 rest;
    u8 k;

    for (i = 0; i < 9; i++) {
        total += save->player[player].unk948[i];
    }
    memset(out, 0, 9);
    if (total != 0) {
        rest = 100;
        for (i = 0; i < 9; i++) {
            u8 *p = &out[i];

            *p = save->player[player].unk948[i] * 100 / total;
            *p = PERCENT(*p);
            rest -= *p;
        }
        /* @bug: meant to find the largest share, it keeps the last one larger than its neighbour
           before it. */
        for (k = 0, i = 0; i < 8; i++) {
            if (out[i] < out[i + 1]) {
                k = i + 1;
            }
        }
        out[k] += rest;
    }
}

/* The player's four unk924 tallies as percentages of their sum, the fourth getting what is left of 100. */
void func_00350A70(u8 player, u8 *out) {
    u32 total = 0;
    s32 i;
    SystemSave *save = &D_00301D60;
    u8 rest;

    for (i = 0; i < 4; i++) {
        total += save->player[player].unk924[i];
    }
    memset(out, 0, 4);
    if (total != 0) {
        rest = 100;
        for (i = 0; i < 3; i++) {
            u8 *p = &out[i];

            *p = save->player[player].unk924[i] * 100 / total;
            *p = PERCENT(*p);
            rest -= *p;
        }
        out[3] = rest;
    }
}

/* The player's shots over the sixteen stages. */
static inline u32 Shots(u8 player) {
    u32 shots = 0;
    s32 i;
    s32 j;
    SystemSave *save = &D_00301D60;

    for (i = 0; i < 0x10; i++) {
        for (j = 0; j < 4; j++) {
            shots += save->player[player].stage[i].shots[j];
        }
    }
    return shots;
}

/* The player's unk920 count per shot, at most 100. */
u8 func_00350B80(u8 player) {
    u32 shots = Shots(player);
    u8 r = 0;

    if (shots != 0) {
        r = D_00301D60.player[player].unk920 / shots;
        r = PERCENT(r);
    }
    return r;
}
