/* GAME.BIN: timed claim slot classifier */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern u8 D_0048AE20[];
extern s16 D_0048AE30[];
extern s16 D_0048AE50[];
extern s16 D_0048AE70[];
extern u8 D_0048BF7D[];

s32 is_idle(void);
s32 is_session_submode_1_or_2(void);

/* Returns 0, 1 or 2 for a timed claim slot by who owns it and whether its timer is running. */
s32 classify_timed_claim_slot_with_explicit_owner_fallback(s32 slot, s32 owner) {
    if (is_idle() == 1 || is_session_submode_1_or_2() == 0) {
        if ((u8)owner == D_0048AE20[slot]) {
            return 0;
        }
    } else if (D_0048BF7D[0] == D_0048AE20[slot]) {
        if (D_0048AE70[slot] == D_0048AE50[slot]) {
            return 0;
        }
    }
    return D_0048AE30[slot] == 0 ? 1 : 2;
}
