/* FILE 2 ONLY | game > enemies > common update > enemy_place_messages_f2.c */
/* File 2's online messages that carry where an enemy is: messages 18, 29, 61, 68, 71, 74, 87 and 88, each written by
   one function and applied by another. See common_update_f2.c for how the messages work.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "object.h"
#include "savedtarget.h"
#include "caterpillar_init_f1.h"
#include "shared_decls.h"
#include "enemy_set_routes_f2.h"
#include "enemy_pack_interest_f2.h"

/* A position message as received from the network. */
typedef struct PosMsg {
    s16 pos[3]; /* 0x00 */
    u8 pad06[2];
    s16 unk8; /* 0x08 */
    s16 unkA; /* 0x0A */
    u8 unkC; /* 0x0C */
    u8 unkD; /* 0x0D */
} PosMsg;

/* A position message with byte values, as received from the network. */
typedef struct PosMsg2 {
    s16 pos[3]; /* 0x00 */
    u8 pad06[2];
    s16 unk8; /* 0x08 */
    u8 unkA; /* 0x0A */
    u8 unkB; /* 0x0B */
    u8 unkC; /* 0x0C */
    u8 unkD; /* 0x0D */
} PosMsg2;

extern s16 D_0071A004[];
extern s16 D_0071A008[];
extern s16 D_0071A00C[];
extern s16 D_0071A00E[];
extern u8 D_0071A00F[];
ActorF2 *Enemy_FindActiveOfSet(NetRecord *rec);
s32 Enemy_FollowPendingTargetF2();
u8 *decode_int_xyz(s32 *out, u8 *src, s32 mode, u8 *flag);

/* Message 18, write: puts the enemy's position and heading in its set and in the message, and four more values in the
   message only: two of the enemy's values (not known yet), its target number and one more value (see below).
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WritePlaceBytesMsg18(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    *(u8 *)D_0071A00E = a->unkD39;
    D_0071A00F[0] = a->unkD3D;
    D_00760610[0] = a->targetIndex;
    /* One more value. The enemy kinds that send this message keep a one-byte value in the place where others keep an
       angle; what it holds is not known yet. */
    D_00760611[0] = *(u8 *)&a->unkD3E;
}

/* Message 18, apply: gives the set the position and heading of the message; then finds the set's enemy, if it is in
   this room, and gives it the position, heading, target number and the other three values of the message. Answers
   the enemy, or none.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyPlaceBytesMsg18(NetRecord *rec, PosMsg2 *msg) {
    ActorF2 *a;

    rec->heading = msg->unk8;
    rec->posX = msg->pos[0];
    rec->posY = msg->pos[1];
    rec->posZ = msg->pos[2];
    a = Enemy_FindActiveOfSet(rec);
    if (a == NULL) {
        return NULL;
    }
    a->pos[0] = msg->pos[0];
    a->pos[1] = msg->pos[1];
    a->pos[2] = msg->pos[2];
    a->rot[1] = msg->unk8;
    a->unkD39 = msg->unkA;
    a->unkD3D = msg->unkB;
    a->targetIndex = msg->unkC;
    /* The one-byte value kept where other kinds keep an angle (see the write above). */
    *(u8 *)&a->unkD3E = msg->unkD;
    return a;
}

