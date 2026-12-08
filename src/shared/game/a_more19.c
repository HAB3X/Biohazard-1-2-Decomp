/* GAME.BIN: small actor and effect routines (effect set-up, related-actor picking, timers, state starts). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "item.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} RenderWorkView;

/* The members of an effect that effect.h does not name yet. */
typedef struct {
    u8 pad0[0xA8];
    f32 unkA8;
    u8 padAC[0x1F8 - 0xAC];
    s32 unk1F8;
    u8 pad1FC[0x214 - 0x1FC];
    f32 unk214;
} EffectView;

/* The members of an actor that object.h does not name yet; each group of functions declares the view it reads. */
typedef struct ActorSlideRoot {
    u8 pad0[0x4C];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    Vec3 unk58;
} ActorSlideRoot;

typedef struct {
    u8 pad0[0x115];
    u8 unk115;
    u8 pad116[0xC40 - 0x116];
    ActorSlideRoot *unkC40;
} SlideView;

typedef struct {
    u8 pad0[0x9A];
    s16 unk9A;
    u8 pad9C[VER(0xBD8, 0xBF4) - 0x9C];
    s16 unkBD8;
} TurnView;

typedef struct {
    s8 v[4];
} Bytes4;

typedef struct {
    u8 pad0[2];
    u8 unk2;
} ProxyInfo;

typedef struct {
    s32 box[10];
    u8 pad28[0x34 - 0x28];
    ProxyInfo *info;
    u8 pad38[0x3C - 0x38];
    u8 unk3C;
    u8 pad3D[0x44 - 0x3D];
    s32 unk44;
} CollisionProxy;

typedef struct PhaseView {
    u8 pad0[0x28];
    struct PhaseView *unk28;
    u8 pad2C[0xD24 - 0x2C];
    f32 unkD24;
    f32 unkD28;
} PhaseView;

typedef struct {
    u8 pad0[0x1D8];
    void *unk1D8;
    u8 pad1DC[0xBA3 - 0x1DC];
    u8 unkBA3;
} LateralView;

typedef struct {
    u8 pad0[0x12];
    s16 unk12;
    u8 pad14[0x32 - 0x14];
    u8 unk32;
    u8 pad33[0xAC - 0x33];
    f32 unkAC;
    u8 padB0[0xB8 - 0xB0];
    f32 unkB8;
    u8 padBC[0xD0 - 0xBC];
    f32 unkD0;
    u8 padD4[VER(0x544, 0x540) - 0xD4];
    s16 unk544;
    u8 pad546[VER(0xC94, 0xCB0) - VER(0x546, 0x542)];
    u32 unkC94;
    u8 padC98[VER(0x78, 0x74)];
    f32 unkD10;
} TimerView;

typedef struct {
    u8 pad0[0xBA0];
    u8 unkBA0;
    u8 padBA1[VER(0xBE8, 0xBFC) - 0xBA1];
    u8 unkBE8;
    u8 unkBE9;
    u8 padBEA[VER(0xC36, 0xC54) - VER(0xBEA, 0xBFE)];
    u8 unkC36;
} StepView;

typedef struct {
    u8 pad0[0x4EC];
    f32 unk4EC;
    u8 pad4F0[0xC48 - 0x4F0];
    f32 unkC48;
    u8 padC4C[0xCE2 - 0xC4C];
    u8 unkCE2;
    u8 padCE3[0xF80 - 0xCE3];
    u32 unkF80;
} PreemptView;

typedef struct {
    u8 pad0[0xC7F];
    u8 unkC7F;
    u8 padC80[0xC82 - 0xC80];
    u8 unkC82;
    u8 padC83[0xF78 - 0xC83];
    u32 unkF78;
} ControlView;

