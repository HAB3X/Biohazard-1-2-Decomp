/* GAME.BIN, File 2: functions between 0x5C0000 and 0x640000 that behave like the original but do not match yet. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "gamecond.h"
#include "rwork.h"

extern u32 D_0048AD90[];
extern u8 D_49010C[];
extern u8 D_00760631[];
extern ActorD D_00476DD0[];
extern char D_007526E0[];
extern char D_00752700[];
extern u8 D_003967D6[];
extern u32 D_0073C200[];
extern u8 D_004912BD[];

/* Per weapon, 0x44 bytes; flag 8 of the first word is tested by the actor code. */
typedef struct WeaponRow {
    u32 flags; /* 0x00 */
    u8 pad4[0x40];
} WeaponRow;
extern WeaponRow D_006E5940[];

/* A table of 16-bit scores, ten per row, from 0xC00. */
typedef struct ScoreTable {
    u8 pad0[0xC00];
    s16 value[16][10]; /* 0xC00 */
} ScoreTable;

#ifdef NON_MATCHING /* delay slot: the original sets the result to 0 in the first branch's delay slot; 2 words off */
/* Tells whether the actor in action 2 has the flag its kind checks: byte 0xD00 for kind 0x1A, bit 0x2000 of 0xCB0
   otherwise. */
