/* FILE 2 ONLY | game > enemies > common update > common_update_f2.c */
/* What every enemy shares in File 2, and the messages about enemies that the machines of an online game send each
   other.

   Why the messages: in an online game each enemy is run by one machine (the one that runs its room). So that every
   player sees the same enemy in the same place doing the same thing, that machine sends a short message whenever the
   enemy changes, and the others copy it.

   A message has a number (the Msg number at the end of a function's name). A function whose name starts with Write
   puts what the other machines need into the message being sent (and into the enemy set, the record each machine keeps
   for every enemy in the scenario); one whose name starts with Apply reads it on the other machine and puts the enemy
   in the state it names. Where the enemy is in a room this machine has not loaded, only its enemy set is changed.
   Apply functions answer the enemy they changed, or none when it is not in this room. The game picks a Write or Apply
   function from its table of message handlers by the message number; none of them is called by name.

   Words used here:
   - action and step: most enemies share their action numbers: 1 moving about, 2 attacking, 3 hurt, 4 down or dead,
     5 hidden or waiting to appear. The step is the part of the action it is in.
   - hidden step: the step of action 5 an enemy waits in, plus one (0 when it is not hiding). Its set keeps it too.
   - hit details: who hit the enemy and how: the type and number of the one who hit it, the type and number of whoever
     fired the shot (0xFF when no one did), the kind of hit and which way it reels.
   - packed position: a position squeezed into fewer bytes for the message (encode_float_xyz writes it,
     decode_int_xyz reads it back).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "vu0.h"
#include "options.h"
#include "gamecond.h"
#include "rwork.h"
#include "enemy.h"
#include "item.h"
#include "sce.h"
#include "actor_f2.h"
#include "actorm.h"
#include "effect.h"
#include "game.h"
#include "object.h"
#include "talkcond.h"
#include "thing.h"
#include "job.h"
#include "enemy_update.h"
#include "enemy_update_f2.h"
#include "rusted_rods.h"
#include "game_enemies_common_update_decls.h"
#include "shared_decls.h"
#include "alpha_hunter_actions.h"
#include "enemy_splash.h"
#include "game_enemies_common_update_file_types.h"
#include "game_player_decls.h"
#include "enums/enemy_type.h"
#include "enums/actor_type.h"

extern u8 gNpcPool[][0x1180];
extern ActorD gPlayers[];
/* Written this way so it rebuilds the original exactly; the game plays the same. match: no parameters listed, as
   Enemy_FollowPendingTargetF2 passes one more */
void Enemy_ForgetTargets();
extern u8 D_49010C[];

extern f32 D_24928C;
s32 Geom_HeadingTo(const f32 *a, const f32 *b);
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 range);
s32 Motion_PassesFrame(ActorD *a, u8 layer, f32 frame, f32 speed);
void func_00595390(s32 a, s32 b, s32 c, s32 d, f32 e);

s8 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(f32 *route, u8 node);
extern void (*D_0071EA20[])(ActorD *);
s32 is_locally_controlled_actor(ActorD *a);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);

/* A message that places an actor in action 3: its position, heading, health and bytes. */
typedef struct {
    s16 pos[3];         /* 0x00 */
    u8 pad6[2];
    s16 yaw;            /* 0x08 */
    s16 hp;             /* 0x0A */
    s16 unkC;           /* 0x0C */
    u8 unkE[5];         /* 0x0E */
} PlaceMsg;

/* A message with an actor's health and bytes. */
typedef struct {
    s16 hp;             /* 0x00 */
    u8 unk2[7];         /* 0x02 */
    u8 pad9[0xC - 0x9];
    s16 setHp;          /* 0x0C */
} StateMsg;

/* A message that starts a step of action 1. */
typedef struct {
    s16 unk0;           /* 0x00 */
    u8 step;            /* 0x02 */
    u8 unk3;            /* 0x03 */
} StepMsg;
extern u8 D_0071A004[];             /* (the message being written) */
ActorF2 *Enemy_FindActiveOfSet(EnemySet *set);   /* the set's actor, if it is in the room */


/* The halfwords of an actor from 0xC read as an array. */
typedef struct {
    u8 pad00[0xC];
    s16 pair[4]; /* 0x0C */
} ActorPairD;
extern ShortMsgD gNetMsg;
extern u8 D_0071A00C[];
extern s16 D_0071A00E[];
u8 * append_low_order_integer_bits(s32 v, u8 *p, s8 bit, s8 n, s8 *end);
u8 *decode_int_xyz(s32 *out, u8 *src, s32 mode, u8 *flag);

void Enemy_WriteActionTargetMsg47();
void Enemy_WriteDeadStartBytes(ActorF2 *a, EnemySet *set);

