/* GAME.BIN (File 1 only): a scripted relocation, two phase ticks of the state-one actors and the scenario flag writer (run 10, fourth batch) */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad[0x1E4];
    f32 a;
    f32 b;
} CmpView;
s32 func_00656B10(Thing *t);
void func_00658760(Thing *t, s32 motion, s8 mode, f32 a, f32 b);
void select_actor_state_one_pattern_with_health_weighted_rejection(Thing *t);
void func_00658520(Thing *t);
void func_006564A0(Thing *t);
void select_actor_state_five_pattern_and_random_route_hold(void);
void func_00657EE0(Thing *t);
typedef struct {
    u8 pad[0xFB7];
    u8 held;
    s8 heldB;
    u8 pad2[0xFD2 - 0xFB9];
    u8 phase;
} ScenView;
typedef struct {
    u8 unk0;
    s8 unk1;
    u8 pad2[6];
    Vec3 pos;
    s16 unk14;
    u8 pad16[0x28 - 0x16];
    s32 unk28;
    u8 pad2C[0x78 - 0x2C];
} NpcRec78;
extern Vec3 D_006FBB68;
extern NpcRec78 D_003614F0[];
extern u8 D_0071A030[];
extern s8 D_006E57D0[];
extern s8 D_006E57E0[];
void EvFlag_PutAsOurs(s32 id, s32 on);

/* Phase 0 starts motion 8 once func_00656B10 reports a non-zero count (used as the blend); phase 1 sets bit 0 of
   0x115 and picks the next pattern when 0x1E4 is not below 0x1E8; every other path resets the 0xC timer to 0x7FFF
   and runs func_006564A0. */
void func_00656A00(Thing *t) {
    u32 n;

    switch (t->act[3]) {
    case 0:
        n = func_00656B10(t) & 0xFF;
        if (n != 0) {
            t->act[3]++;
            FIELD(t, s8, 0x115) = 0;
            func_00658760(t, 8, 0, 0.0f, (f32)n);
        }
        break;
    case 1:
        if (!(((CmpView *)t)->a < ((CmpView *)t)->b)) {
            FIELD(t, u8, 0x115) |= 1;
            if (t->act[0] == 1) {
                select_actor_state_one_pattern_with_health_weighted_rejection(t);
                return;
            }
            func_00658520(t);
            return;
        }
        break;
    }
    FIELD(t, s16, 0xC) = 0x7FFF;
    func_006564A0(t);
}

/* Phase 0 (or 0xFF) starts motion 8 once the helper func_00656B10 reports a non-zero count, using that count as the
   blend; phase 1 counts down 0xC and picks the next state-five pattern when it runs out and the two floats at 0x1E4
   and 0x1E8 are not ordered; then runs func_00657EE0. */
void func_00658420(Thing *t) {
    u32 n;
    s16 left;

    switch (t->act[3]) {
    case 0xFF:
    case 0:
        n = func_00656B10(t) & 0xFF;
        if (n != 0) {
            t->act[3]++;
            FIELD(t, s8, 0x115) = 0;
            func_00658760(t, 8, 0, 0.0f, (f32)n);
        }
        break;
    case 1:
        left = FIELD(t, s16, 0xC) - 1;
        FIELD(t, s16, 0xC) = left;
        if (left <= 0 && !(((CmpView *)t)->a < ((CmpView *)t)->b)) {
            select_actor_state_five_pattern_and_random_route_hold();
        }
        break;
    }
    func_00657EE0(t);
}

/* Scripted relocation: phase 0 holds the actor (action bytes cleared) and starts its turn, phase 1 waits for the
   0xFCC flag to drop and hides it, phase 2 moves it to the fixed position D_006FBB68 with heading -0x4370 and
   mirrors that into its D_003614F0 record (kind 0x4C). */
void rotate_then_relocate_actor_and_write_room4c_slot_record_candidate(Thing *t) {
    Vec3 dest = D_006FBB68;
    ScenView *v = (ScenView *)t;
    NpcRec78 *r = &D_003614F0[FIELD(t, u8, 0xFB5)];

    switch (v->phase) {
    case 0:
        if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
            if (v->held != 3) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->heldB = 0;
            }
            v->held = 3;
            t->visible = 1;
        }
        v->phase++;
        FIELD(t, s8, 0xFCC) = 1;
        FIELD(t, s16, 0xFF4) = 0x4000;
        return;
    case 1:
        if (FIELD(t, s8, 0xFCC) == 0) {
            v->phase++;
            t->visible = 0;
            return;
        }
        break;
    case 2:
        *(Vec3 *)t->pos = dest;
        v->phase++;
        r->pos = *(Vec3 *)t->pos;
        t->rot[1] = -0x4370;
        r->unk14 = -0x4370;
        r->unk1 = 0x4C;
        r->unk28 = 0;
        break;
    case 3:
        break;
    }
}

/* Looks up the roster record's scenario flag id (table D_006E57E0 by its sub-index and the D_006E57D0 slot) and
   sets it through EvFlag_PutAsOurs with on. */
void write_actor_roster_status_selected_scenario_flag_candidate(s32 idx, s32 on) {
    u8 *rec = D_0071A030 + (idx & 0xFF) * 0x60;
    s8 k = D_006E57D0[rec[0x22]];

    if (k >= 0) {
        EvFlag_PutAsOurs(D_006E57E0[rec[0x29] + (s8)(s32)k * 4], on);
    }
}
