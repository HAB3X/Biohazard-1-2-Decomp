/* GAME.BIN, File 2: actor step handlers, script conditions and small helpers between 0x5C0000 and 0x640000. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamecond.h"
#include "gamedecl.h"
#include "options.h"

/* The record an actor's link at 0x11C points to. */
typedef struct LinkTarget {
    u8 pad0[3];
    s8 kind; /* 0x03 */
} LinkTarget;

/* The two angle blocks of the work area at gp-0x5FE4: three signed angles and a mode byte each. */
typedef struct AngleBlock {
    s16 angle[3]; /* 0x00 */
    u8 pad6[0x11 - 6];
    u8 mode; /* 0x11 */
} AngleBlock;

typedef struct AngleBlocks {
    u8 pad0[0x60];
    AngleBlock blk[2]; /* 0x60 */
} AngleBlocks;

extern ActorD D_00476DD0[];
extern s32 D_24AFCC;
extern ActorD *D_24AFAC;
extern AngleBlocks *D_24B10C;
extern u8 D_24B1D0;
extern u8 D_47C8E0[];
extern u8 D_0071A052[];
extern u8 D_0071A074[];
extern void (*D_0071EA20[])(ActorD *);
extern u8 D_0071A075[];
extern u8 D_003967D6[];
extern u32 D_0048AC10[];
extern u32 D_0048FFF8[];
extern void (*D_0071C450[])(ActorD *);
extern void (*D_249AD0[2])(ActorD *, s32);
extern void (*D_249AD8[2])(ActorD *);

u16 func_001ADEF0(s32 n);
void func_005D9490(ActorD *a);
void func_005D95D0(ActorD *a);
void func_005D9440(ActorD *a);
void func_005D9860(ActorD *a, s32 x, s32 y);
s32 is_locally_controlled_actor_candidate(ActorD *a);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(ActorD *a, s32 motion, f32 start);
s16 Thing_GetPlayerBackAngle(ActorD *a, s32 kind);
void select_health_and_runtime_slot_flag_terminal_transition_candidate(ActorD *a);
void func_005D9DB0(ActorD *a, s32 motion, f32 speed);
void func_0057CB50(ActorD *a, s16 motion, f32 start, f32 blend);
void func_0057CC60(ActorD *a, s16 motion, f32 start, f32 blend);
s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void activate_actor_animation_track_banks(ActorD *a);
void compose_actor_model_node_basis_from_signed16_angle_triple_candidate(ActorD *a, u8 mode, s16 *angle);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(ActorD *a, u8 what);
s32 func_005C6DD0(ActorD *a, u8 *p);
ActorD *func_00651300(s32 i);
s32 func_0063A470(ActorD *a, ActorD *e, f32 *p, s32 x);
void func_005E90D0(ActorD *a, s32 x, s32 y);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(ActorD *a);
void func_1AEDF0(void);
void func_1AEC20(void);
void func_1B7A10(void);
void flPS2VramFullClear(void);
void clear_float_overlay_state_and_status_candidate(void);
void cancel_profile_fade_and_clear_fullscreen_fade_candidate(void);
void start_letterbox_alpha_ramp_with_selected_direction_candidate(s32 a, s32 b);
void func_005CE9A0(void);
void func_005CE8C0(void);
void clr_shell_work(void);
void clr_item_work(void);

/* Scene start: clears the fade, overlay and letterbox state, then the online shell and item work areas or the offline
   ones, and the video memory. */
void f2_func_005CE900(void) {
    func_1AEDF0();
    clear_float_overlay_state_and_status_candidate();
    cancel_profile_fade_and_clear_fullscreen_fade_candidate();
    initialize_cutscene_keyed_fullscreen_color_and_clear_track_pointer_candidate(0);
    start_letterbox_alpha_ramp_with_selected_direction_candidate(1, 1);
    func_005CE9A0();
    D_00306590.unkB = 0;
    if (D_00306590.online == 1) {
        func_005CE8C0();
        func_1AEC20();
        func_1B7A10();
    } else {
        clr_shell_work();
        clr_item_work();
    }
    flPS2VramFullClear();
}

