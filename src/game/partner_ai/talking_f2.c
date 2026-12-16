/* FILE 2 ONLY | game > partner ai > talking_f2.c */
/* SINGLE.BIN, File 2's computer-controlled partner: the ad-libs it calls. A partner never speaks itself: it leaves an
   ad-lib number and a delay in its character, and the talk code (Talk_Update in game/talk/speech) says it. File 2
   queues up to two ad-libs, where File 1 queues one (see talking_f1.c). Where to start: Partner_RollObeyAdLib answers
   the player's ad-lib, and Partner_QueueAdLibEntry (called by Partner_QueueAdLib, which is not finished yet) leaves
   the partner's own ad-lib. The danger flags they read are set in danger_f2.c, and the capsule shooter and item
   functions of the partner are in partner_items_f2.c. */
#include "partner_ai_file2.h"
#include "partner_ai_talking.h"

/* Rolls whether the partner does as the player's ad-lib of this kind asks (0 to 2, or OBEY_ONCE_PER_ROOM to try once in
   each room). The chance (in 100) is by the player's character, the kind and the partner's own danger level (0 to 2),
   raised by 30% when the lead player is in danger and lowered by 30% when the partner is. The once-a-room kind fails at
   once when the partner has already failed in this room, ignores danger, and marks the room when it fails.
   File 2 only. */
/* match: the results go through `hit`, and the zero-chance branch assigns it, as below; with direct returns the
   compiler builds different branches. The chance is read by summing the offsets in this order (the table is 8 by 4 by
   3). */
s32 Partner_RollObeyAdLib(DrawObjFull *o, DrawObjFull *other, s32 kind) {
    f32 chance = ((s8 *)gObeyPercent)[other->character * 12 + kind * 3 + o->inDanger];
    s32 percent;
    s32 hit;
    u16 roll;

    if (kind == OBEY_ONCE_PER_ROOM) {
        hit = 0;
        if (o->room == o->unk107C) {
            hit = 1;
        }
        if (hit) {
            return 0;
        }
    } else {
        if (o->f2_unk1094[0] != 0) {
            chance *= D_0024925C;
        }
        if (o->f2_unk1094[1] != 0) {
            chance *= D_00249238;
        }
    }
    percent = (s32)chance;
    hit = 0;
    if (percent >= 100) {
        hit = 1;
    } else if (chance <= 0.0f) {
        hit = 0;
    } else if ((roll = random_number(1)) != 0 && roll % 100 <= percent) {
        hit = 1;
    }
    if (hit) {
        return 1;
    }
    if (kind == OBEY_ONCE_PER_ROOM) {
        o->unk107C = o->room;
    }
    return 0;
}

/* Queues the partner's ad-lib for a situation: the number is the table's row, and SITUATION_CALL_FLAG set means ad-lib
   9 in place of the table's. It calls any only by the chance (in 100) for its character and danger level. The table
   gives up to three ad-libs per level: the first is the default, and a roll of 30% moves to the next, and again to
   the one after. The ad-lib then waits the entry's delay. With the entry's lead-in (see AdLibEntry) the partner calls
   ad-lib 7 first and the chosen one 62 frames later (31 at 30 frames a second).
   @bug: when the third roll succeeds and the list has no third ad-lib, the first ad-lib is called again instead of
   keeping the second.
   File 2 only. */
/* match: the chance is read by summing the offsets in this order, and the first ad-lib is read inside the condition. */
void Partner_QueueAdLibEntry(DrawObjFull *obj, s32 id) {
    /* The character's own members for these bytes (unk1099, unk109A, unk109C) are wider than what File 2 stores here
       (one byte at 0x10BE, two-byte numbers at 0x10C0 and 0x10C2), so the overlay RemarkOrder is used until the
       character's layout is settled. In it 0x10BD is the ad-lib to call first, 0x10BE the one after it (0 for none),
       0x10C0 the frames before the first and 0x10C2 the frames between them. */
    RemarkOrder *o = (RemarkOrder *)obj;
    s32 leadIn;
    AdLibEntry *entry = &gAdLibEntries[id & SITUATION_MASK];
    u8 adLib = 0;
    s32 next;

    if (random_number(1) % 100 < *(entry->percent[0] + obj->character + obj->inDanger * 8)) {
        switch (entry->leadIn) {
        default:
            leadIn = 0;
            break;
        case 1:
            leadIn = random_number(1) & 1;
            break;
        case 2:
            leadIn = 1;
            break;
        }
        if (id & SITUATION_CALL_FLAG) {
            adLib = 9;
        } else if ((next = entry->adLib[obj->inDanger][0]) != 0) {
            adLib = next;
            if (random_number(1) % 100 >= ADLIB_SWAP_ROLL) {
                if ((next = entry->adLib[obj->inDanger][1]) != 0) {
                    adLib = next;
                    if (random_number(1) % 100 >= ADLIB_SWAP_ROLL) {
                        next = entry->adLib[obj->inDanger][2];
                        if (next == 0) {
                            adLib = entry->adLib[obj->inDanger][0];
                        } else {
                            adLib = next;
                        }
                    }
                }
            }
        }
        if (adLib != 0) {
            if (leadIn != 0) {
                o->unk10BD = 7;
                o->unk10C0 = entry->delay;
                o->unk10BE = adLib;
                o->unk10C2 = gOptions.halfRate != 0 ? 31 : 62;
            } else {
                o->unk10BD = adLib;
                o->unk10C0 = entry->delay;
                o->unk10BE = 0;
                o->unk10C2 = 0;
            }
        }
    }
}
