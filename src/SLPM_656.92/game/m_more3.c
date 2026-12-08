/* GAME.BIN, File 2: action handlers and dispatchers between 0x5C0000 and 0x640000, part 13. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"

typedef struct ItemRow {
    u32 flags; /* 0x00 */
    u8 pad4[0x3C - 4];
} ItemRow;

typedef struct CondRec {
    u8 unk0;
    u8 op; /* 0x01 */
    u8 unk2[2];
    s32 value; /* 0x04 */
} CondRec;


extern ActorD *D_24AFAC;
extern ActorD D_00476DD0[];
extern ItemRow D_397B58[];
extern f32 D_2492C0;
extern s16 D_0071A04C[][0x30];
extern s16 D_0076064E[][0x30];
extern u8 D_00386310[];
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_0071A075[];
extern u8 D_24B1D0;

void activate_actor_animation_track_banks(ActorD *a);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(ActorD *a);
s16 derive_positive_counter(s16 base, f32 scale, f32 offset);
void func_003404F0(f32 *out, f32 *a, f32 *b);
f32 func_00341860(f32 x);
void func_00346CD0(s16 *ang, const f32 *from, const f32 *to);
s8 func_00586FD0(u8 item, ActorD *a);
void func_005E94F0(ActorD *a, s32 x, s32 y);
void func_005F1950(ActorD *a, s32 flag);
void func_005F1A50(ActorD *a, s32 x, s32 y);
s32 func_00611600(s16 cur, s16 target, s16 step);
s32 func_00613CA0(ActorD *a, f32 *to, u32 range);
s32 func_00631D60(ActorD *a, u8 item);
void func_00631EE0(ActorD *a, u8 item);
ActorD *func_00651300(s16 index);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(ActorD *a, s32 motion, f32 start);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(ActorD *a, s32 motion);
void request_actor_sound_or_class1_remap(ActorD *a, s32 x);
void save_actor_60f710_state_transition_and_select_event_code_candidate(ActorD *a, s32 x, s32 y);
void serialize_actor_state_message_candidate(ActorD *a, s32 x);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(ActorD *a, s32 motion);
s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);

/* Script condition: compares the actor's health percentage (0x540 over 0x542) with the record's value by the record's operator (equal, not equal, less, greater, at most, at
least). */
s32 check_health_percent_condition(CondRec *rec, ActorD *a) {
    u16 percent = 100.0f * ((f32)a->unk540 / (f32)a->unk542);

    switch (rec->op) {
    case 0:
        return percent == rec->value;
    case 1:
        return percent != rec->value;
    case 2:
        return percent < rec->value;
    case 3:
        return percent > rec->value;
    case 4:
        return percent <= rec->value;
    case 5:
        return percent >= rec->value;
    }
    return 0;
}

/* Script condition: compares the health percentage of the actor named by the record's owner (a table entry or a looked-up actor) with the record's value by the record's operator.
*/
s32 check_target_health_condition(CondRec *rec, ActorD *a) {
    ActorD *target;
    u16 percent;

    if (a->unkDD7 < 0) {
        if (a->unkDD2 < 0) {
            return 0;
        }
        target = &D_00476DD0[a->unkDD2];
    } else {
        target = func_00651300(a->unkDD2);
        if (target == NULL) {
            return 0;
        }
    }
    percent = 100.0f * ((f32)target->unk540 / (f32)target->unk542);
    switch (rec->op) {
    case 0:
        return percent == rec->value;
    case 1:
        return percent != rec->value;
    case 2:
        return percent < rec->value;
    case 3:
        return percent > rec->value;
    case 4:
        return percent <= rec->value;
    case 5:
        return percent >= rec->value;
    }
    return 0;
}