/* Returns 1 when blocking test 7 applies, or when the entry's value is 0x2CF4 and the actor's bit (id + 0x40) is
   clear in the bitmap; otherwise whatever func_005C6DD0 says. */
s32 func_005C8220(ActorD *a, u8 *p) {
    s32 bit;

    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(a, 7)) {
        return 1;
    }
    if (*(u16 *)(D_003967D6 + p[0] * 0x3C) == 0x2CF4) {
        bit = a->unk1E2 + 0x40;
        if (!((1 << (bit & 0x1F)) & D_0048AC10[bit >> 5])) {
            return 1;
        }
    }
    return func_005C6DD0(a, p);
}

/* Script condition: whether an active, visible actor of the record's kind is in the actor list (flag 1 clear). */
s32 f2_func_005CDB90(CondRecord *r) {
    ActorD *e = D_24AFAC;
    s32 found = 0;

    for (; e != NULL; e = e->next) {
        if (e->active != 0 && e->visible != 0 && !(e->unkCB0 & 1) && e->kind == r->value) {
            found = 1;
        }
    }
    if (r->invert == 0) {
        /* match: the original builds the negated test from the plain one. */
        return found != 0;
    }
    return !(found != 0);
}

/* Script condition: compares the record's value with byte 0x54B of the actor linked at 0xDD2 (this pool, or the other
   pool through func_00651300), equal when the flag at 4 is set and different when it is clear. */
s32 func_005CC840(CondRecordW *r, ActorD *a) {
    ActorD *e;

    if (a->unkDD7 < 0) {
        s16 slot = a->unkDD2;

        if (slot < 0) {
            return 0;
        }
        e = &D_00476DD0[slot];
    } else {
        e = func_00651300(a->unkDD2);
        if (e == NULL) {
            return 0;
        }
    }
    if (r->equal != 0) {
        return r->value == e->unk54B;
    }
    return r->value != e->unk54B;
}

/* Script condition: compares the record's value with the first byte of the table entry for the actor's link slot at
   0xDD2; fails for the other pool (0xDD7 not negative) and for no slot. */
s32 func_005CB9C0(CondRecord *r, ActorD *a) {
    s16 slot;

    if (a->unkDD7 >= 0) {
        return 0;
    }
    slot = a->unkDD2;
    if (slot < 0) {
        return 0;
    }
    if (r->invert == 0) {
        return r->value == D_47C8E0[slot * 0x1100];
    }
    if (r->invert == 1) {
        return r->value != D_47C8E0[slot * 0x1100];
    }
    return 0;
}

/* The same condition as func_005CB9C0, for the second kind of script record. */
s32 func_005CBA60(CondRecord *r, ActorD *a) {
    s16 slot;

    if (a->unkDD7 >= 0) {
        return 0;
    }
    slot = a->unkDD2;
    if (slot < 0) {
        return 0;
    }
    if (r->invert == 0) {
        return r->value == D_47C8E0[slot * 0x1100];
    }
    if (r->invert == 1) {
        return r->value != D_47C8E0[slot * 0x1100];
    }
    return 0;
}

/* Step handler: runs the actor's per-step function (second action byte) from the table, and ends the actor (action 5,
   step 6) when its model id differs from the one stored for its character. */
void func_005D6D30(ActorD *a) {
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE7 = 0xFF;
    }
    D_0071C450[a->act[1]](a);
    if (a->unk1E2 != D_0071A052[a->unkBB0 * 0x60]) {
        a->visible = 0;
        a->act[0] = 5;
        a->act[1] = 6;
        a->act[3] = 0;
        a->act[2] = 0;
    }
}

/* The same step handler for the kind that also sets flags 0x301 and 0x1 on its first step. */
void func_005D7BF0(ActorD *a) {
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x301;
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE7 = 0xFF;
        a->unk115 |= 1;
    }
    D_249AD8[a->act[1]](a);
    if (a->unk1E2 != D_0071A052[a->unkBB0 * 0x60]) {
        a->visible = 0;
        a->act[0] = 5;
        a->act[1] = 6;
        a->act[3] = 0;
        a->act[2] = 0;
    }
}

/* The same step handler for the kind that marks its character's entry (flag 0x10) and passes the character to the step
   function. */
