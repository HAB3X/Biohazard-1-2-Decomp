/* BOTH GAMES | game > enemies > type 30 > flight.c */
/* Enemy type 30 (probably the small creatures the G mutant lets loose): its jumps, how it latches on to a character
   and clings to the body, and what a hit does to it.

   A jump is timed so that it lands on its landing height: its speed across the floor is fixed, gravity pulls it down
   each frame, and the animation plays at the speed that makes it last as long as the jump.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "enemy_type30.h"
#include "flight_decls.h"
#include "enemy_update.h"
#include "game_enemies_types.h"
#include "enums/act_type_30.h"
#include "enums/actor_type.h"

#ifdef VERSION_F2
#define Enemy_StartMotion Enemy_StartMotionF2
#endif


/* The members of Enemy that type 30 uses its own way. */
typedef struct {
    u8 pad0[VER(0xC2B, 0xC48)];
    u8 entered;            /* 0xC2B / 0xC48: it has come into the room (Enemy.unkC2B) */
    u8 padC2C[VER(0xC40 - 0xC2C, 0xC5C - 0xC49)];
    f32 rate;              /* 0xC40 / 0xC5C: a jump's height, then its animation speed (set_flight_rate) */
    u8 padC44[VER(0xD00 - 0xC44, 0xD18 - 0xC60)];
    Vec3 velocity;         /* 0xD00 / 0xD18: its speed in a jump, per frame */
    u8 targetKindPlusOne;  /* 0xD0C / 0xD24: the kind of the character it clings to, plus one; 0 when none */
    u8 slot;               /* 0xD0D / 0xD25: its place on that character's body (gType30AttachSlots) */
} Type30Flight;


extern Row60 D_0071A05A[]; /* per room record of an enemy: 1 once a type 30 enemy has come in */


/* Gives the enemy the size its type's table sets (Enemy_GetScale), the same across, up and along.
   Called by Enemy30_Init and reset_flight_record, as it is set up or comes back into play.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void set_category_scale(Enemy *t) {
    f32 scale = Enemy_GetScale(t);

    t->scale[2] = scale;
    t->scale[1] = scale;
    t->scale[0] = scale;
}

/* Action 0: sets enemy type 30 up on its first frame. It gets its shadow, its hit shape and its collision sphere
   (from its type's tables D_0023AC38, D_0023AC3C and D_0023AC40), its size and timers, and forgets every target. An
   enemy whose room record says it has already come in (entered) starts drawn, in action 1 (moving about), step 1
   (standing idle); any other starts hidden, in action 5 (hidden), waiting to come in.

   Runs once, on the enemy's first frame (action 0 of its action table); you see it appear or not. In: t, the enemy.
   Out: nothing.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy30_Init(Enemy *t) {
    Type30Flight *v = (Type30Flight *)t;

    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->shadow = 1;
    t->unkF0 = 1.0f; /* moveScale (0xF0): its motion moves it by the motion's own amount */
    t->unkC80 = 0; /* cleared (what it is for in this enemy is not known yet) */
    t->unk520 = -1; /* motion (0x520): no motion yet */
    t->unk1A8 = D_0023AC38[0]; /* its shadow (shadowDef, 0x1A8) */
    t->unk1D8 = D_0023AC3C[0]; /* where it can be hit (hitShape, 0x1D8) */
    /* its collision sphere (centre and size: four numbers), kept first in postureQuat, then copied to this and last
       frame's sphere (quat and prevQuat here) */
    t->postureQuat = *D_0023AC40[0];
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->unk190 = 0x20FFFF; /* collMask (0x190): what it collides with */
    t->unk194 = 0; /* collMask2 (0x194): its attack hurts nothing yet */
    t->unk551 = 3; /* what 3 is for is not known yet */
    t->unk552 = 0xB; /* lookBone (0x552): bone 11 is the one others look at */
    FIELD(t, u8, VER(0xCE8, 0xD00)) = 0; /* two bytes cleared (what they are for is not known yet) */
    FIELD(t, u8, VER(0xCFC, 0xD14)) = 0;
    memset(t->prevAct, 0, 4); /* no old action */
    memset(&t->unkC, 0, 8); /* its four timers cleared */
    v->targetKindPlusOne = 0;
    v->slot = 0;
    gEnemySetTimer[t->set] = 0xFF;
    set_category_scale(t);
    t->unkC27 = 0; /* cleared (not known yet) */
    if (v->entered != 0) {
        t->act[0] = 1;
        t->act[1] = 1;
        v->entered = 1;
    } else {
        t->act[0] = 5;
        t->act[1] = 0;
        v->entered = 0;
        t->visible = 0; /* not drawn */
    }
    Enemy_StartMotion(t, 0, 0.0f, 0.0f);
    t->act[2] = 0;
    t->act[3] = 0;
    Enemy_ForgetTargets(t);
    Enemy30_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Sets up a jump's timing: init_vertical_flight_frames works out how many frames the jump takes from its height
   above a point 25 game units over its floor (unk170, floorY), never less than D_00239E14 (0.001 game units), and the
   animation then plays at a speed that makes it last exactly as long: the animation's length (its last frame, the
   number at 0x1E8, motionTracks[0].endFrame) over the jump's frames. "rate" holds the height first, then the
   animation speed.
   Called by Enemy30_JumpIn and the other jump steps as a jump starts.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void set_flight_rate(Enemy *t, Type30Flight *v) {
    f32 height;

    height = t->pos[1] - (25.0f + t->unk170);
    v->rate = height;
    if (height <= D_00239E14) {
        v->rate = D_00239E14;
    }
    init_vertical_flight_frames(t, v->rate, 10.0f);
    if (t->timer1 > 0) {
        v->rate = FIELD(t, f32, 0x1E8) / (f32)t->timer1;
    } else {
        v->rate = 1.0f;
    }
}