/* Script condition: counts the visible actors in the list that are not flagged 1 and compares the count with the record's value by the record's operator. */
s32 check_visible_actor_count_condition(CondRec *rec) {
    s32 count = 0;
    ActorD *actor = D_24AFAC;

    while (actor != NULL) {
        if (actor->active != 0 && actor->visible != 0 && (actor->unkCB0 & 1) == 0) {
            count++;
        }
        actor = actor->next;
    }
    switch (rec->op) {
    case 0:
        if (count == rec->value) {
            return 1;
        }
        break;
    case 1:
        if (rec->value < count) {
            return 1;
        }
        break;
    case 2:
        if (count < rec->value) {
            return 1;
        }
        break;
    case 3:
        if (rec->value < count) {
            return 1;
        }
        break;
    case 4:
        if (count <= rec->value) {
            return 1;
        }
        break;
    case 5:
        if (count >= rec->value) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Glides the actor to a stored point over 20 steps (position and heading in equal parts), then restores the action bytes saved in the actor. */
void glide_actor_to_stored_point(ActorD *a) {
    s16 left;

    a->visible = 1;
    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] /= a->unkCD4;
        a->unkCC8[1] /= a->unkCD4;
        a->unkCC8[2] /= a->unkCD4;
        a->unkCD8 /= a->unkCD4;
        if (a->unkCE2 != 0) {
            func_005E94F0(a, 2, 0);
            activate_actor_animation_track_banks(a);
        } else {
            func_005E94F0(a, 1, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] += a->unkCD8;
        left = a->unkCD4 - 1;
        a->unkCD4 = left;
        if (left <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)&a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA;
            a->act[1] = a->unkCDB;
            a->act[2] = a->unkCDC;
            a->act[3] = a->unkCDD;
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Entry action with steps 0, 1 and 3: sets flags, starts motion 0xE, then waits for the free-slot mark and restores the actor's counter from the slot before saving the state. */
void start_slot_restore_action(ActorD *a) {
    a->unkCB0 |= 1;
    a->unk546 = 4;
    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 1;
        if (a->unkC == 0) {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0xE);
        } else {
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(a, 0xE);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 0.0f);
        if (D_00386310[a->unkBB0] == 0xFF) {
            D_0071A075[a->unkBB0 * 0x60] = 0;
            a->unk540 = D_0076064E[a->unkBB0][0];
            D_0071A04C[a->unkBB0][0] = D_0076064E[a->unkBB0][0];
            save_actor_60f710_state_transition_and_select_event_code_candidate(a, 4, 3);
        }
        break;
    case 3:
        a->act[2] = 1;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0xE);
        a->unkBB8.byte[3] = 1;
        func_005F1A50(a, 1, 1);
        a->unk174 = 1;
        break;
    }
}

/* Waiting action with four steps: starts motion 0x20, waits for the slot's flag, counts a time derived from the slot's value, then plays out the animation and chooses an idle or
roam state. */
void wait_then_idle_action(ActorD *a) {
    s16 left;
    s16 steps;

    a->unk546 = 5;
    a->unkBBC.byte[1] = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        a->unkC9E = 1;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x20);
        break;
    case 1:
        a->unkC9E = 1;
        if (D_0071A05E[a->unkBB0 * 0x60] != 0) {
            a->act[2]++;
            steps = D_0071A071[a->unkBB0 * 0x60];
            a->unkE = steps * 60 / D_24B1D0;
            func_005F1950(a, 1);
        }
        tick_actor_animation_tracks_candidate(a, 0.0f);
        break;
    case 2:
        a->unkC9E = 1;
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            a->act[2]++;
        }
        tick_actor_animation_tracks_candidate(a, 0.0f);
        break;
    case 3:
        a->unkCB0 &= ~8;
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unkBBC.byte[1] = 0;
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(a);
        }
        break;
    }
}