void func_005D79A0(ActorD *a) {
    s32 id = a->unkBB0;

    D_0071A075[id * 0x60] |= 0x10;
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE7 = 0xFF;
        a->unk115 |= 1;
    }
    D_249AD0[a->act[1]](a, id);
    if (a->unk1E2 != D_0071A052[a->unkBB0 * 0x60]) {
        a->visible = 0;
        a->act[0] = 5;
        a->act[1] = 6;
        a->act[3] = 0;
        a->act[2] = 0;
    }
}

/* Picks the actor's next step from its byte 4: 0 chooses step 9 or 2 at random, 4, 2 and 3 run their own start
   functions, anything else starts step 1. */
void func_005D8C20(ActorD *a) {
    switch (a->unk4) {
    case 0:
        if (func_001ADEF0(1) & 1) {
            func_005D9860(a, 1, 9);
        } else {
            func_005D9860(a, 1, 2);
        }
        break;
    case 4:
        func_005D9440(a);
        break;
    case 2:
        func_005D9490(a);
        break;
    case 3:
        func_005D95D0(a);
        break;
    default:
        func_005D9860(a, 1, 1);
        break;
    }
}

/* Sets player flag 0x2B while the actor is below 4500 on the Z axis. Step 0 starts motion 0 and activates the track
   banks; step 1 starts action 1, step 0xB unless bit 0x40000000 of D_0048FFF8 is set, and advances the tracks. */
