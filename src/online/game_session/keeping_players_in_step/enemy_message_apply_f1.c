// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | online > game session > keeping players in step > enemy_message_apply_f1.c */
/* File 1's online play: taking in another console's news about an enemy. In an online game each enemy is run by one
   console, which sends a message each time the enemy does something (enemy_message_write_f1.c writes them,
   enemy_message_send_f1.c sends them). The other consoles copy it here, so every player sees the same enemy. */

#include "enemy_net_message_f1.h"
#include "enums/enemy_type.h"
#include "game.h"

/* The enemy's record as a zombie has it.
   File 1 only. */
#define ZOMBIE_PART(e) ((EnemyZombiePart *)(e))

/* The two timers of the slide to a place a message gave, by number.
   File 1 only. */
#define SLIDE_TIMERS(e) (&(e)->slideTimer0)

/* Takes in another console's message about an enemy, so this console's copy does the same. What the message says of the
   enemy's place, health and target goes to the enemy's set (its record that lasts while it is off screen), and, when
   the enemy is out in this room, to the enemy itself. An enemy that is far from the place given slides there when it
   can, instead of jumping. Messages this console sent itself are left out. In: from, the sending console; msg, the
   message: its kind (byte 0), length, sender (byte 2), the enemy's set (byte 3), then what the kind carries. Runs for
   every enemy message that comes in on channel 8 during an online game (dispatch_received_gameplay_message), and for
   the offline game's own messages (SINGLE.BIN's dispatch_single_gameplay_message).

   Each kind is one thing an enemy did; the kinds follow what the sending enemy's own code reports, and most are not
   named yet. The numbers in "action N" are the enemy's action (act[0]), from its kind's own table of actions. Each
   kind's case below says what it carries; the kind numbers are written in hex (base 16: 0x28 is 40). The main groups
   (other kinds, such as 9, 0xE, 0x12 to 0x14, 0x18, 0x1C, 0x22, 0x2B, 0x2E, 0x32, 0x36 to 0x3E, 0x40 to 0x4F and 0x57
   to 0x59, are described at their case): 0, 1, 6, 7, 0x28, 0x29 where it is, which way it faces, its posture and
   target, and whom it is watching (6 and 7: for an enemy on walls, also which way its floor faces); 2, 0x2A, 0x2D,
   0x11, 0x1D a hit, with who hit it and how; 8, 0x3F, 0x45 health; 0xA, 0x1F, 0x20, 0x21 place, health and action;
   0x23, 0x33, 0x3A a move to another room; 0x50 to 0x54 bring it back, move it, hurt it or kill it, when its set may
   take them; 0x55 it comes back at a return place. */