/* Starts a jump: turns "step" (a move forward, measured from the enemy) the way the enemy faces and keeps its
   sideways and forward parts as the jump's speed a frame. The up-down speed comes from set_flight_rate.
   Called by Enemy30_JumpIn and the other jump steps as a jump starts.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void start_flight(Enemy *t, Type30Flight *v, Vec3 *step) {
    flvecRotY(&step->x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    v->velocity.x = step->x;
    v->velocity.z = step->z;
}

/* The enemy comes (back) into play: drawn, at full health, at its type's size, no longer counted dead in its room
    record, marked as having come in (in its own record and in its enemy set's entry of D_0071A05A, so it does not
   come in again), and the other players are told (message 0x32: an enemy's hidden step changed).
   Called by Enemy30_JumpIn and Enemy30_ComeBack as it comes into play.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void reset_flight_record(Enemy *t, Type30Flight *v) {
    t->visible = 1; /* drawn */
    set_category_scale(t);
    t->hp = t->maxHp;
    t->knockDown = 0;
    gEnemySets[t->set].dead = 0;
    v->entered = 1;
    D_0071A05A[t->set].v = 1;
    Enemy_SendChangedMessage(t, 0x32);
}

/* Moves the enemy one frame along its jump: gravity (unkD0, which is accel[1]: game units a frame, taken off each
   frame) pulls its up-down speed down first.
   Called every frame of a jump by the jump steps.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void move_in_flight(Enemy *t, Type30Flight *v) {
    v->velocity.y -= t->unkD0;
    Vec3_Add(t->pos, t->pos, &v->velocity.x);
}

/* Action 1, step 0: the enemy jumps into the room. It leaps (animation 6) with its jump timed to its height, lands
   (animation 7), then stands idle (action 1 step 1, Enemy30_Idle).

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   The pieces, by the number in act[2]:
        0  start the jump and come into play
        1  fly; when the jump's time runs out, put it on its floor (unk170, floorY) and start the landing animation
        2  when the landing animation ends, go to step 1

   Runs every frame it is in action 1 (Enemy30_RunMoveAction), step 0; the jump goes 10 game units a frame forward
   (gEnemy30JumpInStep).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Enemy30_JumpIn(Enemy *t) {
    Type30Flight *v = (Type30Flight *)t;
    Vec3 step = gEnemy30JumpInStep;

    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 6);
        start_flight(t, v, &step);
        set_flight_rate(t, v);
        reset_flight_record(t, v);
        break;
    case 1:
        move_in_flight(t, v);
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->unk170;
            switch_motion_with_action_blend(t, 7);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, v->rate); /* move the animation on by one frame */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            set_action_and_step_keeping_previous(t, 1, 1);
        }
        break;
    }
}