/* Message 29, write: puts the enemy's position, heading and health in its set and the message, with one more value
   (not known yet) and the hit details (who hit it, who fired the shot, and the kind of hit) in the message.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteHurtStartMsg29(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    rec->unk1C = a->hp;
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_0071A00E[0] = a->hp;
    ((s16 *)D_00760610)[0] = a->unkCFC;
    D_00760612[0] = a->hitterType;
    D_00760613[0] = a->hitterIndex;
    D_00760614[0] = a->hitterOwnerType;
    D_00760615[0] = a->hitterOwnerIndex;
    D_00760616[0] = a->hitKind;
}

/* Message 61, write: puts the enemy's position and heading in its set and the message, and its timer, action and step
   in the message only.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteTimerActionMsg61(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_0071A00E[0] = a->timer1;
    D_00760610[0] = a->act[0];
    D_00760611[0] = a->act[1];
}

/* Message 68, write: puts the enemy's position and heading in its set and the message, and in the message also its
   action, step and the two numbers after them, the route point it goes to next, one more route value and two more
   values (all three not known yet).
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteActionBytesMsg68(ActorF2 *a, NetRecord *rec) {
    u16 i;

    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    for (i = 0; i < 4; i++) {
        gNetMsg[i + 0xE] = a->act[i];
    }
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_00760612[0] = a->unkCB7;
    D_00760613[0] = a->unkCB6;
    D_00760614[0] = a->unkBC7;
    D_00760615[0] = a->unkBC6;
}

/* Message 71, write: puts the enemy's position, heading and health in its set, and its position, heading, action and
   the number of the door it uses in the message.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteHealthPlaceMsg71(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    rec->unk1C = a->hp;
    *(u8 *)D_0071A00E = a->act[0];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_0071A00F[0] = a->doorId;
}

/* Message 74, write: puts the enemy's position and heading in its set and the message, and its timer, step and one
   more value (not known yet) in the message only.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteTimerStepMsg74(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_0071A00E[0] = a->timer3;
    D_00760610[0] = a->act[1];
    D_00760611[0] = a->unkD0A;
}

/* Message 74, apply: gives the set the position and heading of the message; then finds the set's enemy, if it is in
   this room, gives it the position, heading, timer and the other value of the message, and starts the step of its
   attack (action 2) that the message names. Answers the enemy, or none.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyTimerStepMsg74(NetRecord *rec, PosMsg *msg) {
    ActorF2 *a;

    rec->posX = msg->pos[0];
    rec->posY = msg->pos[1];
    rec->posZ = msg->pos[2];
    rec->heading = msg->unk8;
    a = Enemy_FindActiveOfSet(rec);
    if (a == NULL) {
        return NULL;
    }
    a->pos[0] = msg->pos[0];
    a->pos[1] = msg->pos[1];
    a->pos[2] = msg->pos[2];
    a->rot[1] = msg->unk8;
    a->timer3 = msg->unkA;
    a->unkD0A = msg->unkD;
    a->act[0] = 2;
    a->act[1] = msg->unkC;
    a->act[2] = 0;
    a->act[3] = 0;
    return a;
}

/* Does what Enemy_ApplySetHealthMsg78 does (place, health, dead mark and last route point), and for a zombie set
   (type 1) whose value after the dead mark is 1 (what that value is is not known yet) it also sets its script count
   back to 0, so the zombie runs its script commands again from the start. Which message number uses it is not known
   yet (the game reaches it through its table of message handlers).
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplySetHealthFlagMsg(NetRecord *rec, u8 *src) {
    s32 pos[3];
    u8 flag = 0;

    decode_int_xyz(pos, src, 0, &flag);
    rec->posX = pos[0];
    rec->posY = pos[1];
    rec->posZ = pos[2];
    rec->unk1C = *(s16 *)(src + 8);
    rec->unk45 = src[0xA];
    rec->unk40 = src[7];
    if (rec->type == 1 && rec->unk46 == 1) {
        rec->unk39 = 0;
    }
    return NULL;
}

/* Message 87, write: puts the enemy's position and heading in its set and the message, and in the message also its
   action, step, one more value (not known yet) and target number; then Enemy_PackTopInterests adds the
   rest, its interest in each player and NPC.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteTargetActionMsg87(ActorF2 *a, NetRecord *rec) {
    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    rec->heading = a->rot[1];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_00760616[0] = a->act[0];
    D_00760617[0] = a->act[1];
    D_00760618[0] = a->act[3]; /* @bug: overwritten at once by the next line. */
    D_00760618[0] = a->unkD8B;
    D_00760619[0] = a->targetIndex;
    Enemy_PackTopInterests((InterestedEnemy *)a, (u16 *)D_0071A00E);
}

/* Message 88, apply: finds the set's enemy, if it is in this room, gives the set the dead mark of the message (which
   carries the follow mark), and makes the enemy follow the player the message names (Enemy_FollowPendingTargetF2).
   Answers the enemy, or none.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyFollowMsg88(NetRecord *rec, u8 *src) {
    ActorF2 *a;
    u8 who;

    if ((a = Enemy_FindActiveOfSet(rec)) == NULL) {
        return NULL;
    }
    rec->unk45 = src[1];
    a->targetIndex = src[0];
    who = a->targetIndex;
    a->target = &gPlayers[who];
    Enemy_FollowPendingTargetF2(a, who);
    return a;
}
