/* Boot: the hard disk check (the game can run from an HDD install). */
#include "task.h"
#include "options.h"

s32 func_001BC6F0(s32 *job);
void func_001BBD30(s32 *job, s32 err);

typedef struct {
    s32 unk0;
    u8 unk4[4];
    s32 unk8;
    u8 unkC[0x28 - 0xC];
    s32 unk28;
    s32 unk2C;
    u8 unk30[8];
    f32 unk38;
} HddJob;

extern HddJob *D_0023BBBC;
extern void (*D_00217420[])(HddJob *job);
s32 sceClose(s32 fd);
s32 func_001BC770(void);
s32 func_001BC5A0(void);

extern s32 D_00239FE0;      /* HDD found by the IOP set-up: 0 yes, 1 unformatted?, 2/3 none */
extern s32 D_0023BBB4;      /* the game's partition: 0 none, 1 ok, 2 broken */
extern u16 D_003064D0[];    /* player 1's buttons pressed (Ctrl.pressed) */

extern u32 *D_002180B0[];   /* messages */
void func_001B4340(s32 z);
void func_001B4300(s32 size);
void func_001B4370(s32 clut);
void func_001BC600(s32 install);
void func_001C07C0(u32 *msg, s32 x, s32 y);
void func_001BC530(s32 *job, s32 err);

s32 func_001BBA60(void) {
    switch (D_00239FE0) {
    case 1:
        return -2;
    case 2:
    case 3:
        return -1;
    }
    switch (D_0023BBB4) {
    case 2:
        return -6;
    case 0:
        return -4;
    }
    return 0;
}

#ifdef VERSION_F2
extern u8 D_003065CD[];         /* (Options) the language */
extern u32 **D_0021ECA0[];      /* per language */

u32 *func_001C0220(s32 id) {
    return D_0021ECA0[D_003065CD[0]][id];
}
#else
u32 *func_001C0220(s32 id) {
    return D_002180B0[id];
}
#endif

/* 0: carry on, 1: still here */
s32 func_001BB210(Task *t) {
    u16 pressed = D_003064D0[0];

    func_001B4340(-2);
    func_001B4300(20);
    func_001B4370(0);
    switch (t->count) {
    case 0:
        switch (func_001BBA60()) {
        case 0:
            t->count++;
            t->unkB[0] = 0;
            break;
        case -1:
            D_00306590.unk10[1] = 0;
            return 0;
        case -4:
            D_00306590.unk10[1] = 1;
            return 0;
        case -2:
            D_00306590.unk10[1] = 0;
            t->count = 0x5A;
            t->unkB[0] = 0x20;
            break;
        case -6:
            D_00306590.unk10[1] = 1;
            t->count = 0x5B;
            t->unkB[0] = 0x20;
            break;
        }
        break;
    case 1:
        func_001BC600(1);
        D_00306590.unk10[1] = 2;
        return 0;
    case 0x5A:
        if (t->unkB[0] != 0) {
            t->unkB[0]--;
        } else {
            if (pressed & 0xFFF0) {
                return 0;
            }
            func_001C07C0(func_001C0220(2), 0x30, 0x188);
        }
        func_001C07C0(func_001C0220(7), 0x30, 0x138);
        break;
    case 0x5B:
        if (t->unkB[0] != 0) {
            t->unkB[0]--;
        } else {
            if (pressed & 0xFFF0) {
                return 0;
            }
            func_001C07C0(func_001C0220(2), 0x30, 0x188);
        }
        func_001C07C0(func_001C0220(6), 0x30, 0x138);
        break;
    }
    return 1;
}

/* Runs the current job's step (D_00217420 by its state); its +0x38 to out, its +8 returned. -1: no job. */
s32 func_001BBCC0(f32 *out) {
    HddJob *job = D_0023BBBC;

    if (job == NULL) {
        return -1;
    }
    D_00217420[job->unk0](job);
    *out = job->unk38;
    return job->unk8;
}

void func_001BBD30(s32 *job, s32 err) {
    if (err == -5) {
        job[2] = -5;
    } else {
        job[2] = -99;
    }
    func_001BC530(job, err);
}

/* Steps the job: an answer other than 0 and -2 ends it with that error, otherwise the step counts on. */
void func_001BBD60(s32 *job) {
    s32 r;

    switch (r = func_001BC6F0(job)) {
    case 0:
    case -2:
        break;
    default:
        func_001BBD30(job, r);
        return;
    }
    job[0]++;
}

void func_001BC530(s32 *arg, s32 err) {
    HddJob *job;

    D_0023BBB4 = 2;
    job = D_0023BBBC;
    if (job != NULL) {
        if (job->unk28 != 0) {
            sceClose(job->unk28);
        }
        if (job->unk2C != 0) {
            sceClose(job->unk2C);
        }
        func_001BC770();
        func_001BC5A0();
    }
}