s32 Enemy30_PickFreeSlot(Enemy *t);

/* Action 2, step 2: the enemy jumps at its target with sound 0x15 and latches on if it touches a character on the way
   and a free place on that character's body is found (Enemy30_PickFreeSlot); else it lands and goes to action 1, step
   4.

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   The pieces, by the number in act[2]:
        0  start the jump; its attack is on (contact flag 1 off)
        1  fly; on touching a character with a free place, go to action 2, step 1 (hold on). When the jump's time runs
           out, land: attack off
        2  when the landing animation ends, go to action 1, step 4

   Runs every frame it is in action 2 (Enemy30_Attack), step 2.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Enemy30_JumpAndLatch(Enemy *t) {
    Type30Flight *v = (Type30Flight *)t;
    Vec3 step = gEnemy30JumpStep;

    if (!t->target) {
        return;
    }
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->contactFlags &= 0xFE;
        switch_motion_with_action_blend(t, 6);
        Sound_StartFromBank(t, 0x15, 1);
        start_flight(t, v, &step);
        set_flight_rate(t, v);
        reset_flight_record(t, v);
        break;
    case 1:
        move_in_flight(t, v);
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->unk170;
            t->contactFlags |= 1;
            switch_motion_with_action_blend(t, 7);
        } else {
            if ((s8)Enemy_HasTouchedCharacter(t) &&
                (s8)Enemy30_PickFreeSlot(t)) {
                set_action_and_step_keeping_previous(t, 2, 1);
            }
            Actor_AdvanceMotionTracks((DrawObjFull *)t, v->rate); /* move the animation on by one frame */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            set_action_and_step_keeping_previous(t, 1, 4);
        }
        break;
    }
}


void Enemy30_PlaceSlotsOnBones(Enemy *t);

/* One frame of holding on to a character (piece 1 of Enemy30_HoldOn). The enemy lets go (on to the next piece) when
   the character cannot be disturbed, is hit hard (their motionKind, the byte at 0x54F in File 1 and 0x54B in File 2,
   is 0xA0, or 0x90 with hit strength 2), struggles free (timer0, lowered by the player's button mashing:
   Player_MashReductionThisFrame) or timer1 runs out.
   When the character is in their own hurt action (action 3) at step 0x41 (Char_StepShoved: shoved and knocked flat),
   the enemy dies: it falls off (its action 3, step 2, Enemy30_FallOffTarget, started at its piece 10, which takes its
   last health).
   timer1 counts how many more times the holding animation may go round; when the count left is 5 or 0 its bite is on
   again (the lowest mark of contactFlags, the 1, off), with sound 0x14.
   Called every frame by Enemy30_HoldOn while it clings.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void update_attachment(Enemy *t, Enemy *target) {
    if ((u8)Char_CannotBeDisturbed(target)) {
        t->act[2]++; /* on to the next piece */
    } else if (target->act[0] == 3 && target->act[1] == 0x41) {
        t->hp = 0; /* no health left */
        set_action_and_step_keeping_previous(t, 3, 2);
        t->act[2] = 10;
        t->attacker = target;
    } else if (FIELD(target, u8, VER(0x54F, 0x54B)) == 0xA0 ||
               (FIELD(target, u8, VER(0x54F, 0x54B)) == 0x90 && target->hitStrength == 2)) {
        t->act[2]++; /* on to the next piece */
    } else if (t->timer0 < 0) {
        t->act[2]++; /* on to the next piece */
    } else if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
        } else if (t->timer1 % 5 == 0) {
            t->contactFlags &= 0xFE;
            Sound_StartFromBank(t, 0x14, 1);
        }
    }
    t->timer0 -= Player_MashReductionThisFrame(target);
    Enemy30_PlaceSlotsOnBones(t);
}

