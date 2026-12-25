/* FILE 2 ONLY | game > player > player_32_f2.c */
/* File 2's small pieces of monsters and characters, not yet sorted into their own folders: monsters starting a new
   action with fresh waits, the scissortail's answers to hits and walls, the lion's animation events, the crow's
   take-off, two eased moves along a line, reloading while a button is held, three room jobs (scripted waits and camera
   shots), and finding a person or monster by its number.

   A monster or character runs one action at a time (act[0]: 1 normal moves, 2 attacking or aiming, 3 hurt, 4 dead), a
   step of it (act[1]) and pieces of the step (act[2], act[3]). Frames: the game runs at 30 a second, where gFrameStep
   is 2 (it is 1 only in File 2's COLLECTION, at 60 a second); a count of sixtieths of a second divided by it gives
   frames.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "actor_f2.h"
#include "actorm.h"
#include "effect.h"
#include "enemy.h"
#include "game.h"
#include "item.h"
#include "object.h"
#include "options.h"
#include "talkcond.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "gamecond.h"
#include "rwork.h"
#include "motionm.h"
#include "thing.h"
#include "job.h"
#include "vu0.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "collection_f2.h"
#include "giant_moth.h"
#include "game_player_types.h"
#include "game_setup.h"
#include "game_enemies_scissortail_decls.h"
#include "game_items_item_actions_decls.h"
#include "player_32_f2_decls.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"

void func_00562600(ActorF2 *a);
void func_0056A380(ActorF2 *a);
void func_0058D640(Thing *t);
void Enemy_RollStepTimer(Actor *a);
void Scissortail_BuildMatrixAndMove(Actor6c *a);
void *Npc_FindInUseByModel(s32 n, s32 a);
void Char_SaveStart(ActorF2 *a);
void Char_SendUpdate(ActorF2 *a, s32 kind);
void func_00659200(ActorF2 *a);


void Scissortail_PickNextStep(DrawObjFull *o);
void Scissortail_StartMotion(DrawObjFull *t, s32 motion);

/* Reads byte unkBCD of a character (what it holds is not known yet).
   Code note: read through an inline, which keeps the original's order of the argument loads (match).

   Games: File 2 only.
   Versions: Japanese. */
static inline s32 RelocKey(ActorD *a) {
    return a->unkBCD;
}
/* pointer registers: the original keeps the addresses of delta[1], delta[2], from[1] and from[2] in s3 to s6; 81 words
   off */
#ifdef NON_MATCHING
#endif
/* delay slots: the original leaves the chance constants out of the bc1t delay slots; 54 words off */

/* The motion fields of an actor using an item: the event frame and the track flags. */

/* Advances an item use: uses the item when the motion's event frame is crossed and moves on to the next action once
   the motion has played out and the stack is used up or the local player lets go. */
void Char_LoadWhileHeld(DrawObjFull *o, ItemSlot *it, u8 nextAct);

/* Advances an item use: uses the item when the motion's event frame is crossed and moves on to the next action once
   the motion has played out and the stack is used up or the local player lets go. */
void Char_LoadWhileHeldB(DrawObjFull *o, ItemSlot *it, u8 nextAct);

/* Advances an item use: uses the item when the motion's event frame is crossed and moves on to the next action once
   the motion has played out and the stack is used up or the local player lets go. */
void Char_LoadWhileHeldC(DrawObjFull *o, ItemSlot *it, u8 nextAct);

extern void (*D_0074EC50[])(Thing *t);

extern void (*D_0074EC88[])(Thing *);

void Enemy_StepThrown(Thing *t);
void Enemy_StepKnockedBack(Thing *t);
extern void (*jtbl_0074ECB0[])(Thing *);
extern void (*jtbl_0074FFD0[])(Thing *);
void func_005B29C0(Thing *t, s32 a);
extern void (*jtbl_24A408[2])(Thing *t);
extern void (*jtbl_007501B0[])(Thing *t);
extern void (*jtbl_0074ECD0[])(Thing *t);
extern void (*jtbl_0074FF60[])(Thing *t);
extern void (*jtbl_0074FFB0[])(Thing *t);
extern void (*jtbl_00750140[])(Thing *t);
extern void (*jtbl_00750170[])(Thing *t);

/* An NPC's conversation turn work, at 0x10C0. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))

void Npc_StepConversationTurn(Npc *n, NpcCycle *c);
void Actor_QueueReaction(Thing *t, s32 code);

void *EnemySet_FindRouteList(void *rec);
void EnemySet_AdvanceRouteCursor(void *rec, void *seq);

/* Starts a new action and step for a monster of table D_00717C20 (player_28_f2.c): the old ones are kept, the waits
   are set (func_00562600), and the others are told (message 0x18).

   Games: File 2 only.
   Versions: Japanese. */
void func_005625B0(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    func_00562600(a);
    a->unkC54 = 0x18;
}

/* Sets a monster's waits when it starts a new step, so it does not act like clockwork: in action 1 step 0 a random
   variant (0 to 2) and a wait of 300 to 479 ticks (5 to 8 seconds; a tick is a sixtieth of a second); in action 3 step
   0 a random variant; in action 4 step 0 a wait by the difficulty (Enemy_RollWaitByDifficulty, row unkC47). Runs from
   func_005625B0 and Enemy_Step.

   Games: File 2 only.
   Versions: Japanese. */
