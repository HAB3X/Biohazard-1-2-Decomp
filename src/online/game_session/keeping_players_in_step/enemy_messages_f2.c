/* FILE 2 ONLY | online > game session > keeping players in step > enemy_messages_f2.c */
/* Enemies online, File 2: the messages that keep an enemy the same on every console. The console that runs an enemy
   writes a message when the enemy changes (it turns to a player, is hurt, dies); the other consoles apply it to their
   copy. See common_update_f2.c for how messages work. Words used here:
     - a message number (4, 14, 24 ...) says what the message carries; each has a writer, an applier, or both.
     - an enemy's set (NetRecord) is the record every console keeps for one enemy of the room: where it is, its
       heading (the way it faces), its health. A message updates the set too, so an enemy made later starts right.
     - action numbers (act[0] to act[3]) are the enemy's current action and its steps (action 3 is being hurt,
       action 4 dying).
     - the interest table is how much the enemy cares about each player; it chases the one it cares about most.
     - the target is who the enemy goes for (bit 7 set: a computer-run partner, an NPC).
     - positions travel packed: the numbers squeezed into fewer bits to keep the message short.
     - the message being built is gNetMsg; the names D_0071A004 to D_0071A00E and D_00760607 to D_0076061D are its
       bytes 4 to 0x1D, named by their address (D_0071A004 is gNetMsg's byte 4).
   When they run: a Write function runs on the console that runs the enemy, at the moment the change it reports
   happens; an Apply function runs on every other console when that message comes in. No caller of them was found in
   the C: the enemy code reaches them by their addresses.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamecond.h"
#include "gamedecl.h"
#include "options.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "actor_f2.h"
#include "enemy_update.h"
#include "enemy_update_f2.h"
#include "crow_actions.h"
#include "shared_decls.h"
#include "session_keeping_players_in_step_decls.h"
#include "game_setup.h"
#include "game_enemies_common_update_f2_decls.h"
#include "enemy_messages_f2_externs.h"
#include "enums/actor_type.h"
#include "enemy_pack_interest_f2.h"

void EnemySet_ClearFollowFlag(u8 *w);

/* The short message record at gNetMsg: its four action bytes at 4 and two halfwords at 8. */

/* The short message record read with two action bytes at 4 and two halfwords at 6. */
typedef struct {
    u8 pad00[4];
    u8 act[2]; /* 0x04 */
    s16 half[2]; /* 0x06 */
} ShortMsgPair;

/* The tail of the short message record from 0xE, read as four bytes or as four halfwords. */
typedef struct {
    u8 pad00[0xE];
    u8 b[4]; /* 0x0E */
} MsgTailBytes;

typedef struct {
    u8 pad00[0xE];
    s16 h[4]; /* 0x0E */
} MsgTailHalves;

/* A message carrying a position as three halfwords, a heading and two action bytes. */
typedef struct {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    s16 z; /* 0x04 */
    u8 pad06[2];
    s16 yaw; /* 0x08 */
    s16 extra; /* 0x0A */
    u8 act0; /* 0x0C */
    u8 act1; /* 0x0D */
    u8 rest[1]; /* 0x0E */
} MsgPos;

/* A message that starts a player-bound actor: a position, a heading, a block of compact words from 0xA and the action
   bytes from 0x12. */
typedef struct {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    s16 z; /* 0x04 */
    u8 pad06[2];
    s16 yaw; /* 0x08 */
    u8 words[8]; /* 0x0A */
    u8 act0; /* 0x12 */
    u8 act1; /* 0x13 */
    u8 unk14; /* 0x14 */
    u8 player; /* 0x15 */
} MsgBound;

/* A message that starts an actor in action 3: a position, a heading, its health and the actor's bytes. */
typedef struct {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    s16 z; /* 0x04 */
    u8 pad06[4];
    s16 yaw; /* 0x0A */
    s16 hp; /* 0x0C */
    s16 unk0E; /* 0x0E */
    u8 act1; /* 0x10 */
    u8 pad11;
    u8 b12; /* 0x12 */
    u8 b13; /* 0x13 */
    u8 b14; /* 0x14 */
    u8 b15; /* 0x15 */
    u8 b16; /* 0x16 */
    u8 b17; /* 0x17 */
    u8 b18; /* 0x18 */
    u8 flag; /* 0x19 */
} MsgAct3;

