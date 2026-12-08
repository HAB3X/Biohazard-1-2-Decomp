/* GAME.BIN: actor hit-reaction, start-offset and steering states shared by both games. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"

/* File 2 names this callee by its own address. */
#ifdef VERSION_F2
#define request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810 request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40
#endif

/* The members of a knocked-back actor's state that object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0xBA3, 0xBBB)];
    u8 hitKind;
} KnockView;

/* The saved action bytes of an actor's previous state (see object.h's act[]). */
typedef struct {
    u8 pad0[VER(0xBE8, 0xBFC)];
    u8 unkBE8;
    u8 unkBE9;
} SavedActionView;

/* The members of a routed actor that object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0xCE2, 0xCEA)];
    u8 unkCE2;
} RouteView;

extern f32 D_00239E18;
extern Vec3 D_006DADE0;
extern Vec3 D_006DADF0;

void activate_actor_animation_track_banks(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void Char_RunAction(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(DrawObjFull *o);
void flvecRotY(f32 angle, f32 *v);
void func_3404F0(f32 *out, f32 *a, f32 *b);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *o, s32 motion, f32 start);
void select_actor_60bd20_secondary_specific_health_exit_candidate(DrawObjFull *o);
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(DrawObjFull *o, s32 motion);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Starts the hit reaction motion (4 or 5 by the kind of hit, blended in when the actor was in motion 0x21), waits out its timer, then picks the next action; a repeat entry restarts the motion and entry 10 resets the step. */
void tick_hit_reaction_start(DrawObjFull *o) {
    KnockView *v = (KnockView *)o;
    f32 blend = 0.0f;
    s32 frames;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->unk520 == 0x21) {
            blend = 22.0f;
        }
        switch (v->hitKind) {
        case 0:
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 4, blend);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 5, blend);
            break;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        frames = o->unkE - 1;
        o->unkE = frames;
        if ((s16)frames < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(o);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 2:
        o->act[2] = 1;
        switch (v->hitKind) {
        case 0:
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 4, 22.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 5, 22.0f);
            break;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 10:
        o->act[2] = 0;
        break;
    }
}

/* Starts motion 0xE; after one of two earlier actions it shifts the position by a fixed offset rotated by the heading, then waits for the motion to end and picks the health-specific exit. */
void tick_offset_start(DrawObjFull *o) {
    SavedActionView *v = (SavedActionView *)o;
    Vec3 first;
    Vec3 second;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(o, 0xE);
        activate_actor_animation_track_banks(o);
        if (v->unkBE8 == 3 && v->unkBE9 == 1) {
            first = D_006DADE0;
            flvecRotY(D_00239E18 * (f32)(s32)(u16)o->unk92 / 65536.0f, (f32 *)&first);
            func_3404F0(o->unk38, o->unk38, (f32 *)&first);
            *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
        } else if (v->unkBE8 == 3 && v->unkBE9 == 2) {
            second = D_006DADF0;
            flvecRotY(D_00239E18 * (f32)(s32)(u16)o->unk92 / 65536.0f, (f32 *)&second);
            func_3404F0(o->unk38, o->unk38, (f32 *)&second);
            *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            select_actor_60bd20_secondary_specific_health_exit_candidate(o);
        }
        break;
    }
}

/* While the actor is in step 0xA or 0xB, steers its yaw left and right from the d-pad bits and ends the step when the button is released; returns 1 when the zone check already handled the actor. */
s32 steer_actor_yaw(DrawObjFull *o) {
    s16 step = 0x16C;

    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    switch (o->act[2]) {
    case 0xA:
    case 0xB:
        step *= (D_00306590.unkC != 0 ? 2 : 1);
        if (o->ctrl.cur & 8) {
            o->unk92 -= step;
        }
        if (o->ctrl.cur & 4) {
            o->unk92 += step;
        }
        if (!(o->ctrl.cur & 0x10) || !(o->ctrl.cur & 0x440)) {
            o->act[2] = 0xFF;
        }
        break;
    }
    return 0;
}

/* Routes the actor between steps 2, 3 and 4: leaves step 2 on a button or the stick pushed down, ends step 3 once the motion passes frame 10, and in step 4 restarts action 1 as soon as a d-pad direction is pressed. Returns 1 when it started the new action. */
s32 route_actor_by_stick(DrawObjFull *o) {
    RouteView *v = (RouteView *)o;

    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        if ((o->ctrl.cur & 0x80) || o->ctrl.ly > -0x40) {
            o->act[2] = 3;
        }
        break;
    case 3:
        if (!(*(f32 *)&o->unk204[0] < 10.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 4:
        if (o->ctrl.cur & 0xF) {
            v->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}