void func_005D6240(ActorD *a) {
    if (a->pos[2] < 4500) {
        PlayerFlag_Put(0x2B, 1, 0);
    } else {
        PlayerFlag_Put(0x2B, 0, 0);
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_005D9DB0(a, 0, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (!(D_0048FFF8[0] & 0x40000000)) {
            func_005D9860(a, 1, 0xB);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Starts motion `motion` with a 40 frame blend (16 times D_24B1D0 for motion 0x10) unless it is already playing, in
   which case it only advances the animation tracks. */
void func_005D9DB0(ActorD *a, s32 motion, f32 start) {
    f32 blend = 40.0f;

    if (a->unk520 != motion) {
        if (motion == 0x10) {
            blend = 16.0f * D_24B1D0;
        }
        func_0057CC60(a, motion, start, blend);
        return;
    }
    tick_actor_animation_tracks_candidate(a, 1.0f);
}

/* Chooses the actor's next idle step: after step 4 of action 1 it goes to step 5, otherwise to step 0 (7 times in 10)
   or step 1, and step 0 straight after step 1 waits 10 frames first. */
void func_005DDF60(ActorD *a) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = 1;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->unkBFC == 1 && a->unkBFD == 4) {
        a->act[1] = 5;
        a->act[3] = 0;
    } else if ((u16)((s32)func_001ADEF0(1) % 10) < 7) {
        a->act[1] = 0;
        if (a->unkBFC == 1 && a->unkBFD == 1) {
            a->act[2] = 10;
        }
    } else {
        a->act[1] = 1;
    }
    clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(a);
    a->unkC54 = 1;
}

/* Advances the animation tracks and counts down the actor's timer at 0xE; at zero it moves to action 4, step 4 or 5
   by the flag of its character's entry. */
void func_005E6CB0(ActorD *a) {
    s16 left;

    tick_actor_animation_tracks_candidate(a, 1.0f);
    left = a->unkE - 1;
    a->unkE = left;
    if (left <= 0) {
        if (D_0071A074[a->unkBB0 * 0x60] == 1) {
            func_005E90D0(a, 4, 4);
        } else {
            func_005E90D0(a, 4, 5);
        }
    }
}

/* Applies each of the work area's two angle blocks to the actor's model nodes, and clears both unless the actor's
   byte at 0x174 is 1. */
void func_005F19D0(ActorD *a) {
    if (D_24B10C->blk[0].angle[0] != 0) {
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(a, D_24B10C->blk[0].mode,
                                                                            D_24B10C->blk[0].angle);
    }
    if (D_24B10C->blk[1].angle[0] != 0) {
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(a, D_24B10C->blk[1].mode,
                                                                            D_24B10C->blk[1].angle);
    }
    if (a->unk174 != 1) {
        D_24B10C->blk[0].angle[0] = 0;
        D_24B10C->blk[1].angle[0] = 0;
    }
}

/* Moves the first angle of each block back toward zero by 0x200 a step, stopping at zero. The actor argument is not
   used. */
void func_005F1D50(ActorD *a) {
    s16 v = D_24B10C->blk[0].angle[0];

    if (v > 0) {
        D_24B10C->blk[0].angle[0] = v - 0x200;
        if (D_24B10C->blk[0].angle[0] < 0) {
            D_24B10C->blk[0].angle[0] = 0;
        }
    } else if (v < 0) {
        D_24B10C->blk[0].angle[0] = v + 0x200;
        if (D_24B10C->blk[0].angle[0] > 0) {
            D_24B10C->blk[0].angle[0] = 0;
        }
    }
    v = D_24B10C->blk[1].angle[0];
    if (v > 0) {
        D_24B10C->blk[1].angle[0] = v - 0x200;
        if (D_24B10C->blk[1].angle[0] < 0) {
            D_24B10C->blk[1].angle[0] = 0;
        }
    } else if (v < 0) {
        D_24B10C->blk[1].angle[0] = v + 0x200;
        if (D_24B10C->blk[1].angle[0] > 0) {
            D_24B10C->blk[1].angle[0] = 0;
        }
    }
}

/* Runs func_0063A470 against every actor of another kind and every linked actor of the list, and returns the last
   non-zero result. */
s32 func_0063A6B0(ActorD *a, s32 x, f32 range) {
    f32 r = range;
    s32 result = 0;
    u32 i;

    for (i = 0; i < D_24AFCC; i++) {
        ActorD *e = &D_00476DD0[i];

        if (a->kind != e->kind) {
            s32 hit = func_0063A470(a, e, &r, x);

            if (hit != 0) {
                result = hit;
            }
        }
    }
    return result;
}

/* Step handler: sets the actor's status flags, clears them on its first step and runs the per-step function from the
   table (second action byte); on the first step it also hands control back to the local player. */
void func_006173E0(ActorD *a) {
    a->unkBB8.word |= 0x04000000;
    a->unkBE8 = 0;
    a->unkBB8.word |= 0x400;
    a->unkBB8.word |= 0x8000;
    a->unk546 |= 0x4000;
    if (a->act[2] == 0) {
        a->unkBBC.word |= 0x400000;
        a->unk115 |= 1;
        a->unk544 &= ~1;
        a->unkBA8 = 0;
        if (is_locally_controlled_actor_candidate(a) == 1) {
            a->unkFBA = 0;
            a->unkFB8 = 0;
        }
    }
    D_0071EA20[a->act[1]](a);
}

/* For an actor with a link target: step 0 starts motion 0x1A and turns the actor to the target's back angle, step 1
   advances the tracks and makes the terminal transition once they report progress. */
void func_005DCBF0(ActorD *a) {
    LinkTarget *target = a->unk11C;

    if (target != NULL) {
        switch (a->act[2]) {
        case 0:
            a->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(a, 0x1A, 0.0f);
            a->rot[1] = Thing_GetPlayerBackAngle(a, target->kind);
            return;
        case 1:
            if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
                select_health_and_runtime_slot_flag_terminal_transition_candidate(a);
            }
            break;
        }
    }
}

/* Enters action 3 and picks its step from the actor's byte at 0x140 (steps 0 to 2, or 3 and 7 when byte 0xBBD is set);
   step 2 also marks byte 0xBBB by byte 0xB37. Returns 1 for step 2. */
s32 func_005F01B0(ActorD *a) {
    s32 ret = 0;

    a->act[0] = 3;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->unkBBC.byte[1] != 0) {
        if (a->unk140 >= 2) {
            a->act[1] = 7;
        } else {
            a->act[1] = 3;
        }
    } else {
        switch (a->unk140) {
        case 0:
            a->act[1] = 0;
            break;
        case 1:
            a->act[1] = 1;
            break;
        case 2:
            a->act[1] = 2;
            if (a->unkB37 == 0) {
                a->unkBB8.byte[3] = 2;
            } else {
                a->unkBB8.byte[3] = 1;
            }
            ret = 1;
            break;
        }
    }
    return ret;
}