extern u32 D_0023BE14;
extern DrawObjFull *D_0023BE04;
extern DrawObjFull D_00476DD0[];
extern u32 D_0048AD90[];
extern u32 D_0048ADDC[];
extern u8 D_0023BF7C;
extern void *D_0023AB5C[];
extern Bytes4 D_0023AB38;
extern Vec3 D_006D5F38;
extern Vec3 D_006DA790;

void flSetRenderState(s32 cmd, u32 arg);
f32 func_00341860(f32 x);
s16 func_346C50(f32 *from, f32 *to);
f32 flAbs(f32 x);
u16 func_001ADEF0(s32 n);
void func_005436F0(void *p);
void func_005DD730(DrawObjFull *o);
s32 admit_related_actor_and_update_shared_distance_bound_candidate(DrawObjFull *o, DrawObjFull *other, f32 *bound, s32 mode);
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void emit_bounded_jittered_effect7b_burst_with_mode_selected_delay_candidate(void *a, f32 *pos, s32 count, s32 mode);
void set_render_work_and_children_three_float_parameter_override_candidate(Obj250L *p, f32 r, f32 g, f32 b);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 a);
s32 Char_RunAction(DrawObjFull *o);
s32 Char_DoZoneAction(DrawObjFull *o, u8 b);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_TouchZones(DrawObjFull *o, s32 a, s32 b);
void select_related_actor_motion_or_tick_when_already_selected_candidate(DrawObjFull *o, s32 motion, f32 start);
void choose_related_actor_followup_from_counter_and_target_geometry_candidate(DrawObjFull *o);
s16 S16_ClampAbs(s16 v, s16 lim);
void func_00620530(Obj250L *p);
void choose_actor_5fa_side_step_motion_by_two_bounded_lateral_surface_probes_candidate(DrawObjFull *o, s32 a);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005CC6A0(DrawObjFull *o, s32 motion);
void activate_actor_animation_track_banks(DrawObjFull *o);
void save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(DrawObjFull *o, s32 primary, s32 secondary);
void save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(DrawObjFull *o, s32 act, s32 step);

/* Holds a surface mark for 240 frames, fades its opacity out over 60 more, then releases its render work. */
void tick_surface_mark(Obj250L *e) {
    EffectView *v = (EffectView *)e;

    switch (e->unk8[0]) {
    case 0:
        e->unk8[0]++;
        e->unk1 = 1;
        v->unk1F8 = ((RenderWorkView *)e->unk1F4)->unk18;
        e->unkC = VER(0xF0, 0x96);
    case 1:
        if (--e->unkC < 0) {
            e->unk8[0]++;
            e->unkC = 0x3C;
            e->unkF0 = v->unk214 / 60.0f;
        }
        break;
    case 2:
        v->unk214 -= e->unkF0;
        if (--e->unkC > 0) {
            break;
        }
        v->unk214 = 0;
    default:
        func_00620530(e);
        break;
    }
}

/* Creates effect 0x7A at pos, then drops the burst's position to the floor and emits the short delayed burst. */
void spawn_effect_7a(void *owner, f32 *pos, s32 count) {
    Obj250L *e;
    Vec3 burst;
    u8 kind;

    e = create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, pos, 0, 0x7A, 0, 0x1A193);
    if (e != NULL) {
        e->unkC = count;
        burst = *(Vec3 *)pos;
        burst.y = Coll_GetFloorHeight(pos, &kind, 0xFF);
        emit_bounded_jittered_effect7b_burst_with_mode_selected_delay_candidate(owner, (f32 *)&burst, count, 1);
    }
}

/* Fills in effect type 0x0D from a parameter block: its scale, then an optional override of three render parameters. */
void init_effect_0d(Obj250L *e, u8 type, s16 id, f32 *params) {
    if (e != NULL) {
        e->kind = 0xD;
        e->unk4 = type;
        e->unkC = id;
        if (params[0] != 1.0f) {
            e->unk23E = 4;
            e->unkB4[0] = e->unkB4[1] = e->unkB4[2] = params[0];
        } else {
            e->unk23E = 0;
        }
        if (params[1] != 0.0f) {
            set_render_work_and_children_three_float_parameter_override_candidate(e, params[2], params[3], params[4]);
            ((EffectView *)e)->unkA8 = params[5];
            e->unk23E |= 0x100;
        }
    }
}

