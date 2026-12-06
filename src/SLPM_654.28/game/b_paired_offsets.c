/* GAME.BIN (File 1 only): the paired actors' offset keeping and bank alignment phases */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern Vec3 D_006E5470;
extern Vec3 D_006E54D0;
extern f32 D_00239E18;

void flvecRotY(f32 angle, f32 *v);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);

typedef struct {
    u8 pad[0xC];
    s16 count;
} CountView;

extern Vec3 D_006E5460;
extern Vec3 D_006E54C0;

s32 Thing_GetTargetAngle(Thing *t, Thing *other);

void maintain_first_paired_far_offset_and_route_signals_or_two_boundary_cycles(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_006E5470;
    u8 link;

    flvecRotY(D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    link = FIELD(t, u8, 0xB1E);
    if (link == 5) {
        t->act[2] = 6;
        FIELD(t, s16, 0x10) = 0x6A;
        func_00678E60(t, 0x4F, 0);
    } else if (link == 4) {
        t->act[2] = 6;
        func_00678E60(t, 0x4E, 0);
    } else if (link == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x52, 0);
    } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->unkE < 0) {
            t->act[2] = 7;
            FIELD(other, s8, 0xB1E) = 2;
            func_00678E60(t, 0x50, 0);
        } else {
            if (t->unkE & 1) {
                func_00678E60(t, 0x5F, 0);
            } else {
                func_00678E60(t, 0x60, 0);
            }
            activate_actor_animation_track_banks(t);
        }
    }
}

void maintain_second_paired_far_offset_and_route_signals_or_two_boundary_cycles(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_006E54D0;
    u8 link;

    flvecRotY(D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    link = FIELD(t, u8, 0xB1E);
    if (link == 5) {
        t->act[2] = 6;
        FIELD(t, s16, 0x10) = 0x6C;
        func_00678E60(t, 0x4F, 0);
    } else if (link == 4) {
        t->act[2] = 6;
        func_00678E60(t, 0x4E, 0);
    } else if (link == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x52, 0);
    } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->unkE < 0) {
            t->act[2] = 7;
            FIELD(other, s8, 0xB1E) = 2;
            func_00678E60(t, 0x50, 0);
        } else {
            if (t->unkE & 1) {
                func_00678E60(t, 0x5F, 0);
            } else {
                func_00678E60(t, 0x60, 0);
            }
            activate_actor_animation_track_banks(t);
        }
    }
}

void align_first_paired_bank_over_five_calls_then_motion_or_signal_transition(Thing *t) {
    CountView *v = (CountView *)t;

    if (v->count > 0) {
        v->count--;
        t->pos[0] += t->unkCC / 5.0f;
        t->pos[2] += FIELD(t, f32, 0xD4) / 5.0f;
    }
    FIELD(t, s8, 0xC82) = 0;
    if (FIELD(t, u8, 0xB1E) == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x40, 0);
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        FIELD(t, s16, 0x10) = 0;
        func_00678E60(t, 0x5E, 0);
        activate_actor_animation_track_banks(t);
    }
}

void align_second_paired_bank_then_motion_65_or_signal_motion_44(Thing *t) {
    CountView *v = (CountView *)t;

    if (v->count > 0) {
        v->count--;
        t->pos[0] += t->unkCC / 5.0f;
        t->pos[2] += FIELD(t, f32, 0xD4) / 5.0f;
    }
    if (FIELD(t, u8, 0xB1E) == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x44, 0);
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        FIELD(t, s16, 0x10) = 0;
        func_00678E60(t, 0x65, 0);
        activate_actor_animation_track_banks(t);
    }
}

void maintain_first_paired_close_offset_and_process_signals_or_alternating_clip_cycles(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_006E5460;
    u8 link;

    flvecRotY(D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    link = FIELD(t, u8, 0xB1E);
    if (link == 5) {
        t->act[2] = 6;
        FIELD(t, s16, 0x10) = 0x8A;
        func_00678E60(t, 0x41, 0);
    } else if (link == 3) {
        t->act[2]++;
        func_00678E60(t, 0x4C, 0);
        t->rot[1] += (s16)Thing_GetTargetAngle(t, other);
    } else if (link == 4 || link == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x40, 0);
    } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        if (--t->unkE < 0) {
            t->act[2] = 6;
            func_00678E60(t, 0x40, 0);
            FIELD(other, s8, 0xB1E) = 0x63;
        } else {
            if (t->unkE & 1) {
                func_00678E60(t, 0x5D, 0);
            } else {
                func_00678E60(t, 0x5E, 0);
            }
            activate_actor_animation_track_banks(t);
        }
    }
}

void maintain_second_paired_close_offset_and_alternate_motion_64_65(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_006E54C0;
    u8 link;

    flvecRotY(D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    link = FIELD(t, u8, 0xB1E);
    if (link == 5) {
        t->act[2] = 6;
        FIELD(t, s16, 0x10) = 0x66;
        func_00678E60(t, 0x45, 0);
    } else if (link == 3) {
        t->act[2]++;
        func_00678E60(t, 0x53, 0);
        t->rot[1] += (s16)Thing_GetTargetAngle(t, other);
    } else if (link == 4 || link == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x44, 0);
    } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        if (--t->unkE < 0) {
            t->act[2] = 6;
            FIELD(other, s8, 0xB1E) = 0x63;
            func_00678E60(t, 0x44, 0);
        } else if (t->unkE & 1) {
            func_00678E60(t, 0x64, 0);
        } else {
            func_00678E60(t, 0x65, 0);
        }
    }
}