/* The actor's rows of ten halfwords from 0xC00, one row per packed group. */
typedef struct {
    u8 pad000[0xC00];
    s16 row[6][10]; /* 0xC00 */
} ActorRows;
u8 * read_low_order_integer_bits(s32 *out, u8 *p, s8 bit, s8 n, s8 *end);

/* When its set carries the "follow" mark (this clears it), makes an enemy go after the player or NPC whose number it
   keeps as its target number.

   When the game runs it: online, when another machine sends message 88 (Enemy_ApplyFollowMsg88).
   In: a, the enemy. Out: 1 when it took them as its target; 0 when the mark was not there or its type never does
   this (its entry in the per-type table of hold times is 0).

   It forgets its other targets, holds on to this one for its type's number of seconds (from that table) and for 5
   seconds on a second timer, and its interest in them is set to the highest value (8191).

   You see the enemy turn on that player. Play runs at 30 frames a second: the code counts each second as 60 divided
   by the frame step (2 in play), which is 30 frames.
   Name: worked out from what it does.

   How the games differ: File 1's Enemy_FollowPendingTarget does the same with File 1's fields.

   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_FollowPendingTargetF2(ActorD *a) {
    u8 *flags = &gEnemySetsDead[a->set * 0x60];
    s16 speed;
    ActorD *owner;

    if (!(*flags & 0x20)) {
        return 0;
    }
    *flags &= ~0x20;
    speed = D_00737A90[a->kind];
    if (speed == 0) {
        return 0;
    }
    Enemy_ForgetTargets(a, flags);
    a->unkC4E = speed * (s16)(60 / gFrameStep);
    a->unkC50 = 300 / gFrameStep;
    a->unkCB0 |= 0x20;
    owner = &gPlayers[a->unkC43];
    if (owner->type == ACTOR_TYPE_PLAYER) {
        a->target = &gPlayers[owner->index];
        a->unkC42 = 0;
    } else {
        a->target = gNpcPool[owner->index];
        a->unkC42 = 1;
    }
    a->unkC00[a->unkC42][a->unkC43] = 0x1FFF;
    return 1;
}

/* Tells whether an enemy is still holding someone in its grip: it is attacking (action 2) and its "holding" mark is on
   (the Neptune shark keeps its own byte for this). A character held by an enemy asks it every frame (the held steps:
   by a zombie, a dog, the gamma hunter and others) and gets free when the answer is 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
u8 Enemy_HasActionTwoFlag(Enemy *t) {
    ActorD *a = (ActorD *)t;

    if (a->act[0] != 2) {
        return 0;
    }
    switch (a->kind) {
    case ENEMY_NEPTUNE:
        return a->unkD00;
    }
    return (a->unkCB0 & 0x2000) != 0;
}

/* Starts the next step of one enemy with the position and angles of another, and writes the position to its enemy set.
   Runs when one enemy takes over from another (func_00652820 calls it); you see it appear where the other stood. The
   code has a mistake here (marked @bug below): the set gets the x coordinate three times.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_CopyPoseAndAdvanceStep(ActorD *src, ActorD *dst) {
    EnemySet *set;

    dst->act[1]++;
    *(Vec3 *)dst->pos = *(Vec3 *)src->pos;
    *(Rot4 *)dst->rot = *(Rot4 *)src->rot;
    set = &gEnemySets[dst->set];
    /* @bug: the x coordinate is stored three times; y and z never reach the set. */
    set->pos[0] = (s32)dst->pos[0];
    set->pos[1] = (s32)dst->pos[0];
    set->pos[2] = (s32)dst->pos[0];
}