s32 func_00614DD0(ActorD *a) {
    switch (a->act[0]) {
    case 2:
        switch (a->kind) {
        case 0x1A:
            return a->unkD00;
        default:
            return (a->unkCB0 & 0x2000) != 0;
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING /* registers: the constant 30 and the ternary result take other registers; 7 words off */
/* In step 0 sets the frame count at 0xCE5 to 30 and the actor's value at 0x12 to 15 or 30 by the 30-frames option. */
s32 init_actor_frame_counts(ActorD *a) {
    if (a->act[2] != 0) {
        return 0;
    }
    a->unkCE5 = 0x1E;
    a->unk12 = D_00306590.unkC ? 0xF : 0x1E;
    return 0;
}
#endif

#ifdef NON_MATCHING /* registers: address arithmetic is scheduled in another order; 26 words off */
/* Lowers the score at [row][col] by 0x9C4 divided by the divisor for `kind`, plus 1, and zeroes it when it leaves 0
   to 0x1FFF. */
void func_00613B60(ScoreTable *t, s32 unused, u8 kind, u8 row, u8 col) {
    s16 *p = &t->value[row][col];

    *p -= (s16)(0x9C4 / D_0073C200[kind & 7] + 1);
    if (*p < 0 || *p >= 0x2000) {
        *p = 0;
    }
}
#endif

#ifdef NON_MATCHING /* delay slot: the original leaves the delay slots of the early branches empty; 18 words off */
/* For a player-kind actor, counts a point at 0xFCA up to 255 while its weapon has flag 8; otherwise copies the actor's
   byte at 0xC8C to 0xC8F, sets bit 0x20 of 0xD96 and records the kind in 0xDA6. */
void func_00631C50(ActorD *a) {
    u8 kind = a->kind;

    if (a->type == 0 && kind == D_004912BD[0]) {
        if (D_006E5940[a->unkCB8].flags & 8) {
            if (a->unkFCA < 0xFF) {
                a->unkFCA++;
            }
        } else {
            a->unkC8F = a->unkC8C;
            a->unkD96 |= 0x20;
            a->unkDA6 = kind;
        }
    }
}
#endif

#ifdef NON_MATCHING /* delay slot: the original sets the result in the delay slot past the switch; 2 off */
/* Tells whether the actor in action 2 is in step 1, 0x32, or step 2 with flag 8 on its weapon. */
s32 func_00638E50(ActorD *a) {
    switch (a->act[0]) {
    case 2:
        switch (a->act[1]) {
        case 1:
        case 0x32:
            return 1;
        case 2:
            if (D_006E5940[a->unkCB8].flags & 8) {
                return 1;
            }
            break;
        }
    }
    return 0;
}
#endif

/* A pool entry of 0xDB0 bytes whose first two bytes say it is in use and shown. */
typedef struct PoolEntry {
    s8 active; /* 0x00 */
    s8 visible; /* 0x01 */
    u8 padding[0xDB0 - 2];
} PoolEntry;
extern PoolEntry D_003FFCA0[];
void func_007101B0(PoolEntry *e, u8 id, s32 a, u8 b);
void prepare_stream_channel_afs_start(s32 n, s32 byId, s32 file, s32 ptid);
s32 sprintf(char *buf, const char *fmt, ...);
void func_00346CD0(s16 *ang, const f32 *from, const f32 *to);
u16 func_001ADEF0(s32 n);
s32 Char_CheckZonesAndIdle(ActorD *a);
void request_mode2_spk_text_with_sixty_lifetime_and_priority_one(s32 id);
s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void func_005E94F0(ActorD *a, s32 x, s32 y);
extern u8 D_004912BD[];
extern u8 D_00386310[];
extern u8 D_0071A05A[];
s32 get_first_room_owner(u16 room);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(ActorD *a, s32 act, s32 step);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorD *a, s32 x, s32 slot, s32 y);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(ActorD *a, s32 mode);
void turn_actor_toward_world_position_with_bounded_step_candidate(ActorD *a, f32 *pos, s16 step);
void func_005E9C10(ActorD *a);
void func_005E9C40(ActorD *a, s32 x);
s32 func_005E9800(ActorD *a);
s32 try_probe_turn_to_target(ActorD *a);
void activate_actor_animation_track_banks(ActorD *a);
s32 Thing_PickTarget(ActorD *a, s32 range);
void func_005E8D90(ActorD *a);
void func_005E90D0(ActorD *a, s32 act, s32 step);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(ActorD *a, s16 err, s32 step);

#ifdef NON_MATCHING /* delay slot: the original returns through a separate epilogue after the visible test; 4 off */
/* Passes the pool entry of the actor's character to func_007101B0 when the entry is in use and shown. */
void func_0060F7C0(ActorD *a) {
    u8 slot = a->unkB35;
    u8 id = D_00760631[slot * 0x60];
    PoolEntry *e = &D_003FFCA0[id];

    if (e != NULL && e->active != 0) {
        if (e->visible == 0) {
            return;
        }
        func_007101B0(e, id, slot * 0x60, slot);
    }
}
#endif

#ifdef NON_MATCHING /* branch layout of the 0xFF fallback; 7 words off */
/* Adds one, up to 100, to the per-slot counter at D_49010C when `a` is set, the actor's byte at 0x2B is not 1 and the
   attacker kind is 0 (the second pair of arguments when its kind is 0xFF). */
void func_00615CB0(ActorD *rec, s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 kind;
    s32 slot;
    u8 *count;

    if (a != 0) {
        kind = d & 0xFF;
        if (rec->unk2B != 1) {
            slot = e & 0xFF;
            if (kind == 0xFF) {
                kind = b & 0xFF;
                slot = c & 0xFF;
            }
            if (!(kind & 0xFF)) {
                count = &D_49010C[slot & 0xFF];
                *count = *count + 1;
                if (*count >= 0x64) {
                    *count = 0x64;
                }
            }
        }
    }
}
#endif

#ifdef NON_MATCHING /* switch order: the original tests 0x1A, 0xF, 0xA, 0x28, 6 with one shared call; 9 words off */
/* Starts a stream file for rooms 6, 0xA, 0xF, 0x1A and 0x28: the name is built from the room number with one of two
   formats. */
void func_005D3CE0(void) {
    char name[256];
    u16 room = D_00306590.unk1A;

    switch (room) {
    case 6:
    case 0x28:
        sprintf(name, D_007526E0, room);
        break;
    case 0xA:
    case 0xF:
    case 0x1A:
        sprintf(name, D_00752700, room);
        break;
    default:
        return;
    }
    prepare_stream_channel_afs_start(0, 0, (s32)name, 0);
}
#endif

#ifdef NON_MATCHING /* registers: the work pointer is loaded first in the original; 5 words off */
/* The work area at gp-0x6000: the text table and a decode buffer. */
typedef struct TextWork {
    u8 pad0[0xB4];
    char *strings; /* 0xB4 */
    u8 padB8[0x218 - 0xB8];
    char buf[0x100]; /* 0x218 */
} TextWork;
extern TextWork *D_24B0F0;
u32 strlen(const char *s);

/* Decodes string `n` of the work area's text (each byte xor 0xFF) into the work area's buffer and returns the
   buffer. */
char *func_005D35A0(s32 n) {
    TextWork *w;
    char *dst;
    char *src;
    s32 len;
    s32 i;

    if (n < 0 || n > 0x10) {
        return NULL;
    }
    w = D_24B0F0;
    src = w->strings + (n << 8);
    dst = w->buf;
    len = strlen(src);
    for (i = 0; i < len; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return D_24B0F0->buf;
}
#endif

#ifdef NON_MATCHING /* tail: the original loads 0x8000 with ori after a nop; 8 words off */
/* Classifies the angle from the actor's yaw to the direction from `from` to `to` against a cone of `range` (0x10000 is
   all round): 0xFFFF for the full range, 0x8002 inside the cone ahead, 0x8001 inside the cone behind, else 2 or 1 by
   side. */
s32 func_00613D80(ActorD *a, f32 *from, f32 *to, u32 range) {
    u16 ang[4];
    u32 half;
    u32 d;
    s32 side;

    if (range == 0x10000) {
        return 0xFFFF;
    }
    func_00346CD0((s16 *)ang, from, to);
    half = range >> 1;
    d = (u16)(ang[1] + (u16)(0x10000 - (u16)a->rot[1]));
    if (d < half) {
        return 0x8002;
    }
    if (0x10000 - half < d) {
        return 0x8001;
    }
    side = 2;
    if ((s32)d >= 0x8000) {
        side = 1;
    }
    return side;
}
#endif

#ifdef NON_MATCHING /* delay slot and chain: the original tests act byte 1 as 1 then 0 with the result set early; 7 off */
/* In action 3: true when step 0 is current and the actor's byte at 0x140 is above 0, false for step 1 and all others. */
s32 func_005E9A70(ActorD *a) {
    if (a->act[0] == 3) {
        if (a->act[1] == 1) {
            return 0;
        }
        if (a->act[1] == 0) {
            return a->unk140 > 0;
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING /* delay slot and chain, same shape as func_005E9A70; 18 off */
/* In action 3: true when the step number (1 for step 1, 0 for step 0) is below the actor's byte at 0x140. */
s32 func_005F0250(ActorD *a) {
    s32 n;

    if (a->act[0] != 3) {
        return 0;
    }
    switch (a->act[1]) {
    case 0:
        n = 0;
        break;
    case 1:
        n = 1;
        break;
    default:
        return 0;
    }
    return n < a->unk140;
}
#endif

#ifdef NON_MATCHING /* branch layout of the else arm of the step 1 distance tests; 12 off */
/* Step handler that turns toward the target before starting motion 8: step 0 picks the heading, step 1 turns until the
   animation is 6 to 16 away, and step 2 hands over to action 1, step 2. */
void func_005E6320(ActorD *a) {
    f32 dist;
    u8 step = a->act[2];
    u8 next;

    switch (step) {
    case 0:
        a->act[2] = step + 1;
        a->unk10 = a->unkBF4 + a->rot[1];
        a->unk115 &= 0xFE;
        func_005E94F0(a, 8, 0);
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 6.0f)) {
            next = step + 1;
            if (dist <= 16.0f) {
                if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0xA00) != 0) {
                    a->act[2] = a->act[2] + 1;
                }
            } else {
                a->act[2] = next;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            func_005E90D0(a, 1, 2);
        }
        return;
    }
}
#endif

#ifdef NON_MATCHING /* branch layout, same shape as func_005E6320 (motion 5, ends in action 1, step 7); 12 off */
/* Step handler that turns toward the target before starting motion 5: step 0 picks the heading, step 1 turns until the
   animation is 6 to 16 away, and step 2 hands over to action 1, step 7. */
void f2_func_005E6050(ActorD *a) {
    f32 dist;
    u8 step = a->act[2];
    u8 next;

    switch (step) {
    case 0:
        a->act[2] = step + 1;
        a->unk10 = a->unkBF4 + a->rot[1];
        a->unk115 &= 0xFE;
        func_005E94F0(a, 5, 0);
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 6.0f)) {
            next = step + 1;
            if (dist <= 16.0f) {
                if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0xA00) != 0) {
                    a->act[2] = a->act[2] + 1;
                }
            } else {
                a->act[2] = next;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            func_005E90D0(a, 1, 7);
        }
        return;
    }
}
#endif

