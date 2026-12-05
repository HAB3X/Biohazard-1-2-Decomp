#include "common.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"

/* A character as func_005765B0 sees it. */
typedef struct {
    u8 unk0[3];
    u8 kind;            /* 0x003: the player number */
    u8 unk4[0x54F - 0x4];
    u8 motion;          /* 0x54F */
    u8 unk550[0xBA0 - 0x550];
    s32 status;         /* 0xBA0 */
} Victim;
s32 func_005765B0(Thing *t, Victim *p, u32 range, s32 a, f32 far);

/* Thing think helpers and steps (callees of the functions below). */
f32 flAbs(f32 x);
s32 func_00575E40(Thing *t, s32 range, s32 a, f32 far);
s32 func_00579590(Thing *t, s8 p);
s32 func_00579C60(Thing *t);
s32 func_0057E3E0(Thing *t);
s32 func_0059F8D0(Thing *t);
s32 func_0059FA30(Thing *t);
s32 func_0059FAB0(Thing *t);
s32 func_005E6200(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
s32 func_005F2650(Thing *t);
s32 func_0060EF30(Thing *t);
s8 func_005F00B0(Thing *t);
void func_0057D240(Thing *t);
void func_0057D780(Thing *t);
void func_005807F0(Thing *t);
void func_0059EC50(Thing *t);
void func_0059F150(Thing *t, s32 act, s32 step);
void func_0059F200(Thing *t);
void func_005B7AF0(Thing *t);
void func_005B7E40(Thing *t);
void func_005D8650(Thing *t, s32 act, s32 step);
void func_005DD260(Thing *t);
void func_005DD730(Thing *t);
void func_005EFCC0(Thing *t);
void func_005F0900(Thing *t);
void func_006782F0(Thing *t);
void func_00679510(Thing *t);
void func_006BBBD0(Thing *t);

/* GAME.BIN: changing an enemy's motion, with the blend time that suits the change. */

extern u8 D_0023BF7C;           /* frames per game frame (1, or 2 at 30 fps) */

/* A motion of an enemy type: its set (in motions) and the frames its layers start on. */
typedef struct {
    s8 set;
    u8 unk1[7];
    s16 frame1;         /* 0x8: other layers */
    s16 frame0;         /* 0xA: layer 0 */
} ThingMotion;          /* 0xC */

typedef struct {
    u8 unk0;
    u8 nlayers;         /* 0x1 */
} MotionSet;

extern ThingMotion *D_006F4B70[];       /* by enemy type */

s8 func_0055C030(Thing *t, f32 speed);   /* > 0: the motion has ended */
void func_0055B6D0(Thing *t, MotionSet *ms, s32 frame, u16 layer, f32 start, f32 blend);

s32 func_001AF510(void);
void func_00606500(Thing *t, s8 se, u8 *done);
void func_006094A0(Thing *t);

/* With func_001AF510 (Options.unk3B 1 or 2): passes t's event se (0: none) on. */
void func_00576690(Thing *t, s32 se) {
    u8 done;

    if (func_001AF510() == 1 && se != 0) {
        done = 0;
        func_00606500(t, se, &done);
        if (done) {
            func_006094A0(t);
        }
    }
}

void func_0064FB70(s32 type, s32 id, u8 *b, s32 player);
s32 func_0064FF60(Thing *t);
extern u8 *D_006D61E0[4];       /* per mode: per room, the message */

/* With func_001AF510: queues message (3, m) about t's slot (mark type 2) for our player. */
void func_005769F0(Thing *t, s32 unused, u8 m) {
    u8 b[4];

    if (func_001AF510() && t->unkB9C != 1) {
        b[1] = m;
        b[0] = 3;
        b[2] = 0;
        b[3] = 0;
        func_0064FB70(2, t->set, b, D_0048BF60.unk1D);
    }
}

/* Once (0xC2C): message mode (0-3) for this room about t, when t's slot is ours. */
void func_00576A70(Thing *t, s32 mode) {
    if (func_001AF510() && t->unkB9C != 1 && t->unkB9A == 1 && (u8)mode < 4 && t->unkC2C == 0 &&
        func_0064FF60(t)) {
        func_005769F0(t, 0, D_006D61E0[(u8)mode][D_00306590.unk1A]);
        t->unkC2C = 1;
    }
}

/* A knockback: a push (vx, vz) dying away by (dx, dz) each frame. */
typedef struct {
    s16 vx;             /* 0x00 */
    s16 vz;             /* 0x02 */
    u8 unk4[4];
    s16 dx;             /* 0x08 */
    s16 dz;             /* 0x0A */
    u8 unkC[4];
    u8 state;           /* 0x10: 0 off, 1 waiting (timer), 2 start, 3 running */
    u8 arg;             /* 0x11 */
    u8 timer;           /* 0x12 */
    u8 pad13;
} Knock;                /* 0x14 */

/* A knockback's strength (along x and z) and how many frames it lasts. */
typedef struct {
    s16 x;
    s16 z;
    s16 frames;
} KnockDef;

void flmatInvert(f32 *out, const f32 *m);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
f32 flAbs(f32 x);
void func_0055C450(Thing *t, u8 arg, Knock *k);

u16 func_001ADEF0(s32 n);

/* Sets up t's two knockbacks to wait 2 game frames, with args from one of four pairs in args
   (picked at random; 0xFF: none). */
void func_005777B0(u8 *args, Knock *ks);
void func_005777B0(u8 *args, Knock *ks) {
    s8 i;
    u8 *pair;

    pair = &args[(func_001ADEF0(1) & 0xFFFF & 3) * 2];
    for (i = 0; i < 2; i++) {
        ks[i].arg = pair[i];
        ks[i].state = 1;
        ks[i].timer = 2 / D_0023BF7C;
        if (ks[i].arg == 0xFF) {
            ks[i].state = 0;
        }
    }
}

typedef struct {
    f32 v[3];
} AxisVec;

extern AxisVec D_006D61F0;      /* (an axis) */
extern AxisVec D_006D6200;      /* (another axis) */
void func_00577D80(const f32 *a, const f32 *b, f32 *q);
void func_00191D30(const f32 *a, const f32 *b, f32 *out);

/* q for v by mode: 1 from v about D_006D61F0, 2 that times v about D_006D6200 (func_00191D30),
   otherwise the identity (0, 0, 0, 1). */
void func_00577E00(f32 *q, f32 *v, s8 mode);
void func_00577E00(f32 *q, f32 *v, s8 mode) {
    AxisVec a = D_006D61F0;
    AxisVec b = D_006D6200;
    f32 q1[4];
    f32 q2[4];

    switch (mode) {
    case 1:
        func_00577D80(a.v, v, q);
        break;
    case 2:
        func_00577D80(a.v, v, q1);
        func_00577D80(v, b.v, q2);
        func_00191D30(q1, q2, q);
        break;
    default:
        q[2] = 0.0f;
        q[1] = 0.0f;
        q[0] = 0.0f;
        q[3] = 1.0f;
        break;
    }
}

void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void flvecNormalize(f32 *v);
void flvecOuterProduct(f32 *out, const f32 *a, const f32 *b);
f32 flvecInnerProduct(const f32 *a, const f32 *b);

/* q from a and b's normalised func_003404F0: their outer product and inner product. */
void func_00577D80(const f32 *a, const f32 *b, f32 *q);
void func_00577D80(const f32 *a, const f32 *b, f32 *q) {
    f32 axis[4];
    f32 v[4];

    func_003404F0(axis, a, b);
    flvecNormalize(axis);
    flvecOuterProduct(v, a, axis);
    q[0] = v[0];
    q[1] = v[1];
    q[2] = v[2];
    q[3] = flvecInnerProduct(a, axis);
}

/* Runs t's two knockbacks (k, with their strengths in defs). */
void func_00577870(Thing *t, KnockDef *defs, Knock *ks);
#ifdef NON_MATCHING   /* structure right; register use and a kept &state */
void func_00577870(Thing *t, KnockDef *defs, Knock *ks) {
    f32 m[16];
    f32 v[3];
    f32 ax;
    u8 i;
    Knock *k;
    KnockDef *d;

    for (i = 0; i < 2; i++) {
        k = &ks[i];
        switch (k->state) {
        case 1:
            if (--k->timer <= 0) {
                k->state++;
            }
            break;
        case 2:
            k->state++;
            flmatInvert(m, t->mtx);
            flvecApplyMat33(v, (f32 *)((u8 *)t + 0x12C), m);
            ax = flAbs(v[0]);
            d = &defs[i];
            k->vx = d->x;
            k->vz = d->z;
            if (!(ax <= flAbs(v[2]))) {
                k->vx = v[0] * k->vx;
                k->vz = v[2] * k->vz;
            } else {
                k->vz = v[0] * k->vz;
                k->vx = v[2] * k->vx;
            }
            k->dx = -(k->vx / d->frames);
            k->dz = -(k->vz / d->frames);
            k->dx /= (s16)D_0023BF7C;
            k->dz /= (s16)D_0023BF7C;
            break;
        case 3:
            if (k->vx != 0) {
                k->vx += k->dx;
                if (k->dx > 0) {
                    if (k->vx > 0) {
                        k->vx = 0;
                    }
                } else if (k->dx < 0) {
                    if (k->vx < 0) {
                        k->vx = 0;
                    }
                }
            }
            if (k->vz != 0) {
                k->vz += ks[i].dz;
                if (ks[i].dz > 0) {
                    if (k->vz > 0) {
                        k->vz = 0;
                    }
                } else if (ks[i].dz < 0) {
                    if (k->vz < 0) {
                        k->vz = 0;
                    }
                }
            }
            if (k->vx == 0 && k->vz == 0) {
                ks[i].state = 0;
                return;
            }
            break;
        case 0:
            continue;
        }
        func_0055C450(t, ks[i].arg, &ks[i]);
    }
}
#endif

void *func_00631920(u8 type, u8 n);

/* Whether t's watched character (0x119/0x11A, or 0x117/0x118 when 0x11A is 0xFF) exists. */
s32 func_005780F0(Thing *t);
s32 func_005780F0(Thing *t) {
    void *r;

    if (FIELD(t, u8, 0x116) != 0) {
        if (FIELD(t, u8, 0x11A) != 0xFF) {
            r = func_00631920(FIELD(t, u8, 0x119), FIELD(t, u8, 0x11A));
        } else {
            r = func_00631920(FIELD(t, u8, 0x117), FIELD(t, u8, 0x118));
        }
        if (r != NULL) {
            return 1;
        }
    }
    return 0;
}


/* Starts motion on all of t's layers. */
void func_00578150(Thing *t, s16 motion, f32 start, f32 blend) {
    s32 i;
    ThingMotion *m = &D_006F4B70[t->kind][motion];
    MotionSet *ms = t->motions[m->set];
    s32 frames[2];
    s32 f;

    t->unk520 = motion;
    frames[0] = m->frame1;
    frames[1] = m->frame0;
    for (i = 0; i < ms->nlayers; i++) {
        if (i < 2) {
            f = frames[i];
        } else {
            f = frames[0];
        }
        func_0055B6D0(t, ms, f, i, start, blend);
        t->layers[i].frame = f;
    }
}

/* Starts motion on one of t's layers. */
void func_00578250(Thing *t, s16 motion, s8 layer, f32 start, f32 blend) {
    ThingMotion *m = &D_006F4B70[t->kind][motion];
    MotionSet *ms = t->motions[m->set];
    s32 f;

    t->unk520 = motion;
    if (layer == 0) {
        f = m->frame0;
    } else {
        f = m->frame1;
    }
    func_0055B6D0(t, ms, f, layer, start, blend);
    t->layers[layer].frame = f;
}

/* Starts action act, step step on t (the old pair kept in unkBE8), and picks the motion change
   that suits it. */
void func_006782F0(Thing *t);
void func_0067A370(Thing *t, s32 n);
void func_00678180(Thing *t, s32 act, s32 step);
void func_00678180(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006782F0(t);
    if ((u8)act == 2 && ((u32)(u8)step <= 2 || (u8)step == 8)) {
        func_0067A370(t, 5);
        return;
    }
    if (t->unkBE8[0] == 4) {
        if (t->unkBE8[1] == 8 || t->unkBE8[1] == 10 || t->unkBE8[1] == 11) {
            func_0067A370(t, 4);
        } else {
            func_0067A370(t, 3);
        }
    } else {
        func_0067A370(t, 0);
    }
}

void func_0057D780(Thing *t);

/* Enemy kind's think (action 1): with a target, up close (unkBF8 under 250) func_0057D240; else by
   func_00575E40's verdict: walk (1 step 3/4), or (4) attack (action 2) when in reach and level. */
void func_0057D340(Thing *t);
void func_0057D340(Thing *t) {
    DrawObjFull *p = t->target;
    f32 dy;

    if (p == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 250) {
        FIELD(t, s16, 0x10) = 0;
        func_0057D240(t);
        return;
    }
    if (func_0057E3E0(t)) {
        return;
    }
    switch ((s8)func_00575E40(t, 0x3FFC, 0x11, 120.0f)) {
    case 1:
        t->act[0] = 1;
        t->act[1] = 4;
        break;
    case 2:
        t->act[0] = 1;
        t->act[1] = 3;
        break;
    case 3:
        t->act[0] = 1;
        if (t->unkBD4 < 120.0f) {
            t->act[1] = 3;
        } else {
            t->act[1] = 4;
        }
        break;
    case 4:
        if (FIELD(t, u8, 0x188)) {
            if (FIELD(t, s16, 0xC) <= 0 && !(p->unkBA0 & 0x800000) && p->unk188) {
                t->act[0] = 2;
                t->act[1] = 5;
            } else {
                t->act[0] = 1;
                t->act[1] = 3;
            }
        } else {
            dy = p->unk38[1] - t->pos[1];
            if (FIELD(t, s16, 0xC) <= 0 && p->unk544 <= p->unk546 / 4 && flAbs(dy) < 20.0f
                && !(p->unkBA0 & 0x800000) && (s8)func_00579C60(t)) {
                t->act[0] = 2;
                t->act[1] = 3;
            } else if (t->unkBD4 < 120.0f && (p->unk54F == 0x31 || flAbs(dy) < 110.0f)) {
                t->act[0] = 2;
                t->act[1] = 7;
            } else {
                t->act[0] = 1;
                t->act[1] = 3;
            }
        }
        break;
    default:
        t->act[0] = 1;
        t->act[1] = 3;
        break;
    }
    if (t->act[0] == 1 && t->unkBD4 < 200.0f && (t->unkBD8 < -0x3000 || t->unkBD8 > 0x3000)) {
        t->act[3] = t->act[1];
        t->act[1] = 5;
    }
    func_0057D780(t);
    t->unkC36 = 1;
}


/* func_00678180's start of action act, step step, with func_0057D780 and unkC36 set. */
void func_0057D650(Thing *t, s32 act, s32 step);
void func_0057D650(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_0057D780(t);
    t->unkC36 = 1;
}

void func_005F0900(Thing *t);
void func_00629340(Thing *t);

/* Think: func_005F2650 may take over; up close func_005EFCC0; else after func_005F00B0 picks the
   sub-step (10/12) or a turn (step 4) and func_005F0900, unkC36 7. */
void func_005F0440(Thing *t);
void func_005F0440(Thing *t) {
    if (func_005F2650(t)) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 250) {
        func_005EFCC0(t);
        return;
    }
    if (func_005F00B0(t) < 0) {
        return;
    }
    if (t->act[0] == 1 && t->act[1] != 2 && t->act[1] != 13 && (t->unk520 == 4 || t->unk520 == 5)) {
        t->act[2] = 10;
    } else if (t->act[0] == 2 && (t->act[1] == 1 || t->act[1] == 2) && t->unk520 != 4 && t->unk520 != 5) {
        t->act[2] = 12;
    } else if (t->act[0] == 1) {
        if (t->unkBD4 < 130.0f && (t->unkBD8 < -0x4000 || t->unkBD8 > 0x4000)) {
            t->act[3] = t->act[1];
            t->act[1] = 4;
        }
    }
    func_005F0900(t);
    t->unkC36 = 7;
}


/* func_00678180's start of action act, step step, with func_005F0900 and unkC36 7. */
void func_005F06E0(Thing *t, s32 act, s32 step);
void func_005F06E0(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005F0900(t);
    t->unkC36 = 7;
}

/* The same with func_00629340. */
void func_006290E0(Thing *t, s32 act, s32 step);
void func_006290E0(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_00629340(t);
    t->unkC36 = 7;
}

