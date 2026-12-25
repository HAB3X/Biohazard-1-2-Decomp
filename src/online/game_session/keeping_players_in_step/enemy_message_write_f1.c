// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | online > game session > keeping players in step > enemy_message_write_f1.c */
/* Enemies online, File 1: writing a message about an enemy. The console that runs an enemy writes a message when the
   enemy changes, so the other consoles can do the same to their copy (they apply it in the appliers of the other files
   here). Each message kind (0x00 to 0x59) carries what that change needs: the enemy's place and heading (the way it
   faces), its action numbers (act[0] to act[3]: its current action and steps), timers, health, its target, its interest
   (how much it cares about each player), or what hit it. The enemy's set (EnemySet) is the record every console keeps
   for the enemy; the writer copies the same values into it, so an enemy made later starts right. Numbers are packed
   (squeezed into fewer bits) to keep the message short.
   Games: File 1 only.
   Versions: Japanese. */

#include "enemy_net_message_f1.h"
#include "enums/actor_type.h"
#include "enums/enemy_type.h"

/* The enemy's place goes to its set.
   Games: File 1 only.
   Versions: Japanese. */
#define KEEP_POINT()            \
    set->pos[0] = o->pos[0];    \
    set->pos[1] = o->pos[1];    \
    set->pos[2] = o->pos[2]

/* The enemy's place and heading go to its set.
   Games: File 1 only.
   Versions: Japanese. */
#define KEEP_PLACE()            \
    KEEP_POINT();               \
    set->rot[1] = o->rot[1]

/* The enemy's place goes to the message, in whole numbers.
   Games: File 1 only.
   Versions: Japanese. */
#define PUT_PLACE()                 \
    gNetMsg.h[2] = (s32)o->pos[0];  \
    gNetMsg.h[3] = (s32)o->pos[1];  \
    gNetMsg.h[4] = (s32)o->pos[2]

/* Adds a number to the packed end of the message, in the given number of bits.
   Games: File 1 only.
   Versions: Japanese. */
#define PACK(v, bits) at = append_low_order_integer_bits(v, at, end, bits, &end)

/* Starts the packed part of the message at byte n with the enemy's place, 18 bits for each number.
   Games: File 1 only.
   Versions: Japanese. */
#define PACK_PLACE(n)           \
    end = 0;                    \
    at = &gNetMsg.b[n];         \
    PACK(o->pos[0], 18);        \
    PACK(o->pos[1], 18);        \
    PACK(o->pos[2], 18)

