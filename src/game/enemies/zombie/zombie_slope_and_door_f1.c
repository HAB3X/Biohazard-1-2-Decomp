/* FILE 1 ONLY | game > enemies > zombie > zombie_slope_and_door_f1.c */
/* Zombie (type 1), File 1 only: the loops that go to a destination on a slope (Zombie_GoSlopePlusLoop,
   Zombie_GoSlopeMinusLoop), the start of going around an obstacle, the lying down action (Zombie_LieDowned) and the
   starts of coming in by a door.

   When the game runs them: each piece runs every frame the zombie is in it. Times: a count set as N / gFrameStep is
   N 60ths of a second (gFrameStep is 2 in normal play, which runs 30 frames a second); a plain count lowered by 1 a
   frame counts 30 a second. Distances are game units.

   The "Runs every frame it is in" lines give each function's place in the enemy's tables: act[0] is the action,
   act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"; docs/enemies/zombie.md
   lists them in words). Steps and pieces are numbered from 0. Door states (Switch_GetStatus) are listed in
   zombie_enemy45_f2.c's top comment: 1 and 6 the way is open, 4 an ordinary shut door, 5 a door it waits at, 2 and 3
   shut by the room's flags.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_zombie_decls.h"
#include "game_enemies_types.h"
#include "game_enemies_zombie_types.h"
#include "gamma_hunter.h"
#include "regis_licker.h"
#include "avatar_scene_f1_decls.h"
#include "enums/act_zombie.h"

void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a);
s32 Zombie_CanChaseTarget(Thing *t);
s32 Zombie_ChooseActionByTargetHeight(Thing *t);
void Enemy_EndAction(Thing *t);

typedef struct {
    u8 pad0[0x38];
    f32 x;
    f32 y;
    f32 z;
    u8 pad44[0xBDA - 0x44];
    s16 turnStep;
    u8 padBDC[0xC44 - 0xBDC];
    f32 goal[3];
    u8 padC50[0xD45 - 0xC50];
    s8 exitDir;
} SlopeDestView;

s32 Coll_DoorLockAhead(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);


typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[0x38 - 0xB];
    V3 pos;
    u8 pad44[0xC37 - 0x44];
    u8 flag;
    u8 padC38[0xC44 - 0xC38];
    V3 route;
    u8 padC50[0xC9A - 0xC50];
    u8 prevNode;
    u8 node;
    u8 padC9C[0xD6C - 0xC9C];
    V3 dest;
} SlopeRouteView;

void Zombie_GoAroundObstacleStart(Thing *t);

extern Row60S D_0071A04E[];
void Enemy_ForgetTargets(Thing *t);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);
void Enemy_EnterAction(Thing *t, s32 act, s32 step);
s32 Enemy_IsRunByThisMachine(Thing *t);
extern u8 D_0071A054[];
extern Row60S D_0071A06E[];
void create_three_model_works();
s32 Char_StartDoorOrPose(s32 mode, s32 id, Thing *t);
void Switch_SetUpFromZone(Thing *t, s32 id);
s32 Switch_GetStatus(u8 id);
typedef struct {
    u8 pad0[0xAB8];
    u8 active;
    u8 kind;
    u8 padABA;
    u8 arg;
    Vec3 saved;
    s32 savedYaw;
} SavedView;
void Zone_Trigger(f32 r, f32 *pos, Thing *t, s32 kind);
s32 read_zone_link_endpoint(u8 id, u8 *kind, u8 *room, u8 *bit);
s32 Char_FindPosePlace(s32 id, Thing *t, Vec3 *pos, s32 *yaw, s32 z);

/* A File 1 zombie going uphill to the point its chase round an obstacle picked: it walks on, and at any frame it may
   grab or attack its target instead (Zombie_ChooseActionByTargetHeight). Otherwise it turns toward its goal and ends
   the step when it is within 50 units of the goal or no longer on an uphill slope. You see it climb toward you.
   Runs every frame it is in action 1, step 15 (Zombie_GoSlopePlus), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GoSlopePlusLoop(Thing *t) {
    SlopeDestView *v = (SlopeDestView *)t;
    f32 dx;
    f32 dz;

    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    /* unless it grabs or attacks its target now: turn toward its goal (at most turnStep a frame), and stop within 50
       units of the goal or once it is off the uphill slope (its slope note, 1 uphill) */
    if (Zombie_CanChaseTarget(t) == 0 || Zombie_ChooseActionByTargetHeight(t) == 0) {
        Enemy_TurnTowardPoint(t, v->goal, v->turnStep);
        dx = v->goal[0] - v->x;
        dz = v->goal[2] - v->z;
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f || v->exitDir != 1) {
            Enemy_EndAction(t);
        }
    }
}