s32 func_0060EF30(Thing *t);
extern void (*D_006E57A0[])(Thing *t);

extern void (*D_006E5770[])(Thing *t);

/* Unless func_0060EF30 hands t to its kind's handler (D_006E5770), action 1 step 0 (0x18 for kind
   6, 0x19 for 9) and func_006782F0. */
void func_00677190(Thing *t);
void func_00677190(Thing *t) {
    if (func_0060EF30(t) == 0) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk4 == 6) {
        t->act[0] = 1;
        t->act[1] = 0x18;
    } else if (t->unk4 == 9) {
        t->act[0] = 1;
        t->act[1] = 0x19;
    } else {
        t->act[0] = 1;
        t->act[1] = 0;
    }
    func_006782F0(t);
    } else {
        D_006E5770[t->unk4](t);
    }
}


/* A thing that isn't ours to run waits (action 2 step 7 for kind 6, 1 step 0x19 for kind 9, else
   1 step 0); ours runs its kind's handler from D_006E57A0. */
void func_00677260(Thing *t);
void func_00677260(Thing *t) {
    if (!func_0060EF30(t)) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->unk4 == 6) {
            t->act[0] = 2;
            t->act[1] = 7;
        } else if (t->unk4 == 9) {
            t->act[0] = 1;
            t->act[1] = 0x19;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
        func_006782F0(t);
    } else {
        D_006E57A0[t->unk4](t);
    }
}

void func_005E4000(Thing *t);
s32 is_idle(void);

/* t starts action 1, step 1 or (one time in four) 0, kept in unkBA0; func_005E4000, unkC36 1. */
void func_005E3900(Thing *t);
void func_005E3900(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (func_001ADEF0(1) & 3) {
        t->unkBA0 = 1;
    } else {
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_005E4000(t);
    t->unkC36 = 1;
}

/* Action 1 step 0x1F when idle, else step 6. */
void func_0067AB10(Thing *t);
void func_0067AB10(Thing *t) {
    if (is_idle() == 1) {
        func_00678180(t, 1, 0x1F);
    } else {
        func_00678180(t, 1, 6);
    }
}

/* Turns t by turn when it is within step either way (1), else by step towards it (0). */
u8 func_00679E60(Thing *t, s16 turn, s16 step);
u8 func_00679E60(Thing *t, s16 turn, s16 step) {
    u8 r;

    if (turn <= step && turn >= -step) {
        t->rot[1] += turn;
        r = 1;
    } else {
        if (turn > 0) {
            t->rot[1] += step;
        } else {
            t->rot[1] -= step;
        }
        r = 0;
    }
    return r;
}

void func_00665240(Thing *t);
s32 func_00665360(Thing *t);
extern u8 D_0071A069[][0x60];   /* per enemy set (D_0071A030 + 0x39): its tries */
void func_005A32B0(Thing *t);
extern void *D_0023A840[];
extern Vec4f **D_006F4CA8[];
s32 func_005E43C0(Thing *t);

/* Tries func_00665240 until func_00665360 says it worked, counting the tries (unkD7B, kept in
   its enemy set too); unkC36 0x34. */
void func_006651B0(Thing *t);
void func_006651B0(Thing *t) {
    s8 done = 0;

    while (!done) {
        func_00665240(t);
        done = func_00665360(t);
        t->unkD7B++;
    }
    t->unkD78 = 0;
    D_0071A069[t->set][0] = t->unkD7B;
    t->unkC36 = 0x34;
}

/* Sets t up: func_005A32B0, its pointers and the start point (D_006F4CA8) copied to unkC70,
   unk1AC and unk1BC. */
void func_005A3200(Thing *t);
void func_005A3200(Thing *t) {
    t->unkCE6 = 0;
    func_005A32B0(t);
    t->unk1A8 = NULL;
    t->unk1D8 = D_0023A840[0];
    t->unkC70 = **D_006F4CA8[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
}

/* With a target: up close (unkBF8 under 250) func_005E3900; else, unless func_005E43C0, action
   1 step 3, func_005E4000 and unkC36 1. */
void func_005E39E0(Thing *t);
void func_005E39E0(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBF8[(u8)t->unkC25][t->unkC26] <= 249) {
        func_005E3900(t);
        return;
    }
    if (func_005E43C0(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 3;
        func_005E4000(t);
        t->unkC36 = 1;
    }
}

/* Starts motion (mode 1: func_00578250's way); the same motion just runs on. */
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00678E60(Thing *t, s32 motion, s8 mode) {
    f32 start;
    f32 blend = 10.0f * (f32)(u32)D_0023BF7C;
    s16 cur = t->unk520;

    start = 0.0f;
    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            if ((motion > 0 && motion <= 3) || (cur > 0 && cur < 4)) {
                blend = 20.0f * (f32)(u32)D_0023BF7C;
            } else if (motion == 8) {
                blend = 5.0f * (f32)(u32)D_0023BF7C;
            } else if (t->act[1] == 6 && (cur == 8 || cur == 12 || cur == 14)) {
                blend = 20.0f * (f32)(u32)D_0023BF7C;
            } else if (cur == 8 && (motion == 0x66 || motion == 0x67)) {
                blend = 15.0f * (f32)(u32)D_0023BF7C;
            } else if ((cur == 0x66 || cur == 0x67) && motion == 5) {
                blend = 15.0f * (f32)(u32)D_0023BF7C;
            }
        } else if (t->act[0] == 4) {
            if ((cur == 0x36 && motion == 0x33) || (cur == 0x37 && motion == 0x32)) {
                blend = 20.0f;
            } else {
                blend = 10.0f;
            }
        } else if (t->act[0] == 5) {
            if (t->unkBE8[0] == 4 && (t->unkBE8[1] == 10 || t->unkBE8[1] == 11) &&
                (cur == 0x32 || cur == 0x33)) {
                blend = 0.0f;
            } else if ((cur == 0x57 && motion == 0x58) || (cur == 0x58 && motion == 0x68)) {
                blend = 10.0f;
            }
        } else if (t->act[0] == 2) {
            if (cur == 0x6B && motion == 0x6F) {
                blend = 0.0f;
            }
            if (cur == 0x6F && motion == 0x70) {
                blend = 0.0f;
            }
            if (cur == 0x70 && motion == 0x6C) {
                blend = 0.0f;
            }
        }
        if (cur == 7 && motion == 5) {
            start = 62.0f;
        } else if (motion == 8 && t->unkC37) {
            start = 56.0f;
        }
        switch (mode) {
        case 1:
            func_00578250(t, motion, 1, start, blend);
            break;
        default:
            func_00578150(t, motion, start, blend);
            break;
        }
    } else {
        func_0055C030(t, 1.0f);
    }
}

/* Starts motion from frame start: blend -6 for 0x15-0x17, 10 for a walking enemy's ordinary
   changes; the same motion just runs on. */