void func_00562600(ActorF2 *a) {
    a->timer1 = 0; /* no wait unless a case below sets one */
    if (a->act[0] == 1 && a->act[1] == 0) {
        /* A random number from 0 to 2 picks the variant. The wait is 300 to 479 ticks (a tick is a sixtieth of a
           second), divided by the ticks in a frame to make frames. */
        a->act[3] = (u16)random_number(1) % 3;
        a->timer1 = ((u16)random_number(1) % 180 + 300) / gFrameStep;
    } else if (a->act[0] == 3 && a->act[1] == 0) {
        a->act[3] = (u16)random_number(1) % 3;
    } else if (a->act[0] == 4 && a->act[1] == 0) {
        /* unkC47 says which row of difficulty waits this enemy uses */
        a->timer1 = Enemy_RollWaitByDifficulty((Thing *)a, a->unkC47);
    }
}

/* Starts motion on all layers when the character or monster is not already playing it; otherwise plays it on one
   frame. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_StartMotionIfNew(DrawObjFull *o, s32 motion) {
    if (o->motionTracks[0].motion != motion) {
        start_motion_on_all_tracks_set_two(o, motion, 0.0f, 10.0f);
    } else {
        Actor_AdvanceMotionTracks(o, 1.0f);
    }
}

/* As func_005625B0 for another monster (its waits from func_0056A380; message 0x18).

   Games: File 2 only.
   Versions: Japanese. */
void func_0056A330(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    func_0056A380(a);
    a->unkC54 = 0x18;
}

/* As Actor_StartMotionIfNew, a copy used by another monster's steps (func_00579C50, func_0057A140).

   Games: File 2 only.
   Versions: Japanese. */
void func_0057A6E0(DrawObjFull *o, s32 motion) {
    if (o->motionTracks[0].motion != motion) {
        start_motion_on_all_tracks_set_two(o, motion, 0.0f, 10.0f);
    } else {
        Actor_AdvanceMotionTracks(o, 1.0f);
    }
}

/* The water monster's step 7 (table D_007186E0): it slides over 20 frames to a set place and heading while it plays
   motion 1 (or 2 when it runs), a twentieth of the move and turn each frame; then it is put exactly there and goes
   back to the action, step and waits it had kept.

   Games: File 2 only.
   Versions: Japanese. */
void func_0058C3C0(DrawObjFull *o) {
    Enemy *e = (Enemy *)o; /* the same enemy, for its slide members */

    o->moveFlags = 5;
    o->extraItems[6] = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        e->slideTime = 0x14;
        e->slideStep[0] /= e->slideTime;
        e->slideStep[1] /= e->slideTime;
        e->slideStep[2] /= e->slideTime;
        e->slideTurn /= e->slideTime;
        if (e->slideRun != 0) {
            Char_StartMotionIfNew(o, 2, 0.0f);
            Actor_SetTrackRestartMarks(o);
        } else {
            Char_StartMotionIfNew(o, 1, 0.0f);
            Actor_SetTrackRestartMarks(o);
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f);
        Vec3_Add(o->pos, e->slideStep, o->pos);
        o->rot[1] = o->rot[1] + e->slideTurn;
        if (--e->slideTime <= 0) {
            *(Vec3 *)o->pos = *(Vec3 *)e->slideEnd;
            o->rot[1] = e->slideHeading;
            o->act[0] = e->slideAct[0];
            o->act[1] = e->slideAct[1];
            o->act[2] = e->slideAct[2];
            o->act[3] = e->slideAct[3];
            o->timer0 = e->slideTimer0;
            o->timer1 = e->slideTimer1;
        }
        break;
    }
}

/* As func_005625B0 for the water monster (its waits from func_0058D640; message 1).

   Games: File 2 only.
   Versions: Japanese. */
void func_0058D5F0(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    func_0058D640((Thing *)a);
    a->unkC54 = 1;
}

/* Starts a new action and step for a monster: the old ones are kept, the waits are set (Enemy_RollStepTimer), and the
   others are told (message 1). Many monsters' steps call it. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_SetAction(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    Enemy_RollStepTimer(&a->actor);
    a->unkC54 = 1;
}

/* Reaction 0x29 (File 2's reaction table): the character stands (action 1, step 0) under a script's control (status
   bit 0x1000, unkBE8 set), and the other players' machines are told.

   How the games differ: File 1's slot is set_actor_action_one_snapshot (commands.c).

   Games: File 2 only.
   Versions: Japanese. */
void func_00601BB0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    a->unkBB8 |= 0x1000;
    ((ActorAltF2 *)a)->unkBE8 = 1;
    Char_SendUpdate(a, 1);
}

/* The scissortail's hurt step 1: it plays its recoil (motion 0x20) and, when that ends, picks the recovery that fits
   its health. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Scissortail_RecoilThenRecover(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Scissortail_StartMotion(o, 0x20);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Scissortail_PickNextStep(o);
        }
        break;
    }
}
/* delay slots: the original leaves the chance constants out of the bc1t delay slots; 54 words off */
#ifdef NON_MATCHING