/* The same as Zombie_GoSlopePlusLoop going downhill: it walks on, may grab or attack its target at any frame, turns
   the same way toward its goal, and ends the step within 50 units of the goal or once it is no longer on a downhill
   slope.
   Runs every frame it is in action 1, step 16 (Zombie_GoSlopeMinus), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GoSlopeMinusLoop(Thing *t) {
    SlopeDestView *v = (SlopeDestView *)t;
    f32 dx;
    f32 dz;

    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    /* unless it grabs or attacks its target now: turn toward its goal (at most turnStep a frame), and stop within 50
       units of the goal or once it is off the downhill slope (its slope note, -1 downhill) */
    if (Zombie_CanChaseTarget(t) == 0 || Zombie_ChooseActionByTargetHeight(t) == 0) {
        Enemy_TurnTowardPoint(t, v->goal, v->turnStep);
        dx = v->goal[0] - v->x;
        dz = v->goal[2] - v->z;
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f || v->exitDir != -1) {
            Enemy_EndAction(t);
        }
    }
}

/* Starts a File 1 zombie walking (motion 8) round an obstacle to its destination. It heads straight for the
   destination when nothing blocks the line, or when what is in the way is a door in lock state 1 (one it can open);
   when a wall blocks it, it heads for the next route point on the way round. Then the next piece.
   Runs once, as piece 0 of action 1, step 17 (Zombie_GoAroundObstacle).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GoAroundObstacleStart(Thing *t) {
    SlopeRouteView *v = (SlopeRouteView *)t;
    s32 blocked;
    V3 hit;
    V3 normal;
    V3 off;
    V3 from;
    V3 to;
    f32 dx;
    f32 dz;
    s16 ang;

    v->step++; /* on to the next piece */
    /* the line from its feet to the destination, both raised 20 units */
    from = v->pos;
    to = v->dest;
    from.v[1] += 20.0f;
    to.v[1] += 20.0f;
    dx = to.v[0] - from.v[0];
    dz = to.v[2] - from.v[2];
    off.v[2] = Math_SafeSqrt(dx * dx + dz * dz);
    off.v[0] = 0.0f;
    off.v[1] = 20.0f;
    ang = Geom_HeadingTo(from.v, to.v);
    /* straight for the destination when the thing in the way is a door in lock state 1 (Coll_DoorLockAhead answers
       a door's lock state) or when nothing blocks the line (0x20FFFF: the kinds of wall it tests); else the next
       route point on the way round */
    if (Coll_DoorLockAhead(t, off.v, ang, hit.v, normal.v) == 1 ||
        Coll_IsBlockedOnGrid0(from.v, to.v, 0x20FFFF, 0, &blocked) != 1) {
        v->route = v->dest;
    } else {
        v->prevNode = v->node;
        v->node = Nav_NextPoint(v->route.v, v->dest.v, v->pos.v);
    }
    Zombie_SetMotionBlend(t, 8, 0); /* its walk */
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    v->flag = 1; /* unkC37: it is walking */
}