void func_005F2810(Thing *t, s32 motion, f32 start);
void func_005F2810(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (motion == 0x15 || motion == 0x16 || motion == 0x17) {
            blend = -6.0f;
        } else if (t->act[0] == 1 && cur != 8 && cur != 9 && cur != 0xE && cur != 0xF &&
                   cur != 0x10 && cur != 0x11 && cur != 0x26 && cur != 0x13) {
            blend = 10.0f;
        }
        func_00578150(t, motion, start, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}

/* Action steps 10-13 of t (act[2]): 10 starts motion 0x15, 11 waits for it to end; 12 starts
   0x16 (unkBA3 0, 1) or 0x17 (2), 13 runs it and ends on frame 22. Step 0 is next. */
void func_005F2F30(Thing *t);
void func_005F2F30(Thing *t) {
    switch (t->act[2]) {
    case 10:
        t->act[2]++;
        func_005F2810(t, 0x15, 0.0f);
        break;
    case 11:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    case 12:
        t->act[2]++;
        switch (t->unkBA3) {
        case 0:
            func_005F2810(t, 0x16, 0.0f);
            break;
        case 1:
            func_005F2810(t, 0x16, 0.0f);
            break;
        case 2:
            func_005F2810(t, 0x17, 0.0f);
            break;
        }
        break;
    case 13:
        if (t->layers[0].unk0 == 22.0f) {
            t->act[2] = 0;
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

/* Starts motion: blend 10 (0 when idle, 5 for action 1) per game frame; the same motion just
   runs on. */
void func_005E3ED0(Thing *t, s32 motion);
void func_005E3ED0(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)(u32)D_0023BF7C;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            blend = 5.0f * (f32)(u32)D_0023BF7C;
        }
        func_00578150(t, motion, 0.0f, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}

void flQuatCnv(f32 *q, f32 *m);

/* t's matrix from its angles (and quaternion 0xD18 when unkBA3), moving it by 0xD8 turned plus
   0xE4; both are used up. */
#pragma push
/* match: common-subexpression removal off, so field addresses are not kept in saved registers. */
#pragma opt_common_subs off
void func_00629B30(Thing *t);
void func_00629B30(Thing *t) {
    f32 *m = t->mtx;
    f32 v[4];
    f32 q[16];

    flmatInit(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    if (t->unkBA3) {
        flQuatCnv(&FIELD(t, f32, 0xD18), q);
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(v, &FIELD(t, f32, 0xD8), m);
    t->pos[0] += v[0] + FIELD(t, f32, 0xE4);
    t->pos[1] += v[1] + FIELD(t, f32, 0xE8);
    t->pos[2] += v[2] + FIELD(t, f32, 0xEC);
    FIELD(t, f32, 0xE0) = 0.0f;
    FIELD(t, f32, 0xDC) = 0.0f;
    FIELD(t, f32, 0xD8) = 0.0f;
    FIELD(t, f32, 0xEC) = 0.0f;
    FIELD(t, f32, 0xE8) = 0.0f;
    FIELD(t, f32, 0xE4) = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}
#pragma pop


/* Starts motion with the blend and start frame that suit the change; the same motion just runs
   on. */
void func_0062BAA0(Thing *t, s32 motion);
#ifdef NON_MATCHING   /* 8 off: the unkBE8[0] == 0 test is bnez/nop/b (the open branch-over class) */
void func_0062BAA0(Thing *t, s32 motion) {
    f32 start = 0.0f;
    f32 blend = start;
    s32 cur = t->unk520;

    if (cur != motion) {
        if (t->unkBE8[0] != 0) {
            if (t->act[0] == 1) {
                if (cur == 0x15 || cur == 0x10 || cur == 0x11) {
                    blend = 20.0f;
                } else if (cur == 10 || cur == 11 || cur == 12 || cur == 13 || cur == 14 || cur == 0xF) {
                    blend = 0.0f;
                } else if (cur != 0x29 && motion != 0x29 && cur != 0x2A && motion != 0x2A &&
                           motion != 0x2C && motion != 0x2D && motion != 0x2E) {
                    blend = 10.0f;
                }
            } else if (t->act[0] == 2) {
                if (motion == 0x13) {
                    blend = 20.0f;
                }
            }
        }
        if (motion == 3 && ((cur >= 3 && cur <= 5) || cur == 0x1E || cur == 0x1F || cur == 0x12)) {
            start = 68.0f;
        } else if (motion == 0x1A) {
            start = t->unkC40;
            t->unkC40 = 0.0f;
        }
        func_00578150(t, motion, start, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}
#endif
void func_0062BAA0(Thing *t, s32 motion);

/* Action steps 10-11: start motion 6, then wait for it to end (step 0 next). */
void func_0062BDC0(Thing *t);
void func_0062BDC0(Thing *t) {
    switch (t->act[2]) {
    case 10:
        t->act[2]++;
        func_0062BAA0(t, 6);
        break;
    case 11:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
}



/* Starts motion from frame start, blending over 10 frames except from the idle action and a few
   walking motions; the same motion just runs on. */
void func_00698060(Thing *t, s32 motion, f32 start);
void func_00698060(Thing *t, s32 motion, f32 start) {
    f32 blend = 10.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            if (cur == 9 || cur == 10) {
                blend = 0.0f;
            } else if (cur == 5) {
                blend = 0.0f;
            } else if (motion == 3) {
                blend = 0.0f;
            }
        }
        func_00578150(t, motion, start, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}

void func_0055C520(Thing *t);

/* Starts motion from frame start with the blend that suits the change (some negative); the same
   motion just runs on. */
void func_0057DE60(Thing *t, s32 motion, f32 start);
void func_0057DE60(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 1) {
            if (cur == 14 && motion == 3) {
                blend = -10.0f;
            } else if (cur == 5 && motion == 3) {
                blend = -20.0f;
            } else if (motion == 3 && (cur == 9 || cur == 10)) {
                blend = 20.0f;
            } else if (cur == 3 && (motion == 9 || motion == 10)) {
                blend = 20.0f;
            } else if (cur == 3 && motion == 11) {
                blend = -10.0f;
            } else if (motion != 13 && motion != 14) {
                blend = 10.0f;
            }
        } else if (t->act[0] == 2) {
            if (motion == 0x1B || motion == 0x16 || motion == 0x17 || motion == 0x1C) {
                blend = -4.0f;
            } else if (motion == 0x11) {
                blend = -14.0f;
                func_0055C520(t);
            } else if (motion == 0x12) {
                blend = -16.0f;
                func_0055C520(t);
            }
        } else if (t->act[0] == 3 && t->act[1] == 3) {
            if (motion == 0x2B) {
                blend = -16.0f;
                func_0055C520(t);
            } else if (cur == 0x29 && motion == 0x33) {
                blend = 10.0f;
            }
        }
        func_00578150(t, motion, start, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}

/* Starts motion from frame start, blending over 40 frames except into a few; lying down (2, 3)
   into 0 or 0xE first calls func_0055C520. The same motion just runs on. */
void func_0059F6D0(Thing *t, s32 motion, f32 start);
void func_0059F6D0(Thing *t, s32 motion, f32 start) {
    f32 blend = 40.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (motion == 5 || motion == 0x21 || motion == 0x22) {
            blend = 0.0f;
        } else if (motion >= 15 && motion <= 22) {
            blend = 0.0f;
        } else if (motion == 6 && cur == 5) {
            blend = 0.0f;
        }
        if ((cur == 2 || cur == 3) && (motion == 14 || motion == 0)) {
            func_0055C520(t);
        }
        func_00578150(t, motion, start, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}

/* Starts motion from frame start, blending over 10 frames for action 1 (except from 0xE, 0xF and
   0x1F) and for 0x1F into 0x24 in action 3; the same motion just runs on. */
void func_005D8D50(Thing *t, s32 motion, f32 start);
void func_005D8D50(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 1 && cur != 0x1F && cur != 0xF && cur != 0xE) {
            blend = 10.0f;
        } else if (t->act[0] == 3 && motion == 0x24 && cur == 0x1F) {
            blend = 10.0f;
        } else if (cur == 0x14 && motion == 0x15) {
            blend = 0.0f;
        }
        func_00578150(t, motion, start, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}

/* Starts motion from frame start: blend -5 (action 1 step 11) or 5 (action 1) per game frame,
   none otherwise. */
void func_005B4600(Thing *t, s32 motion, f32 start);
#ifdef NON_MATCHING   /* 24 off: act[0] == 0 is bnez/b (the open branch-over class), the blend constants load late */
void func_005B4600(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 0) {
        } else if (t->act[0] == 1) {
            if (t->act[1] == 11) {
                blend = -5.0f * (f32)(u32)D_0023BF7C;
            } else {
                blend = 5.0f * (f32)(u32)D_0023BF7C;
            }
        }
        func_00578150(t, motion, start, blend);
    }
}
#endif

/* Starts motion from frame start; leaving 0x11, 0x18, 0x1B or 0xC turns t round, and action 1
   blends 5 per game frame except from a few. The same motion just runs on. */
void func_006A11E0(Thing *t, s32 motion, f32 start);
#ifdef NON_MATCHING   /* 2 off: the original multiplies in $f1, then into $f13 */
void func_006A11E0(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (cur == 0x11) {
            t->rot[1] += 0x8000;
        } else if (cur == 0x18) {
            t->rot[1] += 0x8000;
        } else if (cur == 0x1B) {
            t->rot[1] += 0x8000;
        } else if (cur == 0xC) {
            t->rot[1] += 0x8000;
        }
        if (t->act[0] == 1 && cur != 2 && cur != 3 && cur != 0x11 && cur != 0x16 && cur != 5 &&
            cur != 0xC) {
            blend = 5.0f;
            blend *= (f32)(u32)D_0023BF7C;
        }
        func_00578150(t, motion, start, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}
#endif

void func_005E4000(Thing *t);
void func_006979D0(Thing *t);
void func_0059F200(Thing *t);

/* func_00678180's start of action act, step step, with func_005E4000; unkC36 0x20 for action
   10, else 1. */
void func_005E41A0(Thing *t, s32 act, s32 step);
void func_005E41A0(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005E4000(t);
    if ((u8)act == 10) {
        t->unkC36 = 0x20;
    } else {
        t->unkC36 = 1;
    }
}

/* The same with func_006979D0. */
void func_00697930(Thing *t, s32 act, s32 step);
void func_00697930(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006979D0(t);
    if ((u8)act == 10) {
        t->unkC36 = 0x20;
    } else {
        t->unkC36 = 1;
    }
}

/* Idle think: func_0059FAB0 may start action 1 step 0xB; else a random step (unkBA0) or, out of
   steps 0-3, a wait (unkD2C, 3600 frames) with sub-step 5/10 by motion. */
void func_0059EC50(Thing *t);
void func_0059EC50(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    FIELD(t, s16, 0xD2E) = 0;
    if ((s8)func_0059FAB0(t)) {
        func_0059F150(t, 1, 0xB);
        return;
    }
    if (t->act[0] == 1 && t->act[1] >= 0 && t->act[1] < 4) {
        switch (func_001ADEF0(1) & 0xF) {
        case 0:
            t->unkBA0 = 0;
            break;
        case 1:
            t->unkBA0 = 1;
            break;
        case 2:
            t->unkBA0 = 2;
            break;
        default:
            t->unkBA0 = 3;
            break;
        }
    } else {
        FIELD(t, s16, 0xD2C) = 3600 / D_0023BF7C;
        t->unkBA0 = 0;
        switch (t->unk520) {
        case 0xE:
        case 0x12:
        case 0x16:
            t->act[2] = 10;
            break;
        case 3:
            t->act[2] = 5;
            break;
        }
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_0059F200(t);
    t->unkC36 = 1;
}


typedef struct {
    f32 v[3];
} ThingV3;
extern ThingV3 D_006D7008;
void func_0059EE40(Thing *t);
void func_0059EE40(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    ThingV3 off = D_006D7008;
    DrawObjFull *p = t->target;

    if (p == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if ((u8)func_0059F8D0(t) == 0) {
        func_0059EC50(t);
        return;
    }
    if (t->act[0] == 1 && t->act[1] == 8) {
        return;
    }
    if ((p->unkBA0 & 0x20000000) && t->unkBD4 <= 350.0f
        && func_005E6200(t, off.v, (s16)func_00579590(t, p->kind), hit, normal) == 2) {
        func_0059F150(t, 1, 0xE);
        return;
    }
    if (func_0059FA30(t)) {
        if (flAbs(p->unk38[1] - t->pos[1]) < 20.0f) {
            t->act[0] = 2;
            t->act[1] = 1;
        } else {
            t->act[0] = 2;
            t->act[1] = 0;
        }
    } else if (func_005765B0(t, (Victim *)p, 0x8000, 0x15, 350.0f)) {
        if (t->unkBE8[0] != 2 && FIELD(t, s16, 0xC) == 0) {
            t->act[0] = 2;
            t->act[1] = 0;
        } else if (!(t->unkBD4 <= 100.0f)) {
            t->act[0] = 1;
            t->act[1] = 5;
        } else {
            t->act[0] = 1;
            t->act[1] = 4;
        }
    } else if (!(t->unkBD4 <= 100.0f)) {
        t->act[0] = 1;
        t->act[1] = 5;
    } else {
        t->act[0] = 1;
        t->act[1] = 4;
    }
    if (t->unk520 == 0xE || t->unk520 == 0x12 || t->unk520 == 0x16) {
        if (t->act[0] == 1 && (t->act[1] == 0 || t->act[1] == 4)) {
            t->act[2] = 10;
        }
    } else if (t->act[0] == 1 && (t->act[1] == 4 || t->act[1] == 5)
               && (t->unkBD8 < -0x4000 || t->unkBD8 > 0x4000)) {
        t->act[0] = 1;
        t->act[1] = 6;
    }
    if (t->act[0] == 2) {
        FIELD(t, s16, 0xD2E) = 0;
    }
    func_0059F200(t);
    t->unkC36 = 1;
}


/* func_00678180's start of action act, step step, with func_0059F200 and unkC36 1. */
void func_0059F150(Thing *t, s32 act, s32 step);
void func_0059F150(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_0059F200(t);
    t->unkC36 = 1;
}

/* Starts motion from frame start, blending over 10 frames in action 1; the same motion just
   runs on. */
void func_005B8390(Thing *t, s32 motion, f32 start);
void func_005B8390(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 1) {
            blend = 10.0f;
        }
        func_00578150(t, motion, start, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}

s32 flGetHierarchySI(const f32 *pos, s8 group);
void func_00602250(u8 *route, u8 node);

/* Sound 0x32 for t, or (found) its route from the node at its feet and sound 0x1E. */
void func_0067A500(Thing *t, s32 found);
void func_0067A500(Thing *t, s32 found) {
    t->unkC2B = 0;
    if (found == 0) {
        func_00576690(t, 0x32);
    } else {
        func_00602250(t->unkC44, flGetHierarchySI(t->pos, -1));
        func_00576690(t, 0x1E);
    }
}
extern u8 D_0071A074[];

/* Whether t is down (unk544) and its set's entry is 1. */
s32 func_0067A830(Thing *t);
s32 func_0067A830(Thing *t) {
    if (FIELD(t, s16, 0x544) > 0) {
        return 0;
    }
    return D_0071A074[t->set * 0x60] == 1;
}
/* t's colour back to opaque white. */
void func_0067A880(Thing *t);
void func_0067A880(Thing *t) {
    t->color[2] = 0xFF;
    t->color[1] = 0xFF;
    t->color[0] = 0xFF;
    t->color[3] = 0xFF;
}





void func_005D8780(Thing *t);

extern u8 D_0071A074[];

/* Action 4: step 5 when dead (unk544) and its set's entry is 1, else step 1. */
void func_005D85E0(Thing *t);
void func_005D85E0(Thing *t) {
    if (FIELD(t, s16, 0x544) <= 0 && D_0071A074[t->set * 0x60] == 1) {
        func_005D8650(t, 4, 5);
    } else {
        func_005D8650(t, 4, 1);
    }
}


/* func_00678180's start of action act, step step, with func_005D8780 and unkC36 1. */
void func_005D8650(Thing *t, s32 act, s32 step);
void func_005D8650(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005D8780(t);
    t->unkC36 = 1;
}

/* Starts motion, blending 5 per game frame in actions 1 and 4; nothing when it already runs. */
void func_005CC610(Thing *t, s32 motion);
#ifdef NON_MATCHING   /* 2 off: the original multiplies in $f1, then into $f13 (as func_006A11E0) */
void func_005CC610(Thing *t, s32 motion) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 1 || t->act[0] == 4) {
            blend = 5.0f;
            blend *= (f32)(u32)D_0023BF7C;
        }
        func_00578150(t, motion, 0.0f, blend);
    }
}
#endif

/* Starts motion, blending over 10 frames in action 1 (except from 7, 0xC and 0xF) and from 8 in
   action 2; the same motion just runs on. */
void func_005DDA70(Thing *t, s32 motion);
void func_005DDA70(Thing *t, s32 motion) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 1) {
            if (cur != 7 && cur != 0xC && cur != 0xF) {
                blend = 10.0f;
            }
        } else if (t->act[0] == 2) {
            if (cur == 8) {
                blend = 10.0f;
            }
        }
        func_00578150(t, motion, 0.0f, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}

extern void (*D_006E5740[])(Thing *t);

/* func_00677260 for another state: the old action is kept first; a thing that isn't ours waits
   (action 1 step 0x18 for kind 6, 0x19 for kind 9, else 0), ours runs D_006E5740. */
void func_00676B70(Thing *t);
void func_00676B70(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!func_0060EF30(t)) {
        if (t->unk4 == 6) {
            t->act[0] = 1;
            t->act[1] = 0x18;
        } else if (t->unk4 == 9) {
            t->act[0] = 1;
            t->act[1] = 0x19;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
        func_006782F0(t);
    } else {
        D_006E5740[t->unk4](t);
    }
}

/* A target as func_00679F30 sees it. */
typedef struct {
    u8 unk0[8];
    u8 act;             /* 0x008 */
    u8 unk9[0x38 - 0x9];
    f32 pos[3];         /* 0x038 */
    u8 unk44[0xBA0 - 0x44];
    s32 status;         /* 0xBA0 */
} Target;

/* Whether t can go for its target: known for long enough (unkBF8 >= 4000), t not idle or in
   action 2, the target not more than 100 above it, not in a state that rules it out (status
   0x22000178) and not in action 5. */
s32 func_00679F30(Thing *t);
s32 func_00679F30(Thing *t) {
    Target *p = t->target;

    if (p == NULL) {
        return 0;
    }
    if (t->unkBF8[(u8)t->unkC25][t->unkC26] <= 3999) {
        return 0;
    }
    if (t->act[0] == 0) {
        return 0;
    }
    if (t->act[0] == 2) {
        return 0;
    }
    if ((s32)(t->pos[1] + 100.0f) < (s32)p->pos[1]) {
        return 0;
    }
    if ((p->status & 0x22000178) || p->act == 5) {
        return 0;
    }
    return 1;
}

void func_00628880(Thing *t);
s32 func_00628DC0(Thing *t);

/* With a target: up close (unkBF8 under 250) func_00628880; otherwise, when func_00628DC0 allows,
   the next step (1-5 from 2-0, a turn 1-8 when the target is well off to the side, 10 just after
   1-5), then func_00629340 and unkC36 7. */
void func_006289C0(Thing *t);
void func_006289C0(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBF8[(u8)t->unkC25][t->unkC26] <= 249) {
        func_00628880(t);
        return;
    }
    if ((s8)func_00628DC0(t) < 0) {
        return;
    }
    if (t->act[0] == 2 && t->act[1] == 0 && !(t->unkBE8[0] == 1 && t->unkBE8[1] == 5)) {
        t->act[0] = 1;
        t->act[1] = 5;
        t->act[2] = 5;
    } else if (t->act[0] == 1 && t->act[1] == 5) {
        if (t->unkBD8 < -0x800 || t->unkBD8 > 0x800) {
            t->act[0] = 1;
            t->act[3] = t->act[1];
            t->act[1] = 8;
            t->act[2] = 0;
        }
    } else if (t->unkBE8[0] == 1 && t->unkBE8[1] == 5 && t->act[0] == 1 && t->act[1] != 5) {
        t->act[2] = 10;
    }
    func_00629340(t);
    t->unkC36 = 7;
}

extern void *D_00707D70[];
extern void *D_0023B318[];
extern Vec4f **D_006F4D2C[];
void func_006C44D0(Thing *t);
void func_006C45B0(Thing *t);

/* Sets t up (func_006C44D0, then its pointers and the start point D_006F4D2C copied to unkC70,
   unk1AC and unk1BC) and func_006C45B0. */
void func_006C4410(Thing *t);
void func_006C4410(Thing *t) {
    t->unkD65 = 0;
    t->unkD68 = 0;
    t->unkC2E = 0;
    func_006C44D0(t);
    t->unk1A8 = D_00707D70[0];
    t->unk1D8 = D_0023B318[0];
    t->unkC70 = **D_006F4D2C[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    func_006C45B0(t);
}

void func_005DD730(Thing *t);
s16 func_00346C50(const f32 *from, const f32 *to);
u8 func_00679E60(Thing *t, s16 turn, s16 step);

/* Think with a target: up close func_005DD260; attack (action 2) when func_005765B0 allows, walk
   (step 5/6) when far, else turn (7) or stand (4). */
void func_005DD320(Thing *t);
void func_005DD320(Thing *t) {
    s8 next = 0;
    void *p = t->target;
    u16 r;

    if (p == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 250) {
        func_005DD260(t);
        return;
    }
    if (func_005765B0(t, (Victim *)p, 0x3FFC, 0xB, 300.0f)) {
        next = 4;
    } else if (!(t->unkBD4 <= 300.0f)) {
        next = 1;
    }
    switch (next) {
    case 1:
        r = func_001ADEF0(1);
        t->act[0] = 1;
        if ((s16)(r & 0xF) < 2) {
            t->act[1] = 5;
        } else {
            t->act[1] = 6;
        }
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    case 4:
        t->act[0] = 2;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    default:
        t->act[0] = 1;
        if (t->unkBD8 < -0x800 || t->unkBD8 > 0x800) {
            t->act[1] = 7;
        } else {
            t->act[1] = 4;
        }
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    }
    func_005DD730(t);
    t->unkC36 = 1;
}


/* func_00678180's start of action act, step step, with func_005DD730 and unkC36 1. */
void func_005DD5C0(Thing *t, s32 act, s32 step);
void func_005DD5C0(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005DD730(t);
    t->unkC36 = 1;
}

/* Starts motion with no blend; the same motion just runs on. */
void func_005E3FB0(Thing *t, s32 motion);
void func_005E3FB0(Thing *t, s32 motion) {
    if (t->unk520 != motion) {
        func_00578150(t, motion, 0.0f, 0.0f);
    } else {
        func_0055C030(t, 1.0f);
    }
}

/* func_00679E60 with the turn from t's heading to the direction of pos. */
void func_00679ED0(Thing *t, f32 *pos, s16 a);
void func_00679ED0(Thing *t, f32 *pos, s16 a) {
    func_00679E60(t, func_00346C50(t->pos, pos) - t->rot[1], a);
}

void func_005B7E40(Thing *t);
void func_005CC1C0(Thing *t);

/* Think with a target: up close func_005B7AF0; attack (action 2) when func_005765B0 allows and
   the heights are within 200, else walk (steps 3-5, turning 6). */
void func_005B7B70(Thing *t);
void func_005B7B70(Thing *t) {
    s8 next = 0;
    Thing *p = t->target;
    u16 r;
    s16 k;

    if (p == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 250) {
        func_005B7AF0(t);
        return;
    }
    if (func_005765B0(t, (Victim *)p, 0x3FFC, 4, 100.0f)) {
        if (flAbs(p->pos[1] - t->pos[1]) < 200.0f) {
            next = 4;
        }
    } else if (!(t->unkBD4 <= 100.0f)) {
        next = 1;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    switch (next) {
    case 1:
        r = func_001ADEF0(1);
        t->act[0] = 1;
        k = r & 0xF;
        if (k < 2) {
            t->act[1] = 3;
        } else if (k < 9) {
            t->act[1] = 4;
        } else {
            t->act[1] = 5;
        }
        break;
    case 4:
        t->act[0] = 2;
        t->act[1] = 0;
        break;
    default:
        t->act[0] = 1;
        t->act[1] = 3;
        break;
    }
    if (t->act[0] == 1 && t->act[1] == 3 && (t->unkBD8 < -0x800 || t->unkBD8 > 0x800)) {
        t->act[3] = t->act[1];
        t->act[1] = 6;
    }
    func_005B7E40(t);
    t->unkC36 = 1;
}


/* func_00678180's start of action act, step step, with func_005B7E40 and unkC36 1. */
void func_005B7D60(Thing *t, s32 act, s32 step);
void func_005B7D60(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005B7E40(t);
    t->unkC36 = 1;
}

/* The same with func_005CC1C0. */
void func_005CC140(Thing *t, s32 act, s32 step);
void func_005CC140(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005CC1C0(t);
    t->unkC36 = 1;
}

/* Starts action act, step step (the old pair kept in unkBE8) with func_005807F0 and unkC36 1. */
void func_005807A0(Thing *t, s32 act, s32 step);
void func_005807A0(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005807F0(t);
    t->unkC36 = 1;
}


/* Starts motion from frame start: blend -16 into 6, 10 in action 1; the same motion just runs
   on. */
void func_00580B00(Thing *t, s32 motion, f32 start);
void func_00580B00(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (motion == 6) {
            blend = -16.0f;
        } else if (t->act[0] == 1) {
            blend = 10.0f;
        }
        func_00578150(t, motion, start, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}


s8 func_00603640(Thing *t, Victim *p, u32 range, s32 a, f32 far);

/* Whether t can hit p: not in action 2, p not out (0x2000000) or down (0x178: t forgets p,
   unkBF8) nor in motions 0x90, 0xA0, 0xB0, 0xD or 0x2B; then func_00603640. */
s32 func_005765B0(Thing *t, Victim *p, u32 range, s32 a, f32 far);
s32 func_005765B0(Thing *t, Victim *p, u32 range, s32 a, f32 far) {
    if (t == NULL || p == NULL) {
        return 0;
    }
    if (t->act[0] == 2) {
        return 0;
    }
    if (p->status & 0x2000000) {
        return 0;
    }
    if (p->status & 0x178) {
        t->unkBF8[0][p->kind] = 0;
        return 0;
    }
    switch (p->motion) {
    case 0x90:
    case 0xA0:
    case 0xB0:
    case 0xD:
    case 0x2B:
        return 0;
    }
    return func_00603640(t, p, range, a, far) != 0;
}

void func_005B3E00(Thing *t);
void func_005B41C0(Thing *t);

extern s8 D_006D8030[][3];
void func_005B41C0(Thing *t);

/* Next step (unkBA0) from steps 0-6: the one after the current in its row (D_006D8030 by unkB9F),
   one or two on at random; from 7 up, 9. Then action 1, func_005B41C0. */
void func_005B3E00(Thing *t);
void func_005B3E00(Thing *t) {
    s8 i;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[1] < 7) {
        switch ((u8)t->unkB9F & 3) {
        case 0:
        case 1:
        case 2:
        case 3:
            for (i = 0; i < 3; i++) {
                if (t->act[1] == D_006D8030[(u8)t->unkB9F & 3][i]) {
                    break;
                }
            }
            if (i >= 3) {
                i = 2;
            }
            t->unkBA0 = D_006D8030[(u8)t->unkB9F & 3][(s8)((i + (func_001ADEF0(1) & 1) + 1) % 3)];
            break;
        }
    } else {
        t->unkBA0 = 9;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_005B41C0(t);
    t->unkC36 = 1;
}


/* With a target: up close (unkBF8 under 250, unk12 0) func_005B3E00; else action 1 step 7 (kept
   in unkBA0), func_005B41C0 and unkC36 1. */
void func_005B3F70(Thing *t);
void func_005B3F70(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (t->unk12 == 0 && t->unkBF8[(u8)t->unkC25][t->unkC26] <= 249) {
        func_005B3E00(t);
        return;
    }
    t->unkBA0 = 7;
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    t->act[3] = 0;
    t->act[2] = 0;
    func_005B41C0(t);
    t->unkC36 = 1;
}

void func_006352B0(void *p);
void func_0060EA80(Thing *t);

/* t takes its damage (the s16 at 0x138) unless it can't die (hp 0x7FFF); killed, ours dies
   (func_006352B0 for the killer p: 1) and another's stays at 1 hp. Then, ours and alive,
   func_0060EA80: 2 once unkC2E reaches lim. */
s32 func_0060F0C0(Thing *t, void *p, s16 lim);
s32 func_0060F0C0(Thing *t, void *p, s16 lim) {
    s32 r = 0;
    s32 dead = 0;
    s16 hp = t->hp;

    if (hp != 0x7FFF && hp > 0) {
        t->hp = hp - FIELD(t, s16, 0x138);
        if (hp > 0 && t->hp <= 0) {
            dead = 1;
        }
    } else if (hp < 0) {
        dead = 1;
    }
    if (dead) {
        if (func_0060EF30(t)) {
            func_006352B0(p);
            r = 1;
        } else {
            t->hp = 1;
        }
    }
    if (func_0060EF30(t) && t->hp > 0) {
        func_0060EA80(t);
        if (t->unkC2E >= lim) {
            r = 2;
        }
    }
    return r;
}

/* Sets t's unkC36 for event n (0 ours only, by unkBA4; kind 6 has its own), unless unkB9C. */
void func_0067A370(Thing *t, s32 n);
#ifdef NON_MATCHING   /* 39 off: the original's if/else values fill the branch delay slots twice */
void func_0067A370(Thing *t, s32 n) {
    u8 m;

    switch ((s8)n) {
    case 0:
        if (!func_0060EF30(t)) {
            return;
        }
        if (t->unkB9C != 0) {
            return;
        }
        if (t->unkBA4 != 0) {
            if (t->unk4 == 6) {
                m = 0x2C;
            } else {
                m = 0x29;
            }
        } else {
            if (t->unk4 == 6) {
                m = 0x2B;
            } else {
                m = 0x28;
            }
        }
        break;
    case 1:
        if (t->unkB9C != 0) {
            return;
        }
        if (t->unk4 == 6) {
            m = 0x2D;
        } else {
            m = 0x2A;
        }
        break;
    case 3:
        if (t->unkB9C != 0) {
            return;
        }
        m = 0xA;
        break;
    case 4:
        if (t->unkB9C != 0) {
            return;
        }
        if (t->unk4 == 6) {
            m = 0x21;
        } else {
            m = 0x1F;
        }
        break;
    case 5:
        if (t->unkB9C != 0) {
            return;
        }
        if (t->unk4 == 6) {
            m = 0x2F;
        } else {
            m = 0x2E;
        }
        break;
    default:
        return;
    }
    t->unkC36 = m;
}
#endif

extern s8 D_0023BF84[4];        /* per player, times t got close */
s32 func_00688C10(Thing *t);
void func_00604870(Thing *t, f32 c, s32 a, f32 d, s32 b);

/* func_00604870, which for a thing of kind 1 (unless func_00688C10) counts the times it got
   close to player unkC26 (unkBF8 >= 4000), up to 3; after that it forgets the player. */
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b) {
    if (func_00688C10(t) != 0) {
        switch (t->kind) {
        case 1:
            if (D_0023BF84[t->unkC26] >= 3) {
                t->unkBF8[0][t->unkC26] = 0;
            } else {
                func_00604870(t, c, a, d, b);
                if (t->unkBF8[0][t->unkC26] >= 4000) {
                    D_0023BF84[t->unkC26]++;
                }
            }
            break;
        default:
            func_00604870(t, c, a, d, b);
            break;
        }
    } else {
        func_00604870(t, c, a, d, b);
    }
}

void func_005B41C0(Thing *t);
void func_0069F5C0(Thing *t);
extern s16 D_006F78D0[8];       /* frame counts to pick from */

/* func_00678180's start of action act, step step, with func_005B41C0 and unkC36 1. */
void func_005B4140(Thing *t, s32 act, s32 step);
void func_005B4140(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005B41C0(t);
    t->unkC36 = 1;
}

/* The same with func_0069F5C0 and unkC36 7. */
void func_0069F510(Thing *t, s32 act, s32 step);
void func_0069F510(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_0069F5C0(t);
    t->unkC36 = 7;
}

extern s16 D_006F7840[][8];

extern u8 D_006F7740[4][8][8];
extern u8 D_0048C01A[];
extern u8 D_006F79E0[];

/* A random wait of kind (D_006F7740 by difficulty) in seconds, scaled by t's D_006F79E0 %, in game
   frames (at least 1). */
s16 func_00603260(Thing *t, u8 kind);
#ifdef NON_MATCHING   /* 7 off: float registers of the two factors (f1/f2 swapped) */
s16 func_00603260(Thing *t, u8 kind) {
    u16 r = func_001ADEF0(1) & 7;
    s16 n = (s16)(s32)(D_006F7740[D_0048C01A[0] & 3][kind][r] * 60.0f * (D_006F79E0[FIELD(t, u8, 0x142)] / 100.0f));

    n /= D_0023BF7C;
    if (n == 0) {
        n = 1;
    }
    return n;
}
#endif


/* One of kind's eight frame counts (D_006F7840) at random, in game frames (at least 1). */
s16 func_006033A0(u8 kind);
s16 func_006033A0(u8 kind) {
    u16 r = func_001ADEF0(1);
    s16 n = D_006F7840[kind][r & 7];

    n /= D_0023BF7C;

    if (n == 0) {
        n = 1;
    }
    return n;
}

/* One of D_006F78D0's frame counts at random, in game frames (at least 1). */
s16 func_00603480(void);
s16 func_00603480(void) {
    s16 n = D_006F78D0[func_001ADEF0(1) & 7];

    n /= D_0023BF7C;
    if (n == 0) {
        n = 1;
    }
    return n;
}

/* The enemy's size (its variant's scale). */
f32 func_00578820(Thing *t);
f32 func_00578820(Thing *t) {
    return D_00357500[t->kind].defs[t->def].scale;
}

/* Starts action act, step step with func_006BBBD0 and unkC36 1. */
void func_006BBB60(Thing *t, s32 act, s32 step);
void func_006BBB60(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006BBBD0(t);
    t->unkC36 = 1;
}


/* Starts motion, blending 10 per game frame except from the idle action; the same motion just
   runs on. */
void func_006BBF30(Thing *t, s32 motion);
#ifdef NON_MATCHING   /* 9 off: the original loads 10.0f before converting the frame count (as func_005CC610) */
void func_006BBF30(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)(u32)D_0023BF7C;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        }
        func_00578150(t, motion, 0.0f, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}
#endif

extern void *D_00707D74[];
extern void *D_0023B31C[];
void func_006D3A80(Thing *t);

/* func_006C4410 for another kind (start point D_006F4D2C's second); a kind that has lost 1000 hp
   since unkD4E staggers (action 2-4) instead of func_006D3A80. */
void func_006D3980(Thing *t);
void func_006D3980(Thing *t) {
    t->unkD65 = 0;
    t->unkD48 = 0;
    t->unkC2E = 0;
    t->unk1A8 = D_00707D74[0];
    t->unk1D8 = D_0023B31C[0];
    t->unkC70 = *D_006F4D2C[0][1];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    if (t->unk4 != 0 && t->unkD4E >= t->hp) {
        t->unkD4E = t->hp - 1000;
        t->act[0] = 2;
        t->act[1] = 4;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    } else {
        func_006D3A80(t);
    }
}

extern u8 D_00386310[0x100];   /* per enemy set: a timer (0xFF: off) */
extern u8 D_006F7617[][64];     /* per difficulty: the timer an enemy set starts with */
extern u8 D_0048C01A[];         /* the difficulty */
void func_0060DC80(Thing *t, u8 a);
s32 func_001AF440(u16 slot);

/* t leaves: online, when another player runs it, its enemy set's timer restarts (by difficulty,
   plus 2 up to 0xFF); otherwise func_0060DC80. Then it keeps its step and sounds 9. */
void func_00577BC0(Thing *t);
void func_00577BC0(Thing *t) {
    u8 me;

    if (func_001AF510() == 1) {
        me = D_0048BF60.unk1D;
        if (me != func_001AF440(t->scenario)) {
            D_00386310[t->set] = D_006F7617[D_0048C01A[0] & 3][0];
            if (D_00386310[t->set] <= 0xFC) {
                D_00386310[t->set] += 2;
            }
        } else {
            func_0060DC80(t, t->unkC85);
        }
    } else {
        func_0060DC80(t, t->unkC85);
    }
    t->unkB9E = t->act[1];
    func_00576690(t, 9);
}
/* As func_00577BC0, keeping step in unkB9E. */
void func_00577CA0(Thing *t, s32 step);
void func_00577CA0(Thing *t, s32 step) {
    u8 me;

    if (func_001AF510() == 1) {
        me = D_0048BF60.unk1D;
        if (me != func_001AF440(t->scenario)) {
            D_00386310[t->set] = D_006F7617[D_0048C01A[0] & 3][0];
            if (D_00386310[t->set] <= 0xFC) {
                D_00386310[t->set] += 2;
            }
        } else {
            func_0060DC80(t, t->unkC85);
        }
    } else {
        func_0060DC80(t, t->unkC85);
    }
    t->unkB9E = step;
    func_00576690(t, 9);
}



/* A motion of an enemy type as func_006030A0 reads it (6 bytes). */
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 frame;          /* 0x4 */
} ThingMotion6;

extern u8 *D_0030663C[];
typedef struct {
    u8 b[20];
} Rec20;

/* The room's record (D_0030663C: 8-byte keys a, b ending 0xFF, offset at +4) entry n (20 bytes),
   or NULL. */
u8 *func_00602EA0(u16 a, u16 b, u16 n);
#ifdef NON_MATCHING   /* 2 off: v0/v1 around the record address */
u8 *func_00602EA0(u16 a, u16 b, u16 n) {
    u8 *base = D_0030663C[0];
    u8 *p = base;

    goto test;
loop:
    if (p[0] == a && p[1] == b) {
        return (u8 *)(n * 20 + (s32)(base + *(u16 *)(p + 4)));
    }
    p += 8;
test:
    if (p[0] != 0xFF) {
        goto loop;
    }
    return NULL;
}
#endif


/* Starts motion on every layer of t that isn't held (0x1FF), blending by blend. */
void func_006030A0(Thing *t, s16 motion, u32 blend, f32 start);
void func_006030A0(Thing *t, s16 motion, u32 blend, f32 start) {
    s16 i;
    s16 *f;

    f = &((ThingMotion6 *)D_006F4B70[t->kind])[motion].frame;
    for (i = 0; i < t->anims->per; i++) {
        if (t->layers[i].unk10[0xB] == 0) {
            func_0055B6D0(t, (MotionSet *)t->anims, *f, i, start, blend);
            t->layers[i].frame = *f;
        }
    }
}

/* A work block as func_005E3A90 sees it. */
typedef struct {
    u8 unk0[0x40];
    u8 unk40;           /* 0x40 */
    u8 unk41[0x44 - 0x41];
    s16 unk44;          /* 0x44 */
    s16 unk46[3];       /* 0x46 */
    s16 unk4C[6];       /* 0x4C */
} WorkC;

extern WorkC *D_0023BEC0;

/* Clears the work block's flag (0x40) and counters (0x46-0x56). */
void func_005E3A90(void);
void func_005E3A90(void) {
    D_0023BEC0->unk4C[0] = D_0023BEC0->unk4C[1] = D_0023BEC0->unk4C[2] = D_0023BEC0->unk4C[3] =
        D_0023BEC0->unk4C[4] = D_0023BEC0->unk4C[5] = D_0023BEC0->unk46[0] =
            D_0023BEC0->unk46[1] = D_0023BEC0->unk46[2] = D_0023BEC0->unk40 = 0;
}

s32 func_005F2650(Thing *t);

/* Unless func_005F2650 takes over: action 1 with a step picked at random from step 0 (1 three
   times in eight, 2 once, 3 twice, else 0; kept in unkBA0), sub-step 10 after motions 4 and 5;
   func_005F0900 and unkC36 7. */
void func_005EFCC0(Thing *t);
void func_005EFCC0(Thing *t) {
    if (func_005F2650(t)) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 0) {
        switch (func_001ADEF0(1) & 7) {
        case 0:
        case 1:
        case 2:
            t->unkBA0 = 1;
            break;
        case 3:
            t->unkBA0 = 2;
            break;
        case 4:
        case 5:
            t->unkBA0 = 3;
            break;
        default:
            t->unkBA0 = 0;
            break;
        }
    } else {
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    if (t->unk520 == 4 || t->unk520 == 5) {
        t->act[2] = 10;
    }
    func_005F0900(t);
    t->unkC36 = 7;
}

void func_006050D0(Thing *t);
extern void *D_0023ACCC[];
extern void *D_0023ACD0[];
extern Vec4f **D_006F4CF4[];
void func_00659AE0(Thing *t);
void func_00659930(Thing *t);

/* Sets t up for its next state: its pointers and start point (D_006F4CF4) copied to unkC70,
   unk1AC and unk1BC, flags 0x20FFFF; func_00659AE0 when unkC30, else a fresh table
   (func_006050D0), 0xD24 6, func_00659930 and 0xD12 1. */
void func_00658520(Thing *t);
void func_00658520(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->unkC2E = 0;
    FIELD(t, u8, 0x115) |= 1;
    t->unk1A8 = D_0023ACCC[0];
    t->unk1D8 = D_0023ACD0[0];
    t->unkC70 = **D_006F4CF4[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    FIELD(t, u8, 0xD2B) = 0;
    if (t->unkC30 != 0) {
        func_00659AE0(t);
        return;
    }
    func_006050D0(t);
    FIELD(t, u8, 0xD24) = 6;
    func_00659930(t);
    FIELD(t, s16, 0xD12) = 1;
}

s32 func_0062C010(Thing *t);
void func_00629340(Thing *t);

/* Unless scenario 1's room 0x12 hands t to func_0062C010: action 1 with a random step from
   steps 0-3 (0, 1, 3, or mostly 2; kept in unkBA0), sub-step 10 after 1-5; func_00629340 and
   unkC36 7. */
void func_00628880(Thing *t);
void func_00628880(Thing *t) {
    if (D_00306590.unk1A == 1 && D_00306590.unk1C == 0x12 && (s8)func_0062C010(t)) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] >= 0 && t->act[1] < 4) {
        switch (func_001ADEF0(1) & 0xF) {
        case 0:
            t->unkBA0 = 0;
            break;
        case 1:
            t->unkBA0 = 1;
            break;
        case 2:
            t->unkBA0 = 3;
            break;
        default:
            t->unkBA0 = 2;
            break;
        }
    } else {
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    if (t->unkBE8[0] == 1 && t->unkBE8[1] == 5) {
        t->act[2] = 10;
    }
    func_00629340(t);
    t->unkC36 = 7;
}

u8 func_00602480(u8 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);
f32 func_00341860(f32 x);

extern u8 D_00476DD0[][0x10E0];
extern u8 D_003E8230[][0x1170];

/* t's target: enemy who & 0x7F (bit 0x80) or player who. */
void func_0060D780(Thing *t, u8 who);
void func_0060D780(Thing *t, u8 who) {
    t->unkC26 = who & ~0x80;
    if (who & 0x80) {
        t->unkC25 = 1;
        t->target = D_003E8230[t->unkC26 % 10];
    } else {
        t->unkC25 = 0;
        t->target = D_00476DD0[t->unkC26 & 3];
    }
}


/* t (re)plans its route in group (any, -1, with unkB9A): from the node at its feet (restart 0),
   or from its current node once it is within 50 of the route's point; a new route sounds 0x38. */
void func_0060E190(Thing *t, s32 restart, s8 group);
void func_0060E190(Thing *t, s32 restart, s8 group) {
    s32 g;
    f32 dx;
    f32 dz;

    if (t->unkB9A != 0) {
        g = -1;
    } else {
        g = group;
    }
    if (restart == 0) {
        t->unkC9B = flGetHierarchySI(t->pos, g);
        t->unkC9A = t->unkC9B;
        t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, g, t->rot[1]);
        if (t->unkC9B != 0xFF) {
            func_00576690(t, 0x38);
        }
    } else {
        dx = FIELD(t, f32, 0xC44) - t->pos[0];
        dz = FIELD(t, f32, 0xC4C) - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            t->unkC9A = t->unkC9B;
            t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, g, t->rot[1]);
            if (t->unkC9B != 0xFF && t->unkB9C != 1) {
                func_00576690(t, 0x38);
            }
        }
    }
}

s32 func_00602A20(f32 *out, f32 *a, f32 *b);
void func_006037B0(Thing *t, f32 *v, f32 *out);
void func_005ABBE0(f32 r, f32 *pos, Thing *t, s32 kind);
s32 func_00549860(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s32 func_005E6370(s32 hit);

/* t heads for its target: restart 0 routes there at once; otherwise every 4th call it looks
   (from 20 up) at the target and 55 ahead of itself. In sight, the target's place becomes its
   route point; out of sight (or blocked ahead), it routes there. Within 50 of the point it
   routes on. A new route sounds 0x38. */
void func_0060E2D0(Thing *t, s32 restart);
void func_0060E2D0(Thing *t, s32 restart) {
    s32 hit;
    f32 from[3];
    f32 to[3];
    f32 v[3];
    f32 off[3];
    Thing *p = t->target;
    u8 blocked;
    s32 ray;
    f32 dx;
    f32 dz;

    if (restart == 0) {
        t->unkC9D = 4;
        t->unkC39 = 0;
        t->unkC9B = func_00602A20((f32 *)t->unkC44, p->pos, t->pos);
        if (t->unkC9B == 0xFF) {
            return;
        }
        if (t->unkB9C == 1) {
            return;
        }
        func_00576690(t, 0x38);
        return;
    }
    if (--t->unkC9D <= 0) {
        t->unkC9D = 4;
        *(Vec3 *)from = *(Vec3 *)t->pos;
        *(Vec3 *)to = *(Vec3 *)p->pos;
        from[1] += 20.0f;
        to[1] += 20.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 55.0f;
        func_006037B0(t, v, off);
        v[0] = t->pos[0] + off[0];
        v[1] = t->pos[1] + off[1];
        v[2] = t->pos[2] + off[2];
        t->unkC9C = 0;
        func_005ABBE0(50.0f, v, t, 1);
        blocked = 0;
        ray = func_00549860(from, to, 0x20FFFF, 0, &hit);
        if (ray == 1) {
            if (func_005E6370(hit) != 2) {
                blocked = 1;
            }
        }
        if (blocked || t->unkC9C) {
            if (t->unkC39) {
                t->unkC39 = 0;
                t->unkC9B = func_00602A20((f32 *)t->unkC44, p->pos, t->pos);
                if (t->unkC9B == 0xFF) {
                    return;
                }
                func_00576690(t, 0x38);
            }
        } else if (t->unkC39 == 0) {
            t->unkC39 = 1;
            *(Vec3 *)t->unkC44 = *(Vec3 *)p->pos;
        } else {
            *(Vec3 *)t->unkC44 = *(Vec3 *)p->pos;
        }
    }
    if (t->unkC39 == 0) {
        dx = FIELD(t, f32, 0xC44) - t->pos[0];
        dz = FIELD(t, f32, 0xC4C) - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            t->unkC9B = func_00602A20((f32 *)t->unkC44, p->pos, t->pos);
            if (t->unkC9B != 0xFF && t->unkB9C != 1) {
                func_00576690(t, 0x38);
            }
        }
    }
}

void func_005E3C10(Thing *t, s16 *v);

/* Aims t's work block at its target when it has one near (under 2000) and ahead (within
   0x6000), else straight; starts it (0x44 = 8) when it isn't running; func_005E3C10. */
void func_005E3AF0(Thing *t, s32 aim);
void func_005E3AF0(Thing *t, s32 aim) {
    s16 v[4];
    void *p = t->target;
    s32 ok;

    if (aim != 0) {
        if (p == NULL || !(t->unkBD4 < 2000.0f) || t->unkBD8 > 0x5FFF || t->unkBD8 < -0x5FFF) {
            D_0023BEC0->unk40 = 0;
            ok = 0;
        } else {
            ok = 1;
        }
    } else {
        ok = 0;
    }
    if (ok) {
        D_0023BEC0->unk4C[3] = 0x1200;
        D_0023BEC0->unk4C[0] = 0x1200;
        D_0023BEC0->unk4C[4] = t->unkBD8;
        D_0023BEC0->unk4C[5] = 0;
    } else {
        D_0023BEC0->unk4C[3] = 0x1200;
        D_0023BEC0->unk4C[0] = 0x1200;
        D_0023BEC0->unk4C[4] = 0;
        D_0023BEC0->unk4C[5] = 0;
        D_0023BEC0->unk40 = 0;
    }
    if (D_0023BEC0->unk40 == 0) {
        D_0023BEC0->unk44 = 8;
        D_0023BEC0->unk40 = 1;
    }
    v[0] = D_0023BEC0->unk4C[3];
    v[1] = D_0023BEC0->unk4C[4];
    v[2] = D_0023BEC0->unk4C[5];
    func_005E3C10(t, v);
}

/* func_00678E60 from frame start, with fewer special blends. */
void func_00679280(Thing *t, s32 motion, s8 mode, f32 start);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 start) {
    f32 blend = 10.0f * (f32)D_0023BF7C;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 2) {
            if (t->act[1] == 10) {
                blend = 0.0f;
            }
        } else if (t->act[0] == 5 && cur == 0x5B && motion == 5) {
            blend = 10.0f;
        }
        switch (mode) {
        case 1:
            func_00578250(t, motion, 1, start, blend);
            break;
        default:
            func_00578150(t, motion, start, blend);
            break;
        }
    } else {
        func_0055C030(t, 1.0f);
    }
}