/* Returns the first of the four players listed for the enemy that is in play and neither dead nor fading out, or 0.
   Runs when an enemy is set up and needs a first player to aim at (the G mutant, the caterpillar, the queen leech and
   others).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 Enemy_FindFirstPlayerInPlay(Thing *t) {
    ActorD *a = (ActorD *)t;
    s16 i;

    for (i = 0; i < 4; i++) {
        u8 id = a->unkBCE[i];

        if (gPlayers[id].active != 0 && !(gPlayers[id].unkBB8.word & 0x140)) {
            return id;
        }
    }
    return 0;
}

/* Sets the enemy's colour to full white at full opacity, so it is drawn as normal again. Runs when an enemy comes
   back into view, for example a zombie coming back through a door or the alpha hunter appearing.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_SetFullColour(ActorF2 *a) {
    a->unkCE6 = 0xFF;
    a->unkCE5 = 0xFF;
    a->unkCE4 = 0xFF;
    a->unkCE7 = 0xFF;
}

/* Counts a kill for a player: adds one, up to 100, to that player's kill count.

   It counts only when asked to (the caller passes 1, as both callers do) and when a script does not move the enemy
   (its set's "scripted" mark is not 1). The killer is whoever fired the shot (the last two numbers); when no one did
   (type 0xFF), it is the one who hit it (the two numbers before). Only a player (type 0) is counted.

   Runs when an enemy dies from a hit (Enemy_ApplyHitDamage), and online when another machine sends who killed one
   (message 4).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_CountKillForPlayer(ActorD *rec, s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 kind;
    s32 slot;
    u8 *count;

    if (a != 0) {
        kind = d & 0xFF;
        if (rec->unk2B != 1) {
            slot = e & 0xFF;
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: a one-case switch
               branches to the case instead of around it. */
            switch (kind) {
            case 0xFF:
                kind = b & 0xFF;
                slot = c & 0xFF;
                break;
            }
            if (!(kind & 0xFF)) {
                count = &D_49010C[slot & 0xFF];
                if (++*count >= 100) {
                    *count = 100;
                }
            }
        }
    }
}

/* Brings a hidden enemy out: clears its hidden step (the step it waited in) and its set's, and tells the other
   players. With flag 0 it sends message 50 (0x32: the hidden step only); else it first makes the nearest route point
   its goal and sends message 30 (0x1E: the set's place and hidden step).

   Runs when a zombie waiting to appear, or waiting behind a door, comes out; you see it start to move.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ClearHiddenStep(Thing *t, s32 flag) {
    t->unkC2B = 0;
    gEnemySets[t->set].hiddenStep = 0;
    if (flag == 0) {
        Enemy_SendChangedMessage(t, 0x32);
    } else {
        Nav_GetNodePos(t->goalPos, flGetHierarchySI(t->pos, -1));
        Enemy_SendChangedMessage(t, 0x1E);
    }
}

/* Moves an actor by a short distance it is given, turned to point at a place, unless it is already within the given
   range of that place (in game units). Only the sideways and forward parts move it; its height stays.

   Runs each frame a zombie walks up to a door or to the spot in front of one; you see it shuffle into place.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void move_actor_by_rotated_offset(Actor *a, f32 range, f32 *target, f32 *offset) {
    f32 v[3];
    u16 yaw;

    if (Enemy_IsPointWithinRange(target, a->pos, range) == 0) {
        yaw = (s16)Geom_HeadingTo(a->pos, target);
        *(Vec3 *)v = *(Vec3 *)offset;
        flvecRotY(v, D_24928C * (s32)yaw / 65536.0f);
        a->pos[0] += v[0];
        a->pos[2] += v[2];
    }
}

/* Once the actor's animation passes the given frame, starts a camera move with the value 1, 2, 4 or 8 (2 to the power
   of `bit`). func_00595390 starts it; the animations' screen shakes and the scripts' camera steps use the same
   function. Enemy type 32's animation events call it; bit 0 falls on its footsteps, so most likely the screen shakes
   as it steps (a guess).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Actor_TriggerOnMotionFrame(s32 frame, ActorD *a, s32 bit, f32 speed) {
    if (Motion_PassesFrame(a, 0, (f32)frame, speed)) {
        func_00595390(0, 0, 6, 0, (f32)(1 << bit));
    }
}

/* Action 5 of a player character or NPC, being held by an enemy (a zombie's or a dog's grab, a bite): runs the step
   it is in, from the table of held steps (one per kind of grab). Each frame it sets four status marks whose uses are
   not known yet. On the step's first frame it sets one more mark, stops hits and bumping into things from reaching it,
   clears two more values (not known yet) and, on the machine that plays the character, stops keeping the direction it
   held since the last camera cut.

   Runs every frame a character is held; you see it struggle in the enemy's grip.
   Name: worked out from what it does.

   How the games differ: File 1's Actor_RunActionFive sets other status flags and does not change contactFlags.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_RunActionFiveF2(ActorD *a) {
    a->unkBB8.word |= 0x04000000;
    a->unkBE8 = 0;
    a->unkBB8.word |= 0x400;
    a->unkBB8.word |= 0x8000;
    a->moveFlags |= 0x4000;
    if (a->act[2] == 0) {
        a->unkBBC.word |= 0x400000;
        a->contactFlags |= 1;
        a->unk544 &= ~1;
        a->unkBA8 = 0;
        if (is_locally_controlled_actor(a) == 1) {
            a->unkFBA = 0;
            a->unkFB8 = 0;
        }
    }
    D_0071EA20[a->act[1]](a);
}

/* Puts a character back to standing (action 1, the standing animation) and tells the other players.
   Runs from the table of character steps when a character comes out of a special action; you see it stand up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_ReturnToStanding(DrawObjFull *t) {
    t->motionKind = 0; /* what others see it doing: nothing special */
    t->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
    /* Back to action 1 (moving about normally), standing. */
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 1;
    t->act[3] = 0;
    Char_SaveStart(t); /* remember where it stands as this begins */
    Char_StartMotion(t, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    Char_SendUpdate(t, 1); /* (online) send its new step to the other players' machines */
}

