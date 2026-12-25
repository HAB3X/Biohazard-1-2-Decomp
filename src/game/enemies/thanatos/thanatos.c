/* BOTH GAMES | game > enemies > thanatos > thanatos.c */
/* Thanatos Tyrant (type 43).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"
#include "script.h"
#include "vu0.h"
#include "thanatos.h"
#include "caterpillar.h"
#include "game_enemies_thanatos_decls.h"

/* The parts of an actor that the cell counter touches. */
typedef struct {
    u8 pad0[0x16C];
    u8 tracksCell;  /* 0x16C: the actor's time in one cell is being counted */
    u8 pad16D[VER(0xD54, 0xD6C) - 0x16D];
    s16 cellFrames; /* 0xD54 */
} CellCounterView;

/* A value (0x1B4) with its step, its limit and whether it runs. */
typedef struct {
    u8 pad0[0x1B4];
    f32 value;
    u8 pad1[VER(0xC68, 0xC84) - 0x1B8];
    f32 step;
    u8 pad2[VER(0xC78, 0xC94) - VER(0xC6C, 0xC88)];
    f32 limit;
    u8 pad3[4];
    s8 active;
    s8 count;
} RampView;


s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Thanatos_ChooseNext(Thing *t);

/* A wait of the actor's. */
typedef struct {
    u8 pad[VER(0xD52, 0xD6A)];
    s16 timer; /* 0xD52 */
} ThanatosTimerView;

/* Counts the frames the actor stays inside one 8 by 8 cell of the room grid: the count restarts at 0 when it is not
   tracked or when it steps into another cell, and the result is kept to 15 bits.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s16 count_frames_in_same_cell(Thing *t) {
    CellCounterView *c = (CellCounterView *)t;
    s32 x, prevX, z, prevZ;

    if (c->tracksCell == 0) {
        return c->cellFrames = 0;
    }
    x = (s32)t->pos[0];
    prevX = (s32)t->prevPos[0];
    z = (s32)t->pos[2];
    prevZ = (s32)t->prevPos[2];
    if ((x & ~7) != (prevX & ~7)) {
        return c->cellFrames = 0;
    }
    if ((z & ~7) != (prevZ & ~7)) {
        return c->cellFrames = 0;
    }
    c->cellFrames++;
    return c->cellFrames & 0x7FFF;
}

/* Steps the value at 0x1B4 toward its limit and stops there.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_StepRampValue(Thing *t) {
    RampView *r = (RampView *)t;

    if (r->active != 0) {
        if (--r->count <= 0) {
            r->count = 1;
            r->value += r->step;
            if (r->step > 0.0f) {
                if (r->value >= r->limit) {
                    r->active = 0;
                    r->value = r->limit;
                }
            } else if (r->value <= r->limit) {
                r->active = 0;
                r->value = r->limit;
            }
        }
    }
}

/* Tests whether the first motion layer is inside the strike window of one of four motions (the frame range where
   the blow lands).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Thanatos_IsInStrikeFrames(Thing *t) {
    switch ((u16)t->layers[0].motion) {
    case 0x12C:
        if (t->layers[0].frame >= 30.0f && t->layers[0].frame <= 44.0f) {
            return 1;
        }
        break;
    case 0xCB:
        if (t->layers[0].frame >= 16.0f && t->layers[0].frame <= 32.0f) {
            return 1;
        }
        break;
    case 0x12D:
        if (t->layers[0].frame >= 158.0f && t->layers[0].frame <= 168.0f) {
            return 1;
        }
        break;
    case 0x139:
        if (t->layers[0].frame >= 16.0f && t->layers[0].frame <= 36.0f) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Sets bit 4 of byte 0x45 of the actor's enemy set, saves its word at 0x11C and runs the handler for its current
   substate.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_Hurt(Thing *t) {
    gEnemySets[t->set].unk45 |= 0x10;
    D_0023BFF0 = t->partner;
    jtbl_00707B20[t->act[1]](t);
}

/* Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40),
   then plays it and hands over to the next action.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        if (D_00707EBE[0] == (u16)t->layers[0].motion && !(t->layers[0].frame < 40.0f)) {
            t->rot[1] += (s16)0x8000;
            flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
            Thanatos_SetMotion(t, D_0023B2E8[t->hitWhere], 0, 0.0f, 10.0f);
        } else {
            Thanatos_SetMotion(t, D_0023B2D8[t->hitWhere], 0, 0.0f, 10.0f);
        }
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            if (t->enemyFlags & 0x20) {
                t->tellOthers = 0x58;
            }
            Thanatos_ChooseNext(t);
        }
        break;
    }
}

/* Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40),
   then plays it and hands over to the next action.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_ReactToHit(Thing *t) {
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        if (D_00707EBE[0] == (u16)t->layers[0].motion && !(t->layers[0].frame < 40.0f)) {
            t->rot[1] += (s16)0x8000;
            flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
            Thanatos_SetMotion(t, D_0023B2E8[t->hitWhere], 0, 0.0f, 10.0f);
        } else {
            Thanatos_SetMotion(t, D_0023B2E0[t->hitWhere], 0, 0.0f, 10.0f);
        }
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            if (t->enemyFlags & 0x20) {
                t->tellOthers = 0x58;
            }
            Thanatos_ChooseNext(t);
        }
        break;
    }
}

/* Every five seconds shows the actor's first four model parts, or only three of them once event flag 0x77 or 0x78 is
   set.
   Both games. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the flags are read by
   address; as gEventFlags[3] the address is loaded once and kept, two instructions fewer.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_ShowModelParts(Thing *t) {
    ThanatosTimerView *v = (ThanatosTimerView *)t;
    s16 i;

    if (--v->timer <= 0) {
        v->timer = 0x12C / gFrameStep;
        for (i = 0; i < 4; i++) {
            t->parts[i] = 1;
        }
        if (gWorldState.flags[0x63] & 0x800000) {
            t->parts[3] = 0;
        }
        if (gWorldState.flags[0x63] & 0x1000000) {
            t->parts[3] = 0;
        }
    }
}

/* Puts the actor in action 7 or 4 (0xB in File 2) by its definition.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_StartAction4Or7(Thing *t) {
    if (t->def != 0) {
        t->act[0] = 7;
    } else {
        t->act[0] = VER(4, 0xB);
    }
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}

typedef struct {
    u8 pad0[0x10];
    s16 holdTimer;                      /* 0x10: hold countdown in motion 0x19 */
    u8 pad12[VER(0xC2A, 0xC47) - 0x12];
    u8 diffParam;                       /* 0xC2A: difficulty timer scale selector */
    u8 padC2B[VER(0xC36, 0xC54) - VER(0xC2B, 0xC48)];
    s8 netEvent;                        /* 0xC36: network event code */
} ThanatosStaggerView;