/* func_00678E60 without blending. */
void func_00679370(Thing *t, s32 motion, s8 mode) {
    f32 start = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (cur == 7 && motion == 5) {
            start = 62.0f;
        } else if (motion == 8 && t->unkC37) {
            start = 56.0f;
        }
        switch (mode) {
        case 1:
            func_00578250(t, motion, 1, start, 0.0f);
            break;
        default:
            func_00578150(t, motion, start, 0.0f);
            break;
        }
    } else {
        func_0055C030(t, 1.0f);
    }
}
/* Action 3: step 6 (kind 6), 8 (9), else by its 0x140 (0: 2, 1: 3, 2: func_00679510), with unkBA3. */
void func_00679700(Thing *t);
void func_00679700(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk4 == 6) {
        t->act[1] = 6;
        t->unkBA3 = 2;
    } else if (t->unk4 == 9) {
        t->act[1] = 8;
        t->unkBA3 = 1;
    } else {
        switch (FIELD(t, u8, 0x140)) {
        case 0:
            t->act[1] = 2;
            t->unkBA3 = 1;
            break;
        case 1:
            t->act[1] = 3;
            t->unkBA3 = 1;
            break;
        case 2:
            func_00679510(t);
            if (FIELD(t, u8, 0xB1F) == 0) {
                t->unkBA3 = 2;
            } else {
                t->unkBA3 = 1;
            }
            break;
        }
    }
}