/* Starts the sliding motion when bit 0 of the local flags is set: stops the root, attaches three contacts, plays sound 0x7A. */
void start_sliding(DrawObjFull *o) {
    SlideView *v = (SlideView *)o;

    if (D_0048ADDC[0] & 1) {
        o->act[0] = 2;
        o->act[1] = 0;
        o->act[3] = 0;
        v->unk115 &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x20, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x21, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x22, 1);
        v->unkC40->unk54 = 0;
        v->unkC40->unk50 = 0;
        v->unkC40->unk4C = 0;
        v->unkC40->unk58 = D_006D5F38;
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate(o->unk38, 0x7A);
    }
}

/* Turns the actor toward its cached heading at a fixed rate until the angle is small, then picks the next follow-up. */
void turn_to_heading(DrawObjFull *o) {
    TurnView *v = (TurnView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (v->unkBD8 < 0) {
            select_related_actor_motion_or_tick_when_already_selected_candidate(o, 1, 0.0f);
        } else {
            select_related_actor_motion_or_tick_when_already_selected_candidate(o, 2, 0.0f);
        }
        activate_actor_animation_track_banks(o);
        v->unk9A = D_0023BF7C * 273;
        break;
    case 1:
        if (v->unkBD8 < 0x800 && v->unkBD8 > -0x800) {
            choose_related_actor_followup_from_counter_and_target_geometry_candidate(o);
        } else {
            o->unk92 += S16_ClampAbs(v->unkBD8, v->unk9A);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays the sound at the centre of the proxy's box once, for proxies of class 0. */
void play_proxy_center_sound(CollisionProxy *p) {
    f32 pos[3];

    if (p->info->unk2 == 0) {
        pos[0] = (f32)(p->box[0] + p->box[2] + p->box[4] + p->box[6]) / 4.0f;
        pos[2] = (f32)(p->box[1] + p->box[3] + p->box[5] + p->box[7]) / 4.0f;
        pos[1] = (f32)(p->box[8] + p->box[9]) / 2.0f;
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate(pos, p->unk44);
        p->unk3C = 0;
    }
}

/* Sets the translation parameter (render state 0x19) from the first or second phase fraction of the actor. */
void set_phase_translation(DrawObjFull *o, s32 which) {
    PhaseView *v = (PhaseView *)o;
    Mat44 m;

    switch (which) {
    case 1:
        flmatMakeTrans(0.0f, v->unkD24, 0.0f, (f32 *)&m);
        flmatSetXYZ33(0.0f, 0.0f, 0.0f, (f32 *)&m);
        flSetRenderState(0x19, (u32)&m);
        break;
    case 2:
        flmatMakeTrans(0.0f, v->unkD28, 0.0f, (f32 *)&m);
        flmatSetXYZ33(0.0f, 0.0f, 0.0f, (f32 *)&m);
        flSetRenderState(0x19, (u32)&m);
        break;
    }
}

/* Counts the two wrapped phase counters down and publishes each as a fraction of its period on the owning actor. */
void update_phase_fractions(DrawObjFull *o) {
    PhaseView *target = ((PhaseView *)o)->unk28;

    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->act[1] = 0;
        o->unkC = 0x1C2;
        o->unkE = 0x5A;
        o->visible = 1;
        break;
    case 1:
        if (--o->unkC < 0) {
            o->unkC = 0x1C1;
        }
        if (--o->unkE < 0) {
            o->unkE = 0x59;
        }
        target->unkD24 = (f32)o->unkC / 450.0f;
        target->unkD28 = (f32)o->unkE / 90.0f;
        break;
    }
}

/* Side-steps, then turns the actor half a turn and restarts its action when the animation tracks finish. */
void tick_lateral_turn(DrawObjFull *o) {
    LateralView *v = (LateralView *)o;

    v->unk1D8 = D_0023AB5C[0];
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        choose_actor_5fa_side_step_motion_by_two_bounded_lateral_surface_probes_candidate(o, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            /* match: written as a plain sum; += compiles to one add of -0x8000. */
            o->unk92 = o->unk92 + 0x8000;
            v->unkBA3 = 1;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005CC6A0(o, 5);
            activate_actor_animation_track_banks(o);
            save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(o, 1, 2);
        }
        break;
    }
}

/* Plays sound 0x73 while the flag is clear, then sound 0x74 once bit 1 of the event flags is set. */
void tick_position_sounds(DrawObjFull *o) {
    Vec3 pos = D_006DA790;

    switch (o->act[0]) {
    case 0:
        if (!(D_0048AD90[0] & 2)) {
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate((f32 *)&pos, 0x73);
            o->act[0]++;
        }
    case 1:
        if (D_0048AD90[0] & 2) {
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate((f32 *)&pos, 0x74);
            func_005436F0(o);
        }
    }
}

/* Same as set_ballistic_timer, but the frame count is multiplied by the frame factor and the speed goes to another slot. */
void set_ballistic_timer_scaled(DrawObjFull *o, f32 height, f32 speed) {
    TimerView *v = (TimerView *)o;
    f32 accel = (f32)(u32)D_0023BF7C;

    v->unkD10 = speed;
    v->unkD0 = accel;
    o->unkE = D_0023BF7C * (s16)(s32)((speed + func_00341860(speed * speed + 2.0f * accel * height)) / accel);
    if (o->unkE == 0) {
        o->unkE = 1;
    }
}

/* Like tick_fade_timer, and clears a counter when the timer starts. */
void tick_shrink_timer(DrawObjFull *o) {
    TimerView *v = (TimerView *)o;
    s16 frames;

    v->unk32 = 0xFF;
    v->unkC94 |= 0x201;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        v->unk544 = 0;
        frames = 60 / D_0023BF7C;
        v->unk12 = frames;
        o->unkE = frames;
        break;
    case 1:
        if (--o->unkE <= 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(o, 5, 0);
        } else {
            v->unkB8 = (f32)o->unkE / (f32)v->unk12;
        }
        break;
    }
}