/* What the scissortail does after a hit: a chance by how much health it has left (4, 8, 20 or 80 per cent); on a hit
   of the chance it starts action 1 step 9 or 4 (and piece 2 in two steps), else it picks an answer to its target.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Scissortail_ReactToHit(ActorD *a) {
    f32 ratio;
    u16 chance;
    u8 owner;

    if ((a->unkC56 & 1) && a->unkBB8.byte[3] == 0) {
        ratio = (f32)a->hp / (f32)a->maxHp;
        if (!(ratio < D_249238)) {
            chance = 4;
        } else if (!(ratio < D_2492C8)) {
            chance = 8;
        } else {
            chance = 0x50;
            if (!(ratio < D_2491B0)) {
                chance = 0x14;
            }
        }
        if (random_number(1) % 100 < chance) {
            owner = *(u8 *)0x4912BD;
            if (owner == get_first_room_owner(a->room)) {
                Scissortail_SetAction((Enemy *)a, 1, 9);
                switch (a->motion) {
                case 0x1F:
                case 0x1E:
                    a->act[2] = 2;
                    break;
                }
            } else {
                Scissortail_SetAction((Enemy *)a, 1, 4);
            }
            return;
        }
    }
    Scissortail_ReactToTarget((Enemy *)a);
}
#endif

/* Looks a set distance to one side of the scissortail (a quarter turn left or right of yaw) for a wall; when there is
   one it turns away (action 1 step 3, or 8 in steps 4 to 8) and answers 1. Scissortail_FollowSurfaceEdge calls it.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Scissortail_CheckSideWall(ActorD *a, s16 yaw, s8 side) {
    s32 kind;
    Vec3 to = D_006DE7B0;
    f32 hit[3];
    f32 normal[3];
    s32 angle;

    Vec3_Scale(&to.x, &to.x, a->unkBC);
    if (side == 0) {
        angle = (s16)(yaw + 0x4000);
    } else {
        angle = (s16)(yaw - 0x4000);
    }
    flvecRotY(&to.x, D_24928C * (s32)(u16)(s16)angle / 65536.0f);
    Vec3_Add(&to.x, &to.x, a->pos);
    if (Grid_ShortenSegment(a->pos, &to.x, hit,
            normal, 0x20FFFF, 0, &kind) != 0) {
        if (a->act[1] >= 4 && a->act[1] < 9) {
            Scissortail_SetAction((Enemy *)a, 1, 8);
        } else {
            Scissortail_SetAction((Enemy *)a, 1, 3);
            a->act[3] = side ^ 1;
        }
        return 1;
    }
    return 0;
}

/* A monster's tilt: in action 1 step 0xB it keeps last frame's position, then builds its tilt (the quaternion at
   0xD30, a set of four numbers for a turn) from the vector at 0xD18 and sets its matrix. Enemy_ApplyTiltAndMoveByType
   calls it.

   Games: File 2 only.
   Versions: Japanese. */
void func_00630E60(Actor6c *a) {
    if (a->act[0] == 1 && a->act[1] == 0xB) {
        a->pos80[0] = a->pos[0];
        a->pos80[1] = a->pos[1];
        a->pos80[2] = a->pos[2];
    }
    Quat_AlignToAxis((f32 *)a->unkD30, (f32 *)a->unkD18, a->unkBBB);
    Scissortail_BuildMatrixAndMove(a);
}

/* Puts a monster in action 1, step 0xC (gEnemySlideStarts entry 0x24).

   Games: File 2 only.
   Versions: Japanese. */
void func_00630FE0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xC;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* After a hit on our own player (Char_TakePendingHit): with a weapon flagged 8 in gWeapons it counts unkFCA up (to
   255); otherwise it keeps the item in hand (unkC8C) in unkC8F, sets bit 0x20 of unkD96 and keeps its number in unkDA6
   (what these are for is not known yet).

   Games: File 2 only.
   Versions: Japanese. */
void func_00631C50(ActorD *a) {
    if (a->type == ACTOR_TYPE_PLAYER && a->kind == gGamePlayerNo[0]) {
        if (gWeapons[a->unkCB8].flags & 8) {
            if (a->unkFCA < 0xFF) {
                a->unkFCA++;
            }
            return;
        }
        a->unkC8F = a->unkC8C;
        a->unkD96 |= 0x20;
        a->unkDA6 = a->kind;
    }
}

/* Answers 1 when a poisoned character (status bit 2) gives off its poison effect now: not with flag 0x10000 set, and
   only while it walks, runs, backs away or turns (motion kinds 1, 2, 3, 7, 0x22 to 0x24, 0x2E, 0x2F, or 0x1A outside
   step 0x34) or aims (action 2, step 0x32). Effect_SpawnUnderOwnerPeriodically calls it.
   Code note: case 0x1A runs on into the list.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00633B30(ActorD *a) {
    if (!(a->unkBB8.word & 2)) {
        return 0;
    }
    if (a->unkBBC.word & 0x10000) {
        return 0;
    }
    switch (a->motionKind) {
    case 0x1A:
        if (a->act[1] == 0x34) {
            break;
        }
        /* fall through */
    case 1:
    case 2:
    case 3:
    case 7:
    case 0x2E:
    case 0x2F:
    case 0x22:
    case 0x23:
    case 0x24:
        return 1;
    }
    if (a->act[0] == 2 && a->act[1] == 0x32) {
        return 1;
    }
    return 0;
}

/* Stops a character's head look: its mode, turn, angles, the one it looks at and the wait before the next look are all
   cleared. Char_UpdateHeadLook calls it. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_ResetHeadLook(DrawObjFull *o) {
    o->headAngle[1] = 0;
    o->headAngle[0] = 0;
    o->lookStep[1] = 0;
    o->lookStep[0] = 0;
    o->lookMode = 0;
    o->lookTime = 0;
    o->lookWait = 0;
    o->lookAt = NULL;
}

/* Answers 1 while a character aims: action 2 at step 1 or 0x32, or step 2 with a weapon flagged 8 in gWeapons. Name:
   worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_IsAiming(ActorD *a) {
    if (a->act[0] != 2) {
        return 0;
    }
    switch (a->act[1]) {
    case 1:
    case 0x32:
        return 1;
    case 2:
        if (gWeapons[a->unkCB8].flags & 8) {
            return 1;
        }
        break;
    }
    return 0;
}
/* pointer registers: the original keeps the addresses of delta[1], delta[2], from[1] and from[2] in s3 to s6; 81 words
   off */