void func_0061FBC0(Thing *t, f32 speed);
void func_00653870(Thing *t, f32 speed);
void func_0061F210(Thing *t, f32 speed);
void func_00692000(Thing *t, f32 speed);
void func_00601A10(Thing *t, f32 speed);
void func_006999A0(Thing *t, f32 speed);
void func_006A17B0(Thing *t, f32 speed);
void func_005E4850(Thing *t, f32 speed);
void func_0057EE30(Thing *t, f32 speed);
void func_0064B830(Thing *t, f32 speed);
void func_0068F0D0(Thing *t, f32 speed);
void func_005EAC60(Thing *t, f32 speed);
void func_005DA3C0(Thing *t, f32 speed);
void func_005E8620(Thing *t, f32 speed);
void func_0069BDC0(Thing *t, f32 speed);
void func_00690D40(Thing *t, f32 speed);
void func_0064B260(Thing *t, f32 speed);
void func_005F3950(Thing *t, f32 speed);
void func_0062C340(Thing *t, f32 speed);
void func_005AFDF0(Thing *t, f32 speed);
void func_006C5480(Thing *t, f32 speed);
void func_005EA8B0(Thing *t, f32 speed);
void func_006BAC70(Thing *t, f32 speed);

/* A visible thing's per-kind work for its motion advancing by speed (by its enemy type). */
void func_00578B30(Thing *t, f32 speed) {
    if (t->visible != 0) {
        switch (t->kind) {
        case 0x0:
            func_0061FBC0(t, speed);
            break;
        case 0x1:
            func_00653870(t, speed);
            break;
        case 0x2:
            func_0061F210(t, speed);
            break;
        case 0x4:
            func_00692000(t, speed);
            break;
        case 0x5:
            func_00601A10(t, speed);
            break;
        case 0x6:
            func_006999A0(t, speed);
            break;
        case 0x7:
            func_006A17B0(t, speed);
            break;
        case 0x9:
            func_005E4850(t, speed);
            break;
        case 0xA:
            func_0057EE30(t, speed);
            break;
        case 0x12:
            func_0064B830(t, speed);
            break;
        case 0x13:
            func_0068F0D0(t, speed);
            break;
        case 0x14:
            func_005EAC60(t, speed);
            break;
        case 0x16:
            func_005DA3C0(t, speed);
            break;
        case 0x17:
            func_005E8620(t, speed);
            break;
        case 0x1A:
            func_0069BDC0(t, speed);
            break;
        case 0x1B:
            func_00690D40(t, speed);
            break;
        case 0x1D:
            func_0064B260(t, speed);
            break;
        case 0x1E:
            func_005F3950(t, speed);
            break;
        case 0x24:
            func_0062C340(t, speed);
            break;
        case 0x29:
            func_005AFDF0(t, speed);
            break;
        case 0x2B:
            func_006C5480(t, speed);
            break;
        case 0x37:
            func_005EA8B0(t, speed);
            break;
        case 0x3B:
            func_006BAC70(t, speed);
            break;
        }
    }
}

/* Things done on frames of a thing's motions (func_00543460: whether this step of speed passes
   frame of layer 0). */
s32 func_00543460(Thing *t, s32 layer, f32 frame, f32 speed);
u16 func_001ADEF0(s32 n);
void func_001B79B0(Thing *t, s32 sound, s32 a);
void func_001B6FD0(f32 *pos, s32 sound);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void func_005524F0(Thing *t, f32 *m, f32 *pos, s16 *rot, s32 a, s32 b);
void func_005A9960(Thing *t, u8 sound, s32 a);
void func_00540260(Thing *t, u8 a);
extern f32 D_006F4D80[];        /* (a point in the thing's space) */

typedef struct {
    f32 m[16];
} ThingMat;

/* Sound (one of range from it) from the thing. */
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed) {
    if (func_00543460(t, 0, frame, speed)) {
        if (range > 1) {
            sound += (func_001ADEF0(1) & 0xFFFF) % range;
        }
        func_001B79B0(t, sound, 0);
    }
}

/* File 2's func_00578E40 also says whether the sound played. */
#ifdef VERSION_F2
#define PLAYED_T s32
#define PLAYED(v) return v
#else
#define PLAYED_T void
#define PLAYED(v)
#endif

/* Sound plus a variation from the thing: vary 1 alternates by the frame count's low bit, more picks
   one of vary at random. */
PLAYED_T func_00578E40(s32 frame, Thing *t, s32 sound, s32 vary, f32 speed);
PLAYED_T func_00578E40(s32 frame, Thing *t, s32 sound, s32 vary, f32 speed) {
    if (func_00543460(t, 0, frame, speed)) {
        switch (vary) {
        case 1:
            sound += D_0048BF60.unk18 & 1;
            break;
        case 0:
            break;
        default:
            sound += func_001ADEF0(1) % vary;
            break;
        }
        func_001B79B0(t, sound, 0);
        PLAYED(1);
    }
    PLAYED(0);
}

void func_001B7410(Thing *t, s8 kind);

/* A footstep on frame: its sound effect by kind (unless def 9), then step sound 9 (kind 4), 4
   (kind 2) or 2-3 at random. */
void func_006919A0(s32 frame, Thing *t, s32 kind, f32 speed);
void func_006919A0(s32 frame, Thing *t, s32 kind, f32 speed) {
    s32 sound;

    if (func_00543460(t, 0, frame, speed)) {
        if (t->def != 9) {
            if (kind == 4) {
                func_001B7410(t, 2);
            } else {
                func_001B7410(t, kind);
            }
        }
        if (kind == 4) {
            sound = 9;
        } else if (kind == 2) {
            sound = 4;
        } else {
            sound = (func_001ADEF0(1) & 1) + 2;
        }
        func_001B79B0(t, sound, 0);
    }
}

extern s8 D_0023A828[8];        /* x offsets the hit marks take in turn */
void func_005AEE40(u8 *at);
void func_005B95C0(u8 *at, f32 *size, s32 a);
void func_005B9670(Thing *t, s32 part, s32 a, f32 *size, s32 b, s32 c);

/* A hit effect on frame at part of t's model (its block + 0x30), by kind. */
void func_00578FA0(s32 frame, Thing *t, s32 kind, s32 unused, s32 part, f32 speed);
#ifdef NON_MATCHING   /* 51 off: the original recomputes part << 2 per case; registers */
void func_00578FA0(s32 frame, Thing *t, s32 kind, s32 unused, s32 part, f32 speed) {
    f32 size[3];
    u8 *b;

    if (func_00543460(t, 0, frame, speed)) {
        switch (kind) {
        case 0:
            func_005AEE40(((u8 **)t->model->unk820)[part] + 0x30);
            break;
        case 1:
            size[0] = 3.0f;
            size[1] = 3.0f;
            size[2] = 3.0f;
            func_005B95C0(((u8 **)t->model->unk820)[part] + 0x30, size, 0);
            break;
        case 2:
            size[0] = 3.0f;
            size[1] = 3.0f;
            size[2] = 3.0f;
            func_005B95C0(((u8 **)t->model->unk820)[part] + 0x30, size, 1);
            break;
        case 3:
            size[0] = 3.0f;
            size[1] = 3.0f;
            size[2] = 3.0f;
            func_005B9670(t, part, 0, size, 0, 1);
            break;
        case 4:
            size[0] = 2.0f;
            size[1] = 2.0f;
            size[2] = 2.0f;
            t->unkC37 &= 7;
            b = ((u8 **)t->model->unk820)[part];
            *(f32 *)(b + 0x30) = t->pos[0] + D_0023A828[t->unkC37];
            func_005B95C0(b + 0x30, size, 1);
            t->unkC37++;
            t->unkC37 &= 7;
            break;
        }
    }
}
#endif

s32 func_001B7730(Thing *t);