/* Counts the fade timer down, then either sets the fade fraction or ends the state. */
void tick_fade_timer(DrawObjFull *o) {
    TimerView *v = (TimerView *)o;
    s16 frames;

    v->unk32 = 0xFF;
    v->unkC94 |= 0x201;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        frames = 60 / D_0023BF7C;
        v->unk12 = frames;
        o->unkE = frames;
        break;
    case 1:
        if (--o->unkE <= 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(o, 5, 0);
        } else {
            v->unkB8 = (f32)o->unkE / (f32)v->unk12;
        }
        break;
    }
}

/* Remembers the current action, picks the next step (a table entry, or 1 or 3 in step 2), and restarts the action. */
void pick_random_step(DrawObjFull *o) {
    StepView *v = (StepView *)o;
    Bytes4 steps = D_0023AB38;

    v->unkBE8 = o->act[0];
    v->unkBE9 = o->act[1];
#ifdef VERSION_F2
    o->act[0] = 1;
    o->act[2] = 0;
    o->act[3] = 0;
    if (o->act[1] == 2) {
        if (func_001ADEF0(1) & 1) {
            o->act[1] = 1;
        } else {
            o->act[1] = 3;
        }
    } else {
        o->act[1] = steps.v[func_001ADEF0(1) & 3];
    }
    func_005DD730(o);
#else
    if (o->act[1] == 2) {
        if (func_001ADEF0(1) & 1) {
            v->unkBA0 = 1;
        } else {
            v->unkBA0 = 3;
        }
    } else {
        v->unkBA0 = steps.v[func_001ADEF0(1) & 3];
    }
    o->act[0] = 1;
    o->act[1] = v->unkBA0;
    o->act[2] = 0;
    o->act[3] = 0;
    func_005DD730(o);
#endif
    v->unkC36 = 1;
}