#ifdef NON_MATCHING

/* Gives the point a fraction x / y of the way from `from` to `to`, eased so the move starts and ends gently (a Hermite
   curve). Many held-and-carried steps use it to move a character into place over a few frames. Name: worked out from
   what it does.

   Games: File 2 only.
   Versions: Japanese. */
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 x, f32 y) {
    f32 delta[3];
    f32 t;
    f32 scale;

    if (y == 0.0f) {
        t = 1.0f;
    } else {
        t = x / y;
    }
    scale = plFCVFcurveInterpolateHermite(t, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    delta[0] = to[0] - from[0];
    delta[1] = to[1] - from[1];
    delta[2] = to[2] - from[2];
    scale *= flAbs(flvecCalcLength(delta));
    flvecNormalize(delta);
    delta[0] *= scale;
    delta[1] *= scale;
    delta[2] *= scale;
    out[0] = from[0] + delta[0];
    out[1] = from[1] + delta[1];
    out[2] = from[2] + delta[2];
}

/* As interpolate_position_smooth with another curve, which starts slowly and ends fast (start slope 0, end slope 3).
   Char_HeldAndTakenAway uses it. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Vec3_BlendSpeedingUp(f32 *out, f32 *from, f32 *to, f32 x, f32 y) {
    f32 delta[3];
    f32 t;
    f32 scale;

    if (y == 0.0f) {
        t = 1.0f;
    } else {
        t = x / y;
    }
    scale = plFCVFcurveInterpolateHermite(t, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 3.0f);
    delta[0] = to[0] - from[0];
    delta[1] = to[1] - from[1];
    delta[2] = to[2] - from[2];
    scale *= flAbs(flvecCalcLength(delta));
    flvecNormalize(delta);
    delta[0] *= scale;
    delta[1] *= scale;
    delta[2] *= scale;
    out[0] = from[0] + delta[0];
    out[1] = from[1] + delta[1];
    out[2] = from[2] + delta[2];
}
#endif

/* Clears status bit 0x08000000 of a character (after a hit, Char_TakePendingHit).

   Games: File 2 only.
   Versions: Japanese. */
void func_0063A420(ActorF2 *a) {
    a->unkBB8 &= ~0x08000000;
}

/* Clears a player's frame count at 0xD2C (after a hit, Char_TakePendingHit).

   Games: File 2 only.
   Versions: Japanese. */
void func_0063AAE0(DrawObjFull *p) {
    if (p != NULL && p->type == ACTOR_TYPE_PLAYER) {
        p->unkD28 = 0;
    }
}

/* Finds a person or monster by its number: 0xFF none; 0x80 to 0x87 the players; 0x88 and up the NPCs
   (Npc_FindInUseByModel); below 0x80 the monster of that enemy set. The aiming code uses it. Name: worked out from
   what it does.

   Games: File 2 only.
   Versions: Japanese. */
void *Actor_FindByNumber(u8 id) {
    u32 n;
    u8 obj;

    if (id == 0xFF) {
        return NULL;
    }
    n = id & 0x7F;
    if (id & 0x80) {
        if (n < 8) {
            return &gPlayers[n];
        }
        return Npc_FindInUseByModel(n - 8, 0xFF);
    }
    obj = gEnemySets[n].obj;
    if (obj == 0xFF) {
        return NULL;
    }
    return gEnemyPool[obj];
}

/* Reloading while the button is held: at the animation's event frame one load goes in (Char_UseItem); when the
   animation reaches its end it moves on to piece nextAct if the weapon is full, the load ran out (answer 3), or our
   own player has let go of use item (0x800). Name: worked out from what it does.
   Code note: the early return keeps the branch into this arm with an empty delay slot (match).

   Games: File 2 only.
   Versions: Japanese. */
void Char_LoadWhileHeld(DrawObjFull *o, ItemSlot *it, u8 nextAct) {
    UseMotionView *v = (UseMotionView *)o;

    if (Motion_PassesFrame(o, 1, v->eventFrame, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->items[o->loadPlace], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    Actor_AdvanceMotionTracks(o, o->motionSpeed);
    if (v->trackFlags & 0x40) {
        if (it->count == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == gGamePlayerNo[0] && !(o->ctrl.cur & CTRL_USE_ITEM)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            /* (match: this return keeps the branch into this arm with an empty delay slot) */
            return;
        }
    }
}

/* The same as Char_LoadWhileHeld, a second copy for another weapon's reload. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_LoadWhileHeldB(DrawObjFull *o, ItemSlot *it, u8 nextAct) {
    UseMotionView *v = (UseMotionView *)o;

    if (Motion_PassesFrame(o, 1, v->eventFrame, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->items[o->loadPlace], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    Actor_AdvanceMotionTracks(o, o->motionSpeed);
    if (v->trackFlags & 0x40) {
        if (it->count == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == gGamePlayerNo[0] && !(o->ctrl.cur & CTRL_USE_ITEM)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            /* (match: this return keeps the branch into this arm with an empty delay slot) */
            return;
        }
    }
}