/* A short message as it arrives: four action bytes and four halfwords at 4 (the last two overlap the packed values,
   which start at 8). */
typedef struct {
    u8 act[4]; /* 0x00 */
    s16 half[4]; /* 0x04 */
} ShortMsgIn;

/* A message as it arrives: four action bytes, two halfwords at 4, four at 8 and two bytes at 0x10. */
typedef struct {
    u8 act[4]; /* 0x00 */
    s16 pair[2]; /* 0x04 */
    s16 more[4]; /* 0x08 */
    u8 unk10; /* 0x10 */
    u8 unk11; /* 0x11 */
} MsgIn;

ActorF2 *Enemy_FindActiveOfSet(NetRecord *rec);
void Enemy_UnpackInterestRows(ActorF2 *a, u16 *words);

/* An actor's creation message as received from the network. */
typedef struct ActorMsg {
    u8 act[4]; /* 0x00 */
    s16 unk4[2]; /* 0x04 */
    s16 unk8; /* 0x08 */
    s16 unkA; /* 0x0A */
    u8 unkC; /* 0x0C */
} ActorMsg;

/* Answers 1 when point a is within range (in the game's distance units) of point b across the floor (x and z; height is
   not counted), else 0. Enemies use it to choose a step near a point (Enemy_ChooseStepNearPoint) and to move by an
   offset (move_actor_by_rotated_offset).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 range) {
    f32 dx = a[0] - b[0];
    f32 dz = a[2] - b[2];

    /* Code note: the answer is cut to one byte, as in the original. */
    return (s8)(Math_SafeSqrt(dx * dx + dz * dz) <= range);
}

/* Message 4, apply: counts a kill for the player the message names (for the results screen). Runs when another console
   reports that a player killed an enemy. Returns 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyKillCreditMsg4(void *a, u8 *p) {
    Enemy_CountKillForPlayer(a, 1, 0, p[0], 0xFF, 0xFF);
    return NULL;
}

/* Message 14, write: puts the enemy's position and heading in its set and the message, with its interest values (how
   much it cares about each player: the "score" in the name), timer, step and four bytes of its state whose use is not
   known yet (unkD39, unkCB7, unkD3B, unkD3C).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WritePlaceScoreMsg14(ActorF2 *a, NetRecord *rec) {
    u16 i;

    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    for (i = 0; i < 4; i++) {
        gNetMsg.more[i] = a->unkC00[i];
    }
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_00760614 = a->rot[1];
    *(s16 *)D_00760616 = a->timer1;
    D_00760618[0] = a->act[1];
    D_00760619[0] = a->unkD39;
    D_0076061A[0] = a->unkCB7;
    D_0076061B[0] = a->unkD3B;
    D_0076061C[0] = a->unkD3C;
}

/* Message 19, write: puts the enemy's position and heading in its set and the message, with its interest values (how
   much it cares about each player), step and target.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WritePlaceScoreStepMsg19(ActorF2 *a, NetRecord *rec) {
    u16 i;

    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_0071A00C = a->rot[1];
    for (i = 0; i < 4; i++) {
        ((MsgTailHalves *)&gNetMsg)->h[i] = a->unkC00[i];
    }
    D_00760616[0] = a->act[1];
    D_00760617[0] = a->targetIndex;
}

/* Message 24, write: puts the enemy's action numbers, interest values and timers in the message, then the set's byte at
   0x45 (use not known yet) and its target (a number; 128 is added for an NPC) in the message, and the target in its
   set.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteTargetMsg24(ActorF2 *a, NetRecord *rec) {
    u16 i;
    u16 j;

    for (i = 0; i < 4; i++) {
        gNetMsg.act[i] = a->act[i];
        gNetMsg.more[i] = a->unkC00[i];
    }
    for (j = 0; j < 2; j++) {
        gNetMsg.half[j] = (&a->timer0)[j];
    }
    D_00760615[0] = rec->unk45;
    D_00760614[0] = a->targetIndex;
    if (a->unkC42 == 1) {
        D_00760614[0] |= 0x80;
    }
    rec->unk7 = D_00760614[0];
}

/* Message 24, apply: finds the set's enemy in this room, gives it the message's action numbers, interest values and
   timers and makes it go for the target the message names; the set keeps the target and the message's byte at 0x45.
   Returns the enemy, or NULL when it is not in this room.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyTargetMsg24(NetRecord *rec, MsgIn *src) {
    ActorF2 *a;
    u16 i;
    u16 j;

    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        a->act[i] = src->act[i];
        a->unkC00[i] = src->more[i];
    }
    for (j = 0; j < 2; j++) {
        (&a->timer0)[j] = src->pair[j];
    }
    rec->unk7 = src->unk10;
    rec->unk45 = src->unk11;
    Enemy_SetTargetByIdF2(a, src->unk10);
    return a;
}

/* Message 25, write: puts the enemy's action numbers and two timers in the message, then packs (squeezes into fewer
   bits) two rows of its interest table, how much it cares about each player, after them.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteInterestMsg25(ActorF2 *a) {
    u16 i;
    u16 j;
    u8 *next;
    s8 end;

    for (i = 0; i < 4; i++) {
        gNetMsg.act[i] = a->act[i];
    }
    for (j = 0; j < 2; j++) {
        gNetMsg.half[j] = (&a->timer0)[j];
    }
    end = 0;
    next = Enemy_PackInterest(a, D_0071A00C, 0, &end, 0, 4);
    Enemy_PackInterest(a, next, end, &end, 1, 6);
}

/* Message 25, apply: finds the set's enemy in this room, gives it the message's action numbers and timers and unpacks
   two rows of its interest table. Returns the enemy, or NULL when it is not in this room.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyInterestMsg25(NetRecord *rec, ShortMsgIn *src) {
    ActorF2 *a;
    u16 i;
    u16 j;
    u8 *next;
    s8 end;

    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        a->act[i] = src->act[i];
    }
    /* @bug: copies four 2-byte values where the sender wrote two timers; the last two are the start of the packed
       interest values, so the enemy's two values after its timers get junk. What that changes for the player is not
       known. */
    for (j = 0; j < 4; j++) {
        (&a->timer0)[j] = src->half[j];
    }
    end = 0;
    next = Enemy_UnpackInterest(a, (u8 *)src + 8, 0, &end, 0, 4);
    Enemy_UnpackInterest(a, next, end, &end, 1, 6);
    return a;
}