void Enemy_ApplyMessage(s32 from, u8 *msg, s32 unused) {
    s8 end;
    s32 pos[3];
    f32 point[3];
    EnemyVec dirA;
    EnemyVec dirB;
    s32 bits[16];
    s32 players[4];
    s32 npcs[6];
    u8 *at;
    Thing *e;
    EnemySet *set;
    EnemyNetMsg *m;
    u8 kind = msg[0];
    s8 i;
    s16 damage;
    Thing *killer;
    u8 dead;
    u8 type;
    s32 who;
    s16 health;
    u8 n;
    Thing *by;
    s16 left;
    EnemyHitDef *def;
    EnemyReturnPlace *place;

    /* Our own message: nothing to do. */
    if (msg[2] == gGame.playerNo) {
        return;
    }
    m = (EnemyNetMsg *)(msg + 4);
    n = msg[3];
    set = &gEnemySets[n];
    e = NULL;
    switch (kind) {
    case 0:
        /* Kind 0: place, heading, posture, target, and the 4 players and 6 NPCs it is watching. It slides there when it
           can. */
        end = 0;
        at = &m->b[0xA];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->rot[1] = m->h[4];
        set->target = m->b[0x22];
        set->posture = bits[0];
        set->dead = m->b[0x23];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                SLIDE_TIMERS(e)[i] = m->h[2 + i];
            }
            e->slideHeading = m->h[4];
            e->slideEnd[0] = pos[0];
            e->slideEnd[1] = pos[1];
            e->slideEnd[2] = pos[2];
            e->slideBlock = bits[0];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = pos[0];
                e->pos[1] = pos[1];
                e->pos[2] = pos[2];
                e->rot[1] = m->h[4];
                for (i = 0; i < 4; i++) {
                    e->act[i] = m->b[i];
                }
                for (i = 0; i < 2; i++) {
                    TIMERS(e)[i] = m->h[2 + i];
                }
            }
            e->posture = bits[0];
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            for (i = 0; i < 6; i++) {
                at = read_low_order_integer_bits(&npcs[i], at, end, 13, &end);
                e->interest[1][i] = npcs[i];
            }
            Enemy_SetTargetById(e, m->b[0x22]);
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 1:
        /* Kind 1: as kind 0, watching players only. */
        end = 0;
        at = &m->b[0xA];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->rot[1] = m->h[4];
        set->target = m->b[0x18];
        set->posture = bits[0];
        set->dead = m->b[0x19];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                SLIDE_TIMERS(e)[i] = m->h[2 + i];
            }
            e->slideHeading = m->h[4];
            e->slideEnd[0] = pos[0];
            e->slideEnd[1] = pos[1];
            e->slideEnd[2] = pos[2];
            e->slideBlock = bits[0];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = pos[0];
                e->pos[1] = pos[1];
                e->pos[2] = pos[2];
                e->rot[1] = m->h[4];
                for (i = 0; i < 4; i++) {
                    e->act[i] = m->b[i];
                }
                for (i = 0; i < 2; i++) {
                    TIMERS(e)[i] = m->h[2 + i];
                }
            }
            e->posture = bits[0];
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            Enemy_SetTargetById(e, m->b[0x18]);
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 2:
        /* Kind 2: a hit: place, heading, health, action, who hit it, how hard, where, and how far it is knocked
           down. */
        end = 0;
        at = &m->b[0xE];
        at = decode_int_xyz(pos, at, 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->rot[1] = m->h[4];
        set->hp = m->h[5];
        set->dead = m->b[0x19];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->rot[1] = m->h[4];
            e->hp = m->h[5];
            e->hitterOwnerIndex = m->b[0xD];
            e->hitterIndex = m->b[0xC];
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                TIMERS(e)[i] = m->h[2 + i];
            }
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitterType = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitterOwnerType = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 3, &end);
            e->hitStrength = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitKind = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 3, &end);
            e->hitWhere = bits[0];
            read_low_order_integer_bits(&bits[0], at, end, 10, &end);
            e->knockDown = bits[0];
            e->partner = Enemy_FindAttacker(e);
            e->contactFlags |= 1;
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 6:
        /* Kinds 6 and 7: as kind 1, for an enemy on walls: also which way its floor faces. */
        end = 0;
        at = &m->b[0xC];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 2, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->rot[1] = m->h[3];
        set->target = m->b[0xB];
        set->posture = bits[0];
        set->dead = m->b[0x24];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = m->b[i];
            }
            e->slideTimer0 = 0;
            e->slideTimer1 = m->h[2];
            e->slideHeading = m->h[3];
            e->slideEnd[0] = pos[0];
            e->slideEnd[1] = pos[1];
            e->slideEnd[2] = pos[2];
            e->slideBlock = bits[0];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = pos[0];
                e->pos[1] = pos[1];
                e->pos[2] = pos[2];
                e->rot[1] = m->h[3];
                for (i = 0; i < 4; i++) {
                    e->act[i] = m->b[i];
                }
                e->timer0 = e->timer2 = e->timer3 = 0;
                e->timer1 = m->h[2];
            }
            e->posture = bits[0];
            WALL_PART(e)->way[0] = (s8)m->b[8];
            WALL_PART(e)->way[1] = (s8)m->b[9];
            WALL_PART(e)->way[2] = (s8)m->b[0xA];
            Enemy_AlignToFloorByType(e);
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            Enemy_SetTargetById(e, m->b[0xB]);
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 7:
        end = 0;
        at = &m->b[0xC];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 2, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->rot[1] = m->h[3];
        set->target = m->b[0xB];
        set->posture = bits[0];
        set->dead = m->b[0x1A];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = m->b[i];
            }
            e->slideTimer0 = 0;
            e->slideTimer1 = m->h[2];
            e->slideHeading = m->h[3];
            e->slideEnd[0] = pos[0];
            e->slideEnd[1] = pos[1];
            e->slideEnd[2] = pos[2];
            e->slideBlock = bits[0];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = pos[0];
                e->pos[1] = pos[1];
                e->pos[2] = pos[2];
                e->rot[1] = m->h[3];
                for (i = 0; i < 4; i++) {
                    e->act[i] = m->b[i];
                }
                e->timer0 = e->timer2 = e->timer3 = 0;
                e->timer1 = m->h[2];
            }
            e->posture = bits[0];
            WALL_PART(e)->way[0] = (s8)m->b[8];
            WALL_PART(e)->way[1] = (s8)m->b[9];
            WALL_PART(e)->way[2] = (s8)m->b[0xA];
            Enemy_AlignToFloorByType(e);
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            Enemy_SetTargetById(e, m->b[0xB]);
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 8:
        /* Kind 8: health only. */
        set->hp = m->h[0];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            gEnemySetTimer[e->set] = 0xFF;
            e->hp = m->h[0];
        }
        break;
    case 9:
        /* Kind 9: the set's timer (gEnemySetTimer): one more than sent, never 0xFF. */
        gEnemySetTimer[n] = m->b[0];
        gEnemySetTimer[n]++;
        if (gEnemySetTimer[n] == 0xFF) {
            gEnemySetTimer[n] = 0xFE;
        }
        set->unk21 = m->b[1];
        break;
    case 0xA:
        /* Kind 0xA: place, posture, heading, health and action. */
        end = 0;
        at = &m->b[0xC];
        at = decode_int_xyz(pos, at, 0, &end);
        read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->posture = bits[0];
        set->rot[1] = m->h[4];
        set->hp = m->h[5];
        set->dead = m->b[0x14];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->rot[1] = m->h[4];
            e->hp = m->h[5];
            e->posture = set->posture;
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                TIMERS(e)[i] = m->h[2 + i];
            }
        }
        break;
    case 0xE:
        /* Kind 0xE: start walking (action 1) to the next route point, watching 4 players. */
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->act[0] = 1;
            e->act[1] = m->b[0x14];
            e->act[2] = 0;
            e->act[3] = 0;
            e->nextNode = m->b[0x16];
            Nav_GetNodePos(e->goalPos, e->nextNode);
            e->unkD1C[5] = m->b[0x15];
            e->unkD23 = m->b[0x17];
            e->unkD24 = m->b[0x18];
            for (i = 0; i < 4; i++) {
                e->interest[0][i] = m->h[4 + i];
            }
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = e->act[i];
            }
            e->slideTimer0 = 0;
            e->slideTimer1 = m->h[9];
            e->slideHeading = m->h[8];
            e->slideEnd[0] = m->h[0];
            e->slideEnd[1] = m->h[1];
            e->slideEnd[2] = m->h[2];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = m->h[0];
                e->pos[1] = m->h[1];
                e->pos[2] = m->h[2];
                e->rot[1] = m->h[8];
            }
        }
        break;
    case 0x11:
        /* Kind 0x11: a hit (action 3) with its details, and whether it has a player in its grip. */
        set->rot[1] = m->h[6];
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->hp = m->h[7];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->contactFlags |= 1;
            e->pos[0] = m->h[0];
            e->pos[1] = m->h[1];
            e->pos[2] = m->h[2];
            e->rot[1] = m->h[6];
            e->hp = m->h[7];
            e->act[0] = 3;
            e->act[1] = m->b[0x12];
            e->act[2] = 0;
            e->act[3] = 0;
            e->timer2 = m->h[4];
            e->hitWhere = m->b[0x19];
            e->hitStrength = m->b[0x13];
            e->hitterType = m->b[0x14];
            e->hitterIndex = m->b[0x15];
            e->hitterOwnerType = m->b[0x16];
            e->hitterOwnerIndex = m->b[0x17];
            e->hitKind = m->b[0x18];
            e->hitMotion = m->b[0x1A];
            e->unkD1C[5] = m->b[0x1B];
            e->unkD1C[9] = m->b[0x1C];
            if ((WALL_PART(e)->holdsTarget = m->h[5]) != 0) {
                e->targetIndex = m->b[0x1D];
            }
            e->knockDown = m->h[8];
        }
        break;
    case 0x12:
        /* Kind 0x12: place, heading, target, and three values of the enemy's kind. */
        set->rot[1] = m->h[4];
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = m->h[0];
            e->pos[1] = m->h[1];
            e->pos[2] = m->h[2];
            e->rot[1] = m->h[4];
            e->unkD1C[5] = m->b[0xA];
            e->unkD1C[9] = m->b[0xB];
            e->targetIndex = m->b[0xC];
            e->unkD1C[10] = m->b[0xD];
        }
        break;
    case 0x13:
        /* Kind 0x13: action 5 toward a player. */
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->act[0] = 5;
            e->act[1] = m->b[0x12];
            e->act[2] = 0;
            e->act[3] = 0;
            e->targetIndex = m->b[0x13];
            e->targetIsNpc = 0;
            e->target = &gPlayers[e->targetIndex];
            for (i = 0; i < 4; i++) {
                e->interest[0][i] = m->h[5 + i];
            }
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = e->act[i];
            }
            e->slideTimer0 = 0;
            e->slideHeading = m->h[4];
            e->slideEnd[0] = m->h[0];
            e->slideEnd[1] = m->h[1];
            e->slideEnd[2] = m->h[2];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = m->h[0];
                e->pos[1] = m->h[1];
                e->pos[2] = m->h[2];
                e->rot[1] = m->h[4];
            }
        }
        break;
    case 0x14:
        /* Kind 0x14: action 2, step 3. */
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = m->h[0];
            e->act[0] = 2;
            e->act[1] = 3;
            e->act[2] = e->act[3] = 0;
            e->unkC37 = 1;
            e->contactFlags |= 1;
        }
        break;
    case 0x18:
        /* Kinds 0x18 and 0x19: action and whom it is watching. */
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
                e->interest[0][i] = m->h[4 + i];
            }
            for (i = 0; i < 2; i++) {
                TIMERS(e)[i] = m->h[2 + i];
            }
        }
        break;
    case 0x19:
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
                TIMERS(e)[i] = m->h[2 + i];
            }
            at = &m->b[8];
            end = 0;
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            for (i = 0; i < 6; i++) {
                at = read_low_order_integer_bits(&npcs[i], at, end, 13, &end);
                e->interest[1][i] = npcs[i];
            }
        }
        break;
    case 0x1C:
        /* Kind 0x1C: action 1 with a timer. */
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->act[0] = 1;
            e->act[1] = m->b[2];
            e->act[2] = 0;
            e->act[3] = 0;
            e->timer1 = m->h[0];
            e->unk_CE7 = m->b[3];
        }
        break;
    case 0x1D:
        /* Kind 0x1D: a hit (action 3) at a place, with who hit it. */
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->contactFlags |= 1;
            e->pos[0] = m->h[0];
            e->pos[1] = m->h[1];
            e->pos[2] = m->h[2];
            e->rot[1] = m->h[4];
            e->unkCE4 = m->h[6];
            e->hp = m->h[5];
            e->hitterType = m->b[0xE];
            e->hitterIndex = m->b[0xF];
            e->hitterOwnerType = m->b[0x10];
            e->hitterOwnerIndex = m->b[0x11];
            e->hitKind = m->b[0x12];
            e->act[0] = 3;
            e->act[1] = 0;
            e->act[2] = 0;
            e->act[3] = 0;
        }
        break;
    case 0x1E:
        /* Kind 0x1E: only the set: place and hidden step. */
        end = 0;
        decode_int_xyz(pos, &m->b[0], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->hiddenStep = m->b[7];
        break;
    case 0x1F:
        /* Kinds 0x1F to 0x21: place, posture, heading, health and action. */
        end = 0;
        at = &m->b[0xC];
        at = decode_int_xyz(pos, at, 0, &end);
        read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->posture = bits[0];
        set->rot[1] = m->h[4];
        set->hp = m->h[5];
        set->unk43[0] = m->b[0x14];
        set->dead = m->b[0x15];
        set->unk39 = m->b[0x16];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->rot[1] = m->h[4];
            e->hp = m->h[5];
            e->scriptStep = m->b[0x16];
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                TIMERS(e)[i] = m->h[2 + i];
            }
        }
        break;
    case 0x20:
        end = 0;
        at = &m->b[0xC];
        at = decode_int_xyz(pos, at, 0, &end);
        read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->posture = bits[0];
        set->rot[1] = m->h[4];
        set->hp = m->h[5];
        set->unk43[0] = m->b[0x14];
        set->dead = m->b[0x15];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->rot[1] = m->h[4];
            e->hp = m->h[5];
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                TIMERS(e)[i] = m->h[2 + i];
            }
        }
        break;
    case 0x21:
        set->rot[1] = m->h[4];
        set->hp = m->h[5];
        set->dead = m->b[0xC];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->rot[1] = m->h[4];
            e->hp = m->h[5];
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                TIMERS(e)[i] = m->h[2 + i];
            }
        }
        break;
    case 0x22:
        /* Kind 0x22: action, heading and place (a zombie also keeps it as the spot in front of its door). */
        end = 0;
        decode_int_xyz(pos, &m->b[6], 0, &end);
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
            }
            e->rot[1] = m->h[2];
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            switch (set->type) {
            case ENEMY_ZOMBIE:
                *(EnemyVec *)ZOMBIE_PART(e)->doorSpot = *(EnemyVec *)e->pos;
                break;
            }
        }
        break;
    case 0x23:
        /* Kind 0x23: the set moves to another room and place; an enemy out takes it on. */
        end = 0;
        decode_int_xyz(pos, &m->b[4], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->room = m->b[0];
        set->place = m->b[1];
        /* the set's 2-byte value at 0x3E (no name yet); Code note: written through its place, as the original does */
        set->walkTimeRow = m->h[1];
        set->routeNode = m->b[0xB];
        set->unk39 = 0;
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->room = m->b[0];
            EnemySet_ApplyToEnemy(e, set);
        }
        break;
    case 0x28:
        /* Kinds 0x28 and 0x29: as kinds 0 and 1, in another layout. */
        end = 0;
        at = &m->b[8];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->posture = bits[0];
        set->rot[1] = m->h[3];
        set->target = m->b[0x17];
        set->dead = m->b[0x18];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 2; i++) {
                e->slideAct[i] = m->b[i];
                SLIDE_TIMERS(e)[i] = m->h[1 + i];
            }
            e->slideAct[3] = m->b[3];
            e->slideHeading = m->h[3];
            e->slideEnd[0] = pos[0];
            e->slideEnd[1] = pos[1];
            e->slideEnd[2] = pos[2];
            e->slideBlock = bits[0];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = pos[0];
                e->pos[1] = pos[1];
                e->pos[2] = pos[2];
                e->rot[1] = m->h[3];
                e->act[3] = m->b[0x16];
                for (i = 0; i < 2; i++) {
                    e->act[i] = m->b[i];
                    TIMERS(e)[i] = m->h[1 + i];
                }
            }
            e->posture = bits[0];
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            Enemy_SetTargetById(e, m->b[0x17]);
            e->act[2] = 0;
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 0x2B:
        /* Kinds 0x2B and 0x2C: target and whom it is watching. */
        end = 0;
        at = &m->b[8];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->target = m->b[0x17];
        set->dead = m->b[0x18];
        set->posture = bits[0];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->act[3] = m->b[0x16];
            e->posture = bits[0];
            for (i = 0; i < 2; i++) {
                e->act[i] = m->b[i];
                TIMERS(e)[i] = m->h[1 + i];
            }
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            Enemy_SetTargetById(e, m->b[0x17]);
            e->act[2] = 0;
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 0x29:
        end = 0;
        at = &m->b[8];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->posture = bits[0];
        set->rot[1] = m->h[3];
        set->target = m->b[0x21];
        set->dead = m->b[0x22];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 2; i++) {
                e->slideAct[i] = m->b[i];
                SLIDE_TIMERS(e)[i] = m->h[1 + i];
            }
            e->slideAct[2] = 0;
            e->slideAct[3] = m->b[3];
            e->slideHeading = m->h[3];
            e->slideEnd[0] = pos[0];
            e->slideEnd[1] = pos[1];
            e->slideEnd[2] = pos[2];
            e->slideBlock = bits[0];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = pos[0];
                e->pos[1] = pos[1];
                e->pos[2] = pos[2];
                e->rot[1] = m->h[3];
                e->act[3] = m->b[0x20];
                for (i = 0; i < 2; i++) {
                    e->act[i] = m->b[i];
                    TIMERS(e)[i] = m->h[1 + i];
                }
            }
            e->posture = bits[0];
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            for (i = 0; i < 6; i++) {
                at = read_low_order_integer_bits(&npcs[i], at, end, 13, &end);
                e->interest[1][i] = npcs[i];
            }
            Enemy_SetTargetById(e, m->b[0x21]);
            e->act[2] = 0;
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 0x2C:
        end = 0;
        at = &m->b[8];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->target = m->b[0x21];
        set->dead = m->b[0x22];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->act[3] = m->b[0x20];
            e->posture = bits[0];
            for (i = 0; i < 2; i++) {
                e->act[i] = m->b[i];
                TIMERS(e)[i] = m->h[1 + i];
            }
            for (i = 0; i < 4; i++) {
                at = read_low_order_integer_bits(&players[i], at, end, 13, &end);
                e->interest[0][i] = players[i];
            }
            for (i = 0; i < 6; i++) {
                at = read_low_order_integer_bits(&npcs[i], at, end, 13, &end);
                e->interest[1][i] = npcs[i];
            }
            Enemy_SetTargetById(e, m->b[0x21]);
            e->act[2] = 0;
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 0x2A:
        /* Kinds 0x2A and 0x2D: a hit, as kind 2. */
        end = 0;
        at = &m->b[0xE];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->rot[1] = m->h[4];
        set->hp = m->h[5];
        dead = set->dead;
        set->dead = m->b[0x1A];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->posture = bits[0];
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                TIMERS(e)[i] = m->h[2 + i];
            }
            e->rot[1] = m->h[4];
            e->hp = m->h[5];
            e->hitterOwnerIndex = m->b[0xC];
            e->hitterIndex = m->b[0xD];
            e->grabAnswer = m->b[0x19];
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitterType = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitterOwnerType = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 3, &end);
            e->hitStrength = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitKind = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 1, &end);
            e->hitWhere = bits[0];
            read_low_order_integer_bits(&bits[0], at, end, 10, &end);
            e->knockDown = bits[0];
            e->partner = Enemy_FindAttacker(e);
            e->contactFlags |= 1;
            if ((set->dead & 8) && !(dead & 8)) {
                create_three_model_works(e, 3);
            }
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 0x2D:
        end = 0;
        at = &m->b[0xE];
        at = decode_int_xyz(pos, at, 0, &end);
        at = read_low_order_integer_bits(&bits[0], at, end, 4, &end);
        set->hp = m->h[5];
        set->dead = m->b[0x1A];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[i];
            }
            for (i = 0; i < 2; i++) {
                TIMERS(e)[i] = m->h[2 + i];
            }
            e->hp = m->h[5];
            e->hitterOwnerIndex = m->b[0xC];
            e->hitterIndex = m->b[0xD];
            e->grabAnswer = m->b[0x19];
            e->posture = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitterType = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitterOwnerType = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 3, &end);
            e->hitStrength = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 5, &end);
            e->hitKind = bits[0];
            at = read_low_order_integer_bits(&bits[0], at, end, 1, &end);
            e->hitWhere = bits[0];
            read_low_order_integer_bits(&bits[0], at, end, 10, &end);
            e->knockDown = bits[0];
            e->partner = Enemy_FindAttacker(e);
            e->contactFlags |= 1;
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 0x2E:
        /* Kinds 0x2E and 0x2F: a new target. */
        end = 0;
        at = &m->b[8];
        at = decode_int_xyz(pos, at, 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->rot[1] = m->h[3];
        set->target = m->b[0x11];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->rot[1] = m->h[3];
            e->grabAnswer = m->b[0x10];
            for (i = 0; i < 2; i++) {
                e->act[i] = m->b[i];
                TIMERS(e)[i] = m->h[1 + i];
            }
            read_low_order_integer_bits(&bits[0], at, end, 2, &end);
            e->hitWhere = bits[0];
            Enemy_SetTargetById(e, m->b[0x11]);
            e->found = e->target;
            e->act[2] = 0;
        }
        break;
    case 0x2F:
        end = 0;
        at = &m->b[8];
        at = decode_int_xyz(pos, at, 0, &end);
        set->target = m->b[0x11];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->grabAnswer = m->b[0x10];
            for (i = 0; i < 2; i++) {
                e->act[i] = m->b[i];
                TIMERS(e)[i] = m->h[1 + i];
            }
            read_low_order_integer_bits(&bits[0], at, end, 2, &end);
            e->hitWhere = bits[0];
            Enemy_SetTargetById(e, m->b[0x11]);
            e->found = e->target;
            e->act[2] = 0;
        }
        break;
    case 0x32:
        /* Kind 0x32: the set's hidden step. */
        set->hiddenStep = m->b[1];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->unkC2B = m->b[1];
        }
        break;
    case 0x33:
        /* Kind 0x33: the set moves to another room and place. */
        end = 0;
        decode_int_xyz(pos, &m->b[2], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->room = m->b[0];
        set->place = m->b[1];
        set->unk39 = 0;
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->room = m->b[0];
            EnemySet_ApplyToEnemy(e, set);
        }
        break;
    case 0x34:
        /* Kind 0x34: the set's script step (unk39). */
        set->unk39 = m->b[1];
        break;
    case 0x35:
        /* Kind 0x35: only the set: place, with its script step (unk39) back to 0. */
        end = 0;
        decode_int_xyz(pos, &m->b[0], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->unk39 = 0;
        break;
    case 0x36:
        /* Kind 0x36: action 2 with no health left. */
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->act[0] = 2;
            e->act[1] = 0;
            e->act[2] = 0;
            e->act[3] = 0;
            e->hitShape = (void *)gSharedHitShapes[0];
            e->hp = -1;
        }
        break;
    case 0x37:
        /* Kind 0x37: action and target (bit 0x80: an NPC). */
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            for (i = 0; i < 4; i++) {
                e->act[i] = m->b[6 + i];
            }
            e->targetIndex = m->b[4] & ~0x80;
            if (m->b[4] & 0x80) {
                e->targetIsNpc = 1;
                e->target = &gNpcPool[e->targetIndex % 10];
            } else {
                e->targetIsNpc = 0;
                e->target = &gPlayers[e->targetIndex & 3];
            }
        }
        break;
    case 0x38:
        /* Kinds 0x38 and 0x39: route points. */
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->nextNode = m->b[0];
            e->node = m->b[1];
        }
        break;
    case 0x39:
        set->routeNode = m->b[0];
        break;
    case 0x3A:
        /* Kind 0x3A: the set moves to another room and place. */
        end = 0;
        decode_int_xyz(pos, &m->b[4], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->room = m->b[0];
        set->place = m->b[1];
        /* the set's 2-byte value at 0x3E (no name yet); Code note: written through its place, as the original does */
        set->walkTimeRow = m->h[1];
        set->unk39 = 0;
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->room = m->b[0];
            EnemySet_ApplyToEnemy(e, set);
        }
        break;
    case 0x3B:
        /* Kind 0x3B: place, heading, timer, action and the next route point; it slides there when it can. */
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->rot[1] = m->h[4];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->timer1 = m->h[5];
            e->act[0] = m->b[0xC];
            e->act[1] = m->b[0xD];
            e->act[2] = 0;
            e->act[3] = 0;
            e->nextNode = m->b[0xE];
            Nav_GetNodePos(e->goalPos, e->nextNode);
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = e->act[i];
            }
            e->slideTimer0 = 0;
            e->slideTimer1 = m->h[5];
            e->slideHeading = m->h[4];
            e->slideEnd[0] = m->h[0];
            e->slideEnd[1] = m->h[1];
            e->slideEnd[2] = m->h[2];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = m->h[0];
                e->pos[1] = m->h[1];
                e->pos[2] = m->h[2];
                e->rot[1] = m->h[4];
            }
            if (e->kind == ENEMY_THANATOS) {
                e->unkD65 = 1;
            }
        }
        break;
    case 0x3C:
        /* Kind 0x3C: place, heading and action (Thanatos: one more value). */
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->rot[1] = m->h[4];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = m->h[0];
            e->pos[1] = m->h[1];
            e->pos[2] = m->h[2];
            e->rot[1] = m->h[4];
            e->act[0] = m->b[0xC];
            e->act[1] = m->b[0xD];
            e->act[2] = 0;
            e->act[3] = 0;
            if (e->kind == ENEMY_THANATOS) {
                e->unk_D56 = m->h[5];
            }
        }
        break;
    case 0x3D:
        /* Kind 0x3D: place, heading, timer and action; it slides there when it can. */
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->rot[1] = m->h[4];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->timer1 = m->h[5];
            e->act[0] = m->b[0xC];
            e->act[1] = m->b[0xD];
            e->act[2] = 0;
            e->act[3] = 0;
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = e->act[i];
            }
            e->slideTimer0 = 0;
            e->slideTimer1 = m->h[5];
            e->slideHeading = m->h[4];
            e->slideEnd[0] = m->h[0];
            e->slideEnd[1] = m->h[1];
            e->slideEnd[2] = m->h[2];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = m->h[0];
                e->pos[1] = m->h[1];
                e->pos[2] = m->h[2];
                e->rot[1] = m->h[4];
            }
        }
        break;
    case 0x3E:
        /* Kind 0x3E: a hit (action 3). */
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->rot[1] = m->h[5];
        set->hp = m->h[6];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->contactFlags |= 1;
            e->pos[0] = m->h[0];
            e->pos[1] = m->h[1];
            e->pos[2] = m->h[2];
            e->rot[1] = m->h[5];
            e->hp = m->h[6];
            e->act[0] = 3;
            e->act[1] = m->b[0x10];
            e->act[2] = 0;
            e->act[3] = 0;
            e->hitterType = m->b[0x12];
            e->hitterIndex = m->b[0x13];
            e->hitterOwnerType = m->b[0x14];
            e->hitterOwnerIndex = m->b[0x15];
            e->hitKind = m->b[0x16];
            e->hitMotion = m->b[0x18];
            e->hitWhere = m->b[0x17];
            e->knockDown = m->h[7];
        }
        break;
    case 0x3F:
        /* Kind 0x3F: health, and who hit it (a zombie notes that a message told it). */
        set->hp = m->h[6];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            ZOMBIE_PART(e)->hitByMessage = 1;
            e->hp = m->h[0];
            e->hitterType = m->b[2];
            e->hitterIndex = m->b[3];
            e->hitterOwnerType = m->b[4];
            e->hitterOwnerIndex = m->b[5];
            e->hitKind = m->b[6];
            e->hitMotion = m->b[8];
            e->hitWhere = m->b[7];
        }
        break;
    case 0x40:
        /* Kind 0x40: place, heading, health, timer, action, target and whom it is watching; it slides there when it
           can. */
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->rot[1] = m->h[4];
        set->hp = m->h[5];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->timer1 = m->h[6];
            e->act[0] = m->b[0x16];
            e->act[1] = m->b[0x17];
            e->act[2] = 0;
            e->act[3] = m->b[0x19];
            e->targetIndex = m->b[0x1A];
            e->target = &gPlayers[e->targetIndex];
            Enemy_UnpackInterestRows(e, &gNetMsg.h[9]);
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = e->act[i];
            }
            e->slideTimer0 = 0;
            e->slideTimer1 = m->h[6];
            e->slideHeading = m->h[4];
            e->slideEnd[0] = m->h[0];
            e->slideEnd[1] = m->h[1];
            e->slideEnd[2] = m->h[2];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = m->h[0];
                e->pos[1] = m->h[1];
                e->pos[2] = m->h[2];
                e->rot[1] = m->h[4];
            }
        }
        break;
    case 0x41:
        /* Kind 0x41: action 2, with place, heading, timer and the next route point (Thanatos: one more value). */
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->rot[1] = m->h[4];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = m->h[0];
            e->pos[1] = m->h[1];
            e->pos[2] = m->h[2];
            e->rot[1] = m->h[4];
            e->timer3 = m->h[5];
            e->nextNode = m->b[0xD];
            Nav_GetNodePos(e->goalPos, e->nextNode);
            e->act[0] = 2;
            e->act[1] = m->b[0xC];
            e->act[2] = 0;
            e->act[3] = 0;
            if (e->kind == ENEMY_THANATOS) {
                e->unkD1C[5] = m->b[0xE];
            }
        }
        break;
    case 0x42:
        /* Kind 0x42: it dies (action 4). */
        set->hp = -1;
        set->dead = 1;
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->noHitTimer = 0xFF;
            e->contactFlags |= 1;
            /* Code note: only the low byte of the 2-byte value is written, as in the original */
            *(u8 *)&e->unkCE8 = m->b[0];
            e->act[0] = 4;
            e->act[1] = 0;
            e->act[2] = 0;
            e->act[3] = 0;
            e->hp = -1;
        }
        break;
    case 0x43:
        /* Kind 0x43: action 1 at a place, facing a heading; it slides there when it can. */
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->act[0] = 1;
            e->act[1] = m->b[0xA];
            e->act[2] = 0;
            e->act[3] = 0;
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = e->act[i];
            }
            e->slideTimer0 = 0;
            e->slideHeading = m->h[4];
            e->slideEnd[0] = m->h[0];
            e->slideEnd[1] = m->h[1];
            e->slideEnd[2] = m->h[2];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = m->h[0];
                e->pos[1] = m->h[1];
                e->pos[2] = m->h[2];
                e->rot[1] = m->h[4];
            }
        }
        break;
    case 0x44:
        /* Kind 0x44: the next route point and the one it is at. */
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->nextNode = m->b[0];
            e->node = m->b[1];
            Nav_GetNodePos(e->goalPos, e->nextNode);
        }
        break;
    case 0x45:
        /* Kind 0x45: health, and who hit it. */
        set->hp = m->h[0];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->unkD2C = 1;
            e->hp = m->h[0];
            e->hitterType = m->b[2];
            e->hitterIndex = m->b[3];
            e->hitterOwnerType = m->b[4];
            e->hitterOwnerIndex = m->b[5];
            e->hitKind = m->b[6];
            e->hitMotion = m->b[8];
            e->hitWhere = m->b[7];
        }
        break;
    case 0x46:
        /* Kind 0x46: it dies (action 4) from a hit, with its details. */
        set->hp = -1;
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->noHitTimer = 0xFF;
            e->contactFlags |= 1;
            e->act[0] = 4;
            e->act[1] = m->b[0];
            e->act[2] = 0;
            e->act[3] = 0;
            e->hitWhere = m->b[7];
            e->hitStrength = m->b[1];
            e->hitterType = m->b[2];
            e->hitterIndex = m->b[3];
            e->hitterOwnerType = m->b[4];
            e->hitterOwnerIndex = m->b[5];
            e->hitKind = m->b[6];
            e->hitMotion = m->b[8];
            e->hp = -1;
        }
        break;
    case 0x47:
        /* Kind 0x47: action, place, heading and the door it goes through; it slides there when it can. */
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->rot[1] = m->h[4];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->doorId = m->b[0xB];
            e->act[0] = m->b[0xA];
            e->act[1] = 0;
            e->act[2] = 0;
            e->act[3] = 0;
            for (i = 0; i < 4; i++) {
                e->slideAct[i] = e->act[i];
            }
            e->slideTimer0 = 0;
            e->slideHeading = m->h[4];
            e->slideEnd[0] = m->h[0];
            e->slideEnd[1] = m->h[1];
            e->slideEnd[2] = m->h[2];
            if (Enemy_CanSlideToSavedPose(e)) {
                Enemy_StartSlideToSavedPose(e);
            } else {
                e->pos[0] = m->h[0];
                e->pos[1] = m->h[1];
                e->pos[2] = m->h[2];
                e->rot[1] = m->h[4];
            }
        }
        break;
    case 0x48:
        /* Kind 0x48: action. */
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->act[0] = m->b[0];
            e->act[1] = m->b[1];
            e->act[2] = 0;
            e->act[3] = 0;
        }
        break;
    case 0x49:
        /* Kind 0x49: the set's timer. */
        gEnemySetTimer[set->index] = m->b[0];
        break;
    case 0x4A:
        /* Kind 0x4A: action 2, with place, heading and timer. */
        set->pos[0] = m->h[0];
        set->pos[1] = m->h[1];
        set->pos[2] = m->h[2];
        set->rot[1] = m->h[4];
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            e->pos[0] = m->h[0];
            e->pos[1] = m->h[1];
            e->pos[2] = m->h[2];
            e->rot[1] = m->h[4];
            e->timer3 = m->h[5];
            e->unkCDB[0x17] = m->b[0xD];
            e->act[0] = 2;
            e->act[1] = m->b[0xC];
            e->act[2] = 0;
            e->act[3] = 0;
        }
        break;
    case 0x4C:
        /* Kinds 0x4C to 0x4F: only the set: place, health, route point or hidden step. */
        end = 0;
        decode_int_xyz(pos, &m->b[0], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->hiddenStep = m->b[7];
        break;
    case 0x4D:
        end = 0;
        decode_int_xyz(pos, &m->b[0], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->hp = m->h[4];
        set->dead = m->b[0xA];
        set->routeNode = m->b[7];
        if (set->type == ENEMY_ZOMBIE && set->unk46 == 1) {
            set->unk39 = 0;
        }
        break;
    case 0x4E:
        end = 0;
        decode_int_xyz(pos, &m->b[0], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->hp = m->h[4];
        set->dead = m->b[0xA];
        set->routeNode = m->b[7];
        break;
    case 0x4F:
        end = 0;
        decode_int_xyz(pos, &m->b[0], 0, &end);
        set->pos[0] = pos[0];
        set->pos[1] = pos[1];
        set->pos[2] = pos[2];
        set->hiddenStep = m->b[7];
        set->routeNode = m->b[8];
        break;
    case 0x50:
        /* Kind 0x50: brought back through a door, with at least 1 health. */
        e = Enemy_FindActiveOfSet(set);
        if (Enemy_CanActOnMessageClass(set, e, 0)) {
            set->dead = 0;
            if (set->hp <= 0) {
                set->hp = 1;
            }
            gEnemySetTimer[set->index] = 0xFF;
            if (e != NULL) {
                if (e->hp <= 0) {
                    e->hp = 1;
                }
                e->color[0] = e->color[1] = e->color[2] = e->color[3] = 0xFF;
                e->room = m->b[0];
                e->doorId = m->b[1];
                Char_FindPosePlace(m->b[1], e, e->pos, &e->standHeading, 0);
                e->rot[1] = e->standHeading;
                Enemy_RunDoorAction(e);
            }
        }
        break;
    case 0x51:
        /* Kind 0x51: brought back at a route point in another room. */
        e = Enemy_FindActiveOfSet(set);
        if (Enemy_CanActOnMessageClass(set, e, 0)) {
            Enemy_PickRoutePoint(point, (s8)m->b[0], (s8)set->room);
            set->room = m->b[0];
            set->place = m->b[1];
            set->unk39 = 0;
            set->pos[0] = point[0];
            set->pos[1] = point[1];
            set->pos[2] = point[2];
            set->dead = 0;
            if (set->hp <= 0) {
                set->hp = 1;
            }
            gEnemySetTimer[set->index] = 0xFF;
            if (e != NULL) {
                e->room = m->b[0];
                e->pos[0] = point[0];
                e->pos[1] = point[1];
                e->pos[2] = point[2];
                if (e->hp <= 0) {
                    e->hp = 1;
                }
                e->color[0] = e->color[1] = e->color[2] = e->color[3] = 0xFF;
                EnemySet_ApplyToEnemy(e, set);
            }
        }
        break;
    case 0x52:
        /* Kind 0x52: hurt by an attack. */
        e = Enemy_FindActiveOfSet(set);
        if (Enemy_CanActOnMessageClass(set, e, 1)) {
            if (e != NULL) {
                if (e->hp != 0x7FFF && e->hp > 0) {
                    damage = m->h[2];
                    if (damage >= e->hp) {
                        damage = e->hp - 1;
                    }
                }
                who = (u16)m->h[0];
                switch ((u8)(who >> 12)) {
                case 0:
                    type = 0;
                    break;
                case 1:
                    type = 1;
                    break;
                case 2:
                    type = 2;
                    break;
                case 3:
                    type = 3;
                    break;
                case 4:
                    type = 5;
                    break;
                case 5:
                    type = 9;
                    break;
                default:
                    type = 0xFF;
                    break;
                }
                e->hitterOwnerType = type;
                e->hitterOwnerIndex = (u16)who & 0xFFF;
                e->hitterType = type;
                e->hitterIndex = (u16)who & 0xFFF;
                if ((by = Enemy_FindAttacker(e)) == NULL) {
                    dirA.x = dirA.y = dirA.z = 0;
                } else {
                    dirA = *(EnemyVec *)by->pos;
                }
                Vec3_Sub(&dirA.x, e->pos, &dirA.x);
                flvecNormalize(&dirA);
                switch ((m->b[3] >> 3) & 3) {
                case 0:
                    def = &gAttackDefsMain[m->b[2]];
                    break;
                case 1:
                    def = &gAttackDefsSecond[m->b[2]];
                    break;
                case 2:
                    def = &gAttackDefsThird[m->b[2]];
                    break;
                default:
                    def = &gAttackDefsMain[m->b[2]];
                    break;
                }
                e->partner = by;
                *(EnemyVec *)e->hitPos = *(EnemyVec *)e->pos;
                *(EnemyVec *)e->hitDir = dirA;
                e->damage = (s16)damage;
                e->hitStop = def->hitStop;
                e->hurtStep = def->hitEffect;
                e->hitMotion = 0;
                e->hitPending = 0;
                e->hitStrength = m->b[3] & 3;
                if (m->b[3] & 4) {
                    e->hitKind = 9;
                } else {
                    e->hitKind = def->hitKind;
                }
                e->hitWeapon = m->b[2];
                e->hitFlags = def->hitFlags;
                *(s32 *)e->unk144 = 0;
                e->hitTurn = 0;
                e->unk14D = 0;
                e->staggerDamage = 0;
                Enemy_DispatchHitReaction(e);
                health = e->hp;
            } else {
                if (set->hp != 0x7FFF && set->hp > 0) {
                    if ((set->hp -= m->h[2]) <= 0) {
                        set->hp = 1;
                    }
                }
                health = set->hp;
            }
            set->hp = health;
            set->dead &= ~1;
            gEnemySetTimer[set->index] = 0xFF;
        }
        break;
    case 0x53:
        /* Kind 0x53: killed by an attack; its set waits a random time to come back. */
        e = Enemy_FindActiveOfSet(set);
        if (Enemy_CanActOnMessageClass(set, e, 2)) {
            if (e != NULL) {
                left = e->hp;
                who = (u16)m->h[0];
                switch ((u8)(who >> 12)) {
                case 0:
                    type = 0;
                    break;
                case 1:
                    type = 1;
                    break;
                case 2:
                    type = 2;
                    break;
                case 3:
                    type = 3;
                    break;
                case 4:
                    type = 5;
                    break;
                case 5:
                    type = 9;
                    break;
                default:
                    type = 0xFF;
                    break;
                }
                e->hitterOwnerType = type;
                e->hitterOwnerIndex = (u16)who & 0xFFF;
                e->hitterType = type;
                e->hitterIndex = (u16)who & 0xFFF;
                if ((killer = Enemy_FindAttacker(e)) == NULL) {
                    dirB.x = dirB.y = dirB.z = 0;
                } else {
                    dirB = *(EnemyVec *)killer->pos;
                }
                Vec3_Sub(&dirB.x, e->pos, &dirB.x);
                flvecNormalize(&dirB);
                switch ((m->b[3] >> 3) & 3) {
                case 0:
                    def = &gAttackDefsMain[m->b[2]];
                    break;
                case 1:
                    def = &gAttackDefsSecond[m->b[2]];
                    break;
                case 2:
                    def = &gAttackDefsThird[m->b[2]];
                    break;
                default:
                    def = &gAttackDefsMain[m->b[2]];
                    break;
                }
                e->partner = killer;
                *(EnemyVec *)e->hitPos = *(EnemyVec *)e->pos;
                *(EnemyVec *)e->hitDir = dirB;
                e->damage = (s16)left;
                e->hitStop = def->hitStop;
                e->hurtStep = def->hitEffect;
                e->hitMotion = 0;
                e->hitPending = 0;
                e->hitStrength = m->b[3] & 3;
                if (m->b[3] & 4) {
                    e->hitKind = 9;
                } else {
                    e->hitKind = def->hitKind;
                }
                e->hitWeapon = m->b[2];
                e->hitFlags = def->hitFlags;
                *(s32 *)e->unk144 = 0;
                e->hitTurn = 0;
                e->unk14D = 0;
                e->staggerDamage = 0;
                Enemy_DispatchHitReaction(e);
                health = e->hp;
                e->unkB9E = m->b[4];
            } else {
                set->hp = 0;
                health = 0;
            }
            set->hp = health;
            set->dead = 1;
            EnemySet_StartRandomTimer(set->index, set->unk4F);
            set->unk21 = m->b[4];
        }
        break;
    case 0x54:
        /* Kind 0x54: killed by a scripted event (a flag action). */
        e = Enemy_FindActiveOfSet(set);
        if (Enemy_CanActOnMessageClass(set, e, 2)) {
            if (e != NULL) {
                e->hp = 0;
                e->unkB9E = m->b[0];
                Enemy_RunFlagAction(e, m->b[1]);
            }
            set->hp = 0;
            set->dead = 1;
            EnemySet_StartRandomTimer(set->index, set->unk4F);
            set->unk21 = m->b[0];
        }
        break;
    case 0x55:
        /* Kind 0x55: back at a return place with full health (action 5). */
        if ((place = (EnemyReturnPlace *)Epp_LookUpRespawnPoint(m->b[1], m->b[2], m->b[0])) != NULL) {
            set->pos[0] = place->pos[0];
            set->pos[1] = place->pos[1];
            set->pos[2] = place->pos[2];
            set->rot[1] = place->yaw;
            set->hp = set->maxHp;
            set->unk39 = 0;
            set->dead = 0;
            set->unk43[0] = place->variant;
            if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
                e->pos[0] = place->pos[0];
                e->pos[1] = place->pos[1];
                e->pos[2] = place->pos[2];
                e->rot[1] = place->yaw;
                e->hp = e->maxHp;
                e->act[0] = 5;
                e->act[1] = place->step;
                e->act[2] = 0;
                e->act[3] = 0;
            }
            gEnemySetTimer[set->index] = 0xFF;
        }
        break;
    case 0x57:
        /* Kind 0x57: place, heading, action and target player. */
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            set->pos[0] = m->h[0];
            set->pos[1] = m->h[1];
            set->pos[2] = m->h[2];
            set->rot[1] = m->h[4];
            e->pos[0] = m->h[0];
            e->pos[1] = m->h[1];
            e->pos[2] = m->h[2];
            e->rot[1] = m->h[4];
            e->unkD6D[2] = m->b[0x14];
            e->act[0] = m->b[0x12];
            e->act[1] = m->b[0x13];
            e->act[2] = 0;
            e->act[3] = 0;
            e->targetIsNpc = 0;
            e->targetIndex = m->b[0x15];
            e->target = &gPlayers[e->targetIndex];
            Enemy_UnpackInterestRows(e, &gNetMsg.h[7]);
        }
        break;
    case 0x58:
        /* Kind 0x58: a new target player. */
        if ((e = Enemy_FindActiveOfSet(set)) != NULL) {
            set->dead = m->b[1];
            e->targetIndex = m->b[0];
            e->target = &gPlayers[e->targetIndex];
            Enemy_FollowPendingTarget(e);
        }
        break;
    case 0x59:
        /* Kind 0x59: it dies (action 4) from a hit, unless already dying. */
        if ((e = Enemy_FindActiveOfSet(set)) != NULL && e->act[0] != 4) {
            set->hp = -1;
            e->noHitTimer = 0xFF;
            e->contactFlags |= 1;
            e->act[0] = 4;
            e->act[1] = m->b[0];
            e->act[2] = 0;
            e->act[3] = 0;
            e->hitWhere = m->b[7];
            e->hitStrength = m->b[1];
            e->hitterType = m->b[2];
            e->hitterIndex = m->b[3];
            e->hitterOwnerType = m->b[4];
            e->hitterOwnerIndex = m->b[5];
            e->hitKind = m->b[6];
            e->hitMotion = m->b[8];
            e->hp = -1;
        }
        break;
    }
    /* Note where the enemy is now, for its next frame's move. */
    if (e != NULL) {
        *(EnemyVec *)e->prevPos = *(EnemyVec *)e->pos;
    }
}