/* The same as Char_LoadWhileHeld, a third copy. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_LoadWhileHeldC(DrawObjFull *o, ItemSlot *it, u8 nextAct) {
    UseMotionView *v = (UseMotionView *)o;

    if (Motion_PassesFrame(o, 1, v->eventFrame, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->items[o->loadPlace], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    Actor_AdvanceMotionTracks(o, o->motionSpeed);
    if (v->trackFlags & 0x40) {
        if (it->count == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == gGamePlayerNo[0] && !(o->ctrl.cur & CTRL_USE_ITEM)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            /* (match: this return keeps the branch into this arm with an empty delay slot) */
            return;
        }
    }
}

/* A monster's step (table D_00720090, entry 1): it is hidden and byte 0xC9E is set.

   Games: File 2 only.
   Versions: Japanese. */
void func_006538F0(ActorF2 *a) {
    a->visible = 0;
    a->unkC9E = 1;
}

/* The same as func_006538F0 (table D_00720090, entry 3).

   Games: File 2 only.
   Versions: Japanese. */
void func_00653E60(ActorF2 *a) {
    a->visible = 0;
    a->unkC9E = 1;
}

/* Starts a new action and step for a monster: the old ones are kept, the waits are set (func_00659200), and the others
   are told (message 1). Many monsters' steps call it. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ChangeAction(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    func_00659200(a);
    a->unkC54 = 1;
}

/* Puts a monster in action 1, step 0xE (gEnemySlideStarts entries 0x12 and 0x40).

   Games: File 2 only.
   Versions: Japanese. */
void func_0065B640(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xE;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Sets the colours of a model's first material when it is drawn (Actor_DrawByKindF2): for kind 0 with unk4 1 the
   colours from D_007202E0 and D_007202F0, otherwise grey (0.1 and 0.9 of full, its see-through amount kept).

   Games: File 2 only.
   Versions: Japanese. */
void f2_func_0065B660(void *obj) {
    ActorF2 *a = obj;
    Material *mat = &gMaterials[((Slot1468 *)a->model)->ids[0]];

    if (a->def == 0 && a->unk4 == 1) {
        ThingVec4 col = D_007202F0;
        *(ThingVec4 *)mat->col1 = D_007202E0;
        *(ThingVec4 *)mat->col2 = col;
        return;
    }
    mat->col1[0] = mat->col1[1] = mat->col1[2] = kOneTenth;
    mat->col2[0] = mat->col2[1] = mat->col2[2] = D_249148;
}

/* Online: keeps the server's answer to a pick-up (0xB4C) and the request it answers (0xB4D) for player n (counted from
   1).

   Games: File 2 only.
   Versions: Japanese. */
void func_0065F590(s32 n, s8 answer, s8 request) {
    DrawObjFull *p;

    if (is_session_submode_1_or_2() != 0) {
        p = &gPlayers[n - 1];
        p->serverAnswer = answer;
        p->serverAnswerTo = request;
    }
}

/* Clears the tables of who owns each claim when a session starts (Game_InitSession). Name: worked out from what it
   does.

   How the games differ: File 1's initialize_claim_owner_arrays also clears the pending commands.

   Games: File 2 only.
   Versions: Japanese. */
void Claim_ClearOwners(void) {
    memset(gWorldState.claimHolder, 0xFF, sizeof(gWorldState.claimHolder));
    memset(gClaimTimes, 0, sizeof(gClaimTimes));
    memset(gClaimCounts, 0, sizeof(gClaimCounts));
    memset(D_0048AE50, -1, sizeof(D_0048AE50));
}

/* The lion's animation events (enemy kind 0x21, the lion in Wild Things): as each of its animations passes set frames,
   it plays footsteps, roars and other sounds, and starts its attacks (Enemy_SetAttackAtFrame; some attacks depend on
   its variant). Speed is how far the animation moved this frame. Runs once a frame while it is in our room.

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_00697BA0(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x22, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x44, t, 0xB, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xBC, t, 0xB, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x134, t, 0xB, 1, speed);
        break;
    case 0x65:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x22, t, 0, 1, speed);
        Enemy_PlaySoundAtFrame(0x44, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(0x104, t, 0xA, 0, speed);
        break;
    case 0x6E:
        Enemy_PlayVariedSoundAtFrame(0x2C, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x64, t, 0, 1, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 9, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x88, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xB2, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xC8, t, 0xB, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xDE, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x118, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x13A, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x14A, t, 0xB, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x166, t, 0, 1, speed);
        break;
    case 0x6F:
        Enemy_PlayVariedSoundAtFrame(0x14, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x14, t, 0xD, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x36, t, 0, 1, speed);
        break;
    case 0x70:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0, 1, speed);
        break;
    case 0x78:
    case 0x79:
        Enemy_PlayVariedSoundAtFrame(0x1A, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x38, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x3C, t, 0xB, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x4A, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x6E, t, 0, 1, speed);
        break;
    case 0x7C:
    case 0x7D:
        Enemy_PlayVariedSoundAtFrame(2, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0, 1, speed);
        /* falls through into the events of motion 0x7E */
    case 0x7E:
        Enemy_PlayVariedSoundAtFrame(6, t, 9, 1, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 3, 0, speed);
        break;
    case 0x82:
        Enemy_PlayVariedSoundAtFrame(6, t, 9, 1, speed);
        Enemy_PlaySoundAtFrame(8, t, 3, 0, speed);
        break;
    case 0x83:
        Enemy_PlayVariedSoundAtFrame(6, t, 9, 1, speed);
        Enemy_PlaySoundAtFrame(8, t, 3, 0, speed);
        break;
    case 0xC8:
        Enemy_PlayVariedSoundAtFrame(6, t, 9, 1, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 8, 0, speed);
        Enemy_SetAttackAtFrame(0x16, t, 0, (u8)(t->def + 0x8B), speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0xF, 0, speed);
        break;
    case 0xCD:
        Enemy_PlayVariedSoundAtFrame(6, t, 9, 1, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 8, 0, speed);
        Enemy_SetAttackAtFrame(0x16, t, 0, (u8)(t->def + 0x95), speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0xF, 0, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x22, t, 9, 0, speed);
        break;
    case 0xCA:
        if (t->def == 0) {
            if (t->unk9 == 3) {
                Enemy_SetAttackAtFrame(0x18, t, 0, 0x8E, speed);
            } else {
                Enemy_SetAttackAtFrame(0x18, t, 0, 0x8D, speed);
            }
        } else {
            if (t->unk9 == 3) {
                Enemy_SetAttackAtFrame(0x18, t, 0, 0x90, speed);
            } else {
                Enemy_SetAttackAtFrame(0x18, t, 0, 0x8F, speed);
            }
        }
        Enemy_PlayVariedSoundAtFrame(6, t, 9, 1, speed);
        Enemy_PlaySoundAtFrame(8, t, 3, 0, speed);
        break;
    case 0x84:
    case 0xCB:
        Enemy_PlaySoundAtFrame(2, t, 2, 0, speed);
        break;
    case 0xCE:
        Enemy_PlaySoundAtFrame(0x2C, t, 0x12, 0, speed);
        break;
    case 0xCF:
        if (t->def == 0) {
            Enemy_SetAttackAtFrame(8, t, 0, 0xC5, speed);
            Enemy_SetAttackAtFrame(8, t, 0, 0xC1, speed);
            Enemy_SetAttackAtFrame(8, t, 0, 0xC2, speed);
        } else {
            Enemy_SetAttackAtFrame(8, t, 0, 0xC6, speed);
            Enemy_SetAttackAtFrame(8, t, 0, 0xC3, speed);
            Enemy_SetAttackAtFrame(8, t, 0, 0xC4, speed);
        }
        Enemy_PlaySoundAtFrame(2, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 0xF, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x24, t, 0, 1, speed);
        break;
    case 0xD0:
        if (t->def == 0) {
            Enemy_SetAttackAtFrame(8, t, 0, 0xC5, speed);
            Enemy_SetAttackAtFrame(8, t, 0, 0xC1, speed);
            Enemy_SetAttackAtFrame(8, t, 0, 0xC2, speed);
        } else {
            Enemy_SetAttackAtFrame(8, t, 0, 0xC6, speed);
            Enemy_SetAttackAtFrame(8, t, 0, 0xC3, speed);
            Enemy_SetAttackAtFrame(8, t, 0, 0xC4, speed);
        }
        Enemy_PlaySoundAtFrame(2, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 0xF, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x24, t, 0, 1, speed);
        break;
    case 0xCC:
        Enemy_SetAttackAtFrame(0x1A, t, 0, 0x97, speed);
        Enemy_PlayVariedSoundAtFrame(6, t, 9, 1, speed);
        Enemy_PlaySoundAtFrame(8, t, 3, 0, speed);
        /* falls through into the next motion's events */
    case 0x12C:
        if (t->unk8 != 4) {
            Enemy_PlayVariedSoundAtFrame(6, t, 5, 1, speed);
        }
        Enemy_PlaySoundAtFrame(0x4E, t, 4, 0, speed);
        break;
    case 0x12E:
        Enemy_PlayVariedSoundAtFrame(0xC, t, 0xB, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x5A, t, 9, 1, speed);
        break;
    case 0x130:
        if (t->unk8 == 4) {
            Enemy_PlaySoundAtFrame(0x10, t, 7, 0, speed);
        } else {
            Enemy_PlayVariedSoundAtFrame(0x10, t, 5, 1, speed);
        }
        Enemy_PlaySoundAtFrame(0xBA, t, 4, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x62, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x86, t, 0, 1, speed);
        break;
    case 0x131:
        Enemy_PlaySoundAtFrame(0x1A, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x94, t, 4, 0, speed);
        break;
    }
}

