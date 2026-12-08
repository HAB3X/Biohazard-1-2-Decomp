#include "common.h"
#include "actorf2.h"
#include "gamedecl.h"

extern u16 D_003065AC[];
extern u8 D_00476DD0[];
extern RoomObjRec D_00395720[];
extern u32 D_007586C0[][3];
extern s16 D_24B210;
extern u32 D_00395EB0[];
s32 Char_IsOutOfGame(ActorF2 *a, s32 x);
f32 Thing_MeasurePlayerDistance(ActorF2 *t, s8 p);
s32 test_actor_category_two_substate_forty_one_candidate(ActorF2 *a);
void *memcpy(void *dst, const void *src, u32 n);

/* Moves a character's bit (its number from the third argument) in the room objects' mask: sets it on the object with the first id and clears it on the one with the second, when they differ and are in use. */
void func_0068AF40(s8 enter, s8 leave, s32 who) {
    RoomObjRec *r;

    if (enter != leave) {
        if (enter >= 0) {
            r = &D_00395720[enter & 0x1F];
            if (r == NULL || r->used == 0) {
                return;
            }
            r->unk19 |= 1 << ((u8)who & 3);
        }
        if (leave >= 0) {
            r = &D_00395720[leave & 0x1F];
            if (r == NULL || r->used == 0) {
                return;
            }
            r->unk19 &= ~(1 << ((u8)who & 3));
        }
    }
}

/* Rebuilds the table of blocked grid cells: copies the base table, then sets the cells under every room object of the current room that has flag 1. */
void func_006899A0(void) {
    s32 i;
    s32 col;
    s32 row;
    s32 colEnd;
    s32 row0;
    s32 rowEnd;
    RoomObjRec *r;

    memcpy(D_007586C0, D_00395EB0, 0x480);
    r = D_00395720;
    for (i = 0; i < 0x10; i++, r++) {
        if (r->used != 0 && (r->flags & 1) && r->room == D_003065AC[0]) {
            col = r->unk16;
            colEnd = col + r->unk1D;
            row0 = r->unk17;
            rowEnd = row0 + r->unk1F;
            for (; col < colEnd; col++) {
                for (row = row0; row < rowEnd; row++) {
                    D_007586C0[col][row >> 5] |= 1 << (row & 0x1F);
                }
            }
        }
    }
}

/* Returns the number (0 to 3) of the in-game player nearest to the given actor, leaving out the ones the category test flags; 0xFF when there is none. */
u8 func_006A2A30(ActorF2 *who) {
    u8 best;
    f32 bestDist;
    f32 dist;

    best = 0xFF;
    bestDist = 999999;
    for (D_24B210 = 0; D_24B210 < 4; D_24B210++) {
        if (Char_IsOutOfGame((ActorF2 *)(D_00476DD0 + D_24B210 * 0x1100), 0) == 0
            && !(((ActorF2 *)(D_00476DD0 + best * 0x1100))->unkBB8 & 8)
            && test_actor_category_two_substate_forty_one_candidate((ActorF2 *)(D_00476DD0 + D_24B210 * 0x1100)) == 0) {
            dist = Thing_MeasurePlayerDistance(who, D_24B210);
            if (dist < bestDist) {
                best = D_24B210;
                bestDist = dist;
            }
        }
    }
    return best;
}