/* Action 2, step 1: the enemy holds on to a character and bites, then jumps off.

   What the player sees: the creature clings to the character's body and bites until it is shaken off or lets go; then
   it turns round, jumps off backwards and lands.
   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
    act[3] holds where it clings, two numbers from 0 to 15 packed in one: the character's kind plus one, times 16,
   plus the place (gType30AttachSlots).
   While it clings, the players' aim (and partners') skips it.
   The pieces, by the number in act[2]:
        0  start the holding animation (8); timer1 10 loops, timer0 25 for the struggle
        1  hold on (update_attachment)
        2  turn half round, step 10 game units back (gEnemy30LetGoOffset) and jump off (animation 6)
        3  fly; land when the jump's time runs out (animation 7)
        4  when the landing ends: alive, go to action 1, step 4; dead, action 4, step 6 (fall the other way)

   Runs every frame it is in action 2 (Enemy30_Attack), step 1.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Enemy30_HoldOn(Enemy *t) {
    Type30Flight *v = (Type30Flight *)t;
    Vec3 step = gEnemy30LetGoStep;
    Vec3 offset = gEnemy30LetGoOffset;
    Enemy *target = t->target;

    if (!target) {
        return;
    }
    if (t->act[2] < 2) {
        t->moveFlags |= 1; /* for this frame: walls do not stop it */
    }
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 8);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->timer1 = 10;
        t->timer0 = 25;
        v->targetKindPlusOne = (t->act[3] >> 4) & 0xF;
        v->slot = t->act[3] & 0xF;
        Enemy30_PlaceSlotsOnBones(t);
        break;
    case 1:
        update_attachment(t, target);
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        t->rot[1] += 0x8000;
        t->rot[0] = 0;
        switch_motion_with_action_blend(t, 6);
        flvecRotY(&offset.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] -= offset.x;
        t->pos[2] -= offset.z;
        t->contactFlags |= 1;
        start_flight(t, v, &step);
        v->targetKindPlusOne = 0;
        v->slot = 0;
        set_flight_rate(t, v);
        break;
    case 3:
        move_in_flight(t, v);
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->unk170;
            switch_motion_with_action_blend(t, 7);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, v->rate); /* move the animation on by one frame */
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                set_action_and_step_keeping_previous(t, 1, 4);
            } else {
                set_action_and_step_keeping_previous(t, 4, 6);
            }
        }
        break;
    }
}

/* A place on a character's body where a type 30 enemy can cling: the bone it follows and where it sits from it. */
typedef struct {
    s32 bone;
    Vec3 offset;
} Attachment;

#ifdef VERSION_F2
s32 Enemy_BothOnUnmarkedFloor(Enemy *t);
#endif

/* A character's model as this file reads it: its list of bones. */
typedef struct {
    u8 pad0[0x820];
    FlBone *bones[0x200 / sizeof(FlBone *)];
} BoneView;

/* The ten places on a character's body: 0 to 2 at the front, 3 to 5 at the back (bones 11 and 10), 6 to 9 between
   two bones each (the second bone is in D_006DAE00). */
Attachment gType30AttachSlots[10] = {
    { 11, { -15.0f,   0.0f,  30.0f } },
    { 11, {  15.0f,   0.0f,  30.0f } },
    { 10, {   0.0f,   0.0f,  35.0f } },
    { 11, { -15.0f,   0.0f, -30.0f } },
    { 11, {  15.0f,   0.0f, -30.0f } },
    { 10, {   0.0f,   0.0f, -35.0f } },
    {  7, {   0.0f,   0.0f, -30.0f } },
    {  4, {   0.0f,   0.0f, -30.0f } },
    {  8, {   0.0f,   0.0f, -30.0f } },
    {  5, {   0.0f,   0.0f, -30.0f } },
};