/* Sound on frame: sound2 when func_001B7730 says so, else sound; with alt, every other two frames
   the next one. */
void func_00578F00(s32 frame, Thing *t, s32 sound2, s32 sound, s32 alt, f32 speed);
void func_00578F00(s32 frame, Thing *t, s32 sound2, s32 sound, s32 alt, f32 speed) {
    if (func_00543460(t, 0, frame, speed)) {
        sound = func_001B7730(t) == 0 ? sound : sound2;
        if (alt && (D_0048BF60.unk18 & 2)) {
            sound++;
        }
        func_001B79B0(t, sound, 0);
    }
}

/* func_005524F0 at D_006F4D80 in the thing's space. */
void func_00579170(s32 frame, Thing *t, f32 speed) {
    f32 p[4];
    ThingMat m;

    if (func_00543460(t, 0, frame, speed)) {
        m = *(ThingMat *)t->mtx;
        flvecApplyMat33(p, D_006F4D80, m.m);
        p[0] += t->pos[0];
        p[1] += t->pos[1];
        p[2] += t->pos[2];
        func_005524F0(t, m.m, p, t->rot, 0, 0);
    }
}

/* Mode 0: voice sound (0x115 cleared), 1; mode 2: 0x115 bit 0. */
s32 func_00579240(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
s32 func_00579240(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed) {
    if (func_00543460(t, 0, frame, speed)) {
        switch (mode) {
        case 2:
            t->parts[0x21] |= 1;
            break;
        case 0:
            t->parts[0x21] = 0;
            func_005A9960(t, sound, 1);
            return 1;
        }
    }
    return 0;
}

void func_005792F0(s32 frame, Thing *t, f32 speed) {
    if (func_00543460(t, 0, frame, speed)) {
        func_00540260(t, FIELD(t, u8, 0xABB));
    }
}

/* Voice sound, unless in action 3 or 4. */
void func_00579340(s32 frame, Thing *t, s32 sound, f32 speed) {
    if (func_00543460(t, 0, frame, speed) && t->act[0] != 3 && t->act[0] != 4) {
        func_005A9960(t, sound, 1);
    }
}

/* Sound (one of range from it) at pos. */
void func_005793B0(s32 frame, Thing *t, f32 *pos, s32 sound, s32 range, f32 speed) {
    if (func_00543460(t, 0, frame, speed)) {
        if (range > 1) {
            sound += (func_001ADEF0(1) & 0xFFFF) % range;
        }
        func_001B6FD0(pos, sound);
    }
}
s32 func_00604000(Thing *t, s32 a);
s32 is_idle(void);

/* Where bone slot off of t's model is (its world translation). */
#define BONE(t, off) ((f32 *)(FIELD((t)->model, u8 *, off) + 0x30))

/* Kind 1's sounds (steps and the like) on frames of its motions; 0xD7D picks the other set. */
#ifdef NON_MATCHING   /* first draft: scheduling around the calls of case 0x85 and later */
void func_00653870(Thing *t, f32 speed) {
    s32 snd;
    s32 snd2;
    s32 snd1;
    s32 range;
    s32 n;

    if (FIELD(t, u8, 0xD7D) != 0) {
        snd2 = 0x10;
        snd = 0xF;
        snd1 = 0x10;
        range = 0;
    } else {
        snd = 0;
        snd2 = 4;
        snd1 = 9;
        range = 2;
    }
    switch (FIELD(t, u16, 0x1F2)) {
    case 0x64:
    case 0x65:
    case 0x66:
        if (func_00604000(t, 0xFA0) != 0 && !(func_001ADEF0(1) & 0xFFFF & 3)) {
            func_00578DB0(0, t, 0x48, 0x10, speed);
        }
        break;
    case 0x6E:
        func_00578DB0(0x10, t, snd, range, speed);
        func_00578DB0(0x7C, t, snd, range, speed);
        break;
    case 0x6F:
        func_00578DB0(0x62, t, snd, range, speed);
        func_00578DB0(0xA4, t, snd, range, speed);
        break;
    case 0x70:
        func_00578DB0(0xC, t, snd, range, speed);
        func_00578DB0(0x50, t, snd, range, speed);
        func_00578DB0(0x6E, t, snd, range, speed);
        break;
    case 0x71:
        if (t->act[0] == 5 && t->act[1] == 0x17) {
            break;
        }
        func_00578DB0(0x14, t, snd, range, speed);
        func_00578DB0(0x38, t, snd, range, speed);
        break;
    case 0x72:
        func_00578DB0(0x14, t, snd, range, speed);
        func_00578DB0(0x38, t, snd, range, speed);
        break;
    case 0x73:
        func_00578DB0(0x1C, t, snd, range, speed);
        func_00578DB0(0x32, t, snd, range, speed);
        break;
    case 0x74:
        func_00578DB0(0x52, t, 3, 0, speed);
        func_00578DB0(0xA6, t, 3, 0, speed);
        break;
    case 0x75:
        func_00578DB0(0x22, t, snd, range, speed);
        func_00578DB0(0x58, t, snd, range, speed);
        func_00578DB0(0xB8, t, snd, range, speed);
        func_00578DB0(0xEE, t, snd, range, speed);
        break;
    case 0x76:
        func_00578DB0(0x18, t, snd, range, speed);
        func_00578DB0(0x3E, t, snd, range, speed);
        func_00578DB0(0x62, t, snd, range, speed);
        func_00578DB0(0x84, t, snd, range, speed);
        break;
    case 0x77:
        func_00578DB0(0x16, t, snd, range, speed);
        func_00578DB0(0x4C, t, snd, range, speed);
        func_00578DB0(0x9C, t, snd, range, speed);
        break;
    case 0x78:
        func_00578DB0(0x1C, t, snd, range, speed);
        func_00578DB0(0x38, t, snd, range, speed);
        func_00578DB0(0x5E, t, snd, range, speed);
        break;
    case 0x79:
        func_00578DB0(0x7A, t, 3, 0, speed);
        func_00578DB0(0x90, t, 3, 0, speed);
        func_00578DB0(0xB6, t, 3, 0, speed);
        func_00578DB0(0xD4, t, 3, 0, speed);
        break;
    case 0x7A:
        func_00578DB0(0x38, t, snd, range, speed);
        func_00578DB0(0x68, t, snd, range, speed);
        break;
    case 0x7B:
        func_00578DB0(0x2C, t, snd, range, speed);
        func_00578DB0(0x58, t, snd, range, speed);
        break;
    case 0x7C:
        func_00578DB0(0x36, t, snd1, 0, speed);
        func_00578DB0(0x68, t, snd2, 0, speed);
        func_00578DB0(0x74, t, snd2, 0, speed);
        func_00578DB0(0xA0, t, snd2, 0, speed);
        break;
    case 0x82:
        if (t->act[0] == 1 && t->act[1] == 0x12) {
            func_00578DB0(0x12, t, 8, 0, speed);
        } else if (t->act[0] == 1 && t->act[1] == 0x1D) {
            func_00578DB0(0x12, t, 8, 0, speed);
        } else if (t->act[0] == 5 && t->act[1] == 0x18) {
            func_005793B0(0x12, t, BONE(t, 0x86C), 0x37, 2, speed);
        } else if (t->act[0] == 5 && (t->act[1] == 0x24 || t->act[1] == 0xB || t->act[1] == 0x1C)) {
            switch (t->unkBAC[6]) {
            case 1:
                func_005793B0(0x12, t, BONE(t, 0x86C), 0x37, 2, speed);
                break;
            case 2:
                func_005793B0(0x12, t, BONE(t, 0x86C), 0x8D, 2, speed);
                break;
            }
        }
        break;
    case 0x83:
        if (t->act[0] == 1 && t->act[1] == 0x12) {
            func_00578DB0(0x18, t, 8, 0, speed);
            func_00578DB0(0x5E, t, 8, 0, speed);
            func_00578DB0(0x82, t, 8, 0, speed);
            func_00579240(0x18, t, 0, 0x16, speed);
            func_00579240(0x1A, t, 2, 0, speed);
        } else if (t->act[0] == 1 && t->act[1] == 0x1D) {
            func_00578DB0(0x18, t, 8, 0, speed);
            func_00578DB0(0x5E, t, 8, 0, speed);
            func_00578DB0(0x82, t, 8, 0, speed);
            func_00579240(0x18, t, 0, 0x16, speed);
            func_00579240(0x1A, t, 2, 0, speed);
        } else if (t->act[0] == 5 && t->act[1] == 0x18) {
            func_005793B0(0x18, t, BONE(t, 0x86C), 0x37, 2, speed);
            func_005793B0(0x5E, t, BONE(t, 0x86C), 0x37, 2, speed);
            func_005793B0(0x82, t, BONE(t, 0x85C), 0x37, 2, speed);
        } else if (t->act[0] == 5 && (t->act[1] == 0x24 || t->act[1] == 0xB || t->act[1] == 0x1C)) {
            switch (t->unkBAC[6]) {
            case 1:
                func_005793B0(0x18, t, BONE(t, 0x86C), 0x37, 2, speed);
                func_005793B0(0x5E, t, BONE(t, 0x86C), 0x37, 2, speed);
                func_005793B0(0x82, t, BONE(t, 0x85C), 0x37, 2, speed);
                break;
            case 2:
                func_005793B0(0x18, t, BONE(t, 0x86C), 0x8D, 2, speed);
                func_005793B0(0x5E, t, BONE(t, 0x86C), 0x8D, 2, speed);
                func_005793B0(0x82, t, BONE(t, 0x85C), 0x8D, 2, speed);
                break;
            }
        } else {
            func_00579240(0x18, t, 0, 0x16, speed);
            func_00579240(0x1A, t, 2, 0, speed);
        }
        break;
    case 0x84:
        func_00578DB0(0x28, t, snd, range, speed);
        func_00578DB0(0x3C, t, snd, range, speed);
        break;
    case 0x85:
        func_00578DB0(0x20, t, snd, range, speed);
        func_00578DB0(0x48, t, snd, range, speed);
        func_00578DB0(0x6E, t, snd, range, speed);
        func_00578DB0(0xA2, t, snd, range, speed);
        func_00578DB0(4, t, 0x48, 0x10, speed);
        if (is_idle() == 1) {
            if (t->unkB9B & 1) {
                func_00579240(0x16, t, 0, 0x77, speed);
                func_00579240(0x1C, t, 2, 0, speed);
                func_00579240(0x32, t, 0, 0x78, speed);
                func_00579240(0x38, t, 2, 0, speed);
            } else {
                func_00579240(0x16, t, 0, 0x75, speed);
                func_00579240(0x1C, t, 2, 0, speed);
                func_00579240(0x32, t, 0, 0x76, speed);
                func_00579240(0x38, t, 2, 0, speed);
            }
        } else if (t->unkB9B & 1) {
            func_00579240(0x16, t, 0, 0x5C, speed);
            func_00579240(0x1C, t, 2, 0, speed);
            func_00579240(0x32, t, 0, 0x5D, speed);
            func_00579240(0x38, t, 2, 0, speed);
        } else {
            func_00579240(0x16, t, 0, 0x5A, speed);
            func_00579240(0x1C, t, 2, 0, speed);
            func_00579240(0x32, t, 0, 0x5B, speed);
            func_00579240(0x38, t, 2, 0, speed);
        }
        break;
    case 0x86:
        func_00578DB0(0x3A, t, snd, range, speed);
        func_00578DB0(0x56, t, snd, range, speed);
        func_00578DB0(4, t, 0x48, 0x10, speed);
        if (t->unkB9B & 1) {
            func_00579240(0xE, t, 0, 0x38, speed);
            func_00579240(0x16, t, 2, 0, speed);
        } else {
            func_00579240(0xE, t, 0, 0x29, speed);
            func_00579240(0x16, t, 2, 0, speed);
        }
        break;
    case 0x87:
        func_00578DB0(0x1C, t, snd, range, speed);
        func_00578DB0(0x40, t, snd, range, speed);
        func_00578DB0(0x56, t, snd, range, speed);
        func_00578DB0(0x92, t, snd, range, speed);
        func_00578DB0(0xBA, t, snd, range, speed);
        func_00578DB0(0xD2, t, snd, range, speed);
        func_00578DB0(0x10C, t, snd, range, speed);
        func_00578DB0(0x124, t, snd, range, speed);
        func_00578DB0(0x144, t, snd, range, speed);
        func_005792F0(0x88, t, speed);
        break;
    case 0x88:
        func_00578DB0(0x56, t, 3, 0, speed);
        func_00578DB0(0x66, t, 3, 0, speed);
        func_00578DB0(0x84, t, 3, 0, speed);
        func_00578DB0(0xAA, t, 3, 0, speed);
        func_00578DB0(0xCC, t, 3, 0, speed);
        break;
    case 0x8C:
        func_00578DB0(2, t, 5, 0, speed);
        func_00578DB0(0x80, t, snd, range, speed);
        func_00578DB0(0x9A, t, snd, range, speed);
        break;
    case 0x8D:
        func_00578DB0(2, t, 5, 0, speed);
        func_00578DB0(0xA4, t, snd, range, speed);
        func_00578DB0(0xB8, t, snd, range, speed);
        break;
    case 0x8E:
        func_00578DB0(2, t, 5, 0, speed);
        func_00578DB0(0x6E, t, snd, range, speed);
        func_00578DB0(0x106, t, snd, range, speed);
        break;
    case 0x8F:
        func_00578DB0(2, t, 5, 0, speed);
        func_00578DB0(0xA2, t, snd, range, speed);
        func_00578DB0(0xD8, t, snd, range, speed);
        func_00578DB0(0xE6, t, snd, range, speed);
        break;
    case 0x90:
        func_00578DB0(2, t, 5, 0, speed);
        func_00578DB0(0x56, t, snd, range, speed);
        func_00578DB0(0x78, t, snd, range, speed);
        break;
    case 0x91:
        func_00578DB0(2, t, 5, 0, speed);
        func_00578DB0(0xA0, t, snd, range, speed);
        break;
    case 0x92:
        func_00578DB0(0x12, t, snd, range, speed);
        func_00578DB0(0x2C, t, snd, range, speed);
        func_00578DB0(0x48, t, snd1, 0, speed);
        func_00578DB0(0x82, t, snd2, 0, speed);
        func_00578DB0(0x9E, t, snd2, 0, speed);
        break;
    case 0xC8:
        func_00578DB0(5, t, 6, 0, speed);
        func_00579170(0x32, t, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
    case 0x12F:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
    case 0x134:
    case 0x135:
    case 0x136:
    case 0x137:
    case 0x138:
    case 0x139:
        func_00578DB0(2, t, 0x38, 8, speed);
        break;
    case 0x13A:
        func_00578DB0(2, t, 0x38, 8, speed);
        func_00578DB0(0x10, t, snd, range, speed);
        func_00578DB0(0x2A, t, snd, range, speed);
        func_00578DB0(0x3A, t, 3, 0, speed);
        func_00578DB0(0x7A, t, snd, range, speed);
        break;
    case 0x13B:
        func_00578DB0(2, t, 0x38, 8, speed);
        func_00578DB0(0x20, t, snd, range, speed);
        func_00578DB0(0x36, t, snd, range, speed);
        func_00578DB0(0x68, t, snd, range, speed);
        break;
    case 0x13C:
        if (t->act[0] == 2 && t->act[1] == 0xA) {
            break;
        }
        if (t->act[0] == 5 && t->act[1] == 0x20) {
            break;
        }
        func_00578DB0(2, t, 0x40, 8, speed);
        func_00578DB0(0x32, t, snd2, 0, speed);
        break;
    case 0x13D:
        func_00578DB0(2, t, 0x40, 8, speed);
        func_00578DB0(0x40, t, snd2, 0, speed);
        func_00578DB0(0x4A, t, snd2, 0, speed);
        break;
    case 0x13E:
        func_00578DB0(2, t, 0x38, 8, speed);
        func_00578DB0(0x32, t, snd2, 0, speed);
        func_00578DB0(0x92, t, snd2, 0, speed);
        break;
    case 0x13F:
        func_00578DB0(2, t, 0x38, 8, speed);
        func_00578DB0(0x34, t, snd1, 0, speed);
        func_00578DB0(0x6C, t, snd2, 0, speed);
        func_00578DB0(0x86, t, snd2, 0, speed);
        break;
    case 0x140:
        func_00578DB0(2, t, 0x40, 8, speed);
        func_00578DB0(0x26, t, 3, 0, speed);
        func_00578DB0(0x42, t, 3, 0, speed);
        func_00578DB0(0x58, t, 3, 0, speed);
        func_00578DB0(0x8A, t, snd2, 0, speed);
        func_00578DB0(0x92, t, snd2, 0, speed);
        break;
    case 0x141:
        func_00578DB0(2, t, 0x40, 8, speed);
        func_00578DB0(0x18, t, 3, 0, speed);
        func_00578DB0(0x2E, t, 3, 0, speed);
        func_00578DB0(0x6A, t, snd2, 0, speed);
        func_00578DB0(0x84, t, snd2, 0, speed);
        break;
    case 0x142:
        func_00578DB0(2, t, 0x40, 8, speed);
        func_00578DB0(0x2A, t, snd2, 0, speed);
        func_00578DB0(0x42, t, snd2, 0, speed);
        break;
    case 0x143:
    case 0x144:
        func_00578DB0(0x22, t, snd1, 0, speed);
        func_00578DB0(0x50, t, snd2, 0, speed);
        break;
    case 0x14B:
        func_00578DB0(0x30, t, snd2, 0, speed);
        break;
    case 0x14F:
        func_00578DB0(0x15, t, snd, range, speed);
        break;
    case 0x150:
        func_00578DB0(0x12, t, snd, range, speed);
        func_00578DB0(0x5A, t, snd2, 0, speed);
        func_00578DB0(0x6E, t, snd2, 0, speed);
        break;
    case 0x151:
        func_00578DB0(0x38, t, snd, range, speed);
        func_00578DB0(0x46, t, snd, range, speed);
        break;
    case 0x152:
        func_00578DB0(0x46, t, snd2, 0, speed);
        func_00578DB0(0x56, t, snd2, 0, speed);
        break;
    case 0x153:
        func_00578DB0(0x24, t, snd2, 0, speed);
        func_00578DB0(0x68, t, snd2, 0, speed);
        func_00578DB0(0x72, t, snd2, 0, speed);
        func_00578DB0(0x80, t, snd2, 0, speed);
        break;
    case 0x154:
        func_00578DB0(0x22, t, snd2, 0, speed);
        func_00578DB0(0x7C, t, snd2, 0, speed);
        break;
    case 0x155:
        func_00578DB0(2, t, 0x12, 0, speed);
        break;
    case 0x156:
        func_00578DB0(0x16, t, 0x12, 0, speed);
        func_00578DB0(0x52, t, 0x12, 0, speed);
        break;
    case 0x157:
        func_00578DB0(0x22, t, 0x40, 8, speed);
        break;
    case 0x158:
        func_00578DB0(0x14, t, 0x12, 0, speed);
        func_00578DB0(0x50, t, 0x12, 0, speed);
        break;
    case 0x159:
        func_00578DB0(0x20, t, snd, range, speed);
        func_00578DB0(0x3A, t, snd, range, speed);
        func_00578DB0(0x52, t, snd, range, speed);
        func_00578DB0(0x70, t, snd, range, speed);
        break;
    case 0x15A:
        func_00578DB0(0x16, t, snd, range, speed);
        func_00578DB0(0x24, t, snd, range, speed);
        func_00578DB0(0x3A, t, snd, range, speed);
        func_00578DB0(0x4A, t, snd, range, speed);
        func_00578DB0(0xD0, t, snd, range, speed);
        break;
    case 0x190:
        func_00578DB0(0x40, t, snd2, 0, speed);
        func_00578DB0(0x4E, t, snd2, 0, speed);
        break;
    case 0x191:
        func_00578DB0(0xC, t, snd, range, speed);
        func_00578DB0(0x14, t, snd, range, speed);
        break;
    case 0x193:
        func_00578DB0(0x12, t, snd, range, speed);
        func_00578DB0(0x2C, t, snd, range, speed);
        func_00578DB0(0x4A, t, snd, range, speed);
        break;
    case 0x194:
        func_00578DB0(0xD0, t, snd, range, speed);
        func_00578DB0(0xF0, t, snd, range, speed);
        func_00578DB0(0x108, t, snd, range, speed);
        break;
    case 0x196:
        func_00578DB0(0x5A, t, snd1, 0, speed);
        break;
    case 0x197:
        func_00578DB0(0x66, t, snd, range, speed);
        func_00578DB0(0x80, t, snd, range, speed);
        func_00578DB0(0x90, t, snd, range, speed);
        func_00578DB0(0xAE, t, snd, range, speed);
        func_00578DB0(0x100, t, snd, range, speed);
        break;
    case 0x198:
        func_00578DB0(0x70, t, snd, range, speed);
        func_00578DB0(0x98, t, snd, range, speed);
        func_00578DB0(0xB4, t, snd, range, speed);
        func_00578DB0(0xC6, t, snd, range, speed);
        break;
    case 0x199:
        func_00578DB0(0x3E, t, 0x30, 0, speed);
        break;
    case 0x19B:
        func_00578DB0(0x30, t, snd, range, speed);
        func_00578DB0(0x46, t, snd, range, speed);
        func_00578DB0(0x70, t, snd, range, speed);
        func_00578DB0(0x92, t, snd, range, speed);
        func_00578DB0(0xAC, t, snd, range, speed);
        break;
    case 0x19C:
        func_00578DB0(0x16, t, snd, range, speed);
        func_00578DB0(0x20, t, snd, range, speed);
        break;
    case 0x19D:
        func_00578DB0(0x1C, t, snd, range, speed);
        func_00578DB0(0x36, t, snd, range, speed);
        func_00578DB0(0x4C, t, snd, range, speed);
        func_00578DB0(2, t, 0x48, 0x10, speed);
        if (t->unk4 != 6) {
            if (is_idle() == 1) {
                n = (t->unkB9B & 1) ? 0x73 : 0x71;
            } else {
                n = (t->unkB9B & 1) ? 0x56 : 1;
            }
            func_00579340(0xA, t, n, speed);
        }
        break;
    case 0x19F:
        func_00578DB0(0x40, t, snd, range, speed);
        func_00578DB0(0x5A, t, snd, range, speed);
        func_00578DB0(0xBE, t, snd, range, speed);
        break;
    case 0x1A0:
        func_00578DB0(0x92, t, snd, range, speed);
        func_00578DB0(0xB8, t, snd, range, speed);
        func_00578DB0(0xE0, t, snd, range, speed);
        break;
    case 0x1A1:
        func_00578DB0(0x66, t, snd, range, speed);
        func_00578DB0(0x7C, t, snd, range, speed);
        func_00578DB0(0xA2, t, snd1, 0, speed);
        break;
    case 0x1A2:
        func_00578DB0(0x24, t, 3, 0, speed);
        func_00578DB0(0x5C, t, 3, 0, speed);
        break;
    case 0x1A3:
        if (is_idle() == 1) {
            n = (t->unkB9B & 1) ? 0x74 : 0x72;
        } else {
            n = (t->unkB9B & 1) ? 0x57 : 2;
        }
        func_00579340(0x13, t, n, speed);
        break;
    case 0x1A6:
        func_00578DB0(0x3E, t, 0xC, 0, speed);
        break;
    case 0x1A7:
        func_00578DB0(0x4C, t, snd2, 0, speed);
        break;
    case 0x1C2:
        func_00579240(4, t, 0, 0x28, speed);
        func_00579240(2, t, 2, 0, speed);
        break;
    case 0x1C4:
        func_00578DB0(2, t, 0x48, 0x10, speed);
        break;
    case 0x1C5:
        func_00578DB0(0x16, t, 0x30, 0, speed);
        break;
    case 0x1F4:
        func_00578DB0(0x18, t, 0x30, 0, speed);
        break;
    case 0x1F5:
        func_00578DB0(0x28, t, 0x30, 0, speed);
        break;
    case 0x1F6:
        func_00578DB0(0x22, t, 0x30, 0, speed);
        break;
    case 0x1F7:
        func_00578DB0(0x16, t, 0x30, 0, speed);
        break;
    case 0x1FA:
        func_00578DB0(0x1A, t, 0x31, 0, speed);
        break;
    case 0x1FB:
        func_00578DB0(0x1A, t, 0x31, 0, speed);
        break;
    case 0x1FC:
        func_00578DB0(0xE, t, 0x30, 0, speed);
        break;
    }
}
#endif

/* After an action starts: 60 frames' wait (unkE) when action 1 step 0 follows action 2 step 0; a
   random sub-step (0 to 2) for action 3 step 0. */
void func_005807F0(Thing *t) {
    t->unkE = 0;
    if (t->act[0] == 1 && t->act[1] == 0 && t->unkBE8[0] == 2 && t->unkBE8[1] == 0) {
        t->unkE = 60 / D_0023BF7C;
    }
    if (t->act[0] == 3 && t->act[1] == 0) {
        t->act[3] = func_001ADEF0(1) % 3;
    }
}

/* Starts action 1 at a random step (0 to 2, kept in unkBA0) with func_005B7E40 and unkC36 1. */
void func_005B7AF0(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    t->unkBA0 = func_001ADEF0(1) % 3;
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_005B7E40(t);
    t->unkC36 = 1;
}

extern u8 D_006F75E0[4][8][8];  /* per difficulty and kind: timers to pick from */

/* Sets t's set's timer (D_00386310) to a random one of the 8 for kind. */
void func_0060DC80(Thing *t, u8 kind) {
    u8 r = func_001ADEF0(1) & 7;

    D_00386310[t->set] = D_006F75E0[D_0048C01A[0] & 3][kind][r];
}

/* Counts t's unkC40 down by its speed (unk4E4); at 0 the speed is cleared and act[2] becomes
   step. */
void func_005579C0(Thing *t, s32 step) {
    t->unkC40 -= flAbs(t->unk4E4[0]);
    if (t->unkC40 <= 0.0f) {
        t->act[2] = step;
        t->unk4E4[0] = 0.0f;
        t->unk4E4[1] = 0.0f;
        t->unk4E4[2] = 0.0f;
    }
}

/* Starts t falling to a floor h below with speed v: unkE gets the frames it takes at gravity
   2 * step (v + sqrt(v * v + 2 * step * h), over step), unkD0 the step. */
void func_005B85F0(Thing *t, f32 h, f32 v) {
    f32 step = D_0023BF7C;

    FIELD(t, f32, 0xD04) = v;
    t->unkD0 = step;
    t->unkE = (v + func_00341860(v * v + 2.0f * step * h)) / step;
}

#include "effect.h"

extern s32 D_006D81E0[][2];     /* per kind: the effect and its update function */
extern u8 D_006DE480[];         /* per effect: its mask */

/* effects.c defines func_00620DB0 with an s16 id; this file's callers pass the table's word as it
   is. */
Obj250L *func_00620DB0(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
void func_005BA250(Obj250L *e);

/* Makes effect kind of D_006D81E0 at pos, on t's matrix when t is given; owned by t. */
Obj250L *func_005B97D0(Thing *t, s32 kind, f32 *pos);
#ifdef NON_MATCHING   /* the two table words' addresses are computed one after the other in the original (12 off) */
Obj250L *func_005B97D0(Thing *t, s32 kind, f32 *pos) {
    s32 id = D_006D81E0[kind][0];
    void *update = (void *)D_006D81E0[kind][1];
    Mat44 *m;
    Obj250L *e;

    m = NULL;
    if (t != NULL) {
        m = (Mat44 *)t->mtx;
    }
    e = func_00620DB0(m, pos, D_006DE480[id], id, 0, 0x1A193, update);
    if (e != NULL) {
        e->unk4 = kind;
        e->unk50.m[3][2] = 0.0f;
        e->unk50.m[3][1] = 0.0f;
        e->unk50.m[3][0] = 0.0f;
        e->unk50.m[3][3] = 1.0f;
        e->unk23E = 0;
        e->owner = (DrawObjFull *)t;
        func_005BA250(e);
    }
    return e;
}
#endif

f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);

/* Makes effect kind on the floor under pos when that floor is of kind 0x81; scale (when given)
   becomes its velocity, with flag 4. */
void func_005B95C0(u8 *pos, f32 *scale, s32 kind) {
    Vec3 p;
    u8 floor;
    Obj250L *e;

    p = *(Vec3 *)pos;
    p.y = func_005E5B40(&p.x, &floor, 0x81);
    if (floor == 0x81) {
        e = func_005B97D0(NULL, kind, &p.x);
        if (scale != NULL) {
            *(Vec3 *)e->unkB4 = *(Vec3 *)scale;
            e->unk23E |= 4;
        }
    }
}

/* Starts action 1 with func_0057D780 and unkC36 1: from action 1 step 0, step 1 with a 7 in 10
   chance when unk188 is set, 9 in 10 otherwise; step 0 in every other case. */
void func_0057D240(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 0) {
        if (FIELD(t, u8, 0x188) != 0) {
            if (func_001ADEF0(1) % 10 < 3) {
                t->unkBA0 = 0;
            } else {
                t->unkBA0 = 1;
            }
        } else {
            if (func_001ADEF0(1) % 10 <= 0) {
                t->unkBA0 = 0;
            } else {
                t->unkBA0 = 1;
            }
        }
    } else {
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_0057D780(t);
    t->unkC36 = 1;
}

/* Picks t's next action by unkBA3: 0 gives action 4 (step 0 when unk140 is 2, else 5 when dead
   and 3 when alive); 1 and 2 give action 3 with that step. */
void func_0069F9A0(Thing *t) {
    switch (t->unkBA3) {
    case 0:
        if (FIELD(t, u8, 0x140) == 2) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else {
            t->act[0] = 4;
            if (t->hp <= 0) {
                t->act[1] = 5;
            } else {
                t->act[1] = 3;
            }
        }
        break;
    case 1:
        t->act[0] = 3;
        t->act[1] = 1;
        break;
    case 2:
        t->act[0] = 3;
        t->act[1] = 2;
        break;
    }
}

u8 func_005B84A0(Thing *t);

/* Whether func_00604000 (range 250) or func_005B84A0 says yes for t; both are always asked. */
u8 func_005B8450(Thing *t) {
    u8 a = func_00604000(t, 0xFA);
    u8 b = func_005B84A0(t);

    return a || b;
}

/* Turns t toward the point `to` by at most step. */
void func_005E4210(Thing *t, f32 *to, s16 step) {
    s16 d = func_00346C50(t->pos, to) - t->rot[1];

    if (d <= step && d >= -step) {
        t->rot[1] += d;
    } else if (d > 0) {
        t->rot[1] += step;
    } else {
        t->rot[1] -= step;
    }
}

void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);

/* Whether t's two first layers hold the same motion, or (after starting `motion` at layer 0's
   frame, blend 10) layer 1 has not passed its unk4 yet: 0 only while it has. */
s32 func_006567C0(Thing *t, s32 motion) {
    if ((u16)t->layers[0].frame == (u16)t->layers[1].frame) {
        return 1;
    }
    if (!(t->layers[1].unk0 < FIELD(t, f32, 0x208))) {
        func_00658760(t, motion, 0, t->layers[0].unk0, 10.0f);
        return 1;
    }
    return 0;
}

extern f32 D_006FC1E8[];
void func_00699580(Thing *t, s16 a);

/* func_00699580 with the direction to turn to: toward the point D_006FC1E8 when unk4 is 1, else
   toward the target (unkBD8). */
void func_006995E0(Thing *t) {
    s16 a;

    if (t->unk4 == 1) {
        a = func_00346C50(t->pos, D_006FC1E8) - t->rot[1];
    } else {
        a = t->unkBD8;
    }
    func_00699580(t, a);
}

/* Starts action 4, step 0. */
void func_006BC010(Thing *t) {
    t->act[0] = 4;
    t->act[1] = 0;
    t->act[2] = 0;
}

void func_005805D0(Thing *t);

/* A hit thing: dead (hp at or below 0, set to 0) starts action 4, step 0; alive goes on with
   func_005805D0. */
void func_00580750(Thing *t) {
    if (t->hp <= 0) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        func_005807A0(t, 4, 0);
    } else {
        func_005805D0(t);
    }
}

