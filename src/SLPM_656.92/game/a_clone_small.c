/* GAME.BIN, File 2 only: functions that File 1 has once, in src/shared/game/a_small.c, and File 2 has again at other addresses
   under its own names (same code, other data addresses and offsets). */

#include "common.h"
#include "object.h"
#include "effect.h"
void finish_actor_interaction_and_clear_room_flags_candidate(void *o);
void Char_SaveStart(DrawObjFull *o);
s32 sample_joint_effect_children_and_advance_two_step_render_counters(DrawObjFull *o);
void initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(DrawObjFull *o);
void func_0057CB50(void *t, s16 motion, f32 start, f32 blend);
void func_00596850(void *o);
void save_actor_5fa_state_then_select_primary_one_secondary_from_previous_zero_candidate(void *o);
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(void *o);
extern void (*D_006D5680[])(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void func_005489B0(DrawObjFull *o);
void mark_joint_effect_for_thirty_count_fade_when_owner_status_or_identity_is_invalid(DrawObjFull *o);
void follow_linked_actor_d7_d8_d9_sequence_and_publish_completion(DrawObjFull *o);
void advance_fallback_sequence_and_enable_selected_parts_after_signed_timer(DrawObjFull *o);
extern DrawObjFull *D_0023BE58;
extern void (*D_0023A808[1])(DrawObjFull *o);
extern void (*D_00249730[1])(DrawObjFull *o);
extern void (*D_00249734[1])(DrawObjFull *o);
extern void (*D_0023A80C[1])(DrawObjFull *o);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c);
u8 choose_nearest_resource_action_or_cached_same_room_related_actor(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void clear_actor_transient_command_and_restore_saved_word_candidate(DrawObjFull *o);
extern void (*D_006D6250[])(DrawObjFull *o);
extern void (*D_00718460[])(DrawObjFull *o);
extern void (*D_0071A190[])(DrawObjFull *o);
extern void (*D_0071CC80[])(DrawObjFull *o);
extern void (*D_006D7FB0[])(DrawObjFull *o);
extern void (*D_006D8B80[])(DrawObjFull *o);
extern void (*D_006DAE50[])(DrawObjFull *o);
extern s8 D_00729020[];
void func_00604750(DrawObjFull *o, f32 c, s32 a, f32 d, s32 b);
extern s8 D_006E7840[];
extern s8 D_00728FF8[];
extern s8 D_00729000[];
extern s8 D_00729040[];
extern u8 D_0030659C[];
void Char_RunAction(DrawObjFull *o);
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);
extern s8 D_00729018[];
extern s8 D_00729028[];
extern s8 D_00729030[];
extern s8 D_00729058[];
s32 Char_TakeMotionChange(DrawObjFull *o);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
s32 choose_actor_5fa_directional_reaction_motion_from_attacker_yaw_and_height_candidate(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

s32 f2_func_00555F80(DrawObjFull *o);
void f2_func_00601D10(DrawObjFull *o);
s32 func_00556370(DrawObjFull *o);
void func_005580F0(DrawObjFull *o);
s32 func_005582B0(DrawObjFull *o);
s32 func_00558300(DrawObjFull *o);
void func_0055B7C0(DrawObjFull *o);
void func_00562B40(DrawObjFull *o);
void func_00562DF0(DrawObjFull *o);
s32 func_00568080(DrawObjFull *o);
s32 func_00568830(DrawObjFull *o);
s32 func_005689B0(DrawObjFull *o);
s32 func_00568D50(DrawObjFull *o);
s32 func_00568E70(DrawObjFull *o);
s32 func_00568EF0(DrawObjFull *o);
s32 func_00569010(DrawObjFull *o);
s32 func_00569130(DrawObjFull *o);
s32 func_00569530(DrawObjFull *o);
void func_00576470(DrawObjFull *o);
void func_00576F70(DrawObjFull *o);
void func_0057EBA0(DrawObjFull *o);
void func_00594380(DrawObjFull *o, f32 *pos, s32 frames);
void func_005B5C00(DrawObjFull *o);
void func_005E5020(DrawObjFull *o);
void func_006015C0(DrawObjFull *o);
void func_00601610(DrawObjFull *o);
void func_00601660(DrawObjFull *o);
s32 func_00602810(DrawObjFull *o);
s32 func_00602860(DrawObjFull *o);
s32 func_006028C0(DrawObjFull *o);
s32 func_00602920(DrawObjFull *o);
s32 func_00604AC0(DrawObjFull *o);
s32 func_00604B00(DrawObjFull *o);
s32 func_00604B40(DrawObjFull *o);
s32 func_00604CA0(DrawObjFull *o);
s32 func_00604E00(DrawObjFull *o);
s32 func_00605130(DrawObjFull *o);
s32 func_00605170(DrawObjFull *o);
s32 func_00605220(DrawObjFull *o);
s32 func_00620120(DrawObjFull *o);
s32 func_006212A0(DrawObjFull *o);
s32 func_006213F0(DrawObjFull *o);
void func_00638950(DrawObjFull *o, f32 *pos, s32 frames);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(DrawObjFull *o, s32 motion);

s32 f2_func_00555F80(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

void f2_func_00601D10(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xb8);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 1);
}