/* Looks for a free place on the target's body to cling to: the free place nearest the enemy. An enemy facing the same
   way as the target (from behind) may take places 3 to 9 (its back, and places between two bones); one facing it may
   take places 0 to 2 (its front). Places other type 30 enemies hold on the same target are not free.

    Runs when a jump touches a character. In: t, the enemy. Out: 1 when a place was found (its target and place are
   kept in Type30Flight); 0 when not.
   @bug (the original's): the record of places held has one on/off mark for each place but only eight marks (places
   0 to 7), so places 8 and 9 never count as held.

   Called by Enemy30_JumpAndLatch and Enemy30_LeapAtTarget.
   How the games differ: File 2 also needs the target to be a player, both on a floor without marks
   (Enemy_BothOnUnmarkedFloor), and the target not busy (Char_CannotBeDisturbed).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
s32 Enemy30_PickFreeSlot(Enemy *t) {
    Enemy *other;
    s32 i;
    s32 first;
    s32 last;
    s32 found = 0;
    s8 closest = -1;
    u8 used = 0;
    f32 best = 10000;
    s16 angle;
    Enemy *target = t->target;

    if (!target) {
        return 0;
    }
#ifdef VERSION_F2
    if (target->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
    if (!(s8)Enemy_BothOnUnmarkedFloor(t)) {
        return 0;
    }
    if ((u8)Char_CannotBeDisturbed(target)) {
        return 0;
    }
#endif
    for (other = gEnemyList; other; other = other->next) {
        Type30Flight *v = (Type30Flight *)other;

        if (other != t && other->active && other->visible && other->kind == 0x1E &&
            v->targetKindPlusOne - 1 == target->kind) {
            used |= (u8)(1 << v->slot);
        }
    }
    angle = target->rot[1] - t->rot[1];
    if (angle >= -0x4000 && angle <= 0x4000) {
        first = 3;
        last = 9;
    } else {
        first = 0;
        last = 2;
    }
    for (i = first; i <= last; i++) {
        if (!(used & (1 << i))) {
            Attachment *slot = &gType30AttachSlots[i];
            Vec3 pos = slot->offset;
            f32 distance;

            flvecRotY(&pos.x, kTwoPi * (f32)(s32)(u16)target->rot[1] / 65536.0f);
            Vec3_Add(&pos.x, &pos.x, ((BoneView *)target->model)->bones[slot->bone]->world[3]);
            distance = flvecCalcDistance(t->pos, &pos.x);
            if (!(best <= distance)) {
                closest = i;
                best = distance;
            }
        }
    }
    if (closest >= 0) {
        Type30Flight *v = (Type30Flight *)t;

        v->targetKindPlusOne = target->kind + 1;
        v->slot = closest;
        found = 1;
    }
    return found;
}

#ifdef VERSION_F2
#define D_006DAE00 D_0071CC40
#endif

/* For places 6 to 9: the second bone each sits midway to. Read as one 16-byte copy. */
typedef union {
    u128 packed;
    s32 bone[4];
} PartnerBones;

/* The second of the two bones each place sits between.
   Games: File 1 only.
   Versions: Japanese. */
#ifdef VERSION_F2
extern PartnerBones D_006DAE00;
#else
PartnerBones D_006DAE00 = { .bone = { 8, 5, 9, 6 } };
#endif

