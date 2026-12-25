/* FILE 2 ONLY | game > enemies > giant bee > giant_bee_move_f2.c */
/* The giant bee (enemy type 6), File 2's own: GiantBee_Move (action 1, moving about), the timers each step starts
   with, settling its move for the frame, and looking for a wall ahead. File 1's are in giant_bee_f1.c,
   giant_bee_actions.c and giant_bee_steering_f1.c.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "vu0.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "game_enemies_crow_decls.h"
#include "gamma_hunter.h"
#include "hit_shapes_decls.h"
#include "game_enemies_giant_bee_decls.h"
#include "gamem.h"
#include "bee_tail.h"
#include "enums/act_giant_bee.h"

extern u8 gFrameStep; /* how many 60ths of a second one game frame lasts (1 or 2) */

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

/* Action 1, moving about: brings up to date how interested the bee is in each player (sight range, view, the near range
   in unkBD0 where it senses players outside its view, and 0x18, passed on, not known yet), then runs the step of action
   1 it is in (the table gGiantBeeMoveStepsF2).
   When the game runs it: every frame of action 1; you see it idle, walk and fly about. In: t, the bee. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x18);
    gGiantBeeMoveStepsF2[t->act[1]](t);
}

/* Sets the timers a step of action 1 starts with: timer1, its wait, and timer0, the flight heading or side to keep.
   Step 0: a random wait. Step 1: 5 to 15 seconds. Step 4: 30 frames, 1 second; its heading carries on from the last
   flight or is its facing. Step 8: a random side for 30 or 60 frames, 1 or 2 seconds. Step 11: its heading only. Step
   14: 1.5 to 4 seconds. Steps 15 and 16: 10, 20 or 30 frames (a third of a second to 1 second).
   When the game runs it: whenever the bee starts a step. In: t, the bee. Out: nothing.
   Code note: this copy is a draft, not built: the game uses the original's machine code. It is shorter than the
   original, because the steps are tested in another order.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#ifdef NON_MATCHING /* 148 instructions, not 174: the step is compared in another order, and 15 and 16 share a block */
void GiantBee_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    t->timer0 = 0;
    if (t->act[0] == GIANT_BEE_ACT_MOVE) {
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
            t->timer1 = (random_number(1) % 600 + 300) / gFrameStep;
            break;
        case 4:
            if (t->prevAct[0] == 1 && (t->prevAct[1] == 0xB || t->prevAct[1] == 4 || t->prevAct[1] == 0xF)) {
                t->timer0 = t->turnStep;
            } else {
                t->timer0 = t->rot[1];
            }
            t->timer1 = 30;
            break;
        case 8:
            t->timer0 = random_number(1) & 1;
            t->timer1 = (random_number(1) & 1) * 30 + 30;
            break;
        case 14:
            if (t->prevAct[0] == 1 && t->prevAct[1] == 0xF) {
                t->timer0 = t->turnStep;
            } else {
                t->timer0 = t->rot[1];
            }
            t->timer1 = ((random_number(1) % 6 + 3) * 30) / gFrameStep;
            break;
        case 11:
            if (t->prevAct[0] == 1 && t->prevAct[1] == 4) {
                t->timer0 = t->turnStep;
            } else {
                t->timer0 = t->rot[1];
            }
            break;
        case 15:
        case 16:
            t->timer0 = t->turnStep;
            t->timer1 = (random_number(1) % 3 + 1) * 10;
            break;
        }
    }
    GiantBee_ReadStepOnly(t);
}
#endif

/* Settles the bee's move for this frame. It builds its turn matrix (a grid of numbers that holds its rotation and
   place) from its heading and, off the floor, the surface it clings to. Then it moves the bee by this frame's pushes
   (one along its own directions, one in the room's), clears them, and puts its new place in the matrix.

   When the game runs it: after the bee moves or changes surface. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_CommitMovement(Thing *t) {
    f32 w[3];
    f32 q[16];
    f32 *m = t->mtx;
    BeeTail *bee = (BeeTail *)t;

    flmatInit(m);
    /* In the air its turn is built from its angles by Actor_BuildRotationFromTurns; elsewhere by Mtx_SetAngles, then
       lined up with its surface. */
    if (t->posture == 3) {
        Actor_BuildRotationFromTurns(t->rot[0], t->rot[1], t->rot[2], m);
    } else {
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
        if (t->posture != 0) {
            flQuatCnv(bee->alignQuat, q);
            flmatMul33_2(m, q);
        }
    }
    /* The pushes, then clear them. */
    flvecApplyMat33(w, t->pushLocal, m);
    t->pos[0] = t->pos[0] + (w[0] + t->pushWorld[0]);
    t->pos[1] = t->pos[1] + (w[1] + t->pushWorld[1]);
    t->pos[2] = t->pos[2] + (w[2] + t->pushWorld[2]);
    t->pushLocal[2] = 0.0f;
    t->pushLocal[1] = 0.0f;
    t->pushLocal[0] = 0.0f;
    t->pushWorld[2] = 0.0f;
    t->pushWorld[1] = 0.0f;
    t->pushWorld[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* Looks for a wall the bee could hold on to, along a line ahead of it: len game units long, turned yawOffset from its
   heading (0x10000 is a full turn) and tilted with its pitch. A wall counts when its surface kind has bit 0x100000 (the
   climbable ones) and is not kind 2.
   When the game runs it: from its flying and swooping steps, to see whether it can land on a wall; you see it fly onto
   the wall. In: t, the bee; normalOut and pointOut, where to put the wall's facing and the point hit; yawOffset; len.
   Out: 1 when there is such a wall (the two are filled in), else 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 GiantBee_FindWallAhead(Thing *t, Vec3 *normalOut, Vec3 *pointOut, s16 yawOffset, f32 len) {
    f32 m[16];
    s32 kind;
    V3F hit;
    V3F dir;
    Vec3 end;
    s16 pitch = t->rot[0];
    s16 yaw = t->rot[1] + yawOffset;

    /* The end of the line: len straight ahead, turned with the bee. */
    dir.v[2] = len;
    dir.v[1] = 0.0f;
    dir.v[0] = 0.0f;
    flmatInit(m);
    Mtx_RotAngles(pitch, yaw, 0, m);
    flvecApplyMat33(&end.x, dir.v, m);
    Vec3_Add(&end.x, &end.x, t->pos);
    /* A hit on a surface it can hold on to (kind bit 0x100000, and not kind 2). */
    if (Grid_ShortenSegment(t->pos, &end.x, hit.v, dir.v, 0x20FFFF, 0, &kind) != 0) {
        if ((kind & 0xFF) != 2 && (kind & 0x100000)) {
            *(V3F *)normalOut = dir;
            *(V3F *)pointOut = hit;
            return 1;
        }
    }
    return 0;
}