/* Works out how many frames a ballistic arc takes from its height and starting speed, and stores the frame factor. */
void set_ballistic_timer(DrawObjFull *o, f32 height, f32 speed) {
    TimerView *v = (TimerView *)o;
    f32 accel = (f32)(u32)D_0023BF7C;

    v->unkAC = speed;
    v->unkD0 = accel;
    o->unkE = (s32)((speed + func_00341860(speed * speed + 2.0f * accel * height)) / accel);
    if (o->unkE == 0) {
        o->unkE = 1;
    }
}

/* Answers a zone action with a serialized message, starts the motion for control bit 0x10, or remembers the held item for bit 0x20. */
s32 route_control_request(DrawObjFull *o) {
    ControlView *v = (ControlView *)o;

    if (Char_DoZoneAction(o, 0)) {
        serialize_actor_state_message_candidate(o, 3);
        return 1;
    }
    if (v->unkF78 & 0x10) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return 1;
    }
    if (v->unkF78 & 0x20) {
        v->unkC82 = v->unkC7F;
        Char_TouchZones(o, 1, 6);
        o->act[2] = 1;
    }
    return 0;
}

/* Switches to action 1 and runs it when the motion has run out and one of the control bits is held. */
s32 preempt_state_2c(DrawObjFull *o) {
    PreemptView *v = (PreemptView *)o;

    switch (o->act[3]) {
    case 1:
        if (v->unkC48 - v->unk4EC <= 0.0f && (v->unkF80 & 0xF3F)) {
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

/* Offers each of the fixed-slot actors to the related-actor test and returns the last one it accepts. */
s32 pick_related_actor_in_slots(DrawObjFull *o, s32 mode, f32 bound) {
    s32 found = 0;
    u32 i;
    s32 r;

    for (i = 0; i < D_0023BE14; i++) {
        if (o->kind != D_00476DD0[i].kind) {
            r = admit_related_actor_and_update_shared_distance_bound_candidate(o, &D_00476DD0[i], &bound, mode);
            if (r != 0) {
                found = r;
            }
        }
    }
    return found;
}

/* Like pick_related_actor_in_slots, then goes on through the list of NPCs in use. */
s32 pick_related_actor(DrawObjFull *o, s32 mode, f32 bound) {
    s32 found = 0;
    u32 i;
    DrawObjFull *p;
    s32 r;

    for (i = 0; i < D_0023BE14; i++) {
        if (o->kind != D_00476DD0[i].kind) {
            r = admit_related_actor_and_update_shared_distance_bound_candidate(o, &D_00476DD0[i], &bound, mode);
            if (r != 0) {
                found = r;
            }
        }
    }
    for (p = D_0023BE04; p != NULL; p = p->next) {
        r = admit_related_actor_and_update_shared_distance_bound_candidate(o, p, &bound, mode);
        if (r != 0) {
            found = r;
        }
    }
    return found;
}

/* Tells whether the actor's heading is within limit of the opposite of the direction it pushes against; a zero limit always passes. */
s32 check_yaw_opposite_heading(DrawObjFull *o, s32 limit) {
    f32 zero[3];
    s16 heading;

    zero[0] = 0.0f;
    zero[1] = 0.0f;
    zero[2] = 0.0f;
    heading = func_346C50(zero, o->unk534);
    if ((s16)limit != 0) {
        if (!(flAbs((s16)(o->unk92 - ((s16)heading + 0x8000))) <= limit)) {
            return 0;
        }
    }
    return 1;
}