/* Message 30, write: puts the enemy's goal position (where it is heading) and a step number kept apart from its action
   numbers (unkC48) in its set and the message.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteGoalMsg30(ActorF2 *a, NetRecord *rec) {
    s8 end;

    rec->posX = (s32)a->unkC60[0];
    rec->posY = (s32)a->unkC60[1];
    rec->posZ = (s32)a->unkC60[2];
    rec->unk2A = a->unkC48;
    D_0071A00B[0] = a->unkC48;
    end = 0;
    encode_float_xyz(a->unkC60, D_0071A004, 0, &end);
}

/* Message 33, write: puts the enemy's heading and health in its set. The message gets its action numbers, two timers,
   the heading, the health and the set's byte at 0x45 (use not known yet).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteHealthActionMsg33(ActorF2 *a, NetRecord *rec) {
    u16 i;

    rec->heading = a->rot[1];
    rec->unk1C = a->hp;
    for (i = 0; i < 4; i++) {
        gNetMsg.act[i] = a->act[i];
    }
    for (i = 0; i < 2; i++) {
        gNetMsg.half[i] = (&a->timer0)[i];
    }
    *(s16 *)D_0071A00C = a->rot[1];
    D_0071A00E[0] = a->hp;
    D_00760610[0] = rec->unk45;
}

/* Message 33, apply: puts the message's heading, health and byte at 0x45 in the set, then gives the heading, health,
   the action numbers and two timers to the set's enemy. Returns the enemy, or NULL when it is not in this room.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyHealthActionMsg33(NetRecord *rec, ActorMsg *msg) {
    ActorF2 *a;
    u16 i;

    rec->heading = msg->unk8;
    rec->unk1C = msg->unkA;
    rec->unk45 = msg->unkC;
    a = Enemy_FindActiveOfSet(rec);
    if (a == NULL) {
        return NULL;
    }
    a->rot[1] = msg->unk8;
    a->hp = msg->unkA;
    for (i = 0; i < 4; i++) {
        a->act[i] = msg->act[i];
    }
    for (i = 0; i < 2; i++) {
        (&a->timer0)[i] = msg->unk4[i];
    }
    return a;
}

/* Message 34, apply: gives the set's enemy the message's action numbers, heading and position; for a set of type 1 it
   also keeps the position as its place to go back to. Returns the enemy, or NULL when it is not in this room.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyActionPlaceMsg34(NetRecord *rec, u8 *src) {
    s8 end;
    s32 pos[3];
    ActorF2 *a;
    u16 i;

    end = 0;
    decode_int_xyz(pos, src + 6, 0, &end);
    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        a->act[i] = src[i];
    }
    a->rot[1] = *(s16 *)(src + 4);
    a->pos[0] = pos[0];
    a->pos[1] = pos[1];
    a->pos[2] = pos[2];
    switch (rec->type) {
    case 1:
        *(Vec3 *)((ActorAltF2 *)a)->unkD60 = *(Vec3 *)a->pos;
        break;
    }
    return a;
}

/* Message 35, apply: as Enemy_ApplyPlaceValueMsg58, for a message that also carries one more byte, which the set
   keeps.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyPlaceExtraMsg35(NetRecord *rec, u8 *src) {
    s8 end;
    s32 pos[3];
    ActorF2 *a;

    end = 0;
    decode_int_xyz(pos, src + 4, 0, &end);
    rec->posX = pos[0];
    rec->posY = pos[1];
    rec->posZ = pos[2];
    rec->unk22 = src[0];
    rec->unk24 = src[1];
    rec->unk3E = *(s16 *)(src + 2);
    rec->unk40 = src[0xB];
    rec->unk39 = 0;
    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = pos[0];
    a->pos[1] = pos[1];
    a->pos[2] = pos[2];
    a->room = src[0];
    EnemySet_ApplyToEnemy(a, rec);
    return a;
}

/* Message 47, write: puts the enemy's two action numbers, two timers, heading and its byte unkB36 (use not known yet)
   in the message, then its packed position, a 2-bit value (unkB37, 0 to 3) and its target (128 added for an NPC), which
   the set keeps too. Enemy_WritePlaceFullMsg46 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteActionTargetMsg47(ActorF2 *a, NetRecord *rec) {
    u16 i;
    u16 j;
    s8 end;
    u8 *next;
    ActorF2 *target;

    for (i = 0; i < 2; i++) {
        ((ShortMsgPair *)&gNetMsg)->act[i] = a->act[i];
    }
    for (j = 0; j < 2; j++) {
        ((ShortMsgPair *)&gNetMsg)->half[j] = (&a->timer0)[j];
    }
    *(s16 *)D_0076060A = a->rot[1];
    D_00760614[0] = a->unkB36;
    end = 0;
    next = encode_float_xyz(a->pos, D_0071A00C, 0, &end);
    append_low_order_integer_bits(a->unkB37, next, end, 2, &end);
    D_00760615[0] = a->targetIndex;
    target = a->target;
    if (target != NULL && target->type == ACTOR_TYPE_NPC) {
        D_00760615[0] |= 0x80;
    }
    rec->unk7 = D_00760615[0];
}

/* Message 51, apply: reads a position from the message into the set, then puts the set's enemy at that position in the
   room the message names and starts it from the set. Returns the enemy, or NULL when it is not in this room.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyPlaceRoomMsg51(NetRecord *rec, u8 *src) {
    s8 end;
    s32 pos[3];
    ActorF2 *a;

    end = 0;
    decode_int_xyz(pos, src + 2, 0, &end);
    rec->posX = pos[0];
    rec->posY = pos[1];
    rec->posZ = pos[2];
    rec->unk22 = src[0];
    rec->unk24 = src[1];
    rec->unk39 = 0;
    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = pos[0];
    a->pos[1] = pos[1];
    a->pos[2] = pos[2];
    a->room = src[0];
    EnemySet_ApplyToEnemy(a, rec);
    return a;
}

/* Message 58, apply: as Enemy_ApplyPlaceRoomMsg51, for a message that carries one more value, which the set keeps.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyPlaceValueMsg58(NetRecord *rec, u8 *src) {
    s8 end;
    s32 pos[3];
    ActorF2 *a;

    end = 0;
    decode_int_xyz(pos, src + 4, 0, &end);
    rec->posX = pos[0];
    rec->posY = pos[1];
    rec->posZ = pos[2];
    rec->unk22 = src[0];
    rec->unk24 = src[1];
    rec->unk3E = *(s16 *)(src + 2);
    rec->unk39 = 0;
    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = pos[0];
    a->pos[1] = pos[1];
    a->pos[2] = pos[2];
    a->room = src[0];
    EnemySet_ApplyToEnemy(a, rec);
    return a;
}

/* Message 59, write: puts the enemy's position and heading in its set and the message. The message also gets its goal
   (where it is heading), timer, first two action numbers, two bytes not known yet (unkCB7, unk1F2) and its route node
   (a point on the paths it walks, written by Enemy_PackTopInterests).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteRouteMsg59(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_00760614 = a->rot[1];
    *(s16 *)D_0071A00C = a->unkC60[0];
    D_0071A00E[0] = a->unkC60[1];
    *(s16 *)D_00760610 = a->unkC60[2];
    *(s16 *)D_00760616 = a->timer1;
    D_00760618[0] = a->act[0];
    D_00760619[0] = a->act[1];
    D_0076061A[0] = a->unkCB7;
    D_0076061B[0] = a->unk1F2;
    Enemy_PackTopInterests((InterestedEnemy *)a, (u16 *)D_0076061C);
}

/* Message 60, write: puts the enemy's position and heading in its set and the message, with its two action numbers and
   the interest table; enemy type 43 (Thanatos, ENEMY_THANATOS) adds one more value.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WritePlaceActionMsg60(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_0071A00C = a->rot[1];
    D_00760610[0] = a->act[0];
    D_00760611[0] = a->act[1];
    Enemy_PackTopInterests((InterestedEnemy *)a, (u16 *)D_00760612);
    if (a->kind == 0x2B) {
        D_0071A00E[0] = ((ActorAltF2 *)a)->unkD6E;
    }
}

/* Message 60, apply: puts the message's position and heading in the set, then starts the set's enemy from the two
   action numbers and restores its interest table; enemy type 43 (Thanatos) keeps one more value. Returns the enemy, or
   NULL when it is not in this room.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyPlaceActionMsg60(NetRecord *rec, MsgPos *src) {
    ActorF2 *a;

    rec->posX = src->x;
    rec->posY = src->y;
    rec->posZ = src->z;
    rec->heading = src->yaw;
    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = src->x;
    a->pos[1] = src->y;
    a->pos[2] = src->z;
    a->rot[1] = src->yaw;
    a->act[0] = src->act0;
    a->act[1] = src->act1;
    a->act[2] = 0;
    a->act[3] = 0;
    Enemy_UnpackInterestRows(a, (u16 *)src->rest);
    if (a->kind == 0x2B) {
        ((ActorAltF2 *)a)->unkD6E = src->extra;
    }
    return a;
}

/* Message 62, write (the enemy is hurt): puts the enemy's position, heading and health in its set. The message gets its
   position, heading, step, health, the hit bytes (who hit it and with what: the hitter's kind and number, its owner's
   kind and number, the kind of hit and the hit's motion), unkB37, unkC4C and the set's byte at 0x45 (uses not known
   yet).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteHurtMsg62(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    rec->unk1C = a->hp;
    D_0076061D[0] = rec->unk45;
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    D_0071A00E[0] = a->rot[1];
    D_00760616[0] = a->hitterType;
    D_00760617[0] = a->hitterIndex;
    D_00760618[0] = a->hitterOwnerType;
    D_00760619[0] = a->hitterOwnerIndex;
    D_0076061A[0] = a->hitKind;
    D_0076061C[0] = a->hitMotion;
    D_0076061B[0] = a->unkB37;
    D_00760614[0] = a->act[1];
    *(s16 *)D_00760610 = a->hp;
    *(s16 *)D_00760612 = a->unkC4C;
}

/* Message 62, apply (the enemy is hurt): gives the set's enemy the message's position, heading, health and hit bytes
   (who hit it) and puts it in action 3. Returns the enemy, or NULL when it is not in this room.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyHurtMsg62(NetRecord *rec, MsgAct3 *src) {
    ActorF2 *a;

    rec->posX = src->x;
    rec->posY = src->y;
    rec->posZ = src->z;
    rec->heading = src->yaw;
    rec->unk1C = src->hp;
    rec->unk45 = src->flag;
    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    a->contactFlags |= 1;
    a->pos[0] = src->x;
    a->pos[1] = src->y;
    a->pos[2] = src->z;
    a->rot[1] = src->yaw;
    a->hp = src->hp;
    a->act[0] = 3;
    a->act[1] = src->act1;
    a->act[2] = 0;
    a->act[3] = 0;
    a->hitterType = src->b12;
    a->hitterIndex = src->b13;
    a->hitterOwnerType = src->b14;
    a->hitterOwnerIndex = src->b15;
    a->hitKind = src->b16;
    a->hitMotion = src->b18;
    a->unkB37 = src->b17;
    a->unkC4C = src->unk0E;
    return a;
}

/* Message 63, write: puts the enemy's position, heading and health in its set, and its health and hit bytes (who hit it
   and with what: the hitter's kind and number, its owner's kind and number, the kind of hit and its motion) in the
   message.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteHitBytesMsg63(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    rec->unk1C = a->hp;
    *(s16 *)D_0071A004 = a->hp;
    *(u8 *)D_0071A006 = a->hitterType;
    D_00760607[0] = a->hitterIndex;
    D_0071A008[0] = a->hitterOwnerType;
    D_00760609[0] = a->hitterOwnerIndex;
    D_0076060A[0] = a->hitKind;
    D_0071A00C[0] = a->hitMotion;
    D_0071A00B[0] = a->unkB37;
}

/* Message 65, write: puts the enemy's position and heading in its set and the message, with its timer, two action
   numbers and route node; enemy type 43 (Thanatos, ENEMY_THANATOS) adds one more byte.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteRouteStepMsg65(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_0071A00C = a->rot[1];
    D_0071A00E[0] = a->timer3;
    D_00760610[0] = a->act[0];
    D_00760611[0] = a->act[1];
    D_00760612[0] = a->unkCB7;
    if (a->kind == 0x2B) {
        D_00760613[0] = a->unkD3A;
    }
}

/* Message 65, apply: gives the set's enemy the message's position, heading, timer and route node (a point on the paths
   enemies walk), takes the node's position as its goal and starts it from the two action numbers. Returns the enemy, or
   NULL when it is not in this room.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyRouteStepMsg65(NetRecord *rec, MsgPos *src) {
    ActorF2 *a;

    rec->posX = src->x;
    rec->posY = src->y;
    rec->posZ = src->z;
    rec->heading = src->yaw;
    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = src->x;
    a->pos[1] = src->y;
    a->pos[2] = src->z;
    a->rot[1] = src->yaw;
    a->timer3 = src->extra;
    a->unkCB7 = src->rest[0];
    Nav_GetNodePos(a->unkC60, a->unkCB7);
    a->act[0] = src->act0;
    a->act[1] = src->act1;
    a->act[2] = 0;
    a->act[3] = 0;
    /* Thanatos (type 43): its extra byte goes to unkD39, though the writer sends unkD3A; whether that is a mistake in
       the original is not known. */
    if (a->kind == 0x2B) {
        a->unkD39 = src->rest[1];
    }
    return a;
}

