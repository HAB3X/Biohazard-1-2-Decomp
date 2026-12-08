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

extern s16 D_00249E28[];
extern DrawObjFull D_00476DD0[];
extern s8 D_0038AE14[];
extern s8 D_0048BF88[];
extern u8 D_0048C01D[];
extern u8 D_0048C026[];
void *memset(void *p, s32 c, u32 n);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_SaveStart(DrawObjFull *o);
s32 serialize_actor_state_message_candidate(void *, s32);
s32 test_first_room_owner_by_session_mode_candidate(u8 player);
void func_0034B7D0(s32 a, s32 b, s32 c);
void set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(DrawObjFull *o, s32 a);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(void *p, s32 a, u8 b);
void release_resource_instances_with_actor_locality_gate_and_journal_candidate(DrawObjFull *o, s32 a, u8 b);
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
s32 return_disabled_resident_feature_query_zero_candidate(s32);
s32 is_session_submode_1_or_2();
s32 is_locally_controlled_actor_candidate(void *o);
void func_00631C50(DrawObjFull *o);
void func_0063A420(void *o);
void func_0063AAE0(void *o);
void func_0063E180(DrawObjFull *o);
void Char_ChangeVirusGauge(DrawObjFull *o, s32 amount, s8 mode);
void func_006BC0C0(void);
void func_0063CA10(DrawObjFull *o);
s32 func_00634500(DrawObjFull *o);
void func_005A3A60(DrawObjFull *o);
s32 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, s32 amount, s32 b);
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(DrawObjFull *o, s32 a);
void func_006340E0(DrawObjFull *o, s32 a);
void func_0068FCB0(DrawObjFull *o, s32 a);

/* match: a view of the character with a named member per byte this function reads (one address register per FIELD otherwise). */
typedef struct {
    u8 pad115[0x115];
    u8 syncFlags;
    u8 pad138[0x22];
    s32 damage;
    u8 pad13D[0x1];
    u8 reaction;
    u8 pad13F[0x1];
    u8 hitPending;
    u8 hitStrength;
    u8 pad143[0x2];
    u8 hitFlags;
    u8 pad148[0x4];
    u8 attackerKind;
    u8 attackerSlot;
    u8 attackerKind2;
    u8 pad14E[0x3];
    u16 gaugeChange;
    u8 floorKind;
    u8 effectBits;
    u8 padC5E[0xC6E - 0x152];
    u16 bleedHealth;
} HitView;

/* Applies the hit this character took this frame: a fall into a pit kills it, a bleeding character loses reserve health,
   otherwise it takes the damage and reacts with action 3 (action 5 for strong hits). File 2 adds the virus gauge change
   and the extra effect bits. match: the attacker tests are switches and the early returns are separate ifs. */