/* Message 4, write: puts the player who killed the enemy into the message. The killer is whoever fired the shot that
   hit it; when no one did, it is the one who hit it directly. Only a player (type 0) is written.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteKillCreditMsg4(ActorF2 *a) {
    u8 value;
    u8 player;

    player = a->hitterOwnerType;
    if (player != 0xFF) {
        value = a->hitterOwnerIndex;
    } else {
        player = a->hitterType;
        value = a->hitterIndex;
    }
    if (player == 0) {
        D_0071A004[0] = value;
    }
}

/* Message 8, apply: gives an enemy set the health the message carries and, if its enemy is here, the enemy too; that
   also switches off the set's wait timer.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyHealthMsg8(EnemySet *set, s16 *msg) {
    ActorF2 *a;

    set->hp = *msg;
    a = Enemy_FindActiveOfSet(set);
    if (a == NULL) {
        return NULL;
    }
    gEnemySetTimer[a->set] = 0xFF;
    a->hp = *msg;
    return a;
}

/* Message 9, write: puts the set's wait timer and one of the enemy's values (not known yet) into the message, and
   keeps that value in the set too. The wait timer counts down once every 5 seconds; when it runs out the set's enemy
   comes back.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteSetTimerMsg9(ActorD *a, EnemySet *set) {
    set->unk21 = a->unkBB6;
    D_0071A004[0] = gEnemySetTimer[a->set];
    D_0071A005[0] = a->unkBB6;
}

/* Message 9, apply: sets the set's wait timer to the sender's plus one (at most 254; 255 is off) and takes the other
   value in the message (not known yet). The timer counts down once every 5 seconds.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplySetTimerMsg9(EnemySet *set, u8 *msg) {
    gEnemySetTimer[set->index] = msg[0];
    gEnemySetTimer[set->index]++;
    if (gEnemySetTimer[set->index] == 0xFF) {
        gEnemySetTimer[set->index] = 0xFE;
    }
    set->unk21 = msg[1];
    return NULL;
}

/* Writes the enemy's whole state: its position, heading, posture and health go to its set; its action and step, two
   more values (not known yet), heading, health, the set's dead mark, its packed position and its posture go to the
   message.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteAllFieldsMsg(ActorF2 *a, EnemySet *set) {
    u16 i;
    u16 j;
    s8 end;
    u8 *next;
    ActorAltF2 *alt = (ActorAltF2 *)a;
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the later reads go
       through this second pointer, which keeps the actor in its saved register from the start. */
    ActorF2 *self = (ActorF2 *)alt;

    set->pos[0] = (s32)a->pos[0];
    set->pos[1] = (s32)a->pos[1];
    set->pos[2] = (s32)a->pos[2];
    set->rot[1] = a->rot[1];
    set->posture = alt->unkBBB;
    set->hp = a->hp;
    for (i = 0; i < 4; i++) {
        gNetMsg.act[i] = self->act[i];
    }
    for (j = 0; j < 2; j++) {
        gNetMsg.half[j] = ((ActorPairD *)self)->pair[j];
    }
    *(s16 *)D_0071A00C = self->rot[1];
    D_0071A00E[0] = self->hp;
    D_00760618[0] = set->dead;
    end = 0;
    next = encode_float_xyz(self->pos, D_00760610, 0, &end);
    append_low_order_integer_bits(alt->unkBBB, next, end, 4, &end);
}