/* Message 67, write: puts the enemy's position, heading and health in its set. The message gets the position, heading
   and four action numbers, but not the health.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WritePlaceHealthActionMsg67(ActorF2 *a, NetRecord *rec) {
    s16 i;

    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    rec->unk1C = a->hp;
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_0071A00C = a->rot[1];
    for (i = 0; i < 4; i++) {
        ((MsgTailBytes *)&gNetMsg)->b[i] = a->act[i];
    }
}

/* A second copy of Enemy_WriteHitBytesMsg63, line for line the same, at another place in the program (0x006EF040).
   Which message or enemy uses this copy is not known yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteHitBytesSameAsMsg63(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    rec->unk1C = a->hp;
    *(s16 *)D_0071A004 = a->hp;
    *(u8 *)D_0071A006 = a->hitterType;
    D_00760607[0] = a->hitterIndex;
    D_0071A008[0] = a->hitterOwnerType;
    D_00760609[0] = a->hitterOwnerIndex;
    D_0076060A[0] = a->hitKind;
    D_0071A00C[0] = a->hitMotion;
    D_0071A00B[0] = a->unkB37;
}

/* Puts the enemy's position and heading in its set, sets the health of both to -1 (dead), sets the set's byte at 0x45
   to 1 and writes the enemy's step and hit bytes (the hit's strength, who hit it and with what) in the message.
   Enemy_WriteDeadStartMsg89 calls it as the enemy starts to die.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteDeadStartBytes(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    a->hp = -1;
    rec->unk1C = -1;
    rec->unk45 = 1;
    D_0071A004[0] = a->act[1];
    D_0071A00B[0] = a->unkB37;
    D_0071A005[0] = a->hitStrength;
    *(u8 *)D_0071A006 = a->hitterType;
    D_00760607[0] = a->hitterIndex;
    D_0071A008[0] = a->hitterOwnerType;
    D_00760609[0] = a->hitterOwnerIndex;
    D_0076060A[0] = a->hitKind;
    D_0071A00C[0] = a->hitMotion;
}

/* Message 87, apply: gives the set's enemy the message's position, heading and action numbers, makes the player the
   message names its target and restores its interest table. Returns the enemy, or NULL when it is not in this room.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyTargetActionMsg87(NetRecord *rec, MsgBound *src) {
    ActorF2 *a;

    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    rec->posX = src->x;
    rec->posY = src->y;
    rec->posZ = src->z;
    rec->heading = src->yaw;
    a->pos[0] = src->x;
    a->pos[1] = src->y;
    a->pos[2] = src->z;
    a->rot[1] = src->yaw;
    a->unkD8B = src->unk14;
    a->act[0] = src->act0;
    a->act[1] = src->act1;
    a->act[2] = 0;
    a->act[3] = 0;
    a->unkC42 = 0;
    a->targetIndex = src->player;
    a->target = &gPlayers[a->targetIndex];
    Enemy_UnpackInterestRows(a, (u16 *)src->words);
    return a;
}

/* Message 88, write: puts the set's byte at 0x45 (use not known yet) and the enemy's target number in the message, then
   clears the set's follow mark (EnemySet_ClearFollowFlag: the enemy no longer follows its target).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteFollowMsg88(Thing *t, u8 *w) {
    D_0071A005[0] = w[0x45];
    D_0071A004[0] = t->targetIndex;
    EnemySet_ClearFollowFlag(w);
}

/* Message 89, apply (the enemy dies): unless the set's enemy is dying already (action 4), starts action 4 with the
   message's step and hit bytes. Returns the enemy, or NULL when it is not in this room.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyDeadStartMsg89(NetRecord *rec, u8 *src) {
    ActorF2 *a = Enemy_FindActiveOfSet(rec);

    if (a == NULL) {
        return NULL;
    }
    if (a->act[0] == 4) {
        return a;
    }
    rec->unk1C = -1;
    a->noHitTimer = 0xFF;
    a->contactFlags |= 1;
    a->act[0] = 4;
    a->act[1] = src[0];
    a->act[2] = 0;
    a->act[3] = 0;
    a->unkB37 = src[7];
    a->hitStrength = src[1];
    a->hitterType = src[2];
    a->hitterIndex = src[3];
    a->hitterOwnerType = src[4];
    a->hitterOwnerIndex = src[5];
    a->hitKind = src[6];
    a->hitMotion = src[8];
    a->hp = -1;
    return a;
}

/* Message 90, write: as Enemy_WriteGoalMsg30, and also puts the enemy's step in the message.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteGoalStepMsg90(ActorF2 *a, NetRecord *rec) {
    s8 end;

    rec->posX = (s32)a->unkC60[0];
    rec->posY = (s32)a->unkC60[1];
    rec->posZ = (s32)a->unkC60[2];
    rec->unk2A = a->unkC48;
    D_0071A00B[0] = a->unkC48;
    end = 0;
    encode_float_xyz(a->unkC60, D_0071A004, 0, &end);
    D_0071A00C[0] = a->act[1];
}

/* Makes the enemy go for target slot (a number; with 128 added it is an NPC, else a player). File 2's copy of
   Enemy_SetTargetById. Runs when message 24 comes in (Enemy_ApplyTargetMsg24).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_SetTargetByIdF2(ActorF2 *a, s32 slot) {
    s32 id = slot & 0xFF;

    a->targetIndex = id & ~0x80;
    if (id & 0x80) {
        a->unkC42 = 1;
        a->target = &gNpcPool[a->targetIndex % 10];
    } else {
        a->unkC42 = 0;
        a->target = &gPlayers[a->targetIndex & 3];
    }
}