void Char_TakePendingHit(DrawObjFull *o) {
    HitView *hit = (HitView *)o;
    s16 hp;
    s32 id;

    if (D_0048BF88[0] != 0 || D_0048C01D[0] != 0) {
        hit->hitPending = 0;
        return;
    }
    if (hit->hitPending == 0) {
        return;
    }
    hit->hitPending = 0;
    hit->syncFlags |= 1;
    if (o->type == 0 && hit->floorKind == 2 && hit->reaction == 9) {
        o->unkBA0 |= 0x210000;
        o->unk544 = 0;
        o->unkBA0 |= 0x40;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        hit->syncFlags |= 1;
        serialize_actor_state_message_candidate(o, 5);
        return;
    }
    if (o->unkBA0 & 0x1008) {
        return;
    }
    if (o->type == 1 && test_first_room_owner_by_session_mode_candidate(D_0048BF60.unk1D) == 0) {
        return;
    }
    if (o->unkBD0 != 0 && hit->attackerKind == 0) {
        return;
    }
    if ((D_0048C026[0] & 2) && o->act[0] >= 3) {
        switch (hit->attackerKind) {
        case 0:
        case 1:
            return;
        }
        switch (hit->attackerKind2) {
        case 0:
        case 1:
            return;
        }
    }
    if (hit->reaction >= 0x10 && hit->reaction < 0x40) {
        hit->reaction = 0;
    }
    if (o->unkBA0 & 0x20) {
        if ((s16)hit->bleedHealth - D_00249E28[hit->hitStrength] <= 0) {
            hit->bleedHealth = 1;
        } else {
            hit->bleedHealth -= D_00249E28[hit->hitStrength];
        }
        if (hit->reaction >= 0x10) {
            hit->reaction = 1;
        }
        o->act[0] = 3;
        o->act[1] = hit->reaction;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        hit->syncFlags |= 1;
        return;
    }
    if (hit->attackerKind == 0 && is_locally_controlled_actor_candidate(o) == 1 && (D_00476DD0[hit->attackerSlot & 3].unkBA0 & 0x20)) {
        func_0034B7D0(0x25, (u16)(((D_00476DD0[hit->attackerSlot].unkB98 & 0xF) << 12) | (D_00476DD0[hit->attackerSlot].unkBB4 & 0xFFF)), 0);
    }
    if ((hit->hitFlags & 2) && !(o->unkBA0 & 0x10000000)) {
        set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(o, 1);
    }
    if ((hit->hitFlags & 4) && !(o->unkBA0 & 0x10000000) && Char_FindItemSlot(o, 0x1A2) == 0) {
        set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(o, 2);
    }
    if (hit->effectBits & 1) {
        func_006340E0(o, 3);
        func_0068FCB0(o, 1);
    }
    if (hit->effectBits & 2) {
        func_006340E0(o, 2);
        func_0068FCB0(o, 2);
    }
    if (hit->effectBits & 4) {
        o->unkBA4 |= 8;
        func_0068FCB0(o, 0);
    }
    if (hit->damage < 0) {
        func_0068FCB0(o, 3);
    }
    o->unkC64 = 0;
    o->unkAB8 = 0;
    o->unkAD4 = 0;
    if (is_locally_controlled_actor_candidate(o) == 1) {
        clear_gameplay_ui_owner_gate_and_close_candidate();
    }
    if (o->type == 0 && o->act[0] == 1 && o->act[1] == 0x16) {
        if (o->type == 0) {
            id = o->kind + 1;
        } else {
            id = o->unkBB4 + 5;
        }
        {
            u16 cur = D_003967D0[o->unkC7A].owner;

            if (cur != id) {
                clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
            }
        }
    }
    if (o->type == 0 && o->act[0] == 1 && o->act[1] == 0x24) {
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 1, o->unkC7F);
        release_resource_instances_with_actor_locality_gate_and_journal_candidate(o, 0, o->unkC7F);
    }
    if (o->type == 0 && o->act[0] == 2 && o->act[1] == 0xB) {
        o->unkBA0 |= 0x80000000;
        func_00631C50(o);
    }
    func_0063A420(o);
    func_0063AAE0(o);
    func_0063E180(o);
    if (hit->gaugeChange != 0) {
        Char_ChangeVirusGauge(o, hit->gaugeChange, 0);
    }
    if (return_disabled_resident_feature_query_zero_candidate(0xAD) == 0) {
        if (is_locally_controlled_actor_candidate(o) == 1) {
            func_006BC0C0();
        }
    }
    func_0063CA10(o);
    if (hit->reaction >= 0x80) {
        if (is_locally_controlled_actor_candidate(o) == 1 && !(hit->hitFlags & 1)) {
            D_0038AE14[0] = 1;
        }
        if (o->unkBA0 & 0x2000) {
            return;
        }
        if (o->unkBA0 & 0x68) {
            return;
        }
        if (func_00634500(o) != 0) {
            return;
        }
        o->act[0] = 5;
        o->act[1] = (s8)hit->reaction - 0x80;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        memset(&FIELD(o, u8, 0xB34), 0, 0x18);
    } else {
        hp = o->unk544;
        if (hit->damage > 0) {
            if (is_locally_controlled_actor_candidate(o) == 1) {
                D_0038AE14[0] = 1;
            }
            request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 3);
        } else {
            if (hit->reaction != 0xA) {
                request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 3);
            }
        }
        if (gate_actor_health_adjustment_and_refresh_remote_class_candidate(o, (s16)hit->damage, 0) != 0) {
            o->unk544 = 0;
            if (func_00634500(o) != 0) {
                return;
            }
            func_005A3A60(o);
            if (hp > 1) {
                o->unk544 = 1;
            }
            o->act[0] = 3;
            o->act[1] = hit->reaction;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 5);
        } else {
            if (func_00634500(o) != 0) {
                return;
            }
            func_005A3A60(o);
            o->act[0] = 3;
            o->act[1] = hit->reaction;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 5);
        }
    }
    hit->syncFlags |= 1;
    if (is_session_submode_1_or_2() == 1 && o->type == 1) {
        o->unkBA0 |= 0x80000;
        serialize_actor_state_message_candidate(o, 5);
        o->unkBA0 &= ~0x80000;
    }
}