typedef struct {
    u8 pad0[0x824];
    u8 *bone1;                          /* 0x824: skeleton bone 1 */
} ThanatosBone1Model;

/* Plays stagger motions 0xC and 0x13, holds motion 0x19 for a difficulty-scaled duration, and recovers in 0x18.
   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (action 3 staged stagger and hold)
void Thanatos_StaggerAndHold(Thing *t) {
    ThanatosStaggerView *v = (ThanatosStaggerView *)t;

    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        if (D_00707EBE[0] == (u16)t->layers[0].motion) {
            if (!(t->layers[0].frame < 40.0f)) {
                t->rot[1] = t->rot[1] - 0x8000;
                flmatInit33((f32 *)(((ThanatosBone1Model *)t->model)->bone1 + 0x40));
            }
        }
        Thanatos_SetMotion(t, 0xC, 0, 0.0f, 10.0f);
        Actor_ClearTrackRestartMarks(&t->actor);
        if (t->act[2] == 0xFF) {
            v->netEvent = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            t->act[2]++; /* on to the next piece */
            Thanatos_SetMotion(t, 0x13, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            t->act[2]++; /* on to the next piece */
            v->holdTimer = Enemy_RollWaitByDifficulty(
                t, v->diffParam);
            Thanatos_SetMotion(t, 0x19, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--v->holdTimer <= 0) {
            t->act[2]++; /* on to the next piece */
            Thanatos_SetMotion(t, 0x18, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(&t->actor);
        }
        break;
    case 4:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            Thanatos_ChooseNext(t);
        }
        break;
    }
}