/* A crow's action: it picks its target, then runs its step.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F3020(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xa);
    D_0074EC50[t->act[1]](t);
}

/* A crow's action: it runs its step only while it has a target.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F4D00(Thing *t) {
    if (t->target != NULL) {
        D_0074EC88[t->act[1]](t);
    }
}

/* The crow's step 0xE (table D_0074EC50): the take-off, by piece: 0 begin (func_006F4DE0), 1 climb (func_006F4E50), 2
   and 3 the next pieces, 4 thrown, 5 knocked back.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F4D40(Thing *t) {
    switch (t->act[2]) {
    case 0:
        func_006F4DE0(t);
        break;
    case 1:
        func_006F4E50(t);
        break;
    case 2:
        func_006F4F30(t);
        break;
    case 3:
        func_006F50A0(t);
        break;
    case 4:
        Enemy_StepThrown(t);
        break;
    case 5:
        Enemy_StepKnockedBack(t);
        break;
    }
}

/* The crow's step 0xF (table D_0074EC50): the same pieces as func_006F4D40.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F5500(Thing *t) {
    switch (t->act[2]) {
    case 0:
        func_006F4DE0(t);
        break;
    case 1:
        func_006F4E50(t);
        break;
    case 2:
        func_006F4F30(t);
        break;
    case 3:
        func_006F50A0(t);
        break;
    case 4:
        Enemy_StepThrown(t);
        break;
    case 5:
        Enemy_StepKnockedBack(t);
        break;
    }
}

/* A monster's action: it marks its slot and runs its step.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F5A10(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    jtbl_0074ECB0[t->act[1]](t);
}

/* A falling monster lands: once its timer is set and it has come down to its resting height (0xD40), its landing runs
   (func_005B29C0) and the timer is cleared.
   Code note: the test reads through a whole-number address so the store does not share its base register (match).

   Games: File 2 only.
   Versions: Japanese. */