/* Glides the actor to a stored point over 20 steps with motion 6 or 7, then restores the action bytes saved in the actor. */
void glide_actor_with_motion_to_stored_point(ActorD *a) {
    s16 left;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] /= a->unkCD4;
        a->unkCC8[1] /= a->unkCD4;
        a->unkCC8[2] /= a->unkCD4;
        a->unkCD8 /= a->unkCD4;
        if (a->unkCE2 != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 7, 0.0f);
            activate_actor_animation_track_banks(a);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 6, 0.0f);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] += a->unkCD8;
        left = a->unkCD4 - 1;
        a->unkCD4 = left;
        if (left <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)&a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA;
            a->act[1] = a->unkCDB;
            a->act[2] = a->unkCDC;
            a->act[3] = a->unkCDD;
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Counts the actor's timer down; when it runs out measures the distance to the point, takes the heading to it and steps the given value toward that heading by a distance-based
amount, returning the step result. */
s32 step_actor_heading_to_point(ActorD *a, f32 *target, s16 modifier, u32 range, s8 delay, s16 turnStep) {
    Vec3 dest;
    s16 ang[4];
    s16 count;
    s16 left;
    f32 dist;
    f32 dx;
    f32 dz;

    dest = *(Vec3 *)target;
    a->unkC9F = 0;
    if (func_00613CA0(a, &dest.x, range & 0xFFFF) == 0) {
        a->unkC9F = 1;
        a->unk12 = 1;
    }
    if (a->unk16C != 0) {
        a->unk12 = 1;
    }
    left = a->unk12 - 1;
    a->unk12 = left;
    if (left <= 0) {
        dx = dest.x - a->pos[0];
        dz = dest.z - a->pos[2];
        dist = func_00341860(dx * dx + dz * dz);
        a->unk12 = delay;
        count = derive_positive_counter(modifier, dist, D_2492C0);
        func_00346CD0(ang, a->pos, &dest.x);
        a->unkBF4 = ang[1];
        return func_00611600(turnStep, a->unkBF4, count);
    }
    return 0;
}

/* Per-frame work of the item in hand (bit 31 of the status word asked for it): clears that bit, then uses the item by the actor's class, whether the actor is the local player and
whether the item is eligible. */
void update_held_item(ActorD *a) {
    u8 item = a->unkC8C;

    a->unkBB8.word &= 0x7FFFFFFF;
    if (item == 0) {
        return;
    }
    if (a->type == 0 && a->kind == *(u8 *)0x4912BD) {
        if (func_00631D60(a, item) != 0) {
            func_00631EE0(a, item);
        }
    } else {
        if (a->type == 0 && (D_397B58[item].flags & 0x40) != 0) {
            request_actor_sound_or_class1_remap(a, 1);
            return;
        }
        if (a->type == 1) {
            switch (func_00586FD0(item, a)) {
            case 0:
                request_actor_sound_or_class1_remap(a, 1);
                return;
            case 1:
                if (func_00631D60(a, item) == 0) {
                    return;
                }
                break;
            }
        }
        func_00631EE0(a, item);
    }
}

/* Restores the actor by mode: resets its counter at 0x540 to the value at 0x542 and/or clears status bits 1 and 2, then sends the actor state message. */
void restore_actor_by_mode(ActorD *a, u8 mode) {
    switch (mode) {
    case 1:
        a->unk540 = a->unk542;
        break;
    case 2:
        a->unkBB8.word &= ~1;
        break;
    case 3:
        a->unkBB8.word &= ~2;
        break;
    case 4:
        a->unk540 = a->unk542;
        a->unkBB8.word &= ~1;
        a->unkBB8.word &= ~2;
        break;
    case 5:
        a->unkBB8.word &= ~1;
        a->unkBB8.word &= ~2;
        break;
    case 6:
        a->unk540 = a->unk542;
        a->unkBB8.word &= ~1;
        break;
    case 7:
        a->unk540 = a->unk542;
        a->unkBB8.word &= ~2;
        break;
    case 8:
        return;
    case 9:
        a->unk540 = a->unk542;
        a->unkBB8.word &= ~1;
        a->unkBB8.word &= ~2;
        break;
    default:
        return;
    }
    serialize_actor_state_message_candidate(a, 0xE);
}