/* Action 4, step 0: a File 1 zombie lies on the floor after it was put down. Pieces:
     0  it lies down (motion 0x32) and forgets its targets; a dead one goes to piece 3
     1  it lies still until its get-up wait (timer1, set by Zombie_SetWait from its difficulty) is over, then gets up
        (action 4, step 1, Zombie_GetUpPoseA) on the machine that runs it; when timer0 is over first, piece 2
     2  it twitches (plays the lying motion once), then lies still again for 1 to 3 seconds (piece 1)
     3  dead, it lies still until its enemy set's timer slot is free (gEnemySetTimer 0xFF); then, on the machine that
        runs it, it comes back to life at full health, gets up (action 4, step 1) and the others are told
     5, 6  lie dead (to piece 3) or alive with a new get-up wait (to piece 1); other code sets these two pieces
   Players' aim and partners skip it; a dead one cannot be hit. You see it lie twitching, then rise.
   Runs every frame it is in action 4 (Zombie_Downed), step 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LieDowned(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags = 4; /* nothing can hit it as it moves */
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    gEnemySets[t->set].dead &= 0xF7; /* its set's tint mark (bit 8) off: a later hit tints its model again */
    switch (t->act[2]) {
    case 0: /* piece 0: lie down (motion 0x32), forgetting its targets; a dead one goes to piece 3 */
        t->act[2]++; /* on to the next piece */
        t->posture = 2;
        Enemy_ForgetTargets(t);
        if (t->act[3] != 0) { /* it went down while getting up: blend into lying */
            Zombie_SetMotionBlend(t, 0x32, 0);
        } else {
            Zombie_SetMotion(t, 0x32, 0);
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->hp <= 0) {
            t->act[2] = 3;
        }
        break;
    case 1: /* piece 1: lie still; get up when the get-up wait (timer1) is over, else twitch when timer0 is */
        if (t->timer1 >= 0) {
            t->timer1--;
        }
        if (Enemy_IsRunByThisMachine(t) && t->timer1 < 0) {
            gEnemySets[t->set].dead = 0;
            Enemy_EnterAction(t, 4, 1); /* to Zombie_GetUpPoseA */
        } else {
            if (--t->timer0 < 0) {
                t->act[2] = 2;
            }
        }
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        return;
    case 2: /* piece 2: twitch (play the lying motion once), then back to piece 1 for 1 to 3 seconds */
        if (t->timer1 >= 0) {
            t->timer1--;
        }
        if (Enemy_IsRunByThisMachine(t)) {
            if (t->timer1 < 0) {
                gEnemySets[t->set].dead = 0;
                Enemy_EnterAction(t, 4, 1); /* to Zombie_GetUpPoseA */
                break;
            }
        }
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->act[2] = 1;
            t->timer0 = (random_number(1) % 120 + 0x3C) / gFrameStep;
        }
        break;
    case 3: /* piece 3: dead, held still; when its set's timer slot is free (0xFF), it comes back to life */
        if (Enemy_IsRunByThisMachine(t)) {
            if (gEnemySetTimer[t->set] == 0xFF) {
                gEnemySets[t->set].dead = 0;
                t->hp = D_0071A04E[t->set].v; /* full health: its set's maxHp (byte 0x1E) */
                t->prevAct[0] = t->act[0];
                t->prevAct[1] = t->act[1];
                t->act[0] = ZOMBIE_ACT_DOWNED;
                t->act[1] = 1; /* get up (Zombie_GetUpPoseA) */
                t->act[2] = 0;
                Zombie_SetWait(t);
                Enemy_SetEventCode(t, 3); /* tell the others: it gets up */
            }
        }
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 5: /* piece 5 (set by other code): lie dead (piece 3) */
        t->act[2] = 3;
        Zombie_SetMotionBlend(t, 0x32, 0);
        t->posture = 2;
        break;
    case 6: /* piece 6 (set by other code): lie alive (piece 1), with a get-up wait by difficulty */
        t->act[2] = 1;
        t->timer1 = Enemy_RollWaitByDifficulty(t, t->unkC2A);
        t->timer0 = (random_number(1) % 120 + 0x3C) / gFrameStep;
        Zombie_SetMotionBlend(t, 0x32, 0);
        t->posture = 2;
        break;
    }
}