void func_006F64C0(Thing *t) {
    /* landed: run the landing once */
    if (t->timer0 != 0 && t->pos[1] <= FIELD(t, f32, 0xD40)) {
        func_005B29C0(t, 0);
        t->timer0 = 0;
    }
}

/* A monster's action while it cannot be hit: flags set (4, and 0x201: players and partners do not aim at it), hit
   timer held, then its step runs.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F6510(Thing *t) {
    t->moveFlags |= 4;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    jtbl_24A408[t->act[1]](t);
}

/* A monster's action: runs its step.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F6830(Thing *t) {
    jtbl_0074ECD0[t->act[1]](t);
}

/* A monster's step (table D_0074ECD0, entry 3): it is hidden and kept out of play (off the floor, nothing can hit it,
   no one aims at it), its set marked hidden at step 3.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F6B80(Thing *t) {
    t->visible = 0;
    t->moveFlags = 0x1F;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x209;
    FIELD(t, u8, 0xC48) = 3;
    gEnemySets[t->set].hiddenStep = 3;
}

/* Sends a monster that has a target after it (action 1, step 7), unless no wait runs and its interest in that person
   is under 250, when it goes on idling (Enemy_PickNextIdleStep). Its old action is kept and the others are told. The
   idle steps of several monsters call it. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_GoAfterTarget(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->timer3 == 0 && t->interest[(u8)t->targetIsNpc][t->targetIndex] <= 249) {
        Enemy_PickNextIdleStep(t);
        return;
    }
    t->nextStep = 7;
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    t->act[3] = 0;
    t->act[2] = 0;
    Enemy_InitStepTimer(t);
    t->tellOthers = 1;
}

/* Puts a monster in action 3 (hurt) at step 7 or 6, by a flag.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F74C0(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->noFloor != 0) {
        t->act[1] = 7;
    } else {
        t->act[1] = 6;
    }
}

/* Stores x, y and z in a three-number point. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Vec3_Set(f32 *p, f32 x, f32 y, f32 z) {
    p[0] = x;
    p[1] = y;
    p[2] = z;
}

/* A room job's first entry (table D_006D5E70, entry 0): the thing becomes kind 3 (variant 1), and the other gets
   reaction 5 (a script holds its controls).

   Games: File 2 only.
   Versions: Japanese. */
void func_006FC0C0(Thing *t, Thing *other) {
    t->unk4 = 1;
    t->unk5 = 0;
    t->index = 0;
    t->kind = 3;
    Actor_QueueReaction(other, 5);
}

/* A room job (table D_006D5E70, entry 1), once: for job argument 0x1D or 0x1E it gives the character its stand spot
   (4550, 0, 7740 facing half a turn, or 4550, 0, 7550 facing 0; game units) with a walk-on of 170, and queues reaction
   0x18. File 2's Job_InitFourTargetPoses.

   Games: File 2 only.
   Versions: Japanese. */
void func_006FC0F0(Job *j, Thing *o) {
    if ((s8)j->unk5 == 0) {
        j->unk5 = 1;
        if (j->args[0] == 0x1D) {
            o->standPos[0] = 4550;
            o->standPos[1] = 0;
            o->standPos[2] = 7740;
            o->standHeading = 0x8000;
            o->walkOn = 170.0f;
            Actor_QueueReaction(o, 0x18);
        }
        if (j->args[0] == 0x1E) {
            o->standPos[0] = 4550;
            o->standPos[1] = 0;
            o->standPos[2] = 7550;
            o->standHeading = 0;
            o->walkOn = 170.0f;
            Actor_QueueReaction(o, 0x18);
        }
    }
}

/* A room job (table D_0074FDA0, entry 0): it clears the byte at 0x491192, waits until that byte has every bit of
   args[0], then sets event flag args[1] as ours and ends. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Job_WaitForBitsSetFlag(Job *j) {
    s32 *args = j->args;

    switch (j->step) {
    case 0:
        D_00491192[0] = 0;
        j->step++;
    case 1:
        if (args[0] == (D_00491192[0] & (u8)args[0])) {
            EvFlag_PutAsOurs(args[1], 1);
            Job_Clear(j);
        }
        break;
    }
}

/* A room job (table D_0074FDA0, entry 2): a camera shot. It shows room camera args[0] for args[1] frames with our
   player held (reaction 5) and the status screen closed, then gives the camera and the player back (reaction 0).
   Code note: step 0 runs on into step 1.

   Games: File 2 only.
   Versions: Japanese. */
void func_006FD540(Job *j) {
    s32 *args = j->args;

    switch (j->step) {
    case 0:
        j->unkC = args[1];
        Actor_QueueReaction((Thing *)&gPlayers[gGame.playerNo], 5);
        Camera_ForceRoomCamera((u8)args[0], 0xFFFE);
        close_status_menu();
        j->step++;
    case 1:
        if (--j->unkC <= 0) {
            RoomCamera_ReleaseForced();
            Actor_QueueReaction((Thing *)&gPlayers[gGame.playerNo], 0);
            Job_Clear(j);
        }
        break;
    }
}