#ifdef NON_MATCHING /* delay slot: the original sets a0 in the delay slot of the beqz after func_005E9800; 17 off */
/* Chase step handler that also waits for a second timer at 0x10: like f2_func_005E5BC0, but it ends with try_probe_turn_to_target
   and, once the timer at 0x10 is out and the actor is 300 or more away, hands over to action 1, step 4. */
void f2_func_005E5490(ActorD *a) {
    s16 left;
    s16 wait;

    a->visible = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkC = 0x1E;
        a->unk10 = 0x3C;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 0);
        func_005E94F0(a, 1, 0);
        activate_actor_animation_track_banks(a);
        func_005E9C10(a);
        break;
    case 1:
        if (a->unkC != 0) {
            wait = a->unkC - 1;
            a->unkC = wait;
            if (wait <= 0) {
                a->unkC = 0;
            }
        } else if (func_005E9800(a) != 0) {
            func_005E9C10(a);
            return;
        }
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
        turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, *(s16 *)((u8 *)a + 0xBF8));
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_005E9C40(a, 1);
        if (!(Thing_PickTarget(a, 0xFA) & 0xFF)) {
            func_005E8D90(a);
            return;
        }
        if (try_probe_turn_to_target(a) == 0) {
            left = a->unk10;
            if (left <= 0) {
                if (!(a->unkBEC < 300.0f)) {
                    func_005E90D0(a, 1, 4);
                    return;
                }
            } else {
                a->unk10 = left - 1;
            }
        } else {
            return;
        }
        break;
    }
}
#endif

