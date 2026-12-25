/* FILE 1 ONLY | game > enemies > licker > licker_goal_and_heading_f1.c */
/* Licker (type 0), File 1: reaching for a goal point (Licker_ReachForGoalStep), moving by the motion's own movement
   and finding which way it faces.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "alpha_hunter_actions.h"
#include "actor_step.h"
#include "game_enemies_licker_decls.h"

/* An enemy as the root motion reads it: its posture (what it holds on to: floor, wall or ceiling) and the alignment
   quaternion that
   overlaps pushB there. */
typedef struct {
    u8 pad0[0xBA3];
    u8 posture;
    u8 padBA4[0xD18 - 0xBA4];
    f32 alignQuat[4];
} RootView;

/* A model as the goal move sees it: its bones' matrices. */
typedef struct {
    u8 pad0[0x890];
    Mat44 *unk890;
} GoalModel;

/* Returns v unchanged; it does nothing in the game.
   Called by Licker_ApplyMotionMovement. Code note: it keeps the original's order of steps so it rebuilds exactly.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 v) {
    return v;
}

/* Tells whether bit number "bit" (0 to 31) of a 32-bit word is on: here, whether one of the game's event flags is up.
   Called by Licker_ReachForGoalStep to test an event flag. Code note: the word comes in as an input so it rebuilds
   exactly.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 IsBitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Licker_StartReach(DrawObjFull *o, void *goal);
void Licker_PickIdleStep(DrawObjFull *o, s32 a);
void Licker_ChangeAction(DrawObjFull *t, s32 a, s32 b);

/* An actor as the heading function reads it. */
typedef struct {
    u8 pad0[0x92];
    s16 yaw;                /* 0x092 */
    u8 pad94[0xBA3 - 0x94];
    u8 posture;           /* 0xBA3: its alignment (floor, wall or ceiling) */
    u8 padBA4[0xD18 - 0xBA4];
    f32 quat[4];            /* 0xD18 */
} FacingActor;

s32 Geom_HeadingTo(const f32 *a, const f32 *b);

/* Action 1, step 20: in scenario 2 (Hellfire), room 0x23, the licker reaches for one of three fixed goal points
   (D_006DBCB0, picked by the event flag 0x85, 0x86 or 0x87 kept in act[3]), stretching one bone of its model (its
   reach, by unkC40) toward it. When the reach motion ends it rests (action 1, step 19) while that event flag (in bank 6
   of the game's flags) is up, else it picks an idle step.
   Pieces: 0 start the reach toward the point; 1 and 2 play it (2 with two animation layers mixed,
   Licker_TickBlendedMotion); 10 goes back to piece 0.
   Runs every frame it is in action 1, step 20; you see it stretch toward a spot.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_ReachForGoalStep(DrawObjFull *o) {
    Thing *t = (Thing *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        /* Which flag (0x85 to 0x87) picks the goal point: one of three, 12 bytes each. */
        t->pickup = o->act[3];
        Licker_StartReach(
            o, D_006DBCB0 + (t->pickup - 0x85) * 0xC);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
            if (!IsBitSet(gWorldState.flagBanks[6][t->pickup >> 5], t->pickup & 0x1F)) {
                Licker_PickIdleStep(o, 1);
            } else {
                Licker_ChangeAction(o, 1, 0x13);
                o->act[3] = t->pickup;
            }
        }
        /* Stretch its reaching bone by unkC40 (1 is no stretch). */
        if (t->unkC40 != 1.0f) {
            flmatScaleFactor33(((GoalModel *)o->model)->unk890 + 1, 1.0f, 1.0f, t->unkC40);
        }
        break;
    case 2:
        if (Licker_TickBlendedMotion(o, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
            if (!IsBitSet(gWorldState.flagBanks[6][t->pickup >> 5], t->pickup & 0x1F)) {
                Licker_PickIdleStep(o, 1);
            } else {
                Licker_ChangeAction(o, 1, 0x13);
                o->act[3] = t->pickup;
            }
        }
        /* Stretch its reaching bone by unkC40 (1 is no stretch). */
        if (t->unkC40 != 1.0f) {
            flmatScaleFactor33(((GoalModel *)o->model)->unk890 + 1, 1.0f, 1.0f, t->unkC40);
        }
        break;
    case 10:
        o->act[2] = 0;
        break;
    }
}