/* A room job (table D_0074FDA0, entry 3): as func_006FD540, but at the end it sets event flag args[2] as ours and
   keeps the camera.

   Games: File 2 only.
   Versions: Japanese. */
void func_006FD630(Job *j) {
    s32 *args = j->args;

    switch (j->step) {
    case 0:
        j->unkC = args[1];
        Actor_QueueReaction((Thing *)&gPlayers[gGame.playerNo], 5);
        Camera_ForceRoomCamera((u8)args[0], 0xFFFE);
        close_status_menu();
        j->step++;
    case 1:
        if (--j->unkC <= 0) {
            EvFlag_PutAsOurs(args[2], 1);
            Actor_QueueReaction((Thing *)&gPlayers[gGame.playerNo], 0);
            Job_Clear(j);
        }
        break;
    }
}

/* A monster's action (table D_0074FF30, entry 1): runs its step.

   Games: File 2 only.
   Versions: Japanese. */
void func_006FE890(Thing *t) {
    jtbl_0074FF60[t->act[1]](t);
}

/* Works out how a monster turns to face a point: frames is its turn speed per frame (0x10000 is a full turn), the
   nearer way round; timer0 gets how many frames the turn takes.

   Games: File 2 only.
   Versions: Japanese. */
void func_006FF600(Thing *t, Vec3 *target, s16 frames) {
    Vec3 v;
    u32 diff;
    u32 cur;
    s32 speed;

    v = *target;
    diff = (u16)Geom_HeadingTo(t->pos, (f32 *)&v);
    cur = (u16)t->rot[1];
    if (diff < cur) {
        diff += 0x10000;
    }
    diff -= cur;
    if (diff > 0x8000) {
        speed = frames * gFrameStep;
        t->turnStep = -speed;
        t->timer0 = (diff - 0x8000) / speed;
    } else {
        speed = frames * gFrameStep;
        t->turnStep = speed;
        t->timer0 = diff / speed;
    }
}

/* A monster's action (table D_0074FF30, entry 7): runs its step.

   Games: File 2 only.
   Versions: Japanese. */
void func_00700190(Thing *t) {
    jtbl_0074FFB0[t->act[1]](t);
}

/* A monster's action (table D_0074FF30, entry 3): it marks its slot and runs its step.

   Games: File 2 only.
   Versions: Japanese. */
void func_00701A70(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    jtbl_0074FFD0[t->act[1]](t);
}

/* An NPC's turn in the room's talk (Npc_StepConversationTurn); func_00703560 calls it.

   Games: File 2 only.
   Versions: Japanese. */
void func_00703720(Npc *n) {
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* Does nothing; func_00703560 calls it.

   Games: File 2 only.
   Versions: Japanese. */
void func_00703730(void) {
}

/* A monster's action (table D_00750110, entry 1): runs its step.

   Games: File 2 only.
   Versions: Japanese. */
void func_007046C0(Thing *t) {
    jtbl_00750140[t->act[1]](t);
}

/* A monster's action (table D_00750110, entry 2): runs its step.

   Games: File 2 only.
   Versions: Japanese. */
void func_00705060(Thing *t) {
    jtbl_00750170[t->act[1]](t);
}

/* As func_006FF600, a copy for another monster.

   Games: File 2 only.
   Versions: Japanese. */
void func_00705530(Thing *t, Vec3 *target, s16 frames) {
    Vec3 v;
    u32 diff;
    u32 cur;
    s32 speed;

    v = *target;
    diff = (u16)Geom_HeadingTo(t->pos, (f32 *)&v);
    cur = (u16)t->rot[1];
    if (diff < cur) {
        diff += 0x10000;
    }
    diff -= cur;
    if (diff > 0x8000) {
        speed = frames * gFrameStep;
        t->turnStep = -speed;
        t->timer0 = (diff - 0x8000) / speed;
    } else {
        speed = frames * gFrameStep;
        t->turnStep = speed;
        t->timer0 = diff / speed;
    }
}

/* A monster leaving by a door (Enemy_LeaveByDoorB): its set moves on along its route, it takes the route's next point,
   and goes through the link telling the others (kind 0x23, with a random number 0 to 7).

   Games: File 2 only.
   Versions: Japanese. */
void func_00707740(Thing *t, s8 a, void *b) {
    void *seq;
    Vec3 pt;

    seq = EnemySet_FindRouteList(&gEnemySets[t->set]);
    if (seq != NULL) {
        EnemySet_AdvanceRouteCursor(&gEnemySets[t->set], seq);
    }
    Enemy_PickRoutePoint(&pt, a, (s8)t->room);
    EnemySet_MoveThroughLinkAndTell(t, b, 0x23,
        (s16)(random_number(1) & 7));
}

/* A monster's action (table D_00750110, entry 3): it marks its enemy set, clears its "told the others" byte and runs
   its step.

   Games: File 2 only.
   Versions: Japanese. */
void func_00707EC0(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    t->toldOthers = 0;
    jtbl_007501B0[t->act[1]](t);
}

/* Answers 1 when the action a monster kept (slideAct[0]) is 1, 5 or 6. The two branches on def test the same.
   func_00708C60 calls it.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00708D00(Thing *t) {
    u8 act = t->slideAct[0];

    if (act == 1) {
        return 1;
    }
    if (t->def != 0) {
        if (act == 6) {
            return 1;
        }
        if (act == 5) {
            return 1;
        }
    } else {
        if (act == 6) {
            return 1;
        }
        if (act == 5) {
            return 1;
        }
    }
    return 0;
}
