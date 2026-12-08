#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"
#include "vu0.h"
#include "object.h"

/* A row of the animation speed table at D_006F4DC0, 12 bytes per entry. */
typedef struct {
    f32 speed; /* 0x00 */
    u8 pad4[8];
} SpeedRow;

/* A row of the 0x60 byte player table at D_0071A04C. */
typedef struct {
    s16 unk0; /* 0x00 */
    u8 pad2[0x5E];
} HitRow;

/* One byte of a 0x60 byte row of the player table. */
typedef struct {
    u8 val; /* 0x00 */
    u8 pad1[0x5F];
} ByteRow;

/* One halfword of a 0x60 byte row of the player table. */
typedef struct {
    s16 val; /* 0x00 */
    u8 pad2[0x5E];
} HalfRow;

extern SpeedRow D_006F4DC0[];
extern u8 D_24B1D0;
extern s8 D_24B2CC;
extern s8 D_24B2F4;
extern void *D_24B17C;
extern u8 D_0023ACD8[8];
extern u8 D_0023ACE0[8];
extern s16 D_24B188;
extern HitRow D_0071A04C[];
extern f32 D_007201F8[];
extern f32 D_00720200[];
extern ByteRow D_0071A054[];
extern ByteRow D_0071A071[];
extern ByteRow D_0071A073[];
extern HalfRow D_0071A06E[];
void activate_actor_animation_track_banks(ActorF2 *a);
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void func_00658C20(ActorF2 *a);
void func_00659EA0(ActorF2 *a, s32 motion, f32 start);
void func_006F1F50(ActorF2 *a, s32 x);
void func_006F1CB0(ActorF2 *a, s32 x, s32 y);
void func_00654000(ActorF2 *a);
s8 func_00654140(ActorF2 *a);
void func_0065AA20(void);
void func_00701F10(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_00701FE0(ActorF2 *a);
void func_00708360(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_00708430(ActorF2 *a);
void *Thing_GetHeldObject(ActorF2 *a);
void func_00659BF0(ActorF2 *a);
void func_00658760(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_00658520(ActorF2 *a);
void clear_active_byte_zero_for_both_actor_animation_track_banks(ActorF2 *a);
void Player_CountHit(void *p);
s32 resolve_interaction_pose_through_two_id_banks_candidate(s32 id, ActorF2 *a, void *pos, void *yaw, s32 z);
u8 func_00702680(ActorF2 *a, f32 range);
u8 func_00708B20(ActorF2 *a, f32 range);
void func_00701590(ActorF2 *a, s32 node, s32 slot);
void func_00701600(ActorF2 *a, f32 *pos, s32 x);
void func_00707740(ActorF2 *a, s32 node, s32 slot);
void func_00707800(ActorF2 *a, f32 *pos, s32 x);
void func_006F7500(ActorF2 *a, s32 motion, f32 start);
void func_006F7030(ActorF2 *a, s32 act, s32 step);
void attach_contact_descriptor_from_three_banks_to_owner_packet(ActorF2 *a, s32 id, s32 kind);
u8 func_0065AB10(ActorF2 *a, s32 x);
void func_00679370(ActorF2 *a, s32 motion, s32 mode);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(ActorF2 *a, s32 x);
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(ActorF2 *a);
s32 Thing_PickTarget(ActorF2 *a, s32 range);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void func_006F6E50(ActorF2 *a);
void func_006F6CE0(ActorF2 *a);
s32 func_006D57E0();
s32 func_00708D00();
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);

/* Action handler: step 0 starts a motion, step 1 keeps the actor's x position at or below 11488 and plays its animation at the speed from table D_006F4DC0. */
void func_006561C0(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_00659EA0(a, 5, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1: {
        f32 limit = 11488;

        if (limit - a->pos[0] < 50.0f) {
            func_00658C20(a);
        } else if (!(a->pos[0] <= limit)) {
            a->pos[0] = limit;
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[((ActorAltF2 *)a)->unkBB9].speed);
        break;
    }
    }
}

/* Action handler: step 0 starts the animation, step 1 plays it until frame 16 and step 2 lowers the actor by 5 a frame until it reaches the height stored at 0x170. */
void func_006F1910(ActorF2 *a) {
    f32 y;
    f32 lim;

    a->unk32 = 0xFF;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk115 |= 1;
        func_006F1F50(a, 1);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (!(a->unk1E4 < 16.0f)) {
            a->act[2]++;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        lim = a->unk170;
        y = a->pos[1] - 5.0f;
        a->pos[1] = y;
        if (y <= lim) {
            a->pos[1] = a->unk170;
            func_006F1CB0(a, 4, 1);
        }
        break;
    }
}

/* Action handler: step 0 starts motion 0x1F, step 1 plays the animation until frame 100 and starts motion 1, step 2 sets the timer at 0xD26 once func_00654140 reports done. */
void func_00656EC0(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_00659EA0(a, 0x1F, 0.0f);
        func_00654000(a);
        func_0065AA20();
        break;
    case 1:
        if (!(a->unk1E4 < 100.0f)) {
            a->act[2]++;
            func_00659EA0(a, 1, 30.0f);
            activate_actor_animation_track_banks(a);
        } else {
            tick_actor_animation_tracks_candidate(a, 1.0f);
        }
        break;
    case 2:
        if (func_00654140(a) == 0) {
            ((ActorAltF2 *)a)->unkD26 = 360 / D_24B1D0;
            func_00658C20(a);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Action handler: step 0 starts the actor's motion, step 1 counts down the timer at 0xE while it plays, step 2 waits for the animation to end and then calls func_00701FE0. */
void func_006FF110(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        func_00701F10(a, a->act[1], 0, 0.0f, 20.0f);
        a->unkC54 = 0x3D;
        break;
    case 0:
        a->act[2] = 1;
        func_00701F10(a, a->act[1], 0, 0.0f, 20.0f);
        break;
    case 1:
        D_24B2CC = tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            if (D_24B2CC != 0) {
                func_00701FE0(a);
            } else {
                a->act[2]++;
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0) {
            func_00701FE0(a);
        }
        break;
    }
}

/* Action handler for the other actor kind with the same steps as func_006FF110, using func_00708360 and func_00708430. */
void func_00704F40(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        func_00708360(a, a->act[1], 0, 0.0f, 20.0f);
        a->unkC54 = 0x3D;
        break;
    case 0:
        a->act[2] = 1;
        func_00708360(a, a->act[1], 0, 0.0f, 20.0f);
        break;
    case 1:
        D_24B2F4 = tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            if (D_24B2F4 != 0) {
                func_00708430(a);
            } else {
                a->act[2]++;
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0) {
            func_00708430(a);
        }
        break;
    }
}

/* Action handler: step 0 picks the held object and starts the motion for the actor's side from the table at D_0023ACD8 or D_0023ACE0, step 1 waits for the animation to end and then calls func_00658520. */
void func_00668430(ActorF2 *a) {
    s32 motion;

    switch (a->act[2]) {
    case 0xFF:
        ((ActorAltF2 *)a)->unkD3F++;
        ((ActorAltF2 *)a)->unkD3F &= 7;
        a->unkC54 = 0x11;
    case 0:
        D_24B17C = Thing_GetHeldObject(a);
        a->unk11C = (s32)D_24B17C;
        func_00659BF0(a);
        a->act[2] = 1;
        if (a->unkB37 == 1) {
            motion = D_0023ACD8[((ActorAltF2 *)a)->unkD3F];
        } else {
            motion = D_0023ACE0[((ActorAltF2 *)a)->unkD3F];
        }
        func_00658760(a, motion, 0, 0.0f, 0.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_00658520(a);
        }
        break;
    }
}

/* Action handler: step 0 starts motion 0x13 and clears the actor's hit and layer marks, other steps plays the animation with bits 0 and 2 of the flags at 0x546 set. */
void func_006690D0(ActorF2 *a) {
    switch (a->act[2]) {
    case 0xFF:
        a->unkC54 = 0x46;
    case 0:
        func_00659BF0(a);
        Player_CountHit(D_24B17C);
        a->act[2] = 1;
        a->unkC57 = 0;
        a->unk540 = -1;
        D_0071A04C[a->unkBB0].unk0 = -1;
        D_24B188 = 0;
        while (D_24B188 < ((u8 *)a->unk51C)[1]) {
            *((u8 *)a + (D_24B188 << 5) + 0x1FF) = 0;
            D_24B188++;
        }
        func_00658760(a, 0x13, 0, 0.0f, 7.0f);
        break;
    default:
        a->unk546 |= 5;
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Action handler: step 0 finds the interaction pose, picks the next action from the pose group and the distance test, then starts motion 5 or the table animation. */
void func_007001B0(ActorF2 *a) {
    u8 base;

    switch (a->act[2]) {
    case 0xFF:
        a->unkC54 = 0x47;
    case 0:
        a->unkD6E = 0;
        if (resolve_interaction_pose_through_two_id_banks_candidate(a->unkAD0, a, a->unkD20, &a->unkAC8, 0) != 0) {
            if (a->unkAD0 >= 0x10) {
                base = 3;
            } else {
                base = 0;
            }
            if (func_00702680(a, 40.0f) == 0) {
                a->act[1] = base + 2;
            } else {
                a->act[1] = base + 1;
            }
            a->act[2] = 0;
            a->act[3] = 0;
            if (a->unk1F2 == 0x6E || a->unk1F2 == 0x6F) {
                tick_actor_animation_tracks_candidate(a, 1.0f);
            } else {
                func_00701F10(a, 5, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* Action handler like func_00668430 that also clears the layer marks and picks motion 0xF or 0x10 by the actor's side. */
void func_00668540(ActorF2 *a) {
    switch (a->act[2]) {
    case 0xFF:
        a->unkC54 = 0x11;
    case 0:
        D_24B17C = Thing_GetHeldObject(a);
        a->unk11C = (s32)D_24B17C;
        func_00659BF0(a);
        a->act[2] = 1;
        D_24B188 = 0;
        while (D_24B188 < ((u8 *)a->unk51C)[1]) {
            *((u8 *)a + (D_24B188 << 5) + 0x1FF) = 0;
            D_24B188++;
        }
        if (a->unkB37 == 1) {
            func_00658760(a, 0xF, 0, 0.0f, 0.0f);
        } else {
            func_00658760(a, 0x10, 0, 0.0f, 0.0f);
        }
        clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_00658520(a);
        }
        break;
    }
}

/* Action handler like func_007001B0 for another actor kind that also clears the counter at 0xD66 and starts motion 3. */
void func_00706010(ActorF2 *a) {
    u8 base;

    switch (a->act[2]) {
    case 0xFF:
        a->unkC54 = 0x47;
    case 0:
        a->unkD6E = 0;
        a->unkD66 = 0;
        if (resolve_interaction_pose_through_two_id_banks_candidate(a->unkAD0, a, a->unkD20, &a->unkAC8, 0) != 0) {
            if (a->unkAD0 >= 0x10) {
                base = 3;
            } else {
                base = 0;
            }
            if (func_00708B20(a, 40.0f) == 0) {
                a->act[1] = base + 2;
            } else {
                a->act[1] = base + 1;
            }
            a->act[2] = 0;
            a->act[3] = 0;
            if (a->unk1F2 == 0x6E) {
                tick_actor_animation_tracks_candidate(a, D_006F4DC0[((ActorAltF2 *)a)->unkBB9].speed);
            } else {
                func_00708360(a, 3, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* Action handler: step 0 sets the timer at 0xE from D_24B1D0 and starts motion 5, step 1 plays the animation and, when the timer ends, switches to action 9 and updates the position. */
void func_00701450(ActorF2 *a) {
    s16 left;

    a->unk546 = 0xB;
    a->unk32 = 0xFF;
    a->unkCB0 |= 1;
    switch (a->act[2]) {
    case 0xFF:
        a->unkC54 = 0x3C;
    case 0:
        a->act[2] = 1;
        a->unkE = 0xB4 / D_24B1D0;
        if (a->unk1F2 != 0x64) {
            func_00701F10(a, 5, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[((ActorAltF2 *)a)->unkBB9].speed);
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            a->act[0] = 9;
            a->act[1] = 0;
            a->act[2] = 0;
            a->act[3] = 0;
            a->visible = 0;
            a->unk32 = 0xFF;
            func_00701590(a, ((ActorAltF2 *)a)->unk1E2, a->unkAD0);
            a->unkC54 = 0x48;
        }
        break;
    }
    func_00701600(a, a->unkD20, ((ActorAltF2 *)a)->unkAC8);
}

/* Action handler like func_00701450 for another actor kind, using func_00708360, func_00707740 and func_00707800. */
void func_00707600(ActorF2 *a) {
    s16 left;

    a->unk546 = 0xF;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    switch (a->act[2]) {
    case 0xFF:
        a->unkC54 = 0x3C;
    case 0:
        a->act[2] = 1;
        a->unkE = 0xB4 / D_24B1D0;
        if (a->unk1F2 != 0x64) {
            func_00708360(a, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[((ActorAltF2 *)a)->unkBB9].speed);
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            a->act[0] = 9;
            a->act[1] = 0;
            a->act[2] = 0;
            a->act[3] = 0;
            a->visible = 0;
            a->unk32 = 0xFF;
            func_00707740(a, ((ActorAltF2 *)a)->unk1E2, a->unkAD0);
            a->unkC54 = 0x48;
        }
        break;
    }
    func_00707800(a, a->unkD20, ((ActorAltF2 *)a)->unkAC8);
}

/* Action handler with four steps that play motions 0x18, 0x14 and 0x16 in turn and finish with motion 7. */
void func_006F5B10(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_006F7500(a, 0x18, 0.0f);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            func_006F7500(a, 0x14, 0.0f);
        }
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            func_006F7500(a, 0x16, 0.0f);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_006F7500(a, 7, 20.0f);
            activate_actor_animation_track_banks(a);
            func_006F7030(a, 1, 8);
        }
        break;
    }
}

/* Action handler: step 0 starts motion 3 or 4 by the actor's action and attaches a contact descriptor, step 1 plays the animation and then keeps the actor's z position inside the limits D_007201F8 and D_00720200. */
void func_00656080(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk115 &= 0xFE;
        if (a->act[1] == 0xB) {
            func_00659EA0(a, 3, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(a, 0xBF, 1);
        } else {
            func_00659EA0(a, 4, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(a, 0xC0, 1);
        }
        ((ActorAltF2 *)a)->unkBBB = a->act[3];
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            ((ActorAltF2 *)a)->unkBBB = func_0065AB10(a, 0);
            ((ActorAltF2 *)a)->unkD28 = 0xB4 / D_24B1D0;
            func_00658C20(a);
        } else {
            if (a->pos[2] < D_007201F8[0]) {
                a->pos[2] = D_007201F8[0];
            }
            if (!(a->pos[2] <= D_00720200[0])) {
                a->pos[2] = D_00720200[0];
            }
        }
        break;
    }
}

/* Action handler: step 0 copies the player row's values and starts a 10 frame wait, step 1 counts it down and then switches to action 7 step 4. */
void func_00684530(ActorF2 *a) {
    s16 left;

    a->unk546 = 5;
    a->unkBBD = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        ((ActorAltF2 *)a)->unkBBB = 0;
        a->visible = 0;
        D_0071A054[a->unkBB0].val = D_0071A073[a->unkBB0].val;
        D_0071A06E[a->unkBB0].val = D_0071A071[a->unkBB0].val % 8;
        a->unkE = 10;
        func_00679370(a, 0, 0);
        activate_actor_animation_track_banks(a);
        clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1);
        reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(a);
        break;
    case 1:
        a->visible = 0;
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            a->act[0] = 7;
            a->act[1] = 4;
            a->act[2] = 0;
            a->act[3] = 0;
        }
        break;
    }
}

/* Action handler like func_006690D0 that also copies the actor's side to 0xD32 and starts motion 0x20 or 0x21. */
void func_00668F80(ActorF2 *a) {
    switch (a->act[2]) {
    case 0xFF:
        a->unkC54 = 0x46;
    case 0:
        func_00659BF0(a);
        Player_CountHit(D_24B17C);
        a->act[2] = 1;
        a->unkC57 = 0;
        a->unk540 = -1;
        D_0071A04C[a->unkBB0].unk0 = -1;
        D_24B188 = 0;
        while (D_24B188 < ((u8 *)a->unk51C)[1]) {
            *((u8 *)a + (D_24B188 << 5) + 0x1FF) = 0;
            D_24B188++;
        }
        a->unkD32 = a->unkB37;
        if (a->unkB37 == 1) {
            func_00658760(a, 0x20, 0, 0.0f, 0.0f);
        } else {
            func_00658760(a, 0x21, 0, 0.0f, 0.0f);
        }
        clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        break;
    case 1:
        a->unk546 |= 5;
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Action handler for an idle actor: step 0 starts motion 2, step 1 waits for a target within range 250 and then sets a random delay, step 2 counts the delay down. */
void func_006F3350(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_006F7500(a, 2, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (a->unk12 != 0) {
            func_006F6E50(a);
            break;
        }
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
            func_006F6CE0(a);
            break;
        }
        if (Thing_PickTarget(a, 0xFA) != 0) {
            a->act[2]++;
            a->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(a->unkCA2);
        }
        break;
    case 2:
        if (a->unk12 != 0) {
            func_006F6E50(a);
        } else {
            left = a->unkC - 1;
            a->unkC = left;
            if (left < 0) {
                if (Thing_PickTarget(a, 0xFA) != 0) {
                    func_006F6E50(a);
                } else {
                    a->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Action handler like func_006F3350 with motion 3. */
void func_006F34A0(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_006F7500(a, 3, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (a->unk12 != 0) {
            func_006F6E50(a);
            break;
        }
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
            func_006F6CE0(a);
            break;
        }
        if (Thing_PickTarget(a, 0xFA) != 0) {
            a->act[2]++;
            a->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(a->unkCA2);
        }
        break;
    case 2:
        if (a->unk12 != 0) {
            func_006F6E50(a);
        } else {
            left = a->unkC - 1;
            a->unkC = left;
            if (left < 0) {
                if (Thing_PickTarget(a, 0xFA) != 0) {
                    func_006F6E50(a);
                } else {
                    a->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Action handler like func_006F3350 with motion 4. */
void func_006F3600(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_006F7500(a, 4, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (a->unk12 != 0) {
            func_006F6E50(a);
            break;
        }
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
            func_006F6CE0(a);
            break;
        }
        if (Thing_PickTarget(a, 0xFA) != 0) {
            a->act[2]++;
            a->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(a->unkCA2);
        }
        break;
    case 2:
        if (a->unk12 != 0) {
            func_006F6E50(a);
        } else {
            left = a->unkC - 1;
            a->unkC = left;
            if (left < 0) {
                if (Thing_PickTarget(a, 0xFA) != 0) {
                    func_006F6E50(a);
                } else {
                    a->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Measures the distance and heading from the actor to its target when func_006D57E0 allows it; returns 1 when the target is within 500 and sets byte 0xCE2 to 0 up to 200 and 1 beyond. */
s32 func_006D5740(ActorF2 *a) {
    f32 len;

    if (func_006D57E0() != 0) {
        func_00340560(a->unkCC8, a->unkCBC, a->pos);
        len = flvecCalcLength(a->unkCC8);
        a->unkCD8 = a->unkCD6 - a->rot[1];
        if (!(len < 500.0f)) {
            return 0;
        }
        if (len <= 200.0f) {
            a->unkCE2 = 0;
        } else {
            a->unkCE2 = 1;
        }
        return 1;
    }
    return 0;
}

/* Same distance and heading measurement as func_006D5740, gated by func_00708D00. */
s32 func_00708C60(ActorF2 *a) {
    f32 len;

    if (func_00708D00() != 0) {
        func_00340560(a->unkCC8, a->unkCBC, a->pos);
        len = flvecCalcLength(a->unkCC8);
        a->unkCD8 = a->unkCD6 - a->rot[1];
        if (!(len < 500.0f)) {
            return 0;
        }
        if (len <= 200.0f) {
            a->unkCE2 = 0;
        } else {
            a->unkCE2 = 1;
        }
        return 1;
    }
    return 0;
}

/* Moves the actor by its velocity at 0x4E4 turned through its rotation and scale and multiplied by the factor at 0xF0. */
void func_006F76F0(ActorF2 *a) {
    f32 v[4];
    f32 m[16];
    f32 s[16];

    flmatInit(m);
    func_00340310(0, a->rot[1], 0, (Mat44 *)m);
    if (!(a->unk546 & 8)) {
        flmatMakeScale(a->unkB4, 1.0f, a->unkBC, s);
        flmatMul2(m, s);
    }
    a->unk546 &= ~8;
    flvecApplyMat33(v, a->unk4E4, m);
    v[0] *= a->unkF0;
    v[1] *= a->unkF0;
    v[2] *= a->unkF0;
    a->pos[0] += v[0];
    a->pos[1] += v[1];
    a->pos[2] += v[2];
}