/* A File 1 zombie comes in by a door. It is drawn, put at the spot its set's door gives (Char_StartDoorOrPose), up to
   30 units to the left or right at random, and keeps that spot. Then the door request it got there picks its piece:
   kind 7, it walks in (motion 8) as the door swings open (piece 1); kinds 0x1A and 0x29, by the door's state: open,
   it walks in; a door it waits at, it stands (piece 2); an ordinary door, the door opens while it waits a second
   (piece 3); shut, it waits in the doorway (piece 4); kinds 1 to 6, 0x27 and 0x28, it waits in the doorway. With no
   request it stays at piece 0. You see a zombie come through a door.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInDoor), piece 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ComeInDoorStart(Thing *t) {
    SavedView *v = (SavedView *)t;
    Vec3 off;
    s32 id;

    t->visible = 1; /* drawn */
    t->shadow = 0; /* no shadow yet */
    if (gEnemySets[t->set].dead & 8) { /* its set's tint mark: tint its model as when it was hit */
        create_three_model_works(t, 3);
    }
    v->active = 0; /* no door request yet */
    v->kind = 0;
    id = D_0071A054[t->set * 0x60]; /* its set's door (place, byte 0x24) */
    Char_StartDoorOrPose(1, id, t); /* puts it at the door's spot (saved, savedYaw) and may set a door request */
    t->rot[1] = v->savedYaw;
    *(Vec3 *)t->pos = v->saved;
    /* up to 30 units to the left or right of the spot, at random */
    off.x = (f32)(random_number(1) % 60 - 0x1E);
    off.z = 0.0f;
    off.y = 0.0f;
    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] += off.x;
    t->pos[2] += off.z;
    FIELD(t, Vec3, 0xD48) = *(Vec3 *)t->pos; /* its door spot (0xD48) */
    if (v->active != 0) { /* a door request: its kind (the door zone's kind) picks the piece */
        switch (v->kind) {
        default:
            return;
        case 0:
            break;
        case 7: /* kind 7: the door swings open as it walks in (piece 1) */
            t->act[2] = 1;
            t->shadow = 1;
            FIELD(t, u8, 0xD7A) = 1;
            t->timer1 = D_006E56E0[D_0071A06E[t->set].v]; /* one of eight walk-in times (30 a second) */
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            Switch_SetUpFromZone(t, id);
            break;
        case 0x1A: /* kinds 0x1A and 0x29: by the door's state */
        case 0x29:
            switch (Switch_GetStatus(id)) {
            case 1: /* open: walk in as for kind 7 */
            case 6:
                t->act[2] = 1;
                t->shadow = 1;
                FIELD(t, u8, 0xD7A) = 1;
                t->timer1 = D_006E56E0[D_0071A06E[t->set].v];
                Zombie_SetMotionBlend(t, 8, 0);
                Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
                Switch_SetUpFromZone(t, id);
                break;
            case 5: /* a door it waits at: stand (piece 2) */
                t->act[2] = 2;
                Zombie_SetMotionBlend(t, 0, 0);
                Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
                break;
            case 4: /* an ordinary door: it opens (the door model moves) while the zombie waits a second (piece 3) */
                t->act[2] = 3;
                FIELD(t, u8, 0xD7A) = 1;
                t->timer1 = 0x1E;
                Actor_StartDoorModelProgram(t, v->arg);
                Zombie_SetMotionBlend(t, 0, 0);
                Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
                break;
            default: /* shut: wait in the doorway (piece 4, motion 0x57) */
                t->act[2] = 4;
                Zombie_SetMotionBlend(t, 0x57, 0);
                break;
            }
            break;
        case 1: /* the other kinds it knows: wait in the doorway (piece 4, motion 0x57) */
        case 3:
        case 2:
        case 4:
        case 5:
        case 6:
        case 0x27:
        case 0x28:
            t->act[2] = 4;
            Zombie_SetMotionBlend(t, 0x57, 0);
            break;
        }
    }
}