/* A relocation record: a heading and a position in whole units. */
typedef struct RelocDesc {
    u8 pad0[2];
    u16 yaw; /* 0x02 */
    s32 x; /* 0x04 */
    s32 y; /* 0x08 */
    s32 z; /* 0x0C */
} RelocDesc;
RelocDesc *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 room, u16 variant, u8 slot);

#ifdef NON_MATCHING /* argument load order: the original loads the room before the variant for the lookup; 3 off */
/* Step handler: step 0 hides the actor; step 1, once this machine owns the room and the character's slot byte is 0xFF,
   looks up a relocation record for the room, variant and the actor's byte at 0xBCD and moves the actor there,
   otherwise sets step 0xFF. */
void relocate_actor_to_room_record(ActorD *a) {
    RelocDesc *d;
    s32 slot;

    a->unk546 |= 5;
    a->unkBBC.byte[1] = 1;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 0;
        a->unkC4C = 0;
        break;
    case 1:
        if (D_004912BD[0] == get_first_room_owner(a->unk1E2) &&
            D_00386310[a->unkBB0] == 0xFF) {
            d = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(a->unk1E2, D_00306590.unk1E, a->unkBCD);
            if (d != NULL) {
                a->pos[0] = d->x;
                a->pos[1] = d->y;
                a->pos[2] = d->z;
                a->rot[1] = d->yaw;
                a->unkC48 = 4;
                slot = a->unkBB0;
                D_0071A05A[slot * 0x60] = 4;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 4);
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(a, 5, 3);
                return;
            }
            a->act[2] = 0xFF;
        }
        break;
    }
}
#endif

#ifdef NON_MATCHING /* registers: the record pointer, the counter and the slot take other temporaries; 29 words off (the row-count pointer is right; all 24 declaration orders tried) */
typedef struct Rec24 {
    u8 unk0[2];
    u16 id;
    u8 unk4[2];
    s16 unk6;
    s32 unk8;
    u8 unkC[0x24 - 0xC];
} Rec24;

typedef struct Slot8C {
    u8 pad[0x140];
    s32 count;
    s32 a[16];
    s32 b[16];
} Slot8C;