/* Moves the licker by the movement its animation gives this frame (root motion: unk4E4, the animation's own move),
   turned to its heading and tilt (unk90 and unk94: its two other turn angles) and tilted to the wall or ceiling it
   holds on to, scaled by its width and depth unless move flag 8 is on this frame (cleared here), and by its move scale
   (a speed factor). While it climbs onto another surface (action 1, step 15) it uses its turn as it is (its matrix,
   unk50).
   Called every frame by Licker_Update (still in assembly; File 2's update calls its own copy); you see it move as its
   limbs do.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_ApplyMotionMovement(DrawObjFull *o) {
    RootView *v = (RootView *)o;
    f32 rot[16];
    f32 quat[16];
    f32 scale[16];

    /* Its turn: by its heading on the floor; as it is while it climbs round; by its heading and its surface on a wall
       or ceiling. */
    if (v->posture == 0) {
        flmatInit(rot);
        Mtx_SetAngles(o->unk90, o->rot[1], o->unk94, (Mat44 *)rot);
    } else if (o->act[0] == 1 && o->act[1] == 0xF) {
        flmatCopy((Mat44 *)rot, (Mat44 *)o->unk50);
    } else if (v->posture == 1) {
        flmatInit(rot);
        Mtx_SetAngles(o->unk90, o->rot[1], o->unk94, (Mat44 *)rot);
        flQuatCnv(v->alignQuat, quat);
        flmatMul33_2(rot, quat);
    } else if (v->posture == 2) {
        flmatInit(rot);
        Mtx_SetAngles(o->unk90, o->rot[1], o->unk94, (Mat44 *)rot);
        flQuatCnv(v->alignQuat, quat);
        flmatMul33_2(rot, quat);
    }
    /* Scaled by its size unless move flag 8 is on this frame. */
    if (!(o->moveFlags & 8)) {
        flmatMakeScale(scale, o->scale[0], 1.0f, o->scale[2]);
        flmatMul33_2(rot, scale);
    }
    o->moveFlags &= ~8;
    /* The animation's move, turned, times its move scale, added to its place. */
    flvecApplyMat33(o->vel, (f32 *)o->unk4E4, rot);
    o->vel[0] *= o->moveScale;
    o->vel[1] *= o->moveScale;
    o->vel[2] *= o->moveScale;
    o->pos[0] += o->vel[0];
    o->pos[1] = Identity_F32(o->pos[1] + o->vel[1]);
    o->pos[2] = Identity_F32(o->pos[2] + o->vel[2]);
}

/* Returns which way the licker faces, as a heading (0x10000 a full turn): its heading (yaw); on the ceiling, its
   forward direction (D_006DBDA0, straight ahead) turned by its heading (D_00239D30 is two pi, to turn the heading into
   radians) and its body's tilt, then read as a heading.
   Called by Licker_HoldTargetStep and Char_StepPairedGrab3 (and File 2's copies, func_005FA7B0 and func_00617530) when
   it holds a player, so the held player faces the right way.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s16 Licker_GetFacingAngle(FacingActor *a) {
    Vec3 dir = D_006DBDA0;
    Vec3 target = {0.0f, 0.0f, 0.0f};
    Mat44 mat;

    switch (a->posture) {
    case 2:
        flvecRotY((f32 *)&dir, D_00239D30 * (s32)(u16)a->yaw / 65536.0f);
        flQuatCnv(a->quat, (f32 *)&mat);
        flvecApplyMat33_2((f32 *)&dir, (f32 *)&mat);
        return Geom_HeadingTo((f32 *)&target, (f32 *)&dir);
    }
    return a->yaw;
}