/* Message 20, apply: moves a set's enemy to the x position in the message and starts step 3 of its attack (action 2).
   It also sets one more value (not known yet) and stops hits and bumping into things from reaching it.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyPlaceXMsg20(EnemySet *set, s16 *msg) {
    ActorF2 *a = Enemy_FindActiveOfSet(set);

    if (a != NULL) {
        a->pos[0] = *msg;
        a->act[0] = 2;
        a->act[1] = 3;
        a->act[3] = 0;
        a->act[2] = 0;
        a->unkC55 = 1;
        a->contactFlags |= 1;
    }
    return a;
}

/* Message 28, write: puts the enemy's position and heading in its set, and its step of moving about (action 1), its
   timer and one more value (not known yet) in the message.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteMoveStepMsg28(ActorF2 *a, EnemySet *set) {
    set->pos[0] = (s32)a->pos[0];
    set->pos[1] = (s32)a->pos[1];
    set->pos[2] = (s32)a->pos[2];
    set->rot[1] = a->rot[1];
    *(u8 *)D_0071A006 = a->act[1];
    *(s16 *)D_0071A004 = a->timer1;
    D_00760607[0] = a->unkCFF;
}

/* Message 28, apply: puts a set's enemy in the step of moving about (action 1) that the message names, with its timer
   and the other value Message 28 carries. Answers the enemy, or none.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyMoveStepMsg28(EnemySet *set, StepMsg *msg) {
    ActorF2 *a = Enemy_FindActiveOfSet(set);

    if (a == NULL) {
        return NULL;
    }
    a->act[0] = 1;
    a->act[1] = msg->step;
    a->act[2] = 0;
    a->act[3] = 0;
    a->timer1 = msg->unk0;
    a->unkCFF = msg->unk3;
    return a;
}

/* Message 29, apply: starts a set's enemy being hurt (action 3) with the position, heading, health and hit details of
   the message. Answers the enemy, or none.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyHurtStartMsg29(EnemySet *set, PlaceMsg *msg) {
    ActorF2 *a = Enemy_FindActiveOfSet(set);

    if (a == NULL) {
        return NULL;
    }
    a->contactFlags |= 1;
    a->pos[0] = msg->pos[0];
    a->pos[1] = msg->pos[1];
    a->pos[2] = msg->pos[2];
    a->rot[1] = msg->yaw;
    a->unkCFC = msg->unkC;
    a->hp = msg->hp;
    a->hitterType = msg->unkE[0];
    a->hitterIndex = msg->unkE[1];
    a->hitterOwnerType = msg->unkE[2];
    a->hitterOwnerIndex = msg->unkE[3];
    a->hitKind = msg->unkE[4];
    a->act[0] = 3;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    return a;
}

/* Message 30, apply: gives a set the place in the message (a packed position) and its hidden step. This is where the
   set's enemy will be, for example the route point a zombie leaves its hiding place for.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyGoalMsg30(EnemySet *set, u8 *src) {
    s32 v[3];
    u8 flag = 0;

    decode_int_xyz(v, src, 0, &flag);
    set->pos[0] = v[0];
    set->pos[1] = v[1];
    set->pos[2] = v[2];
    set->hiddenStep = src[7];
    return NULL;
}

/* Writes the enemy's whole state for the other players' machines, as Enemy_WriteAllFieldsMsg does, with three
   differences: the set gets one of the enemy's values (not known yet) in place of its posture, and the message also
   carries two more of the set's values (not known yet) beside its dead mark.

   Which message and which enemy use it is not known yet: no C code calls it (the game reaches it through its table of
   message writers).
   Games: File 2 only.
   Versions: Japanese. */
void func_006EB720(ActorF2 *a, EnemySet *set) {
    u16 i;
    u16 j;
    s8 end;
    u8 *next;
    ActorAltF2 *alt = (ActorAltF2 *)a;
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the later reads go
       through this second pointer, as in Enemy_WriteAllFieldsMsg. */
    ActorF2 *self = (ActorF2 *)alt;

    set->pos[0] = (s32)a->pos[0];
    set->pos[1] = (s32)a->pos[1];
    set->pos[2] = (s32)a->pos[2];
    set->rot[1] = a->rot[1];
    set->hp = a->hp;
    set->unk39 = a->unkD93;
    for (i = 0; i < 4; i++) {
        gNetMsg.act[i] = self->act[i];
    }
    for (j = 0; j < 2; j++) {
        gNetMsg.half[j] = ((ActorPairD *)self)->pair[j];
    }
    *(s16 *)D_0071A00C = self->rot[1];
    D_0071A00E[0] = self->hp;
    D_00760618[0] = set->unk43a;
    D_00760619[0] = set->dead;
    D_0076061A[0] = set->unk39;
    end = 0;
    next = encode_float_xyz(self->pos, D_00760610, 0, &end);
    append_low_order_integer_bits(alt->unkBBB, next, end, 4, &end);
}

/* Writes the enemy's whole state for the other players' machines, the same as func_006EB720 except that the message
   leaves out the last of the set's values. Which message and which enemy use it is not known yet: no C code calls it
   (the game reaches it through its table of message writers).
   Games: File 2 only.
   Versions: Japanese. */
