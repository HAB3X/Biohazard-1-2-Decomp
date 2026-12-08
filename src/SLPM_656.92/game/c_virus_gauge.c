// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* File 2 near-miss drafts for the PC port's hooked functions (game C run 4). Each one compiles and has the right
   structure but is not byte-exact: the note above it says how far off it is. Build with -DNON_MATCHING to compile them. */
#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
static inline u32 U16Val(s32 v) {
    return (u16)v;
}
extern f32 D_00239DC8;
extern u32 D_006E6C70[];
void notify_progression_gauge_threshold_crossings_candidate(DrawObjFull *o, u32 from, u32 to);
u32 convert_actor_gauge_cap_percentage_to_integer_threshold_plus_five_candidate(DrawObjFull *o, f32 pct);
f32 Player_GetVirusPercent(void);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void func_0034B7D0(s32 a, s32 b, s32 c);
/* Adds (mode 0) or removes (mode 1) virus gauge for the player character being updated; a type 1 character is ignored.
   Adding returns 1 once the gauge reaches the cap of the character's stage, and does nothing while the character is
   busy or flagged. match: the first use of the amount is masked through U16Val and the second through & 0xFFFF so each use keeps its own mask. */
s32 Char_ChangeVirusGauge(DrawObjFull *o, s32 amount, s8 mode) {
    u32 cap;

    switch (o->type) {
    case 0:
        if (o->kind != D_0048BF60.unk1D) {
            return 0;
        }
        break;
    case 1:
        return 0;
    }
    switch (mode) {
    case 0:
        if (o->unkBB6 != 0 || o->unkBB8 != 0 || o->unkBBA != 0) {
            return 0;
        }
        if (o->unkBA4 & 0x1000) {
            return 0;
        }
        if (o->unkBA0 & 0x10000000) {
            return 0;
        }
        notify_progression_gauge_threshold_crossings_candidate(o, o->unkBAC, o->unkBAC + U16Val(amount));
        o->unkBAC = o->unkBAC + (amount & 0xFFFF);
        if (!(Player_GetVirusPercent() < D_00239DC8)) {
            o->unkBAC = convert_actor_gauge_cap_percentage_to_integer_threshold_plus_five_candidate(o, 100.0f);
        }
        cap = D_006E6C70[o->unkB98];
        if (o->unkBAC >= cap) {
            o->unkBAC = cap;
            if (is_locally_controlled_actor_candidate(o) == 1) {
                if (!(o->unkBA4 & 0x10000000)) {
                    o->unkBA4 |= 0x10000000;
                    func_0034B7D0(0x24, 0, 0);
                }
            }
            return 1;
        }
        return 0;
    case 1:
        if ((s32)(o->unkBAC - U16Val(amount)) <= 0) {
            o->unkBAC = 0;
        } else {
            o->unkBAC = o->unkBAC - U16Val(amount);
        }
        return 0;
    }
    return 0;
}