extern u8 D_00360E8C[];
extern s32 D_00360110[];
extern u8 D_0035FFD0[];

/* Copies up to 15 entries of the actor slot's record list into the slot's two arrays and counts them. */
void func_005BFE90(s32 n) {
    Rec24 *rec = *(Rec24 **)(D_00360E8C + n * 0x20);
    Slot8C *slot = (Slot8C *)(D_0035FFD0 + n * 0x8C);
    s32 *count = &slot->count;
    s32 i;

    D_00360110[n * 35] = 0;
    if (rec->id != 0xFFFF) {
        for (i = 0; i < 15; ) {
            if (rec->id == 0xFFFF) {
                break;
            }
            *count += 1;
            slot->a[i] = rec->unk6;
            slot->b[i] = rec->unk8;
            i++;
            rec++;
        }
    }
}
#endif

#ifdef NON_MATCHING /* branch layout: the original's empty first arm becomes a jump to the flag test with its load in the delay slot; 27 words off */
/* Packs the actor's health class (the 0xD18 counter in thresholds of 300 and 700, then its health percentage in thresholds of 2, 20 and 50) and its two status bits into one value. */
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate(ActorD *a) {
    s32 result;
    s32 percent = 100.0f * ((f32)a->unk540 / (f32)a->unk542);

    if (*(u16 *)a->unkD18 < 300) {
        result = 0;
    } else if (*(u16 *)a->unkD18 < 700) {
        result = 1;
    } else {
        result = 2;
    }
    if (percent < 2) {
    } else if (percent < 20) {
        result += 3;
    } else if (percent < 50) {
        result += 6;
    } else {
        result += 9;
    }
    if (a->unkBB8.word & 1) {
        result |= 0x10;
    } else if (a->unkBB8.word & 2) {
        result |= 0x20;
    }
    return result;
}
#endif

#ifdef NON_MATCHING /* registers: the class stays in a1 where the original keeps it in a2; 7 words off */
typedef struct PosRecord {
    u8 unk0;
    u8 id;
    u16 unk2;
    s16 x;
    s16 z;
} PosRecord;

extern u8 D_003967F8[][0x3C];
extern u8 D_003967D1[][0x3C];
extern u8 D_003967D8[][0x3C];
extern u8 D_003967E0[][0x3C];
s32 ItemSlot_GetClass(u8 i);
void insert_or_replace_bounded_position_record_by_byte_id_candidate(PosRecord *rec);

/* Publishes the position of an item that has no owner yet, with its class and the item's template values, to the bounded position record list. */
void publish_unowned_item_position(ActorD *a, u8 id) {
    s32 cls = (s8)ItemSlot_GetClass(id);
    PosRecord rec;

    if (cls != 0 && *(u16 *)D_003967F8[id] == 0) {
        rec.unk0 = (s8)cls - 1;
        rec.id = id;
        rec.unk2 = D_003967D1[id][0];
        rec.x = *(f32 *)D_003967D8[id];
        rec.z = *(f32 *)D_003967E0[id];
        insert_or_replace_bounded_position_record_by_byte_id_candidate(&rec);
    }
}
#endif

#ifdef NON_MATCHING /* registers: the child's address and the element address swap t1 and t2; 6 words off (all 720 declaration orders tried) */
/* Adds `delta` to every scalar channel of each child of a render work and keeps each channel between 0 and 1. */
void add_delta_clamped_to_channels(RenderWork *job, f32 delta) {
    s16 idx;
    RenderChild **list = job->list;
    RenderChild *child;
    BankData *bank;
    s32 i;
    u32 j;
    f32 v;

    for (i = 0; i < job->count; i++) {
        child = list[i + 8];
        bank = job->unk1F4->data;
        idx = bank->map[child->unk2][child->unk1];
        for (j = 0; j < bank->entries[idx].count; j++) {
            v = child->scalar[j] + delta;
            child->scalar[j] = v;
            if (v < 0.0f) {
                child->scalar[j] = 0.0f;
            } else if (!(v <= 1.0f)) {
                child->scalar[j] = 1.0f;
            }
        }
    }
}
#endif

