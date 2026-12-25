// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > partner ai > talking_f1.c */
/* SINGLE.BIN, File 1: the computer-controlled partner's ad-libs: when it calls out, and whether it does what the
   player's ad-lib asks. A partner never speaks itself. Partner_QueueAdLib leaves an ad-lib number and a delay in the
   partner; once the delay has run out, the talk code (Talk_Update in game/talk/speech) turns the number into the same
   ad-lib a player would call. Where to start: the partner's thinking step (choosing_a_goal.c) calls
   Partner_QueueAdLib with a situation, and Partner_RollObeyAdLib for each ad-lib the player calls.

   Situations 0 to 12: 5 to 8 answer the player's ad-libs 2, 4, 5 and 8, 9 is the call after 60 idle frames, and the
   others come from the steps in following_and_waiting.c, helping_the_player.c and picking_up_items.c (a number above 12
   queues nothing in File 1). In 5 to 8 the partner calls the table's ad-lib only when its strongest goal weight is the
   goal the table's third column names; otherwise it calls ad-lib 0xB when that goal is goal 3, and ad-lib 0xA for any
   other. The remaining situations call ad-lib 0xB instead of the table's, by the third column's chance. Delays are
   in frames, 30 a second. Ad-libs 0xA and 0xB (10 and 11) are two of the game's stock calls; which words each one
   says is not mapped yet. The talk tables: gAdLibChance (each character's chance, in 100, to speak at all),
   gAdLibNumber (the ad-lib), gAdLibDelay (its delay) and gAdLibExtra (the chance, in 100, to say ad-lib 11 instead).

   Games: File 1 only.
   Versions: Japanese. */
#include "partner_ai.h"
#include "partner_ai_talking.h"

/* match: (kept this way to rebuild the original exactly; the game plays the same) this function is built with the
   compiler's level-4 setting, the rest of the file with level 3. */
#pragma push
#pragma optimization_level 4
/* Queues the partner's ad-lib for a situation (0 to 12; the file top lists them). You hear the partner call it once
   its delay has run out. Called by the goal steps (choosing_a_goal.c, following_and_waiting.c, helping_the_player.c,
   picking_up_items.c) when the situation comes up.
     0 to 4, 9 to 11: only by its character's chance (gAdLibChance, in 100); then the table's ad-lib and delay, or
       ad-lib 0xB by the extra chance (gAdLibExtra);
     5 to 8 (answers to the player's ad-libs 2, 4, 5, 8): the table's ad-lib by chance when its strongest wish
       (weights) is the situation's goal; ad-lib 0xB when that is goal 3, else ad-lib 0xA;
     12: always the table's.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Partner_QueueAdLib(DrawObjFull *obj, u32 what) {
    s8 *chances;
    s32 i;
    u8 strongest;
    u8 most;

    switch (what) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
        chances = gAdLibChance[what];
        if (random_number(1) % 100 > chances[obj->character]) {
            break;
        }
        obj->unk109A = gAdLibDelay[what][0];
        obj->unk1099 = gAdLibNumber[what][0];
        if (gAdLibExtra[what][0] != 0 && random_number(1) % 100 <= gAdLibExtra[what][0]) {
            obj->unk1099 = 0xB;
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        strongest = 0;
        most = 0;
        for (i = 0; i < GOAL_COUNT; i++) {
            if (most < obj->weights[i]) {
                most = obj->weights[i];
                strongest = i;
            }
        }
        if (strongest == gAdLibExtra[what][0]) {
            chances = gAdLibChance[what];
            if (random_number(1) % 100 > chances[obj->character]) {
                break;
            }
            obj->unk1099 = gAdLibNumber[what][0];
            obj->unk109A = gAdLibDelay[what][0];
        } else if (strongest == 3) {
            obj->unk1099 = 0xB;
            obj->unk109A = gAdLibDelay[what][0];
        } else {
            obj->unk1099 = 0xA;
            obj->unk109A = gAdLibDelay[what][0];
        }
        break;
    case 12:
        obj->unk109A = gAdLibDelay[what][0];
        obj->unk1099 = gAdLibNumber[what][0];
        break;
    }
}
#pragma pop

/* Rolls whether the partner does as the player's ad-lib asks: you see it obey or ignore your call. Asked for each
   ad-lib the player calls (choosing_a_goal.c). Answers 1 to obey, 0 not. By its character's chance (gObeyPercent, in
   100), raised by 30 per cent (the number kept at D_00239E34) while the player is in danger and cut by 30 per cent
   (D_00239D80) while the partner is. With oncePerRoom set: its once-a-room chance instead, never while it sees
   enemies, and after a failed roll not again in the same room (the failed room is kept in unk107C).
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. Code note: the answer is kept in
   `hit` and given back at the end, in the original's order.

   Games: File 1 only.
   Versions: Japanese. */
s32 Partner_RollObeyAdLib(DrawObjFull *obj, DrawObjFull *player, s32 oncePerRoom) {
    f32 chance;
    s32 percent;
    s32 hit;
    u16 roll;

    if (!oncePerRoom) {
        /* The chance rises by 30% when the player is in danger and falls by 30% when the partner is. */
        chance = gObeyPercent[obj->character];
        if (player->inDanger) {
            chance *= D_00239E34;
        }
        if (obj->inDanger) {
            chance *= D_00239D80;
        }
        percent = chance;
        if (percent >= 100) {
            return 1;
        }
        if (chance <= 0.0f) {
            return 0;
        }
        roll = random_number(1);
        if (roll == 0) {
            return 0;
        }
        hit = !(roll % 100 > percent);
        return hit;
    }
    /* Once a room: no roll while the partner sees enemies or has already failed in this room. */
    hit = 0;
    if (obj->room == obj->unk107C) {
        hit = 1;
    } else if (obj->enemiesSeen) {
        hit = 1;
    }
    if (hit) {
        return 0;
    }
    chance = gObeyOncePerRoomPercent[obj->character];
    percent = chance;
    hit = 0;
    if (percent >= 100) {
        hit = 1;
    } else if (chance <= 0.0f) {
        hit = 0;
    } else {
        roll = random_number(1);
        if (roll != 0 && roll % 100 <= percent) {
            hit = 1;
        }
    }
    if (hit) {
        return 1;
    }
    obj->unk107C = obj->room;
    return 0;
}