/* Tilts the enemy (rot[0]) to lie along a line on the target's body, so that it clings flat to an arm or the back:
   the line is first seen from the target's front (turned back by its heading), then its slope (flArcTan2, in radians,
   two pi to a full turn) is turned into game angle units (0x10000 to a turn); a quarter turn less that slope stands
   the enemy along the line.
   Called by Enemy30_PlaceSlotsOnBones.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void set_attachment_pitch(Enemy *t, Enemy *target, Vec3 *axis) {
    flvecRotY(&axis->x, kTwoPi * (f32)(s32)(u16)-target->rot[1] / 65536.0f);
    if (axis->y != 0.0f && axis->z != 0.0f) {
        axis->x = 0.0f;
        flvecNormalize(&axis->x);
        t->rot[0] = 0x4000 - (u16)(s32)(s16)(0.5f + 65536.0f *
                    flArcTan2(axis->y, axis->z) / kTwoPi);
    }
}

/* Keeps a clinging enemy on its place on the target's body: places 0 to 5 follow one bone (a bone is one moving part
    of the model), places 6 to 9 sit midway between two bones (D_006DAE00, PartnerBones, names each place's second
   bone) and lie along the line
   between them. Then the enemy faces the target.

   When the game runs it: each frame the enemy holds on. In: t, the enemy. Out: nothing.

   Called by Enemy30_HoldOn.
   How the games differ: File 2 turns the offset with the bone's own turn (File 1 only with the target's heading) and
   tilts places 3 and 4 too.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_PlaceSlotsOnBones(Enemy *t) {
    Type30Flight *v = (Type30Flight *)t;
    Attachment *slot;
    Enemy *target = t->target;
    Vec3 offset;
    Vec3 axis;
    Vec3 middle;
    PartnerBones partners = D_006DAE00;

    if (target && v->targetKindPlusOne > 0) {
        slot = &gType30AttachSlots[v->slot];
#ifdef VERSION_F2
        t->rot[0] = 0;
#endif
        if (v->slot < 6) {
            Vec3_Scale(&offset.x, &slot->offset.x, target->scale[2]);
#ifdef VERSION_F2
            flvecApplyMat33_2(&offset.x, &((BoneView *)target->model)->bones[slot->bone]->world[0][0]);
#else
            flvecRotY(&offset.x, kTwoPi * (f32)(s32)(u16)target->rot[1] / 65536.0f);
#endif
            Vec3_Add(t->pos, &offset.x, ((FlBone **)target->model->blockTable)[slot->bone]->world[3]);
#ifdef VERSION_F2
            if (v->slot == 3 || v->slot == 4) {
                BoneView *model = (BoneView *)target->model;

                PointToPoint(&axis.x, model->bones[slot->bone]->world[3], model->bones[10]->world[3]);
                set_attachment_pitch(t, target, &axis);
            }
#endif
        } else {
            FlBone **bones;

            flvecApplyMat33(&offset.x, &slot->offset.x, &((BoneView *)target->model)->bones[slot->bone]->world[0][0]);
            bones = ((BoneView *)target->model)->bones;
            Vec3_Add(&middle.x, bones[partners.bone[v->slot - 6]]->world[3], bones[slot->bone]->world[3]);
            Vec3_Scale(&middle.x, &middle.x, 0.5f);
            Vec3_Add(t->pos, &offset.x, &middle.x);
            bones = ((BoneView *)target->model)->bones;
            PointToPoint(&axis.x, bones[slot->bone]->world[3], bones[partners.bone[v->slot - 6]]->world[3]);
            set_attachment_pitch(t, target, &axis);
        }
        t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)target->kind);
    }
}

#ifndef VERSION_F2
#define D_0023AB30 D_23AB30
#endif
extern u8 D_0023AB30[8];

/* What happens when enemy type 30 is hit: it takes the damage and reacts.

    Runs when a hit lands on it, from Enemy30_Update and Enemy30_UpdateF2; you see it flinch, fall off or die. In: t,
   the enemy. Out: 0 when its action stays, 1 when it changed, 2 for a knock-back pair.
   The steps: find who hit it, show the hit effect and play sound 6; when the hit did damage, reset a counter in the
   attacker (Player_ClearFrameCounterD2C; what it counts is not known yet); take the damage (its enemy set's record
   notes 1 when the hit killed it, 2 when it knocked it down: its knock-down count reached 1000). Then by what it was
   doing:
        attacking     attack off; early in holding on (step 1, before piece 3) the hold just ends (timer0 = 0); else
                      it is thrown off (action 3, step 2)
        hurt          a knock-back pair starts (Knockback_StartRandomPair)
        dying         nothing more
        anything else a light hit (hit strength 0) hurts it (action 3, step 0) or kills it (action 4, step 6); a
                      heavier one sends it to action 3, step 1 (recoil)

   Called by Enemy30_Update and Enemy30_UpdateF2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Enemy30_OnHit(Enemy *t) {
    void *held = Enemy_FindAttacker(t);
    s8 result;

    t->partner = held;
    gHitEffects[t->hitKind](t, 0x1E);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C(held);
    }
    result = Enemy_ApplyHitDamage(t, held, 1000);
    if (result == 1) {
        gEnemySets[t->set].dead = 1;
    } else if (result == 2) {
        gEnemySets[t->set].dead = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->act[0] == TYPE_30_ACT_ATTACK) {
        t->contactFlags |= 1;
        if (t->act[1] == 1 && t->act[2] < 3) {
            t->timer0 = 0;
            return 0;
        }
        t->act[0] = TYPE_30_ACT_RUN_HURT_ACTION;
        t->act[1] = 2;
    } else if (t->act[0] == TYPE_30_ACT_RUN_HURT_ACTION) {
        /* a knock-back pair, from the table D_0023AB30, kept in its two knock-back bytes (0xCD8 in File 1, 0xCF0 in
           File 2) */
        Knockback_StartRandomPair(D_0023AB30, (u8 *)t + VER(0xCD8, 0xCF0));
        return 2;
    } else if (t->act[0] == TYPE_30_ACT_DIE) {
        return 0;
    } else if (t->hitStrength == 0) {
        if (t->hp <= 0) {
            t->act[0] = TYPE_30_ACT_DIE;
            t->act[1] = 6;
        } else {
            t->act[0] = TYPE_30_ACT_RUN_HURT_ACTION;
            t->act[1] = 0;
        }
    } else {
        t->act[0] = TYPE_30_ACT_RUN_HURT_ACTION;
        t->act[1] = 1;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}