/* As Zombie_ComeInDoorStart, for a door linked to another room: it first reads where the door's link leads
   (read_zone_link_endpoint). For a link of bank 1 or more it is put at the door's spot as usual. For bank 0 it finds
   its spot by the door's pose place (Char_FindPosePlace; nothing more happens this frame when there is none) and
   trips any door zone within 50 units of the point 60 units in front of it, which sets its door request. Then the
   same choice of piece by the request's kind and the door's state.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 6 (Zombie_ComeInLinkedDoor), piece 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ComeInLinkedDoorStart(Thing *t) {
    SavedView *v = (SavedView *)t;
    u8 bank;
    u8 unused1;
    u8 unused2;
    Vec3 pt;
    Vec3 rot;
    Vec3 off;
    s32 id;

    t->visible = 1; /* drawn */
    t->shadow = 0;
    id = D_0071A054[t->set * 0x60];
    if (read_zone_link_endpoint(id, &bank, &unused1, &unused2)) {
        if (bank != 0) {
            Char_StartDoorOrPose(1, id, t);
            t->rot[1] = v->savedYaw;
            *(Vec3 *)t->pos = v->saved;
        } else {
            if (Char_FindPosePlace(id, t, &v->saved, &v->savedYaw, 0) == 0) {
                return;
            }
            t->rot[1] = v->savedYaw;
            *(Vec3 *)t->pos = v->saved;
            /* trip any door zone (kind 4) within 50 units of the point 60 units in front of it, which sets its door
               request */
            pt.x = 0.0f;
            pt.y = 0.0f;
            pt.z = 60.0f;
            Actor_RotateVector(t, &pt.x, &rot.x);
            pt.x = t->pos[0] + rot.x;
            pt.y = t->pos[1] + rot.y;
            pt.z = t->pos[2] + rot.z;
            v->active = 0;
            v->kind = 0;
            Zone_Trigger(50.0f, &pt.x, t, 4);
        }
        off.x = (f32)(random_number(1) % 60 - 0x1E);
        off.z = 0.0f;
        off.y = 0.0f;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[2] += off.z;
        FIELD(t, Vec3, 0xD48) = *(Vec3 *)t->pos;
        if (v->active != 0) {
            switch (v->kind) {
            default:
                return;
            case 0:
                break;
            case 7:
                t->act[2] = 1;
                t->shadow = 1;
                FIELD(t, u8, 0xD7A) = 1;
                t->timer1 = D_006E56E0[D_0071A06E[t->set].v];
                Zombie_SetMotionBlend(t, 8, 0);
                Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
                Switch_SetUpFromZone(t, id);
                break;
            case 0x1A:
            case 0x29:
                switch (Switch_GetStatus(id)) {
                case 1:
                case 6:
                    t->act[2] = 1;
                    t->shadow = 1;
                    FIELD(t, u8, 0xD7A) = 1;
                    t->timer1 = D_006E56E0[D_0071A06E[t->set].v];
                    Zombie_SetMotionBlend(t, 8, 0);
                    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
                    Switch_SetUpFromZone(t, id);
                    break;
                case 5:
                    t->act[2] = 2;
                    Zombie_SetMotionBlend(t, 0, 0);
                    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
                    break;
                case 4:
                    t->act[2] = 3;
                    FIELD(t, u8, 0xD7A) = 1;
                    t->timer1 = 0x1E;
                    Actor_StartDoorModelProgram(t, v->arg);
                    Zombie_SetMotionBlend(t, 0, 0);
                    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
                    break;
                default:
                    t->act[2] = 4;
                    Zombie_SetMotionBlend(t, 0x57, 0);
                    break;
                }
                break;
            case 1:
            case 3:
            case 2:
            case 4:
            case 5:
            case 6:
            case 0x27:
            case 0x28:
                t->act[2] = 4;
                Zombie_SetMotionBlend(t, 0x57, 0);
                break;
            }
        }
    }
}
