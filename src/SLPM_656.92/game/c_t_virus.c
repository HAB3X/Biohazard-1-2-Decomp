// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"

extern s8 D_0048BF88[];
extern f32 D_00239DC8;
void Char_SaveStart(DrawObjFull *o);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
s32 QuestNet_IsRunning(void);
void set_actor_flag400_and_reset_motion_candidate(DrawObjFull *o);
void notify_progression_gauge_threshold_crossings_candidate(DrawObjFull *o, u32 from, u32 to);
s32 Player_UpdateVirus(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
extern u32 D_00728520[];
extern f32 D_00728480[];
extern u8 D_0048BF93[];
extern u8 D_0048BF7D[];
void func_00633540(DrawObjFull *o, s32 a);
void func_007DC7A0(DrawObjFull *o);
void func_006BC0C0(void);

s32 Player_UpdateVirus(DrawObjFull *o) {
    f32 cur = (f32)(u32)o->unkBAC;
    f32 hold1 = 1.0f;
    f32 hold2 = hold1;
    f32 hold3 = hold1;
    f32 add = (f32)D_00728520[o->unkB98];
    u8 step = 60;
    f32 rate = 0.0f;
    f32 t;
    u32 max;
    u32 nv;

    if (return_disabled_resident_feature_query_zero_candidate(8) != 0) {
        return 0;
    }
    if (D_0048BF88[0] != 0) {
        return 0;
    }
    if (o->type != 0) {
        return 0;
    }
    if (o->kind != D_0048BF7D[0]) {
        return 0;
    }
    if (o->unkBA0 & 0x10000000) {
        return 0;
    }
    if (o->unkBA0 & 4) {
        if (D_00306590.unk1A == 10) {
            if (o->unkBA0 & 8) {
                rate = 90.0f;
            } else if (o->unkB98 == 2 && o->unk54F == 0x41 && o->act[2] >= 3) {
                rate = 12.0f;
            } else {
                rate = 2.0f;
            }
        } else {
            if (o->unkBA0 & 8) {
                rate = 120.0f;
            } else if (o->unkB98 == 2 && o->unk54F == 0x41 && o->act[2] >= 3) {
                rate = 20.0f;
            } else {
                rate = 60.0f;
            }
        }
    } else {
        if (o->unkBA0 & 8) {
            rate = 60.0f;
        }
        if (o->unkB98 == 2 && o->unk54F == 0x41 && o->act[2] >= 3) {
            rate = 10.0f;
        }
    }
    if (o->unk54F == 0x46) {
        rate = 30.0f;
    }
    if (o->unkBB4 != 0) {
        add *= D_00728480[o->unkBBE & 7];
    }
    if (Char_FindItemSlot(o, 0x1A4) != 0) {
        add *= 0.75f;
    }
    if (rate != 0.0f) {
        if (return_disabled_resident_feature_query_zero_candidate(0xAD) == 0) {
            if (is_locally_controlled_actor_candidate(o) == 1) {
                func_006BC0C0();
            }
        }
        add = add * rate / (f32)(D_00306590.unkC ? 30 : 60);
        step = 2;
    } else if (D_0048BF93[0] != 0) {
        return 0;
    }
    if (o->unkBA0 & 0x1E0) {
        o->unkBB6 = 0;
        o->unkBB8 = 0;
        o->unkBBA = 0;
        return 0;
    }
    if (o->unkBA0 & 0x10) {
        o->unkBB6 = 0;
        o->unkBB8 = 0;
        o->unkBBA = 0;
    }
    if (o->unkBA4 & 0x80000) {
        o->unkBA4 &= ~0x80000;
        return 0;
    }
    if (o->unkBA4 & 8) {
        o->unkBA4 &= ~8;
        o->unkBB6 = 5400;
    }
    if (o->unkBB6 != 0) {
        t = (f32)o->unkBB6 - (f32)step;
        hold1 = 0.0f;
        if (t <= hold1) {
            t = hold1;
        }
        o->unkBB6 = t;
    }
    add *= hold1;
    if (o->unkBA4 & 0x10) {
        o->unkBA4 &= ~0x10;
        o->unkBB8 = 10800;
    }
    if (o->unkBB8 != 0) {
        t = (f32)o->unkBB8 - (f32)step;
        hold2 = 0.0f;
        if (t <= hold2) {
            t = hold2;
        }
        o->unkBB8 = t;
    }
    add *= hold2;
    if (o->unkBA4 & 0x20) {
        o->unkBA4 &= ~0x20;
        o->unkBBA = 1800;
    }
    if (o->unkBBA != 0) {
        t = (f32)o->unkBBA - (f32)step;
        hold3 = 0.0f;
        if (t <= hold3) {
            t = hold3;
        }
        o->unkBBA = t;
    }
    add *= hold3;
    cur += add;
    max = D_006E6C70[o->unkB98];
    if (!(100.0f * (cur / (f32)max) < D_00239DC8)) {
        cur = (f32)max;
    }
    if (!(cur < (f32)max)) {
        if (is_locally_controlled_actor_candidate(o) == 1 && !QuestNet_IsRunning()) {
            clear_gameplay_ui_owner_gate_and_close_candidate();
        }
        set_actor_flag400_and_reset_motion_candidate(o);
        o->unkBAC = D_006E6C70[o->unkB98];
        if (!(o->unkBA4 & 0x100)) {
            return 0;
        }
        o->unk544 = 0;
        if (is_locally_controlled_actor_candidate(o) == 1 && !(o->unkBA4 & 0x10000000)) {
            o->unkBA4 |= 0x10000000;
            func_0034B7D0(0x24, 0, 0);
        }
        if (o->unkBA0 & 8) {
            o->unkBA0 &= ~8;
            switch (o->type) {
            case 0:
                if (o->isNpc && o->unk1E2 != D_00306590.unk1C) {
                    o->unkBA0 |= 0xC0;
                    Char_DropHeldItems(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                    func_007DC7A0(o);
                } else {
                    o->unkBA0 |= 0x40;
                    if (is_idle() == 1) {
                        o->unkBA0 |= 0x10000;
                    }
                    Char_DropHeldItems(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                }
                break;
            case 1:
                o->unkBA0 |= 0x80;
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                break;
            }
        } else {
            func_00633540(o, 2);
            if (o->type == 0 && o->isNpc && o->unk1E2 != D_00306590.unk1C) {
                func_007DC7A0(o);
            }
        }
        return 1;
    }
    nv = cur;
    notify_progression_gauge_threshold_crossings_candidate(o, o->unkBAC, nv);
    o->unkBAC = nv;
    return 0;
}