/* Action 2, step 0: the enemy crouches and leaps at its target; it latches on in the air when it touches a character
   with a free place on its body, else it lands and goes to action 1 step 4 (Enemy30_StandAndWait). act[3] picks one of
   three leaps: 100, 200 or 300 game units far and 100, 150 or 150 game units high.

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   The pieces, by the number in act[2]:
        0  start the crouch (animation 5)
        1  when the crouch ends, on to piece 2
        2  work out the jump's speed and timing, start the leap (animation 6) and move it to its start place
        3  fly; from frame 14 of the animation its attack is on, with sound 21; on touching a character with a free
           place, go to action 2, step 1 (hold on). Land when within 25 game units of the floor
        4  land (animation 7), attack off
        5  when the landing ends, go to action 1, step 4

   Runs every frame it is in action 2 (Enemy30_Attack), step 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy30_LeapAtTarget(Enemy *t) {
    Type30Flight *v = (Type30Flight *)t;
    Vec3 dists = gEnemy30LeapDistances;
    Vec3 heights = gEnemy30LeapHeights;
    Vec3 dir = { 0.0f };
    Vec3 off = gEnemy30LeapStartOffset;
    f32 floorY;

    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 5);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2: {
        f32 dur;

        t->act[2]++; /* on to the next piece */
        t->noFloor = 1; /* it is not put on the floor */
        t->timer3 = 0;
        dur = derive_ballistic_duration_and_step(t, (&heights.x)[t->act[3]],
                                                                                           7.0f);
        dir.z = (&dists.x)[t->act[3]] / dur;
        flvecRotY(&dir.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        v->velocity.x = dir.x;
        v->velocity.z = dir.z;
        v->rate = 28.0f / gFrameStep / dur;
        switch_motion_with_action_blend(t, 6);
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        Vec3_Add(t->pos, t->pos, &off.x);
        break;
    }
    case 3:
        t->noFloor = 1; /* it is not put on the floor */
        Vec3_Add(t->pos, t->pos, &v->velocity.x);
        v->velocity.y -= t->accel[1];
        floorY = t->floorY;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, v->rate) > 0) {
            t->act[2]++; /* on to the next piece */
        } else if (t->motionTracks[0].frame >= 14.0f) {
            if (t->timer3 == 0) {
                t->timer3 = 1;
                t->contactFlags &= ~1;
                Sound_StartFromBank(t, 21, 1);
            } else {
                if ((s8)Enemy_HasTouchedCharacter(t) != 0 &&
                    (s8)Enemy30_PickFreeSlot(t) != 0) {
                    t->contactFlags |= 1;
                    set_action_and_step_keeping_previous(t, 2, 1);
                    return;
                }
                if (25.0f + floorY >= t->pos[1]) {
                    t->act[2]++; /* on to the next piece */
                }
            }
        }
        break;
    case 4:
        t->act[2]++; /* on to the next piece */
        t->pos[1] = t->floorY;
        t->contactFlags |= 1;
        switch_motion_with_action_blend(t, 7);
        break;
    case 5:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            set_action_and_step_keeping_previous(t, 1, 4);
        }
        break;
    }
}