#ifdef NON_MATCHING /* delay slot: the original saves ra before the first branch; 2 words off */
void func_005E9D30(ActorD *a, s16 *v);

/* While the target is attackable and in reach, keeps the actor's turn offsets at 0x1200 and its aim angle at its heading to the target, then passes them on. */
void func_005E9C40(ActorD *a, s32 track) {
    s16 v[3];
    s32 ok;

    if (track != 0) {
        if (a->target == NULL || !(a->unkBEC < 2000.0f) || !(a->unkBF4 < 0x6000) || !(a->unkBF4 >= -0x5FFF)) {
            a->unkD40 = 0;
            ok = 0;
        } else {
            ok = 1;
        }
    } else {
        ok = 0;
    }
    if (ok != 0) {
        a->unkD52 = 0x1200;
        a->unkD4C = 0x1200;
        a->unkD54 = a->unkBF4;
        a->unkD56 = 0;
    } else {
        a->unkD52 = 0x1200;
        a->unkD4C = 0x1200;
        a->unkD54 = 0;
        a->unkD56 = 0;
        a->unkD40 = 0;
    }
    if (a->unkD40 == 0) {
        a->unkD44 = 8;
        a->unkD40 = 1;
    }
    v[0] = a->unkD52;
    v[1] = a->unkD54;
    v[2] = a->unkD56;
    func_005E9D30(a, v);
}
#endif

