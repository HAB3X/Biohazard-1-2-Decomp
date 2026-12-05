/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"
#include "model.h"
#include "object.h"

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

/* A player's records in the system save (0x964 bytes a player; 0x90 a stage). */
typedef struct {
    u16 shots[4];
    u16 hits[4];
    u8 unk10[0x80];
} StageRecords;

typedef struct {
    u8 unk0[0xE8];
    StageRecords stage[1];  /* 16 */
} RecordView;

typedef struct {
    u8 unk0[0xA54];
    u16 unkA54[4];
} PlayerRecords;

extern u8 D_00389696[];
extern u8 D_00308076[];
extern u8 D_00301D60[];         /* the system save */
extern u8 D_00312738[];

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

#ifdef NON_MATCHING   /* 8 instructions differ: the loop keeps the part's address where the original keeps its strips' */
/* One of a model's 19 shadow parts: its bone, and its strips of points (13 each) in the model's table. */
typedef struct {
    u16 bone;
    u16 nstrips;
    u16 first;
} ShadowPart;

/* A point of a shadow strip. */
typedef struct {
    f32 v[3];
} ShadowPoint;

extern u64 *D_0024B028;     /* the packet being built */
extern u8 *D_0024B030;
extern u8 *D_0024B040;
extern u8 D_0024B008;
extern f32 D_0024B00C;
extern f32 D_00249290;
extern u8 D_002771A0[];
extern f32 D_0035C880[4][4];
extern f32 D_0035C8C0[4];
extern f32 D_0035D310[4][4];
void flmatCopy(void *dst, const void *src);
void func_00347D60(ShadowPoint *p);
void sceVu0DropShadowMatrix(f32 sm[4][4], f32 lv[4], f32 a, f32 b, f32 c, s32 mode);

#define PARTS(o) (*(ShadowPart **)&(o)->model->unk0[0x1460])
#define POINTS(o) (*(ShadowPoint **)&(o)->model->unk0[0x1464])
#define BONES(o) ((FlBone **)&(o)->model->unk0[0x820])
#define MBONES(m) ((FlBone **)&(*(m))->unk0[0x820])

/* Draws o's drop shadow from its parts' strips; 1 when done (or it has none). */
s32 func_0034AFD0(DrawObjFull *o) {
    s32 i;
    s32 j;
    s32 k;
    ShadowPart *parts;
    f32 h;
    ShadowPoint *points;
    ObjModel **model;

    parts = PARTS(o);
    points = POINTS(o);
    if (parts == NULL || points == NULL) {
        return 1;
    }
    D_0024B040 = (u8 *)0x70003F40;
    D_0024B030 = D_002771A0;
    D_0024B008 = 1;
    D_0024B028[0] = 0x68 | ((u64)0x80 << 32);
    D_0024B028[1] = 0x42;
    D_0024B028 += 2;
    D_0024B028[0] = 0x383838;
    D_0024B028[1] = 1;
    D_0024B028 += 2;
    h = BONES(o)[0]->world[3][1] - 200.0f;
    model = &o->model;
    if (h == 0.0f) {
        h = D_00249290;
    }
    D_0024B00C = 1.0f / h;
    sceVu0DropShadowMatrix(D_0035C880, D_0035C8C0, 0.0f, D_0024B00C, 0.0f, 0);
    for (i = 0; i < 19; i++) {
        if (parts[i].nstrips != 0) {
            k = parts[i].first;
            flmatCopy(D_0035D310, MBONES(model)[parts[i].bone]);
            for (j = 0; j < parts[i].nstrips; j++) {
                func_00347D60(&points[k]);
                k += 13;
            }
        }
    }
    return 1;
}
#endif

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

/* 1 unless this stage-5 player's record sum at 0xA54 is exactly 1 (or D_00389696 is clear). */
s32 func_0034FD70(void) {
    s32 i;
    s32 sum;
    PlayerRecords *p;

    if (D_00389696[0] == 0) {
        return 1;
    }
    if (D_00308076[0] != 5) {
        return 1;
    }
    p = (PlayerRecords *)(D_00301D60 + D_00308076[0] * 0x90);
    for (sum = 0, i = 0; i < 4; i++) {
        sum += p->unkA54[i];
    }
    return sum != 1;
}

/* Player's hits per 100 shots over its sixteen stages (0 without shots). */
#ifdef NON_MATCHING   /* registers of the stage pointer and the sums */
s8 func_00350660(u8 player) {
    RecordView *p = (RecordView *)(D_00301D60 + player * 0x964);
    s32 hits = 0;
    s32 shots = 0;
    s8 rate = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            shots += p->stage[i].shots[j];
            hits += p->stage[i].hits[j];
        }
    }
    if (shots != 0) {
        rate = hits * 100 / shots;
    }
    return rate;
}
#endif

static inline s32 Percent(s32 v) {
    if (v < 0) {
        return 0;
    }
    if (v > 100) {
        return 100;
    }
    return v;
}

/* The player's D_00312738 count per shot, kept within 0 to 100. */
#ifdef NON_MATCHING   /* registers; the 100 case's branch */
u8 func_00350B80(u8 player) {
    RecordView *p = (RecordView *)(D_00301D60 + player * 0x964);
    u32 shots = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            shots += p->stage[i].shots[j];
        }
    }
    if (shots != 0) {
        return Percent((u8)(*(u32 *)(D_00312738 + player * 0x964) / shots));
    }
    return 0;
}
#endif