/* Action 3, step 2: the enemy is thrown off the character it held and falls to the floor (animation 13), then lies down
   (action 4 step 0, Enemy30_LieDown) or, without health, dies (action 4 step 3, Enemy30_ShrinkAway).

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   The pieces, by the number in act[2]:
        10  (killed by the shake-off move) no health; runs straight on into piece 0
        0   start the fall: away from the character at 10 game units a frame (PointToPoint gives the enemy's place less
            the character's), or 10 game units a frame straight back (gEnemy30FallBackStep) without one; timed to its
            height (at least D_00239E14, 0.001 game units)
        1   fall; when the fall's time runs out, put it on the floor
        2   when the animation ends, lie down or die

   Runs every frame it is in action 3 (Enemy30_RunHurtAction), step 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy30_FallOffTarget(Enemy *t) {
    Type30Flight *v = (Type30Flight *)t;
    Enemy *partner = t->partner;
    Vec3 diff;
    Vec3 dir;
    f32 h;

    switch (t->act[2]) {
    case 10:
        t->hp = 0; /* no health left */
        t->act[2] = 0;
        /* fall through */
    case 0:
        t->act[2]++; /* on to the next piece */
        t->noFloor = 1; /* it is not put on the floor */
        if (partner != NULL) {
            t->rot[1] = Enemy_GetBearingToPlayer(t, partner->kind);
            PointToPoint(&diff.x, t->pos, partner->pos);
            {
                f32 len = flvecCalcLength(&diff.x);

                if (len > 0.0f) {
                    Vec3_Scale(&v->velocity.x, &diff.x, 10.0f / len);
                } else {
                    v->velocity.z = 0.0f;
                    v->velocity.y = 0.0f;
                    v->velocity.x = 0.0f;
                }
            }
        } else {
            dir = gEnemy30FallBackStep;
            flvecRotY(&dir.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
            v->velocity = dir;
        }
        h = t->pos[1] - t->floorY;
        v->rate = h;
        if (h <= D_00239E14) {
            v->rate = D_00239E14;
        }
        init_vertical_flight_frames(t, v->rate, 0.0f);
        if (t->timer1 > 0) {
            v->rate = 20.0f / gFrameStep / t->timer1;
        } else {
            v->rate = 1.0f;
        }
        switch_motion_with_action_blend(t, 13);
        break;
    case 1:
        t->noFloor = 1; /* it is not put on the floor */
        v->velocity.y -= t->accel[1];
        Vec3_Add(t->pos, t->pos, &v->velocity.x);
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, v->rate); /* move the animation on by one frame */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                set_action_and_step_keeping_previous(t, 4, 0);
            } else {
                set_action_and_step_keeping_previous(t, 4, 3);
            }
        }
        break;
    }
}
