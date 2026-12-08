/* GAME.BIN: primary four response */

#include "common.h"
#include "ver.h"
#include "thing.h"

#ifdef VERSION_F2
typedef struct {
    u8 pad0[0xBB0];
    u8 slot;
} SlotView;
#else
typedef struct {
    u8 pad0[0xB98];
    u8 slot;
} SlotView;
#endif

extern u8 D_0071A074[];

s32 test_actor_nonpositive_health_and_roster_status_one_candidate(Thing *t);

#ifdef VERSION_F2
s32 f2_func_00688010(Thing *t);
#endif
void enter_actor_primary_four_response_from_category_health_and_roster_candidate(Thing *t) {
    SlotView *v = (SlotView *)t;
    u8 kind;

    FIELD(t, s8, 8) = 4;
    FIELD(t, s8, 0xA) = 0;
    FIELD(t, s8, 0xB) = 0;
    kind = FIELD(t, u8, 4);
    if (kind == 6) {
        FIELD(t, s8, 9) = 8;
        return;
    }
    if (kind == 9) {
        FIELD(t, s8, 9) = 9;
        return;
    }
#ifdef VERSION_F2
    if (FIELD(t, u8, 0xBBB) == 1) {
        if (FIELD(t, s16, 0x540) <= 0) {
            if (f2_func_00688010(t) != 0) {
#else
    if (FIELD(t, u8, 0xBA3) == 1) {
        if (FIELD(t, s16, 0x544) <= 0) {
            if (test_actor_nonpositive_health_and_roster_status_one_candidate(t) != 0) {
#endif
                FIELD(t, s8, 9) = 0xB;
                return;
            }
        }
        FIELD(t, s8, 9) = 2;
        return;
    }
#ifdef VERSION_F2
    if (FIELD(t, s16, 0x540) <= 0 && D_0071A074[v->slot * 0x60] == 1) {
#else
    if (FIELD(t, s16, 0x544) <= 0 && D_0071A074[v->slot * 0x60] == 1) {
#endif
        FIELD(t, s8, 9) = 0xA;
        return;
    }
    FIELD(t, s8, 9) = 0;
}