s32 func_00556370(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

void func_005580F0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xcf);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

s32 func_005582B0(DrawObjFull *o) {
    if (FIELD(o, u32, 0xf8c) & 8) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 func_00558300(DrawObjFull *o) {
    if (FIELD(o, u32, 0xf8c) & 4) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

void func_0055B7C0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xbe);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

void func_00562B40(DrawObjFull *o) {
    if (D_0023BE58->visible == 0) {
        o->act[0] = 5;
        o->visible = 0;
    } else {
        D_00249730[o->act[1]](o);
    }
}

void func_00562DF0(DrawObjFull *o) {
    if (D_0023BE58->visible == 0) {
        o->act[0] = 5;
        o->visible = 0;
    } else {
        D_00249734[o->act[1]](o);
    }
}

s32 func_00568080(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E7840[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 7:
        flags = o->unkCE2;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_00568830(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_00728FF8[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 8:
        flags = o->unkCE2;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_005689B0(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_00729000[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 7:
        flags = o->unkCE2;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_00568D50(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_00729018[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

s32 func_00568E70(DrawObjFull *o) {
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_00729020[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    }
    return 0;
}

s32 func_00568EF0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_00729028[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

s32 func_00569010(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_00729030[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

s32 func_00569130(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_00729040[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 6:
        flags = o->unkCE2;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_00569530(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_00729058[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

void func_00576470(DrawObjFull *o) {
    switch (FIELD(o, u16, 0x212)) {
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0x14, 1);
        break;
    }
}

void func_00576F70(DrawObjFull *o) {
    switch (FIELD(o, u16, 0x212)) {
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0x14, 1);
        break;
    }
}

void func_0057EBA0(DrawObjFull *o) {
    func_00604750(o, FIELD(o, f32, 0xbe4), FIELD(o, s32, 0xca8), FIELD(o, f32, 0xbe8), 0x11);
    D_00718460[o->act[1]](o);
}

void func_00594380(DrawObjFull *o, f32 *pos, s32 frames) {
    s32 n = 1;

    if (frames != 0) {
        n = (u16)frames;
    }
    o->unkD90 = n;
    *(Vec3 *)o->unkD74 = *(Vec3 *)pos;
    o->unkD80[0] = 0.0f;
    o->unkD80[1] = 0.0f;
    o->unkD80[2] = 0.0f;
    o->unkD8E = 0;
}

void func_005B5C00(DrawObjFull *o) {
    func_00604750(o, FIELD(o, f32, 0xbe4), FIELD(o, s32, 0xca8), FIELD(o, f32, 0xbe8), 0xa);
    D_0071A190[o->act[1]](o);
}

void func_005E5020(DrawObjFull *o) {
    func_00604750(o, FIELD(o, f32, 0xbe4), FIELD(o, s32, 0xca8), FIELD(o, f32, 0xbe8), 0x1b);
    D_0071CC80[o->act[1]](o);
}

void func_006015C0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 2;
    o->unkBD0 = 1;
}

void func_00601610(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 3;
    o->unkBD0 = 1;
}

void func_00601660(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 4;
    o->unkBD0 = 1;
}

s32 func_00602810(DrawObjFull *o) {
    if (FIELD(o, u32, 0xf8c) & 8) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 func_00602860(DrawObjFull *o) {
    if (FIELD(o, u32, 0xf8c) & 4) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 func_006028C0(DrawObjFull *o) {
    if (!(FIELD(o, u32, 0xf90) & 1)) {
        ENTER_ACTION_ONE(o, 0x8A);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 func_00602920(DrawObjFull *o) {
    if (!(FIELD(o, u32, 0xf90) & 1)) {
        ENTER_ACTION_ONE(o, 0x8A);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 func_00604AC0(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 func_00604B00(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 func_00604B40(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 func_00604CA0(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 func_00604E00(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 func_00605130(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 func_00605170(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 func_00605220(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 func_00620120(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 func_006212A0(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 func_006213F0(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

void func_00638950(DrawObjFull *o, f32 *pos, s32 frames) {
    s32 n = 1;

    if (frames != 0) {
        n = (u16)frames;
    }
    o->unkD90 = n;
    *(Vec3 *)o->unkD74 = *(Vec3 *)pos;
    o->unkD80[0] = 0.0f;
    o->unkD80[1] = 0.0f;
    o->unkD80[2] = 0.0f;
    o->unkD8E = 0;
}

void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(DrawObjFull *o, s32 motion) {
    if (FIELD(o, s16, 0x520) != motion) {
        func_0057CB50(o, motion, 0.0f, 0.0f);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}
