/* GAME.BIN, File 2: functions between 0x5C0000 and 0x640000 that behave like the original but do not match yet. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "gamecond.h"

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

#ifdef NON_MATCHING /* branch layout: the range test leaves an extra b/nop in the original; 3 words off */
/* Hides the actor when the room is 0x15 to 0x17 and the room variant's bit is set in a 32-bit bitmap. */
void func_005E48F0(ActorD *a) {
    u16 room = D_00306590.unk1A;
    u16 idx;

    if (room >= 0x15 && room < 0x18) {
        idx = D_00306590.unk1C;
        if (D_0048AD90[idx >> 5] & (1 << (idx & 0x1F))) {
            a->visible = 0;
        }
    }
}
#endif

#ifdef NON_MATCHING /* registers: the constant 30 and the ternary result take other registers; 7 words off */
/* In step 0 sets the frame count at 0xCE5 to 30 and the actor's value at 0x12 to 15 or 30 by the 30-frames option. */
s32 func_006025C0(ActorD *a) {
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
void prepare_stream_channel_afs_start_with_armed_start_wait_candidate(s32 n, s32 byId, s32 file, s32 ptid);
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
s32 get_first_room_owner_with_local_room_fallback_candidate(u16 room);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(ActorD *a, s32 act, s32 step);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorD *a, s32 x, s32 slot, s32 y);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(ActorD *a, s32 mode);
void turn_actor_toward_world_position_with_bounded_step_candidate(ActorD *a, f32 *pos, s16 step);
void func_005E9C10(ActorD *a);
void func_005E9C40(ActorD *a, s32 x);
s32 func_005E9800(ActorD *a);
s32 func_005E9FC0(ActorD *a);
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
    prepare_stream_channel_afs_start_with_armed_start_wait_candidate(0, 0, (s32)name, 0);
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

#ifdef NON_MATCHING /* delay slot: the original leaves the delay slots of the first two branches empty; 3 words off */
/* A grid record: whether it is in use and its offsets in tiles and half tiles. */
typedef struct DirRecord {
    s8 active; /* 0x00 */
    u8 pad1[0x15];
    s8 dx; /* 0x16 */
    s8 dz; /* 0x17 */
    u8 pad18[5];
    s8 hx; /* 0x1D */
    u8 pad1E;
    s8 hz; /* 0x1F */
} DirRecord;
extern u8 D_00395EA0[];

/* Moves `out` to the table position plus the record's offsets (50 units a tile), unless the record is unused. */
void func_0063E350(Vec3 *out, DirRecord *r) {
    if (r != NULL) {
        if (r->active == 0) {
            return;
        }
        if (out != NULL) {
            *out = *(Vec3 *)D_00395EA0;
            out->x += 50.0f * r->dx;
            out->z += 50.0f * r->dz;
            out->x += 0.5f * (50.0f * r->hx);
            out->z += 0.5f * (50.0f * r->hz);
        }
    }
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
/* Chase step handler that also waits for a second timer at 0x10: like f2_func_005E5BC0, but it ends with func_005E9FC0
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
        if (func_005E9FC0(a) == 0) {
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
void func_005DDE20(ActorD *a) {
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
        if (D_004912BD[0] == get_first_room_owner_with_local_room_fallback_candidate(a->unk1E2) &&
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