/* Starts action 1, step 3 with func_005E4000 and unkC36 1. */
void func_005E3980(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    t->act[0] = 1;
    t->act[1] = 3;
    func_005E4000(t);
    t->unkC36 = 1;
}

/* Clears unkD33 and the six words from unkD36. */
void func_005F3060(Thing *t) {
    FIELD(t, s16, 0xD3A) = FIELD(t, s16, 0xD3C) = FIELD(t, s16, 0xD3E) = FIELD(t, s16, 0xD40) =
        FIELD(t, s16, 0xD36) = FIELD(t, s16, 0xD38) = FIELD(t, u8, 0xD33) = 0;
}

s32 func_00605BB0(Thing *t, u8 a);

/* func_00677260 when func_00605BB0 says so for unkD55; else action 1 (step 0x19 with unk4 at 9,
   else 0). */
void func_00678100(Thing *t) {
    if (func_00605BB0(t, t->unkD55)) {
        func_00677260(t);
    } else if (t->unk4 == 9) {
        func_00678180(t, 1, 0x19);
    } else {
        func_00678180(t, 1, 0);
    }
}

/* Brings both pushes' v back toward 0 by 200: up (from below) when unkD45 is 1, else down. */
void func_00679CE0(Thing *t) {
    if (t->unkD45 == 1) {
        t->pushA.v += 200;
        if (t->pushA.v > 0) {
            t->pushA.v = 0;
        }
        t->pushB.v += 200;
        if (t->pushB.v > 0) {
            t->pushB.v = 0;
        }
    } else {
        t->pushA.v -= 200;
        if (t->pushA.v < 0) {
            t->pushA.v = 0;
        }
        t->pushB.v -= 200;
        if (t->pushB.v < 0) {
            t->pushB.v = 0;
        }
    }
}