#ifdef NON_MATCHING /* switch with the delay slots filled from the cases and registers in v1 where the original uses a1; 39 words off */
/* Tells whether an action state may be left: true for the listed kinds in byte 0x54B, for kind 0x1A unless step 0x34 is current, and for action 2 step 0x32. */
s32 func_00633B30(ActorD *a) {
    if (!(a->unkBB8.word & 2)) {
        return 0;
    }
    if (a->unkBBC.word & 0x10000) {
        return 0;
    }
    switch (a->unk54B) {
    case 0x1A:
        if (a->act[1] != 0x34) {
            return 1;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 7:
    case 0x2E:
    case 0x2F:
    case 0x22:
    case 0x23:
    case 0x24:
        return 1;
    }
    if (a->act[0] == 2 && a->act[1] == 0x32) {
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING /* pointer registers: the original keeps the addresses of delta[1], delta[2], from[1] and from[2] in s3 to s6; 81 words off */
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
f32 flAbs(f32 x);

/* Moves from `from` toward `to` along the straight line by the fraction x / y of the distance, eased by a Hermite curve. */
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 x, f32 y) {
    f32 delta[3];
    f32 t;
    f32 scale;

    if (y == 0.0f) {
        t = 1.0f;
    } else {
        t = x / y;
    }
    scale = plFCVFcurveInterpolateHermite(t, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    delta[0] = to[0] - from[0];
    delta[1] = to[1] - from[1];
    delta[2] = to[2] - from[2];
    scale *= flAbs(flvecCalcLength(delta));
    flvecNormalize(delta);
    delta[0] *= scale;
    delta[1] *= scale;
    delta[2] *= scale;
    out[0] = from[0] + delta[0];
    out[1] = from[1] + delta[1];
    out[2] = from[2] + delta[2];
}

/* The same movement with another Hermite curve (start slope 0, end slope 3). */
void func_00639CF0(f32 *out, f32 *from, f32 *to, f32 x, f32 y) {
    f32 delta[3];
    f32 t;
    f32 scale;

    if (y == 0.0f) {
        t = 1.0f;
    } else {
        t = x / y;
    }
    scale = plFCVFcurveInterpolateHermite(t, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 3.0f);
    delta[0] = to[0] - from[0];
    delta[1] = to[1] - from[1];
    delta[2] = to[2] - from[2];
    scale *= flAbs(flvecCalcLength(delta));
    flvecNormalize(delta);
    delta[0] *= scale;
    delta[1] *= scale;
    delta[2] *= scale;
    out[0] = from[0] + delta[0];
    out[1] = from[1] + delta[1];
    out[2] = from[2] + delta[2];
}
#endif

#ifdef NON_MATCHING /* scheduling: the original sets up the out buffer address before the second subtraction's store and reads the angle through s1; 5 words off */
void write_length10_yaw_forward_xz_leaving_y_unchanged_candidate(f32 *out, s32 unused1, s32 unused2, s32 ang);
f32 turn65536_units_to_radians_single_wrap(u32 a);
f32 cosine_vu0_tail_adapter(f32 x);
f32 func_00191B60(f32 x);
s16 flConvertRtoS(f32 rad);
f32 flArcCos(f32 x);

/* Returns the signed angle between the actor's heading and the direction to (x, z) on the ground plane. */
s16 compute_signed_horizontal_bearing_to_float_target_via_normalized_dot_candidate(ActorD *a, f32 x, f32 z) {
    f32 cosA;
    f32 sinA;
    f32 rad;
    f32 dx;
    f32 dz;
    f32 to[3];
    f32 fwd[3];
    f32 out[3];
    s16 angle;

    to[0] = x - a->pos[0];
    to[1] = 0.0f;
    to[2] = z - a->pos[2];
    dx = to[0];
    dz = to[2];
    write_length10_yaw_forward_xz_leaving_y_unchanged_candidate(out, 5, 0, a->rot[1]);
    fwd[0] = out[0];
    fwd[1] = 0.0f;
    fwd[2] = out[2];
    flvecNormalize(to);
    flvecNormalize(fwd);
    angle = flConvertRtoS(flArcCos(flvecInnerProduct(to, fwd)));
    rad = turn65536_units_to_radians_single_wrap((u16)a->rot[1]);
    cosA = cosine_vu0_tail_adapter(rad);
    sinA = func_00191B60(rad);
    if (cosA * dx - sinA * dz < 0.0f) {
        angle = 0x10000 - angle;
    }
    return angle;
}
#endif

#ifdef NON_MATCHING /* shape: the original forms base / 2 early and corrects the sign after the float math; 27 words off */
/* Turns a base counter and a scale into a counter that is never below 1: half the base plus twice the scale (clamped to 1 to 100 after dividing by 10) times the negative offset. */
s16 derive_positive_counter(s16 base, f32 scale, f32 offset) {
    s16 result;

    scale /= 10.0f;
    if (scale < 1.0f) {
        scale = 1.0f;
    }
    if (!(scale <= 100.0f)) {
        scale = 100.0f;
    }
    result = (s16)(2.0f * scale * -offset) + (s16)(base / 2);
    if (result <= 0) {
        result = 1;
    }
    return result;
}
#endif

#ifdef NON_MATCHING /* registers: the original masks the id into a2 and keeps a1 for the call; 14 words off */
void func_00601CC0(ActorD *a);
s32 is_locally_controlled_actor(ActorD *a);
void f2_func_00601D10(ActorD *a, s32 id);

/* Handles an item pickup by the kind of the item (the half word at 0x3967D6 + 0x3C a row): kind 0x193 runs func_00601CC0, kind 0xA0 also marks the local player, and the kinds 0x2CF4, 0x2B02 and 0x3201 call f2_func_00601D10. Returns 1 when it handled the kind. */
s32 func_0061FFC0(ActorD *a, s32 id) {
    switch (*(u16 *)(D_003967D6 + (id & 0xFF) * 0x3C)) {
    case 0x193:
        func_00601CC0(a);
        break;
    case 0xA0:
        if (is_locally_controlled_actor(a) == 1) {
            *(u8 *)0x38AE15 = 1;
            *(s32 *)0x38ADE4 += 1;
        }
    case 0x3201:
    case 0x2B02:
    case 0x2CF4:
        f2_func_00601D10(a, id);
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

#ifdef NON_MATCHING /* delay slots: the original leaves the chance constants out of the bc1t delay slots; 54 words off */
extern f32 D_249238;
extern f32 D_2492C8;
extern f32 D_2491B0;
s32 get_first_room_owner(u16 room);
void func_006290E0(ActorD *a, s32 act, s32 step);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(ActorD *a);

/* Rolls a chance from the actor's health fraction (4, 8, 20 or 80 per cent); on success the actor starts action 1 step 9 or 4 (and phase 2 in two states), otherwise it picks a response to its target. */
void func_0062E1D0(ActorD *a) {
    f32 ratio;
    u16 chance;
    u8 owner;

    if ((a->unkC56 & 1) && a->unkBB8.byte[3] == 0) {
        ratio = (f32)a->unk540 / (f32)a->unk542;
        if (!(ratio < D_249238)) {
            chance = 4;
        } else if (!(ratio < D_2492C8)) {
            chance = 8;
        } else {
            chance = 0x50;
            if (!(ratio < D_2491B0)) {
                chance = 0x14;
            }
        }
        if (func_001ADEF0(1) % 100 < chance) {
            owner = *(u8 *)0x4912BD;
            if (owner == get_first_room_owner(a->unk1E2)) {
                func_006290E0(a, 1, 9);
                switch (a->unk520) {
                case 0x1F:
                case 0x1E:
                    a->act[2] = 2;
                    break;
                }
            } else {
                func_006290E0(a, 1, 4);
            }
            return;
        }
    }
    select_actor_target_response_then_adjust_approach_turn_and_restore_phase(a);
}
#endif

#ifdef NON_MATCHING /* delay slots: the mode chain keeps nops in its delay slots in the original, unlike remove_item_object_for_actor (same shape, matches); 38 words off */
s32 Char_FindItemSlot(ActorD *a, u16 id);
void ItemSlot_PutAway(u8 id);
s8 remap_active_resource_content_zero_one_b(s8 id);

/* Like remove_item_object_for_actor, but remaps the active item and puts the held one away when it is the same: mode 0 only works for the local player's actor, mode 1 only for the others
   (returns -1 otherwise); returns the remap result, or 0 when it was not 1. */
s8 remap_item_content(ActorD *a, u8 mode, s8 id) {
    s8 result = 0;

    if (a->type != 1) {
        switch (mode) {
        case 0:
            if (a->kind != D_004912BD[0]) {
                return -1;
            }
            break;
        case 1:
            if (a->kind == D_004912BD[0]) {
                return -1;
            }
            break;
        }
    }
    if (!(Char_FindItemSlot(a, 0x1A3) & 0xFF)) {
        result = remap_active_resource_content_zero_one_b(id);
    }
    if (result != 1) {
        return 0;
    }
    if (a->unkC8C == (id & 0xFF)) {
        ItemSlot_PutAway(a->unkC8C);
        a->unkC8C = 0;
        a->unkCB8 = 0;
    }
    if (mode == 1) {
        return result;
    }
    a->unkD96 |= 0x8000;
    a->unkDA6 = id;
    return result;
}
#endif

#ifdef NON_MATCHING /* shape: the original re-extends the s16 angle where the two arms join, before the unsigned mask; 53 words off */
extern Vec3 D_006DE7B0;
extern f32 D_24928C;
void func_003405D0(f32 *out, const f32 *v, f32 s);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void func_006290E0(ActorD *a, s32 act, s32 step);

/* Traces a segment of the preset length sideways from the actor (to the left or right of `yaw` by a quarter turn); when it hits something, turns the actor (action 1 step 3, or
   8 in steps 4 to 8) and returns 1. */
s32 probe_sideways_and_turn(ActorD *a, s16 yaw, s8 side) {
    s32 kind;
    Vec3 to = D_006DE7B0;
    f32 hit[3];
    f32 normal[3];
    s16 angle;

    func_003405D0(&to.x, &to.x, a->unkBC);
    if (side == 0) {
        angle = yaw + 0x4000;
    } else {
        angle = yaw - 0x4000;
    }
    flvecRotY(&to.x, D_24928C * (s32)(u16)angle / 65536.0f);
    func_003404F0(&to.x, &to.x, a->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(a->pos, &to.x, hit, normal, 0x20FFFF, 0, &kind) != 0) {
        if (a->act[1] >= 4 && a->act[1] < 9) {
            func_006290E0(a, 1, 8);
        } else {
            func_006290E0(a, 1, 3);
            a->act[3] = side ^ 1;
        }
        return 1;
    }
    return 0;
}
#endif