void func_006EB9E0(ActorF2 *a, EnemySet *set) {
    u16 i;
    u16 j;
    s8 end;
    u8 *next;
    ActorAltF2 *alt = (ActorAltF2 *)a;
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the later reads go
       through this second pointer, as in Enemy_WriteAllFieldsMsg. */
    ActorF2 *self = (ActorF2 *)alt;

    set->pos[0] = (s32)a->pos[0];
    set->pos[1] = (s32)a->pos[1];
    set->pos[2] = (s32)a->pos[2];
    set->rot[1] = a->rot[1];
    set->hp = a->hp;
    set->unk39 = a->unkD93;
    for (i = 0; i < 4; i++) {
        gNetMsg.act[i] = self->act[i];
    }
    for (j = 0; j < 2; j++) {
        gNetMsg.half[j] = ((ActorPairD *)self)->pair[j];
    }
    *(s16 *)D_0071A00C = self->rot[1];
    D_0071A00E[0] = self->hp;
    D_00760618[0] = set->unk43a;
    D_00760619[0] = set->dead;
    end = 0;
    next = encode_float_xyz(self->pos, D_00760610, 0, &end);
    append_low_order_integer_bits(alt->unkBBB, next, end, 4, &end);
}

/* Message 40, write: puts the enemy's position, heading and posture in its set, then writes the message with
   Enemy_WriteInterestStepMsg43 (still machine code: it writes a packed position and the enemy's interest). It keeps
   the other
   machines' copy of the enemy where this one is.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WritePlaceByteFullMsg40(Thing *t, EnemySet *set) {
    set->pos[0] = (s32)t->pos[0];
    set->pos[1] = (s32)t->pos[1];
    set->pos[2] = (s32)t->pos[2];
    set->rot[1] = t->rot[1];
    set->posture = t->posture;
    Enemy_WriteInterestStepMsg43(t, set);
}

/* Message 41, write: the same as message 40, but the message is written by Enemy_WriteInterestStepMsg44 (still machine
   code; it too
   writes a packed position and the enemy's interest). How messages 40 and 41 differ in the game is not known yet.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WritePlaceByteFullMsg41(Thing *t, EnemySet *set) {
    set->pos[0] = (s32)t->pos[0];
    set->pos[1] = (s32)t->pos[1];
    set->pos[2] = (s32)t->pos[2];
    set->rot[1] = t->rot[1];
    set->posture = t->posture;
    Enemy_WriteInterestStepMsg44(t, set);
}

/* Message 42, write: puts the enemy's position and heading in its set, then writes the message with Enemy_WriteHitMsg
   (still machine code: it writes a packed position and clears the set's follow mark). It keeps the other machines'
   copy of the enemy where this one is.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WritePlaceFullMsg42(Thing *t, EnemySet *set) {
    set->pos[0] = (s32)t->pos[0];
    set->pos[1] = (s32)t->pos[1];
    set->pos[2] = (s32)t->pos[2];
    set->rot[1] = t->rot[1];
    Enemy_WriteHitMsg(t, set);
}

/* Message 46, write: puts the enemy's position and heading in its set, then writes the rest as message 47 does
   (Enemy_WriteActionTargetMsg47, still machine code; by its name, the enemy's action and target).
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WritePlaceFullMsg46(Thing *t, EnemySet *set) {
    set->pos[0] = (s32)t->pos[0];
    set->pos[1] = (s32)t->pos[1];
    set->pos[2] = (s32)t->pos[2];
    set->rot[1] = t->rot[1];
    Enemy_WriteActionTargetMsg47(t, set);
}

/* Message 50, write: puts the enemy's number and its hidden step (the step it waits in while hiding, plus one) in the
   message; the set keeps the hidden step too.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteNumberByteMsg50(ActorD *a, EnemySet *set) {
    D_0071A004[0] = a->index;
    D_0071A005[0] = a->unkC48;
    set->hiddenStep = D_0071A005[0];
}

/* Message 52, write: puts the enemy's number and its set's script count (for zombies, how many script commands it has
   run) in the message, and keeps the count in the set it is given.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteSetByteMsg52(ActorD *a, EnemySet *set) {
    D_0071A004[0] = a->index;
    D_0071A005[0] = gEnemySets[a->set].scriptStep;
    set->unk39 = D_0071A005[0];
}

/* Message 52, apply: gives the set the script count of the message (for zombies, how many script commands it has
   run).
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplySetByteMsg52(EnemySet *set, u8 *msg) {
    set->unk39 = msg[1];
    return NULL;
}

/* Message 53, apply: gives a set the place in the message (a packed position) and sets its script count back to 0.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyPlaceMsg53(EnemySet *set, u8 *src) {
    s32 pos[3];
    u8 flag = 0;

    decode_int_xyz(pos, src, 0, &flag);
    set->pos[0] = pos[0];
    set->pos[1] = pos[1];
    set->pos[2] = pos[2];
    set->unk39 = 0;
    return NULL;
}

/* Message 54, apply: puts a set's enemy in action 2 (for most enemies, attacking) with no health left (health -1, the
   set's too) and gives it the first shared hit shape (the shape shots test against). Other death messages use
   action 4, down or dead. Answers the enemy, or none.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyDeathMsg54(EnemySet *set) {
    ActorF2 *a;

    set->hp = -1;
    a = Enemy_FindActiveOfSet(set);
    if (a == NULL) {
        return NULL;
    }
    a->act[0] = 2;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    a->hitShape = gSharedHitShapes[0];
    a->hp = -1;
    return a;
}

/* Message 56, write: puts the route point the enemy goes to next, and one more value about its route (not known yet),
   in the message.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteRouteBytesMsg56(ActorF2 *a) {
    D_0071A004[0] = a->unkCB7;
    D_0071A005[0] = a->unkCB6;
}

/* Message 56, apply: gives a set's enemy the next route point and the other route value of the message. Answers the
   enemy, or none.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyRouteBytesMsg56(EnemySet *set, u8 *msg) {
    ActorF2 *a = Enemy_FindActiveOfSet(set);

    if (a == NULL) {
        return NULL;
    }
    a->unkCB7 = msg[0];
    a->unkCB6 = msg[1];
    return a;
}

/* Message 57, write: puts the route point the enemy's set was last at (0xFF when it is off its route) in the
   message.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteSetFlagsMsg57(ActorF2 *a) {
    D_0071A004[0] = gEnemySets[a->set].unk3B[5];
}

/* Message 57, apply: gives the set the route point the message carries, the one it was last at (0xFF: off its
   route).
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplySetFlagsMsg57(EnemySet *set, u8 *msg) {
    set->unk3B[5] = *msg;
    return NULL;
}

/* Message 63, apply: gives a set and its enemy the health of the message, the enemy the hit details, and sets a mark
   on the enemy (not known yet). Answers the enemy, or none.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyHitBytesMsg63(EnemySet *set, StateMsg *msg) {
    ActorF2 *a;

    set->hp = msg->setHp;
    a = Enemy_FindActiveOfSet(set);
    if (a == NULL) {
        return NULL;
    }
    a->unkD6D = 1;
    a->hp = msg->hp;
    a->hitterType = msg->unk2[0];
    a->hitterIndex = msg->unk2[1];
    a->hitterOwnerType = msg->unk2[2];
    a->hitterOwnerIndex = msg->unk2[3];
    a->hitKind = msg->unk2[4];
    a->hitMotion = msg->unk2[6];
    a->unkB37 = msg->unk2[5];
    return a;
}

/* Message 66, write: puts the enemy's position, heading and health in its set, which is marked dead, and one of the
   enemy's values (not known yet) in the message.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteDeadMsg66(ActorF2 *a, EnemySet *set) {
    set->pos[0] = (s32)a->pos[0];
    set->pos[1] = (s32)a->pos[1];
    set->pos[2] = (s32)a->pos[2];
    set->rot[1] = a->rot[1];
    set->hp = a->hp;
    set->dead |= 1;
    D_0071A004[0] = a->unkD00;
}

/* Message 66, apply: puts a set's enemy down dead (action 4) with no health left, gives it the value of the message
   (not known yet), makes it impossible to hit, and marks the set dead. Answers the enemy, or none.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyDeadMsg66(EnemySet *set, u8 *msg) {
    ActorF2 *a;

    set->hp = -1;
    set->dead = 1;
    a = Enemy_FindActiveOfSet(set);
    if (a == NULL) {
        return NULL;
    }
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->contactFlags |= 1;
    a->unkD00 = *msg;
    a->act[0] = 4;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    a->hp = -1;
    return a;
}

/* Does what Enemy_ApplyHitBytesMsg63 does, with two differences: the set takes the health the enemy gets (not the
   set's own health in the message), and the mark it sets on the enemy is a different one (not known yet). Which
   enemy type uses it is not known yet: no C code calls it (the game reaches it through its table of message
   handlers).
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyHitBytesSameAsMsg63(EnemySet *set, StateMsg *msg) {
    ActorF2 *a;

    set->hp = msg->hp;
    a = Enemy_FindActiveOfSet(set);
    if (a == NULL) {
        return NULL;
    }
    a->padD44[0] = 1;
    a->hp = msg->hp;
    a->hitterType = msg->unk2[0];
    a->hitterIndex = msg->unk2[1];
    a->hitterOwnerType = msg->unk2[2];
    a->hitterOwnerIndex = msg->unk2[3];
    a->hitKind = msg->unk2[4];
    a->hitMotion = msg->unk2[6];
    a->unkB37 = msg->unk2[5];
    return a;
}

/* Puts a set's enemy down dead (action 4) with no health left, at the set's position, with the step of dying and the
   hit details (and how hard it was hit) from the message; makes it impossible to hit and marks the set dead. Answers
   the enemy, or none. It reads what Message 89 writes.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyDeadStartToSet(EnemySet *set, u8 *msg) {
    ActorF2 *a;

    set->hp = -1;
    set->dead = 1;
    a = Enemy_FindActiveOfSet(set);
    if (a == NULL) {
        return NULL;
    }
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->contactFlags |= 1;
    a->act[0] = 4;
    a->act[1] = msg[0];
    a->act[2] = 0;
    a->act[3] = 0;
    a->pos[0] = set->pos[0];
    a->pos[1] = set->pos[1];
    a->pos[2] = set->pos[2];
    a->unkB37 = msg[7];
    a->hitStrength = msg[1];
    a->hitterType = msg[2];
    a->hitterIndex = msg[3];
    a->hitterOwnerType = msg[4];
    a->hitterOwnerIndex = msg[5];
    a->hitKind = msg[6];
    a->hitMotion = msg[8];
    a->hp = -1;
    return a;
}

/* Message 76, apply: gives a set the place in the message (a packed position) and its hidden step; it does exactly
   what Enemy_ApplyGoalMsg30 does.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyGoalMsg76(EnemySet *set, u8 *src) {
    s32 v[3];
    u8 flag = 0;

    decode_int_xyz(v, src, 0, &flag);
    set->pos[0] = v[0];
    set->pos[1] = v[1];
    set->pos[2] = v[2];
    set->hiddenStep = src[7];
    return NULL;
}

/* Message 89, write: writes what Enemy_WriteDeadStartBytes writes: the place, the step of dying and the hit details of
   an enemy that has just died.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteDeadStartMsg89(ActorF2 *a, EnemySet *set) {
    Enemy_WriteDeadStartBytes(a, set);
}

/* Message 90, apply: gives a set the place in the message (a packed position) and its hidden step; it does exactly
   what Enemy_ApplyGoalMsg30 does.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyGoalStepMsg90(EnemySet *set, u8 *src) {
    s32 v[3];
    u8 flag = 0;

    decode_int_xyz(v, src, 0, &flag);
    set->pos[0] = v[0];
    set->pos[1] = v[1];
    set->pos[2] = v[2];
    set->hiddenStep = src[7];
    return NULL;
}

/* Writes the enemy's interest in a given number of players or NPCs (one row of its interest table) into a message,
   squeezed to 13 binary digits each (0 to 8191, the full interest scale), and returns where the message has got to.

   Runs online when message 25 is written, so the other machines know who the enemy is after.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 *Enemy_PackInterest(ActorF2 *a, u8 *p, s8 bit, s8 *end, u16 group, u16 count) {
    ActorRows *rows = (ActorRows *)a;
    s8 cur = bit;
    u16 i;

    for (i = 0; i < count; i++) {
        p = append_low_order_integer_bits(rows->row[group][i], p, cur, 13, &cur);
    }
    *end = cur;
    return p;
}

/* Reads the enemy's interest in a given number of players or NPCs (one row of its interest table) from a message,
   13 binary digits each (0 to 8191), and returns where the message has got to. It undoes Enemy_PackInterest.

   Runs online when message 25 arrives; the enemy on your screen goes after the same player.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 *Enemy_UnpackInterest(ActorF2 *a, u8 *p, s8 bit, s8 *end, u16 group, u16 count) {
    ActorRows *rows = (ActorRows *)a;
    s8 cur = bit;
    s32 value;
    u16 i;

    for (i = 0; i < count; i++) {
        p = read_low_order_integer_bits(&value, p, cur, 13, &cur);
        rows->row[group][i] = value;
    }
    *end = cur;
    return p;
}

/* Answers 0: the entry in the per-type table of pose checks for types that do not slide to a sent place. The game
   reaches it through Enemy_CanSlideToSavedPose online, when another machine sends where an enemy is.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_ZeroHandlerC(Thing *t) {
    return 0;
}

/* Does nothing: the entry in the per-type table of slide starts for types without a slide. The game reaches it
   through Enemy_StartSlideToSavedPose online.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_EmptyHandlerD(Thing *t) {
}

/* A number for each enemy type, read when an enemy changes the player it goes for. What it counts is not known yet. */
u8 D_00737A90[64] = {
    0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 5, 5, 0, 0, 0, 0, 0, 5, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