s16 func_006034E0(s16 v, s16 lim);

/* Turns t by a (at most 0xCCD a call) unless a is within 0x38E either way. */
void func_00699580(Thing *t, s16 a) {
    if (a >= 0x38F || a < -0x38E) {
        t->rot[1] += func_006034E0(a, 0xCCD);
    }
}

/* Starts action 3 at the step unkBA3 picks: 9, 7, 10 (case 2 stores 8 and runs on into case
   3's 10) or 10. */
void func_00697EA0(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->unkBA3) {
    case 0:
        t->act[1] = 9;
        break;
    case 1:
        t->act[1] = 7;
        break;
    case 2:
        t->act[1] = 8;
    case 3:
        t->act[1] = 10;
        break;
    }
}

void func_006A11E0(Thing *t, s32 motion, f32 start);

/* Starts motion 1 (k 1 or 4) or 0 from its start, then func_0055C4E0. */
void func_006A13A0(Thing *t, s8 k) {
    switch (k) {
    case 1:
    case 4:
        func_006A11E0(t, 1, 0.0f);
        break;
    default:
        func_006A11E0(t, 0, 0.0f);
        break;
    }
    func_0055C4E0(t);
}

/* Starts action 3, at step 0 when unk140 is 0 to 2 (returns 1); otherwise the step stays. */
s32 func_006BBFC0(Thing *t) {
    s32 r = 0;

    t->act[0] = 3;
    switch (FIELD(t, u8, 0x140)) {
    case 0:
    case 1:
    case 2:
        t->act[1] = 0;
        r = 1;
        break;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return r;
}

extern s16 D_0023B3D0[4];       /* waits to pick from, in 60ths */

/* Unless func_0060EF30 says so, starts action 5 with a random one of D_0023B3D0's waits. */
s32 func_006D4380(Thing *t) {
    if ((u8)func_0060EF30(t) == 0) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->unkE = D_0023B3D0[func_001ADEF0(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
        return 1;
    }
    return 0;
}

extern f32 D_0070E4C0[4];

/* Keeps the height of a thing of kind 0 to 3 in D_0070E4C0. */
void func_005B93A0(Thing *t) {
    if (t->kind < 4) {
        D_0070E4C0[t->kind] = t->pos[1];
    }
}

extern u16 D_006D7330[][0x50];

/* Gives each part of t's model (0x24, or 0x49 with unk54D at 1) its word from D_006D7330. */
void func_005A1730(Thing *t) {
    u32 i;
    u32 n = 0x24;
    void **parts;
    void *p;

    if (t->unk54D == 1) {
        n = 0x49;
    }
    parts = (void **)((u8 *)t->model + 0x820);
    for (i = 0; i < n; i++) {
        p = parts[i];
        if (p != NULL) {
            FIELD(p, u16, 0xC6) = D_006D7330[t->unk54D][i];
        }
    }
}

/* The same as func_005B85F0. */
void func_005DDCD0(Thing *t, f32 h, f32 v) {
    f32 step = D_0023BF7C;

    FIELD(t, f32, 0xD04) = v;
    t->unkD0 = step;
    t->unkE = (v + func_00341860(v * v + 2.0f * step * h)) / step;
}

/* The same, keeping v in unkAC. */
void func_0062B9F0(Thing *t, f32 h, f32 v) {
    f32 step = D_0023BF7C;

    FIELD(t, f32, 0xAC) = v;
    t->unkD0 = step;
    t->unkE = (v + func_00341860(v * v + 2.0f * step * h)) / step;
}

/* Starts action 3: step 7 (unkBA3 1) when unkBA5 is set; else by unk140, step 5, 6 or 2, with
   unkBA3 2 when unkB1F is clear in the last two. */
void func_005E3620(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBA5 != 0) {
        t->act[1] = 7;
        t->unkBA3 = 1;
    } else {
        switch (FIELD(t, u8, 0x140)) {
        case 0:
            t->act[1] = 5;
            t->unkBA3 = 1;
            break;
        case 1:
            t->act[1] = 6;
            if (FIELD(t, u8, 0xB1F) == 0) {
                t->unkBA3 = 2;
            } else {
                t->unkBA3 = 1;
            }
            break;
        case 2:
            t->act[1] = 2;
            if (FIELD(t, u8, 0xB1F) == 0) {
                t->unkBA3 = 2;
            } else {
                t->unkBA3 = 1;
            }
            break;
        }
    }
}

/* Clears unkD01 and the four words from unkD04. */
void func_005D98C0(Thing *t) {
    FIELD(t, s16, 0xD08) = FIELD(t, s16, 0xD0A) = FIELD(t, s16, 0xD04) = FIELD(t, s16, 0xD06) =
        FIELD(t, u8, 0xD01) = 0;
}

void *func_001A0320(s32 handle);

/* Clears the word at 0xC6 of the model parts that motion n (set n / 100, number n % 100 of
   t's motion file) lists. */
void func_005A1680(Thing *t, s16 n) {
    u8 *m = t->motions[0];
    s32 k = ((n / 100) * 200 + (n % 100) * m[1] - m[0]) * 2;
    void *r = func_001A0320(FIELD(k + (s32)m, u16, 4));
    u32 i;
    void **parts = (void **)((u8 *)t->model + 0x820);

    for (i = 0; i < FIELD(r, s16, 0x2); i++) {
        FIELD(parts[i], s16, 0xC6) = 0;
    }
}

void func_005D8D50(Thing *t, s32 motion, f32 start);

/* Starts the turn toward the target: motion 0xF (target on the negative side) or 0xE from frame
   12, with the angle to turn kept in unk9A. */
void func_005DA290(Thing *t) {
    FIELD(t, s16, 0x9A) = t->unkBD8;
    if (t->unkBD8 < 0) {
        func_005D8D50(t, 0xF, 12.0f);
    } else {
        func_005D8D50(t, 0xE, 12.0f);
    }
}

/* Starts a turn in place toward the target's side: motion 0xA or 9, turning 0x139 a game frame
   (unk9A). */
void func_005DA220(Thing *t) {
    if (t->unkBD8 < 0) {
        func_005D8D50(t, 0xA, 0.0f);
        FIELD(t, s16, 0x9A) = D_0023BF7C * -0x139;
    } else {
        func_005D8D50(t, 9, 0.0f);
        FIELD(t, s16, 0x9A) = D_0023BF7C * 0x139;
    }
    func_0055C4E0(t);
}

void func_005DD5C0(Thing *t, s32 act, s32 step);

/* From step 0 or 4: action 4 at step 2 or 6 for a dead thing, 1 or 5 for a live one. */
void func_005DD530(Thing *t) {
    if (t->hp <= 0) {
        if (t->act[1] == 0) {
            func_005DD5C0(t, 4, 2);
        } else if (t->act[1] == 4) {
            func_005DD5C0(t, 4, 6);
        }
    } else {
        if (t->act[1] == 0) {
            func_005DD5C0(t, 4, 1);
        } else if (t->act[1] == 4) {
            func_005DD5C0(t, 4, 5);
        }
    }
}

void func_005F06E0(Thing *t, s32 act, s32 step);
void func_005F0440(Thing *t);

/* A hit thing: dead, or with unkC2E at 1000, starts action 4 step 4; in motion 0x21 action 1
   step 0xD; otherwise func_005F0440. */
void func_005F05D0(Thing *t) {
    if (t->hp <= 0 || t->unkC2E >= 1000) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        func_005F06E0(t, 4, 4);
    } else if (t->unk520 == 0x21) {
        func_005F06E0(t, 1, 0xD);
    } else {
        func_005F0440(t);
    }
}

s32 func_001AF440(u16 room);

/* Whether t may act: unkC36 clear and, online, our player the one who runs its scenario slot. */
s32 func_00655FD0(Thing *t) {
    s32 who;

    if ((u8)t->unkC36 != 0) {
        return 0;
    }
    if (func_001AF510() == 1) {
        who = func_001AF440(t->scenario);
        if (D_0048BF60.unk1D != who) {
            return 0;
        }
    }
    return 1;
}

/* Starts motion 8 (k 2, 6, 10 or 0x10), 9 (k 7 or 0xB) or 0, then func_0055C4E0. */
void func_0062BD10(Thing *t, s8 k) {
    switch (k) {
    case 2:
    case 6:
    case 10:
    case 0x10:
        func_0062BAA0(t, 8);
        break;
    case 7:
    case 0xB:
        func_0062BAA0(t, 9);
        break;
    default:
        func_0062BAA0(t, 0);
        break;
    }
    func_0055C4E0(t);
}

/* Whether t is in action 3 at step 2, 3, 4, 6 or 8. */
s32 func_0067A5E0(Thing *t) {
    if (t->act[0] != 3) {
        return 0;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 3) {
        return 1;
    }
    if (t->act[1] == 4) {
        return 1;
    }
    if (t->act[1] == 6) {
        return 1;
    }
    return t->act[1] == 8;
}

void func_0055BC70(Thing *t, s32 motion, f32 start, f32 blend);

/* Keeps t in motion: starts it (blend 10, the old one noted in unk520) when layer 0 holds
   another, else advances the motion a frame. */
void func_00691FB0(Thing *t, s32 motion) {
    if (motion != (u16)t->layers[0].frame) {
        t->unk520 = (u16)t->layers[0].frame;
        func_0055BC70(t, motion, 0.0f, 10.0f);
    } else {
        func_0055C030(t, 1.0f);
    }
}

extern void (*D_0023B078[2])(Thing *t);

/* For a thing with a target: the old action kept, sub-steps cleared, then its unk4's function
   of D_0023B078. */
void func_006975F0(Thing *t) {
    if (t->target != NULL) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        D_0023B078[t->unk4](t);
    }
}

/* Starts action 1 at step 0xE (unk4 at 1) or 4. */
void func_00699540(Thing *t) {
    if (t->unk4 == 1) {
        func_00697930(t, 1, 0xE);
    } else {
        func_00697930(t, 1, 4);
    }
}

/* Picks t's next action: dead, func_0069F9A0; alive with unk140 at 2, by unkBA3 (0 action 4
   step 0; 1 and 2 action 3 with that step); otherwise action 3 step 0. */
void func_0069FA30(Thing *t) {
    if (t->hp <= 0) {
        func_0069F9A0(t);
        return;
    }
    if (FIELD(t, u8, 0x140) == 2) {
        switch (t->unkBA3) {
        case 0:
            t->act[0] = 4;
            t->act[1] = 0;
            break;
        case 1:
            t->act[0] = 3;
            t->act[1] = 1;
            break;
        case 2:
            t->act[0] = 3;
            t->act[1] = 2;
            break;
        }
    } else {
        t->act[0] = 3;
        t->act[1] = 0;
    }
}

/* Starts action 10 (sub-step 1), hidden, without a shadow, unk32 0xFF. */
void func_006BF240(Thing *t) {
    t->act[0] = 10;
    t->act[1] = 0;
    t->act[2] = 1;
    t->act[3] = 0;
    t->visible = 0;
    t->shadow = 0;
    t->unk32 = 0xFF;
}

void func_006CCC80(Thing *t);

/* Starts action act, step step (the old pair kept in unkBE8) with func_006CCC80 and unkC36 1. */
void func_006CCC10(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006CCC80(t);
    t->unkC36 = 1;
}

u8 func_00579740(Thing *t, s8 p);

/* Whether player p is hidden from t (func_00579740). */
s8 func_006D4040(Thing *t, s32 p) {
    return func_00579740(t, (s8)p);
}

/* Online: func_00576690 with t's unkC36. */
void func_0055F430(Thing *t) {
    if (func_001AF510() == 1) {
        func_00576690(t, t->unkC36);
    }
}

extern Thing *D_0023BE58;

/* A number for the motion D_0023BE58's first layer holds: 3, 4, 2 (0xD2 to 0xD4), 5 (0xCA),
   else 0. */
s32 func_0055F500(void) {
    s32 r;

    switch ((u16)D_0023BE58->layers[0].frame) {
    case 0xD2:
        r = 3;
        break;
    case 0xD3:
        r = 4;
        break;
    case 0xD4:
        r = 2;
        break;
    case 0xCA:
        r = 5;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

void func_00578150(Thing *t, s16 motion, f32 start, f32 blend);

/* Starts motion 0x11 (in action 4) or 0 at once, then func_0055C4E0. */
void func_00580B70(Thing *t) {
    if (t->act[0] == 4) {
        func_00578150(t, 0x11, 0.0f, 0.0f);
        func_0055C4E0(t);
    } else {
        func_00578150(t, 0, 0.0f, 0.0f);
        func_0055C4E0(t);
    }
}

/* Starts motion 0xB from frame 50 (in action 4), or motion 0 with func_0055C4E0. */
void func_005B83F0(Thing *t) {
    if (t->act[0] == 4) {
        func_00578150(t, 0xB, 50.0f, 0.0f);
    } else {
        func_00578150(t, 0, 0.0f, 0.0f);
        func_0055C4E0(t);
    }
}

/* Starts motion 0x2B from frame 102 (in action 4), or the motion act[3] names with
   func_0055C4E0. */
void func_005D8E20(Thing *t) {
    if (t->act[0] == 4) {
        func_00578150(t, 0x2B, 102.0f, 0.0f);
    } else {
        func_00578150(t, (s16)(s32)t->act[3], 0.0f, 0.0f);
        func_0055C4E0(t);
    }
}

void func_005DD320(Thing *t);

/* A hit thing: dead, or with unkC2E at 1000, starts action 4 (step 7 when dead, else 4);
   otherwise func_005DD320. */
void func_005DD4B0(Thing *t) {
    if (t->hp <= 0 || t->unkC2E >= 1000) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        if (t->hp > 0) {
            func_005DD5C0(t, 4, 4);
        } else {
            func_005DD5C0(t, 4, 7);
        }
    } else {
        func_005DD320(t);
    }
}

/* Whether t is in action 3 at step 2, 4, 5, 6 or 7. */
s32 func_005E3790(Thing *t) {
    if (t->act[0] != 3) {
        return 0;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 4) {
        return 1;
    }
    if (t->act[1] == 5) {
        return 1;
    }
    if (t->act[1] == 6) {
        return 1;
    }
    return t->act[1] == 7;
}

/* Whether t is in action 4 at step 0 or 2. */
s32 func_005E3810(Thing *t) {
    if (t->act[0] != 4) {
        return 0;
    }
    if (t->act[1] == 0) {
        return 1;
    }
    return t->act[1] == 2;
}

/* Whether t, in action 4, is past frame 56 of motion 0x10 (step 1) or frame 50 of motion 0x11
   (step 3). */
s32 func_005E3850(Thing *t) {
    if (t->act[0] != 4) {
        return 0;
    }
    if (t->act[1] == 1) {
        if (t->unk520 == 0x10 && !(t->layers[0].unk0 < 56.0f)) {
            return 1;
        }
    } else if (t->act[1] == 3) {
        if (t->unk520 == 0x11 && !(t->layers[0].unk0 < 50.0f)) {
            return 1;
        }
    }
    return 0;
}

/* With n = (sqrt(v * v + 2 * step * h) - v) / step cut to a whole number: unkD0 gets the step,
   unkD04 n * step; returns 2 * n. */
f32 func_005DDC20(Thing *t, f32 h, f32 v) {
    f32 step = D_0023BF7C;
    f32 n = (s32)((-v + func_00341860(v * v + 2.0f * step * h)) / step);

    t->unkD0 = step;
    FIELD(t, f32, 0xD04) = n * step;
    return 2.0f * n;
}