/* Writes message kind (0x00 to 0x59) about enemy o into the outgoing message, after its kind, length and set number,
   and keeps in the enemy's set what the message says of its place, health and target. Each kind's case below says what
   it carries (kind numbers in hex, base 16: 0x42 is 66). An enemy a script moves writes none, nor does one whose
   "always" mark is set while it is in another room than its set's; done counts the ones written. Runs on the console
   that runs the enemy, each time the enemy changes in a way the others must know (Enemy_SendChangedMessage).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_WriteMessage(Thing *o, s32 kind, u8 *done) {
    EnemySet *set;
    u8 *at;
    s8 i;
    s8 end;
    s32 knock;

    /* A script moves it, or it is out of its set's room: no message. */
    if (o->scripted == 1) {
        return;
    }
    if (o->always != 0 && o->room != gEnemySets[o->set].room) {
        return;
    }
    (*done)++;
    gNetMsg.b[0] = kind;
    gNetMsg.b[1] = gEnemyMessageLengths[kind];
    gNetMsg.b[3] = o->set;
    set = &gEnemySets[o->set];
    /* What each kind carries: */
    switch (kind) {
    case 0:
        /* 0: posture, actions, timers, heading, place, two rows of interest and the target (the set's follow flag
           cleared). */
        KEEP_PLACE();
        set->posture = o->posture;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.b[0x27] = set->dead;
        PACK_PLACE(0xE);
        PACK(o->posture, 4);
        for (i = 0; i < 4; i++) {
            PACK(o->interest[0][i], 13);
        }
        for (i = 0; i < 4; i++) {
            PACK(o->interest[1][i], 13);
        }
        gNetMsg.b[0x26] = o->targetIndex;
        if (((Thing *)o->target)->type == ACTOR_TYPE_NPC) {
            gNetMsg.b[0x26] |= 0x80;
        }
        set->target = gNetMsg.b[0x26];
        EnemySet_ClearFollowFlag(set);
        break;
    case 1:
        /* 1: as 0, with one row of interest. */
        KEEP_PLACE();
        set->posture = o->posture;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.b[0x1D] = set->dead;
        PACK_PLACE(0xE);
        PACK(o->posture, 4);
        for (i = 0; i < 4; i++) {
            PACK(o->interest[0][i], 13);
        }
        gNetMsg.b[0x1C] = o->targetIndex;
        if (((Thing *)o->target)->type == ACTOR_TYPE_NPC) {
            gNetMsg.b[0x1C] |= 0x80;
        }
        set->target = gNetMsg.b[0x1C];
        EnemySet_ClearFollowFlag(set);
        break;
    case 2:
        /* 2: hurt: health, actions, timers, heading, place and what hit it (who, how hard, where), knocked down or not.
           */
        KEEP_PLACE();
        set->hp = o->hp;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->hp;
        gNetMsg.b[0x10] = o->hitterIndex;
        gNetMsg.b[0x11] = o->hitterOwnerIndex;
        gNetMsg.b[0x1D] = set->dead;
        PACK_PLACE(0x12);
        PACK(o->hitterType, 5);
        PACK(o->hitterOwnerType, 5);
        PACK(o->hitStrength, 3);
        PACK(o->hitKind, 5);
        PACK(o->hitWhere, 3);
        knock = o->knockDown;
        if (knock >= 0x400) {
            knock = 0x3FF;
        }
        PACK((s16)knock, 10);
        EnemySet_ClearFollowFlag(set);
        break;
    case 6:
        /* 6: as 0, with the part of the wall it is on. */
        KEEP_PLACE();
        set->posture = o->posture;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        gNetMsg.h[4] = o->timer1;
        gNetMsg.h[5] = o->rot[1];
        gNetMsg.b[0x28] = set->dead;
        gNetMsg.b[0xC] = (s32)(1.5f * WALL_PART(o)->way[0]);
        gNetMsg.b[0xD] = (s32)(1.5f * WALL_PART(o)->way[1]);
        gNetMsg.b[0xE] = (s32)(1.5f * WALL_PART(o)->way[2]);
        PACK_PLACE(0x10);
        PACK(o->posture, 2);
        for (i = 0; i < 4; i++) {
            PACK(o->interest[0][i], 13);
        }
        for (i = 0; i < 6; i++) {
            PACK(o->interest[1][i], 13);
        }
        gNetMsg.b[0xF] = o->targetIndex;
        if (o->targetIsNpc == 1) {
            gNetMsg.b[0xF] |= 0x80;
        }
        set->target = gNetMsg.b[0xF];
        EnemySet_ClearFollowFlag(set);
        break;
    case 7:
        /* 7: as 1, with the part of the wall it is on. */
        KEEP_PLACE();
        set->posture = o->posture;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        gNetMsg.h[4] = o->timer1;
        gNetMsg.h[5] = o->rot[1];
        gNetMsg.b[0x1E] = set->dead;
        gNetMsg.b[0xC] = (s32)(1.5f * WALL_PART(o)->way[0]);
        gNetMsg.b[0xD] = (s32)(1.5f * WALL_PART(o)->way[1]);
        gNetMsg.b[0xE] = (s32)(1.5f * WALL_PART(o)->way[2]);
        PACK_PLACE(0x10);
        PACK(o->posture, 2);
        for (i = 0; i < 4; i++) {
            PACK(o->interest[0][i], 13);
        }
        gNetMsg.b[0xF] = o->targetIndex;
        if (((Thing *)o->target)->type == ACTOR_TYPE_NPC) {
            gNetMsg.b[0xF] |= 0x80;
        }
        set->target = gNetMsg.b[0xF];
        EnemySet_ClearFollowFlag(set);
        break;
    case 8:
        /* 8: health only. */
        set->hp = o->hp;
        gNetMsg.h[2] = o->hp;
        break;
    case 9:
        /* 9: two bytes of its set. */
        set->unk21 = o->unkB9E;
        gNetMsg.b[4] = gEnemySetTimer[o->set];
        gNetMsg.b[5] = o->unkB9E;
        break;
    case 0xA:
        /* 0xA: posture, health, actions, timers, heading and place. */
        KEEP_PLACE();
        set->posture = o->posture;
        set->hp = o->hp;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->hp;
        gNetMsg.b[0x18] = set->dead;
        PACK_PLACE(0x10);
        PACK(o->posture, 4);
        break;
    case 0xE:
        /* 0xE: interest, place, heading, timer, action and the next route node (a point on the paths enemies walk). */
        KEEP_PLACE();
        for (i = 0; i < 4; i++) {
            gNetMsg.h[6 + i] = o->interest[0][i];
        }
        PUT_PLACE();
        gNetMsg.h[10] = o->rot[1];
        gNetMsg.h[11] = o->timer1;
        gNetMsg.b[0x18] = o->act[1];
        gNetMsg.b[0x19] = o->unkD1C[5];
        gNetMsg.b[0x1A] = o->nextNode;
        gNetMsg.b[0x1B] = o->unkD23;
        gNetMsg.b[0x1C] = o->unkD24;
        break;
    case 0x11:
        /* 0x11: hurt, with the hit's motion: health, place, heading, action, timer and what hit it. */
        KEEP_PLACE();
        set->hp = o->hp;
        PUT_PLACE();
        gNetMsg.h[8] = o->rot[1];
        gNetMsg.h[9] = o->hp;
        gNetMsg.b[0x16] = o->act[1];
        gNetMsg.h[6] = o->timer2;
        gNetMsg.b[0x1D] = o->hitWhere;
        gNetMsg.b[0x17] = o->hitStrength;
        gNetMsg.b[0x18] = o->hitterType;
        gNetMsg.b[0x19] = o->hitterIndex;
        gNetMsg.b[0x1A] = o->hitterOwnerType;
        gNetMsg.b[0x1B] = o->hitterOwnerIndex;
        gNetMsg.b[0x1C] = o->hitKind;
        gNetMsg.b[0x1E] = o->hitMotion;
        gNetMsg.b[0x1F] = o->unkD1C[6];
        gNetMsg.b[0x20] = o->unkD1C[9];
        if ((gNetMsg.h[7] = WALL_PART(o)->holdsTarget) != 0) {
            gNetMsg.b[0x21] = o->targetIndex;
        }
        gNetMsg.h[10] = o->knockDown;
        break;
    case 0x12:
        /* 0x12: place, heading and target. */
        KEEP_PLACE();
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.b[0xE] = o->unkD1C[5];
        gNetMsg.b[0xF] = o->unkD1C[9];
        gNetMsg.b[0x10] = o->targetIndex;
        gNetMsg.b[0x11] = o->unkD1C[10];
        break;
    case 0x13:
        /* 0x13: place, heading, interest, action and target. */
        KEEP_PLACE();
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        for (i = 0; i < 4; i++) {
            gNetMsg.h[7 + i] = o->interest[0][i];
        }
        gNetMsg.b[0x16] = o->act[1];
        gNetMsg.b[0x17] = o->targetIndex;
        break;
    case 0x14:
        /* 0x14: its x place only. */
        gNetMsg.h[2] = (s32)o->pos[0];
        break;
    case 0x18:
        /* 0x18: actions, a row of interest and timers. */
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
            gNetMsg.h[6 + i] = o->interest[0][i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        break;
    case 0x19:
        /* 0x19: actions, timers and two rows of interest. */
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
            gNetMsg.h[4 + i] = TIMERS(o)[i]; /* the last two are written over by what is packed */
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        end = 0;
        at = &gNetMsg.b[0xC];
        for (i = 0; i < 4; i++) {
            PACK(o->interest[0][i], 13);
        }
        for (i = 0; i < 6; i++) {
            PACK(o->interest[1][i], 13);
        }
        break;
    case 0x1C:
        /* 0x1C: action and timer. */
        KEEP_PLACE();
        gNetMsg.b[6] = o->act[1];
        gNetMsg.h[2] = o->timer1;
        gNetMsg.b[7] = o->unk_CE7;
        break;
    case 0x1D:
        /* 0x1D: hurt: health, place, heading and what hit it. */
        KEEP_PLACE();
        set->hp = o->hp;
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->hp;
        gNetMsg.h[8] = o->unkCE4;
        gNetMsg.b[0x12] = o->hitterType;
        gNetMsg.b[0x13] = o->hitterIndex;
        gNetMsg.b[0x14] = o->hitterOwnerType;
        gNetMsg.b[0x15] = o->hitterOwnerIndex;
        gNetMsg.b[0x16] = o->hitKind;
        break;
    case 0x1E:
        /* 0x1E: the goal point it walks to and its hidden step. */
        set->pos[0] = o->goalPos[0];
        set->pos[1] = o->goalPos[1];
        set->pos[2] = o->goalPos[2];
        set->hiddenStep = o->unkC2B;
        gNetMsg.b[0xB] = o->unkC2B;
        end = 0;
        encode_float_xyz(o->goalPos, &gNetMsg.b[4], 0, &end);
        break;
    case 0x1F:
        /* 0x1F: health, actions, timers, heading, place and posture. */
        KEEP_PLACE();
        set->hp = o->hp;
        set->unk39 = o->unkD7B;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->hp;
        gNetMsg.b[0x18] = set->unk43[0];
        gNetMsg.b[0x19] = set->dead;
        gNetMsg.b[0x1A] = set->unk39;
        end = 0;
        at = encode_float_xyz(o->pos, &gNetMsg.b[0x10], 0, &end);
        PACK(o->posture, 4);
        break;
    case 0x20:
        /* 0x20: as 0x1F. */
        KEEP_PLACE();
        set->hp = o->hp;
        set->unk39 = o->unkD7B;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->hp;
        gNetMsg.b[0x18] = set->unk43[0];
        gNetMsg.b[0x19] = set->dead;
        end = 0;
        at = encode_float_xyz(o->pos, &gNetMsg.b[0x10], 0, &end);
        PACK(o->posture, 4);
        break;
    case 0x21:
        /* 0x21: heading, health, actions and timers. */
        set->rot[1] = o->rot[1];
        set->hp = o->hp;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->hp;
        gNetMsg.b[0x10] = set->dead;
        break;
    case 0x22:
        /* 0x22: actions, heading and place. */
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        gNetMsg.h[4] = o->rot[1];
        end = 0;
        encode_float_xyz(o->pos, &gNetMsg.b[0xA], 0, &end);
        break;
    case 0x28:
        /* 0x28: the place and posture, then all of 0x2B (runs on into it). */
        KEEP_PLACE();
        set->posture = o->posture;
    case 0x2B:
        /* 0x2B: actions, timers, heading, place, posture, a row of interest and the target. */
        for (i = 0; i < 2; i++) {
            gNetMsg.b[4 + i] = o->act[i];
            gNetMsg.h[3 + i] = TIMERS(o)[i];
        }
        gNetMsg.b[0x1A] = o->act[3];
        gNetMsg.h[5] = o->rot[1];
        gNetMsg.b[0x1C] = set->dead;
        PACK_PLACE(0xC);
        PACK(o->posture, 4);
        for (i = 0; i < 4; i++) {
            PACK(o->interest[0][i], 13);
        }
        gNetMsg.b[0x1B] = o->targetIndex;
        if (((Thing *)o->target)->type == ACTOR_TYPE_NPC) {
            gNetMsg.b[0x1B] |= 0x80;
        }
        set->target = gNetMsg.b[0x1B];
        EnemySet_ClearFollowFlag(set);
        break;
    case 0x29:
        /* 0x29: the place and posture, then all of 0x2C (runs on into it). */
        KEEP_PLACE();
        set->posture = o->posture;
    case 0x2C:
        /* 0x2C: as 0x2B, with two rows of interest. */
        for (i = 0; i < 2; i++) {
            gNetMsg.b[4 + i] = o->act[i];
            gNetMsg.h[3 + i] = TIMERS(o)[i];
        }
        gNetMsg.b[0x24] = o->act[3];
        gNetMsg.h[5] = o->rot[1];
        gNetMsg.b[0x26] = set->dead;
        PACK_PLACE(0xC);
        PACK(o->posture, 4);
        for (i = 0; i < 4; i++) {
            PACK(o->interest[0][i], 13);
        }
        for (i = 0; i < 6; i++) {
            PACK(o->interest[1][i], 13);
        }
        gNetMsg.b[0x25] = o->targetIndex;
        if (((Thing *)o->target)->type == ACTOR_TYPE_NPC) {
            gNetMsg.b[0x1B] |= 0x80; /* @bug: the target is in byte 0x25, so a target that is an NPC is not marked */
        }
        set->target = gNetMsg.b[0x25];
        EnemySet_ClearFollowFlag(set);
        break;
    case 0x2A:
        /* 0x2A: the place, then all of 0x2D (runs on into it). */
        KEEP_PLACE();
    case 0x2D:
        /* 0x2D: hurt while held or holding (the grab's answer): health, posture, actions, what hit it. */
        set->hp = o->hp;
        set->posture = o->posture;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[4 + i] = o->act[i];
        }
        for (i = 0; i < 2; i++) {
            gNetMsg.h[4 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->hp;
        gNetMsg.b[0x11] = o->hitterIndex;
        gNetMsg.b[0x10] = o->hitterOwnerIndex;
        gNetMsg.b[0x1D] = o->grabAnswer;
        gNetMsg.b[0x1E] = set->dead;
        PACK_PLACE(0x12);
        PACK(o->posture, 4);
        PACK(o->hitterType, 5);
        PACK(o->hitterOwnerType, 5);
        PACK(o->hitStrength, 3);
        PACK(o->hitKind, 5);
        PACK(o->hitWhere, 1);
        knock = o->knockDown;
        if (knock >= 0x400) {
            knock = 0x3FF;
        }
        PACK((s16)knock, 10);
        EnemySet_ClearFollowFlag(set);
        break;
    case 0x2E:
        /* 0x2E: the place, then all of 0x2F (runs on into it). */
        KEEP_PLACE();
    case 0x2F:
        /* 0x2F: a grab: actions, timers, heading, the grab's answer, place and target. */
        for (i = 0; i < 2; i++) {
            gNetMsg.b[4 + i] = o->act[i];
            gNetMsg.h[3 + i] = TIMERS(o)[i];
        }
        gNetMsg.h[5] = o->rot[1];
        gNetMsg.b[0x14] = o->grabAnswer;
        PACK_PLACE(0xC);
        PACK(o->hitWhere, 2);
        gNetMsg.b[0x15] = o->targetIndex;
        if (((Thing *)o->found)->type == ACTOR_TYPE_NPC) {
            gNetMsg.b[0x15] |= 0x80;
        }
        set->target = gNetMsg.b[0x15];
        break;
    case 0x32:
        /* 0x32: its hidden step. */
        gNetMsg.b[4] = o->index;
        gNetMsg.b[5] = o->unkC2B;
        set->hiddenStep = gNetMsg.b[5];
        break;
    case 0x34:
        /* 0x34: a byte of its set. */
        gNetMsg.b[4] = o->index;
        gNetMsg.b[5] = gEnemySets[o->set].unk39;
        set->unk39 = gNetMsg.b[5];
        break;
    case 0x35:
        /* 0x35: its place (packed). */
        KEEP_POINT();
        end = 0;
        encode_float_xyz(o->pos, &gNetMsg.b[4], 0, &end);
        break;
    case 0x37:
        /* 0x37: the target it found, with action and timers. */
        set->target = o->foundIndex;
        for (i = 0; i < 4; i++) {
            gNetMsg.b[0xA + i] = o->act[i];
        }
        gNetMsg.h[2] = o->timer0;
        gNetMsg.h[3] = o->timer3;
        gNetMsg.b[8] = o->targetIndex;
        if (o->targetIsNpc == 1) {
            gNetMsg.b[8] |= 0x80;
        }
        break;
    case 0x38:
        /* 0x38: the next route node. */
        gNetMsg.b[4] = o->nextNode;
        gNetMsg.b[5] = o->node;
        break;
    case 0x3B:
        /* 0x3B: place, heading, timer, actions, the next route node and interest. */
        KEEP_PLACE();
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->timer1;
        gNetMsg.b[0x10] = o->act[0];
        gNetMsg.b[0x11] = o->act[1];
        gNetMsg.b[0x12] = o->nextNode;
        Enemy_PackInterestRows(o, &gNetMsg.b[0x14]);
        break;
    case 0x3C:
        /* 0x3C: place, heading, actions and a value of its kind. */
        KEEP_PLACE();
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.b[0x10] = o->act[0];
        gNetMsg.b[0x11] = o->act[1];
        if (o->kind == ENEMY_THANATOS) {
            gNetMsg.h[7] = o->unk_D56;
        }
        break;
    case 0x3D:
        /* 0x3D: place, heading, timer and actions. */
        KEEP_PLACE();
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->timer1;
        gNetMsg.b[0x10] = o->act[0];
        gNetMsg.b[0x11] = o->act[1];
        break;
    case 0x3E:
        /* 0x3E: hurt: health, place, heading, action, what hit it, knocked down or not. */
        KEEP_PLACE();
        set->hp = o->hp;
        PUT_PLACE();
        gNetMsg.h[7] = o->rot[1];
        gNetMsg.b[0x16] = o->hitterType;
        gNetMsg.b[0x17] = o->hitterIndex;
        gNetMsg.b[0x18] = o->hitterOwnerType;
        gNetMsg.b[0x19] = o->hitterOwnerIndex;
        gNetMsg.b[0x1A] = o->hitKind;
        gNetMsg.b[0x1C] = o->hitMotion;
        gNetMsg.b[0x1B] = o->hitWhere;
        gNetMsg.b[0x14] = o->act[1];
        gNetMsg.h[8] = o->hp;
        gNetMsg.h[9] = o->knockDown;
        break;
    case 0x3F:
        /* 0x3F: hurt: health and what hit it. */
        KEEP_PLACE();
        set->hp = o->hp;
        gNetMsg.h[2] = o->hp;
        gNetMsg.b[6] = o->hitterType;
        gNetMsg.b[7] = o->hitterIndex;
        gNetMsg.b[8] = o->hitterOwnerType;
        gNetMsg.b[9] = o->hitterOwnerIndex;
        gNetMsg.b[0xA] = o->hitKind;
        gNetMsg.b[0xC] = o->hitMotion;
        gNetMsg.b[0xB] = o->hitWhere;
        break;
    case 0x40:
        /* 0x40: health, place, heading, timer, actions, target and interest. */
        KEEP_PLACE();
        set->hp = o->hp;
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->hp;
        gNetMsg.h[8] = o->timer1;
        gNetMsg.b[0x1A] = o->act[0];
        gNetMsg.b[0x1B] = o->act[1];
        gNetMsg.b[0x1C] = 0;
        gNetMsg.b[0x1D] = o->act[3];
        gNetMsg.b[0x1E] = o->targetIndex;
        Enemy_PackInterestRows(o, &gNetMsg.b[0x12]);
        break;
    case 0x41:
        /* 0x41: place, heading, timer, action, next route node and a kind's value. */
        KEEP_PLACE();
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->timer3;
        gNetMsg.b[0x10] = o->act[1];
        gNetMsg.b[0x11] = o->nextNode;
        if (o->kind == ENEMY_THANATOS) {
            gNetMsg.b[0x12] = o->unkD1C[6];
        }
        break;
    case 0x42:
        /* 0x42: health and whether it is dead. */
        KEEP_PLACE();
        set->hp = o->hp;
        set->dead |= 1;
        /* Code note: only the low byte of the 2-byte value is read, as in the original */
        gNetMsg.b[4] = *(u8 *)&o->unkCE8;
        break;
    case 0x43:
        /* 0x43: health, place, heading and action. */
        KEEP_PLACE();
        set->hp = o->hp;
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.b[0xE] = o->act[1];
        break;
    case 0x44:
        /* 0x44: the next route node. */
        KEEP_PLACE();
        gNetMsg.b[4] = o->nextNode;
        gNetMsg.b[5] = o->node;
        break;
    case 0x45:
        /* 0x45: hurt: health and what hit it. */
        KEEP_PLACE();
        set->hp = o->hp;
        gNetMsg.h[2] = o->hp;
        gNetMsg.b[6] = o->hitterType;
        gNetMsg.b[7] = o->hitterIndex;
        gNetMsg.b[8] = o->hitterOwnerType;
        gNetMsg.b[9] = o->hitterOwnerIndex;
        gNetMsg.b[0xA] = o->hitKind;
        gNetMsg.b[0xC] = o->hitMotion;
        gNetMsg.b[0xB] = o->hitWhere;
        break;
    /* 0x46 and 0x59: dying: health -1, the action and what hit it. */
    case 0x46:
    case 0x59:
        KEEP_PLACE();
        set->hp = o->hp = -1;
        gNetMsg.b[4] = o->act[1];
        gNetMsg.b[0xB] = o->hitWhere;
        gNetMsg.b[5] = o->hitStrength;
        gNetMsg.b[6] = o->hitterType;
        gNetMsg.b[7] = o->hitterIndex;
        gNetMsg.b[8] = o->hitterOwnerType;
        gNetMsg.b[9] = o->hitterOwnerIndex;
        gNetMsg.b[0xA] = o->hitKind;
        gNetMsg.b[0xC] = o->hitMotion;
        break;
    case 0x47:
        /* 0x47: health, action, place, heading and the door it goes through. */
        KEEP_PLACE();
        set->hp = o->hp;
        gNetMsg.b[0xE] = o->act[0];
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        /* Code note: the door number is read as 0 to 255 here, as in the original */
        gNetMsg.b[0xF] = *(u8 *)&o->doorId;
        break;
    case 0x48:
        /* 0x48: two action numbers. */
        gNetMsg.b[4] = o->act[0];
        gNetMsg.b[5] = o->act[1];
        break;
    case 0x4A:
        /* 0x4A: place, heading, timer and action. */
        KEEP_PLACE();
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.h[7] = o->timer3;
        gNetMsg.b[0x10] = o->act[1];
        gNetMsg.b[0x11] = o->unkCDB[0x17];
        break;
    case 0x50:
        /* 0x50: its room and the door. */
        gNetMsg.b[4] = o->room;
        /* Code note: the door number is read as 0 to 255 here, as in the original */
        gNetMsg.b[5] = *(u8 *)&o->doorId;
        break;
    case 0x51:
        /* 0x51: nothing. */
        break;
    case 0x57:
        /* 0x57: place, heading, actions, target and interest. */
        KEEP_PLACE();
        PUT_PLACE();
        gNetMsg.h[6] = o->rot[1];
        gNetMsg.b[0x16] = o->act[0];
        gNetMsg.b[0x17] = o->act[1];
        gNetMsg.b[0x18] = o->act[3]; /* the next line writes over it */
        gNetMsg.b[0x18] = o->unkD6D[2];
        gNetMsg.b[0x19] = o->targetIndex;
        Enemy_PackInterestRows(o, &gNetMsg.b[0xE]);
        break;
    case 0x58:
        /* 0x58: dead or not, and its target (the set's follow flag cleared). */
        gNetMsg.b[5] = set->dead;
        gNetMsg.b[4] = o->targetIndex;
        EnemySet_ClearFollowFlag(set);
        break;
    }
}
