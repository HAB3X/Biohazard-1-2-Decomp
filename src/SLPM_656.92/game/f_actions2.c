#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

/* A 0x60 byte row of the route record table at D_0071A030. */
typedef struct {
    u8 pad0[0x60];
} Row60;

extern Row60 D_0071A030[];
extern u8 D_00476DD0[];
extern u8 D_24B1D0;
extern ActorF2 *D_24B2C4;
extern s16 D_24B2D0;
extern s16 D_0071A004[];
extern s16 D_0071A006[];
extern s16 D_0071A008[];
extern s16 D_0071A00C[];
extern s16 D_0071A00E[];
extern u8 D_0071A000[];
extern u8 D_00760610[];
extern u8 D_00760612[];
extern u8 D_00760613[];
extern u8 D_00760614[];
extern u8 D_00760615[];
extern u8 D_00760616[];
extern u8 D_00760617[];
extern u8 D_00760618[];
extern u8 D_00760619[];
extern void (*jtbl_0073E090[])(ActorF2 *);
extern s16 D_24A2F8[4];
extern void (*D_0074FF70[])(ActorF2 *);
extern void (*D_00740DD0[])(ActorF2 *);
extern void (*D_00726B80[])(ActorF2 *);
extern u8 D_0071A074[];
extern Vec3 D_0074E9C8;
void *lookup_record_route_sequence_for_type_bank_and_selector_candidate(void *rec);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, void *seq);
void sample_first_route_point_with_unrestricted_following_node_candidate(Vec3 *out, s32 node, s32 scen);
u16 func_001ADEF0(s32 n);
void update_actor_record_position_from_resolved_interaction_descriptor_candidate(ActorF2 *a, void *b, s32 c, s16 d);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 state, s32 x);
s8 gate_related_actor_admission_by_room_owner_authority_candidate(ActorF2 *a, void *p, s32 x, s32 y, f32 range);
void func_006F04C0(ActorF2 *a, s16 *p);
/* match: reads the divisor first, as the original does */
static inline s16 S16Val(s16 v) {
    return v;
}
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_00659EA0(ActorF2 *a, s32 motion, f32 start);
void activate_actor_animation_track_banks(ActorF2 *a);
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void func_0070E6D0(ActorF2 *a, s32 x, s32 y);
s32 func_0070E890(ActorF2 *a, f32 speed);
void func_00701F10(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_006F7500(ActorF2 *a, s32 motion, f32 start);
s32 func_006D4BB0(ActorF2 *a);
s32 Thing_PickTarget(ActorF2 *a, s32 range);
s32 func_006FEF60(ActorF2 *a, s32 x, f32 y);
s32 func_00702300(ActorF2 *a);
void func_00702220(ActorF2 *a);
void func_006BBB60(ActorF2 *a, s32 x, s32 y);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
void func_00658760(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_0069F480(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_00708360(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_006D36F0(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4300(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_006F7030(ActorF2 *a, s32 act, s32 step);
void func_006F1F50(ActorF2 *a, s32 x);
void func_006F1C10(ActorF2 *a, s32 slot, Vec3 *pos);

/* Takes the first route point of a node for the actor, advances its record's route cursor, writes a random descriptor index 0 to 7 to the actor's record and enters state 7. */
void func_00687650(ActorF2 *a, s8 node, void *rec) {
    void *seq;
    Vec3 pt;

    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(&D_0071A030[a->unkBB0]);
    if (seq != NULL) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(&D_0071A030[a->unkBB0], seq);
    }
    sample_first_route_point_with_unrestricted_following_node_candidate(&pt, node, (s8)((ActorAltF2 *)a)->unk1E2);
    update_actor_record_position_from_resolved_interaction_descriptor_candidate(a, rec, 0x23, (s16)(func_001ADEF0(1) & 7));
    save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 7, 2);
}

/* Copies the player's position to 0xC60, then returns the index of the first of four room records that admits the actor at range 500, or -1; the actor's angle is flipped by 0x8000 while it searches. */
s8 func_007024A0(ActorF2 *a) {
    u8 *p = D_00476DD0;

    a->rot[1] ^= -0x8000;
    *(Vec3 *)a->unkC60 = *(Vec3 *)D_24B2C4->pos;
    for (D_24B2D0 = 0; D_24B2D0 < 4; D_24B2D0++) {
        if (gate_related_actor_admission_by_room_owner_authority_candidate(a, p, 0x1554, 0xE, 500.0f)) {
            a->rot[1] ^= -0x8000;
            return D_24B2D0;
        }
        p += 0x1100;
    }
    a->rot[1] ^= -0x8000;
    return -1;
}

/* Copies the actor's position, rotation and four kind bytes into a network record and the shared words, then calls func_006F04C0. */
void func_006EF970(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_00760616[0] = a->act[0];
    D_00760617[0] = a->act[1];
    D_00760618[0] = a->act[3];
    D_00760618[0] = a->unkD8B;
    D_00760619[0] = a->unkC43;
    func_006F04C0(a, D_0071A00E);
}

/* Copies the actor's position, rotation, 0x540 value and five kind bytes into a network record and the shared words. */
void func_006EB460(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    rec->unk1C = a->unk540;
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_0071A00E[0] = a->unk540;
    ((s16 *)D_00760610)[0] = a->unkCFC;
    D_00760612[0] = a->unk148;
    D_00760613[0] = a->unk149;
    D_00760614[0] = a->unk14A;
    D_00760615[0] = a->unk14B;
    D_00760616[0] = a->unk141;
}

/* Copies the actor's position, rotation, its four action bytes and four more kind bytes into a network record and the shared words. */
void func_006EEDC0(ActorF2 *a, NetRecord *rec) {
    u16 i;

    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    for (i = 0; i < 4; i++) {
        D_0071A000[i + 0xE] = a->act[i];
    }
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_00760612[0] = a->unkCB7;
    D_00760613[0] = a->unkCB6;
    D_00760614[0] = a->unkBC7;
    D_00760615[0] = a->unkBC6;
}

/* Action handler: step 0 starts a motion and divides the stored step by 10 frames, step 1 moves the actor along it each frame and then restores the saved position, rotation and action. */
void func_006562A0(ActorF2 *a) {
    s16 n;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 10;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        func_00659EA0(a, 2, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Action handler like func_006562A0 over 20 frames with the motion routines func_0070E6D0 and func_0070E890. */
void func_0070C5C0(ActorF2 *a) {
    s16 n;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        func_0070E6D0(a, 0, 0);
        break;
    case 1:
        func_0070E890(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Action handler like func_006562A0 over 10 frames that starts motion 5 through func_00701F10. */
void func_007027C0(ActorF2 *a) {
    s16 n;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 10;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        func_00701F10(a, 5, 0, 0.0f, 10.0f);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Action handler like func_006562A0 over 20 frames that starts motion 7 through func_006F7500. */
void func_006F4B70(ActorF2 *a) {
    s16 n;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        func_006F7500(a, 7, 20.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Marks the actor's player row, drops its target when its 0x540 value is not positive and runs the handler for its current step. */
void func_006AE560(ActorF2 *a) {
    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    D_0071A075[a->unkBB0 * 0x60] |= 0x10;
    jtbl_0073E090[a->act[1]](a);
}

/* Returns 1 when func_006D4BB0 accepts the actor; otherwise puts it in action 5 with a random wait from D_24A2F8 and returns 0. */
s32 func_006D4B20(ActorF2 *a) {
    if ((u8)func_006D4BB0(a) == 0) {
        a->act[0] = 5;
        a->act[1] = 0;
        a->act[2] = 0;
        a->act[3] = 0;
        a->unkE = D_24A2F8[func_001ADEF0(1) & 3];
        a->unkE = a->unkE / D_24B1D0;
        return 0;
    }
    return 1;
}

/* Picks a target within range and switches to one of two actions by distance, or else runs the handler for the actor's current step. */
void func_006FF070(ActorF2 *a) {
    if (a->unkD6B == 0 && Thing_PickTarget(a, 0xFA) != 0) {
        if (func_006FEF60(a, 0x8000, 150.0f) != 0) {
            if (func_00702300(a) != 0) {
                return;
            }
        } else {
            func_00702220(a);
            return;
        }
    }
    D_0074FF70[a->act[1]](a);
}

/* Runs the handler for the actor's step, first switching to state 3 when steps 2 to 4 run and the target is not in state 0xB0. */
void func_006CB3E0(ActorF2 *a) {
    ActorF2 *target = a->target;

    a->unk546 = 0x2C;
    a->unkCB0 |= 0x2000;
    if (target->unk54B != 0xB0 && a->act[2] > 1 && a->act[2] < 5) {
        func_006BBB60(a, 3, 0);
        a->unkCB0 &= ~0x2000;
    }
    D_00740DD0[a->act[2]](a);
}

/* Same as func_006CB3E0 for another actor kind, switching to state 2 step 7. */
void func_0067B5E0(ActorF2 *a) {
    ActorF2 *target = a->target;

    a->unk546 = 0x2C;
    a->unkCB0 |= 0x2000;
    a->unkC9E = 1;
    if (target->unk54B != 0xB0 && a->act[2] > 1 && a->act[2] < 5) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 2, 7);
        a->unkCB0 &= ~0x2000;
    } else {
        D_00726B80[a->act[2]](a);
    }
}

/* Action handler like func_006562A0 over 20 frames that starts motion 2 or 3 by byte 0xCE2. */
void func_00679230(ActorF2 *a) {
    s16 n;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        if (a->unkCE2 != 0) {
            func_00678E60(a, 3, 0);
            activate_actor_animation_track_banks(a);
        } else {
            func_00678E60(a, 2, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Action handler like func_00679230 that starts the motion through func_00658760. */
void func_0066B4B0(ActorF2 *a) {
    s16 n;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        if (a->unkCE2 != 0) {
            func_00658760(a, 3, 0, 0.0f, 10.0f);
            activate_actor_animation_track_banks(a);
        } else {
            func_00658760(a, 2, 0, 0.0f, 10.0f);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Action handler like func_0066B4B0 that starts the motion through func_0069F480 without activating the tracks. */
void func_0069E300(ActorF2 *a) {
    s16 n;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        if (a->unkCE2 != 0) {
            func_0069F480(a, 3, 0, 0.0f, 10.0f);
        } else {
            func_0069F480(a, 2, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Action handler like func_006562A0 over 10 frames that starts motion 3 or 4 unless motion 0x6E or 0x6F already plays. */
void func_00708DA0(ActorF2 *a) {
    s16 n;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 10;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        switch (a->unk1F2) {
        case 0x6E:
        case 0x6F:
            tick_actor_animation_tracks_candidate(a, 1.0f);
            break;
        default:
            if (a->unkCE2 != 0) {
                func_00708360(a, 4, 0, 0.0f, 10.0f);
            } else {
                func_00708360(a, 3, 0, 0.0f, 10.0f);
            }
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Action handler like func_00679230 that also picks the motion routine by the u16 at 0xBD2. */
void func_006D5890(ActorF2 *a) {
    s16 n;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        if (a->unkCE2 != 0) {
            if (a->unkBD2 != 0) {
                func_006D36F0(a, 4, 0, 0.0f, 10.0f);
            } else {
                func_006C4300(a, 4, 0, 0.0f, 10.0f);
            }
            activate_actor_animation_track_banks(a);
        } else {
            if (a->unkBD2 != 0) {
                func_006D36F0(a, 3, 0, 0.0f, 10.0f);
            } else {
                func_006C4300(a, 3, 0, 0.0f, 10.0f);
            }
            activate_actor_animation_track_banks(a);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Action handler with four steps that play motions 0x11, 0x14 and 0x17 in turn and then switch to action 4 by the player row's flag. */
void func_006F6060(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_006F7500(a, 0x11, 0.0f);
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
            func_006F7500(a, 0x17, 0.0f);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (D_0071A074[a->unkBB0 * 0x60] == 1) {
                func_006F7030(a, 4, 1);
            } else {
                func_006F7030(a, 4, 0);
            }
        }
        break;
    }
}

/* Action handler with six steps: it fades byte 0xCE4 down by 8, then places the actor at the position in D_0074E9C8 and registers it. */
void func_006F1AA0(ActorF2 *a) {
    Vec3 pos;
    u8 val;
    s32 slot;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_006F1F50(a, 2);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
        }
        break;
    case 2:
        if (a->unkCE4 < 8) {
            a->act[2]++;
            a->unkCE4 = 0;
            a->visible = 0;
            a->unkCE4 = 0xFF;
        } else {
            a->unkCE4 -= 8;
        }
        val = a->unkCE4;
        a->unkCE6 = val;
        a->unkCE5 = val;
        a->unkCE7 = val;
        break;
    case 3:
        pos = D_0074E9C8;
        a->visible = 1;
        slot = a->unkBB0;
        D_0071A075[slot * 0x60] = 0;
        *(Vec3 *)a->pos = pos;
        a->unk540 = a->unk542;
        a->unk10 = 0;
        func_006F1C10(a, slot, &pos);
        break;
    case 5:
        a->act[2] = 3;
        a->visible = 0;
        func_006F1F50(a, 2);
        break;
    }
}
