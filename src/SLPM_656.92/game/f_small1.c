#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

extern u8 D_00476DD0[];
extern u8 D_47C804[];
extern u8 D_47C805[];
extern u8 D_47C806[];
extern u8 D_47C8E0[];
extern u8 D_003614F0[];
extern u8 D_00720BE4[];
extern u8 *D_24B228;
extern s32 D_00740AD0[];
extern void (*D_00726600[])(ActorF2 *);
extern void (*D_24A240[2])(ActorF2 *);
extern u8 D_0071A004[];
extern u8 D_00760607[];

void send_once_actor_event_from_four_scenario_tables_candidate(ActorF2 *a, s32 mode);
u8 *decode_three_signed18bit_xyz_fields_to_integer_words_candidate(s32 *out, u8 *src, s32 mode, u8 *flag);
void destroy_first_matching_inventory_content_with_class6_secondary_scan_candidate(u8 *actor, u16 item);
void request_spatial_actor_sound_in_bank_twelve_candidate(ActorF2 *a, s32 bank, s32 id);
void func_1B98F0(ActorF2 *a, s32 x, s32 y);
s32 func_006AC490(void);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(ActorF2 *a, s32 motion, f32 start, f32 blend);
void func_00709C60(ActorF2 *a, s32 x, f32 blend);
void func_00709E40(ActorF2 *a, f32 blend);
void func_0070DE40(ActorF2 *a, u8 x, u8 y);
s32 func_0070FC40(ActorF2 *a, s32 x, s32 y);
void sample_first_route_point_with_unrestricted_following_node_candidate(Vec3 *out, s32 node, s32 scen);
void update_actor_record_position_from_resolved_interaction_descriptor_candidate(ActorF2 *a, void *b, s32 c, s16 d);
u16 func_001ADEF0(s32 n);

/* Tells whether the actor's second motion is 0x6E, 0x6F or 0x70 and differs from the current motion. */
s32 func_00702570(ActorF2 *a) {
    u16 second = a->unk1F2;

    if (second == a->unk212) {
        return 0;
    }
    if ((u32)(second - 0x6E) <= 1U || second == 0x70) {
        return 1;
    }
    return 0;
}

/* Same test as func_00702570, for another kind's table. */
s32 func_00708A10(ActorF2 *a) {
    u16 second = a->unk1F2;

    if (second == a->unk212) {
        return 0;
    }
    if ((u32)(second - 0x6E) <= 1U || second == 0x70) {
        return 1;
    }
    return 0;
}

/* Script op: sets a flag byte and stores args[0] and args[1] in the local player's row of the table at D_47C804. */
s32 func_00671D60(s32 *args) {
    s32 owner = args[0];
    s32 off = *(u8 *)0x4912BD * 0x1100;

    D_47C804[off] = 1;
    D_47C805[off] = owner;
    *(s16 *)&D_47C806[off] = args[1];
    return 0;
}

/* Script op: destroys the first matching inventory content of player args[0] (the local player when it is 4). */
s32 f2_func_00674260(s32 *args) {
    s32 who = args[0];
    s32 item = args[1];

    if (who == 4) {
        who = *(u8 *)0x4912BD;
    }
    destroy_first_matching_inventory_content_with_class6_secondary_scan_candidate(D_00476DD0 + who * 0x1100, (u16)item);
    return 0;
}

/* Sends the one-shot actor event 2 when the actor is of type 0 or 8 and has byte 0xBBF set, event 0 otherwise. */
void func_00674F70(ActorF2 *a) {
    if (a->unk4 == 0 || a->unk4 == 8) {
        if (a->unkBBF != 0) {
            send_once_actor_event_from_four_scenario_tables_candidate(a, 2);
            return;
        }
    }
    send_once_actor_event_from_four_scenario_tables_candidate(a, 0);
}

/* Shows the actor and runs its per-state handler, but only for state 0xB or when it has a target. */
void func_006793E0(ActorF2 *a) {
    u8 state;
    void *target = a->target;

    a->visible = 1;
    state = a->act[1];
    if (state == 0xB || target != NULL) {
        D_00726600[state](a);
    }
}

/* In state 0 hides the actor, clears bit 0 of byte 7 of its D_003614F0 record and moves to the next step. */
void func_006A4E50(ActorF2 *a) {
    u8 *row = D_003614F0 + a->unkFD1 * 0x78;

    switch (a->unkFEE) {
    case 0:
        a->visible = 0;
        row[7] &= 0xFE;
        a->unkFEE += 1;
        break;
    case 1:
        break;
    }
}

/* Requests sound 0xD in bank 12 and clears the pending field at 0xC once the value at 0x3C is at or below the value at 0xD60. */
void func_006A89E0(ActorF2 *a) {
    if (a->unkC != 0 && a->pos[1] <= a->unkD60) {
        request_spatial_actor_sound_in_bank_twelve_candidate(a, 0xD, 0);
        a->unkC = 0;
    }
}

/* Returns 1 when the screen is 0xA and id is 0xB, or when the id's entry in the current map view record differs from its word at 0x68; otherwise 1 only if that entry is 0xFF. */
s32 func_006B8070(s32 id) {
    u8 *p;
    u8 cur;

    if (*(u16 *)0x3137BA == 0xA && id == 0xB) {
        return 1;
    }
    p = D_24B228;
    cur = p[id + 0x48];
    if (*(s16 *)(p + 0x68) != cur) {
        return 1;
    }
    return cur == 0xFF;
}

/* Returns 1 when the screen is 0xA, its page is 4 and the local player's byte at 0x1100-row offset 0xE0 of D_47C8E0 is 2. */
s32 func_006B80C0(void) {
    if (*(u16 *)0x3137BA == 0xA && *(u16 *)0x3137BC == 4 && D_47C8E0[*(u8 *)0x4912BD * 0x1100] == 2) {
        return 1;
    }
    return 0;
}

/* Returns the 16-bit value at offset 6 of the current map view record when its check passes and D_00720BE4 is 2, otherwise -1. */
s16 func_006BBCB0(void) {
    if (D_24B228 == NULL) {
        return -1;
    }
    if (func_006AC490() != 0 && D_00720BE4[0] == 2) {
        return *(s16 *)(D_24B228 + 6);
    }
    return -1;
}

/* Calls func_1B98F0 with the D_00740AD0 entry for the actor's 0xBB0 value, or with 0xBD when its 0xBC8 value is set to something other than 0x5B. */
void func_006BC750(ActorF2 *a) {
    s32 id = a->unkBC8;

    if (id == 0 || (u16)id == 0x5B) {
        func_1B98F0(a, 0, D_00740AD0[a->unkBB0]);
    } else {
        func_1B98F0(a, 0, 0xBD);
    }
}

/* On its first state advances the state, hides the actor and starts motion 0x66 on all tracks. */
void func_0070A270(ActorF2 *a) {
    switch (a->act[1]) {
    case 0:
        a->act[1]++;
        a->unkCE7 = 0xFF;
        a->visible = 0;
        a->unk54F = 0;
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(a, 0x66, 0.0f, 0.0f);
        break;
    }
}

/* For each of the 8 slots in use that has byte 0xBB4 set, stores 1 at 0x1050 when args[0] is 1 and 0 otherwise. */
s32 func_006D9610(s32 *args) {
    u8 *row;
    s32 i;
    s32 mode = args[0];

    for (i = 0; i < 8; i++) {
        row = D_00476DD0 + i * 0x1100;
        if (*(s8 *)row != 0 && ((ActorF2 *)row)->unkBB4 != 0) {
            if (mode != 1) {
                ((ActorF2 *)row)->unk1050 = 0;
            } else {
                ((ActorF2 *)row)->unk1050 = 1;
            }
        }
    }
    return 0;
}

/* Copies the actor's position as integers, its 0x92 value and its state into a network record and the shared bytes at D_0071A004. */
void func_006EB390(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    *(u8 *)D_0071A006 = a->act[1];
    *(s16 *)D_0071A004 = a->unkE;
    D_00760607[0] = a->unkCFF;
}

/* Like func_006EB390 but also copies the 0x540 value, sets bit 0 of the record's byte 0x45 and writes D_0071A004 from 0xD00. */
void func_006EEA70(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    rec->unk1C = a->unk540;
    rec->unk45 |= 1;
    D_0071A004[0] = a->unkD00;
}

/* Samples the first route point of a node, then updates the actor's record with a random descriptor index 0 to 7. */
void func_00701590(ActorF2 *a, s32 node, s32 slot) {
    Vec3 pos;

    sample_first_route_point_with_unrestricted_following_node_candidate(&pos, (s8)node, (s8)a->unk1E2);
    update_actor_record_position_from_resolved_interaction_descriptor_candidate(a, (void *)slot, 0x23, (s16)(func_001ADEF0(1) & 7));
}

/* State 0 sets the 0xB4 and 0xBC scales to 1.0 and starts the first blend, state 1 runs the second blend, any other state hides the actor. */
void func_00709800(ActorF2 *a) {
    switch (a->act[1]) {
    case 0:
        a->act[1]++;
        a->unkBC = 1.0f;
        a->unkB4 = 1.0f;
        func_00709C60(a, 0, 0.0f);
        break;
    case 1:
        func_00709E40(a, 1.0f);
        break;
    default:
        a->visible = 0;
        break;
    }
}

/* Switches the actor to state 4 (variant 2 when its 0x540 value is not positive, variant 0 when func_0070FC40 allows); returns 1 when it switched. */
s32 func_0070F9B0(ActorF2 *a) {
    if (a->unk540 <= 0) {
        func_0070DE40(a, 4, 2);
        return 1;
    }
    if (func_0070FC40(a, 0, 0) != 0) {
        func_0070DE40(a, 4, 0);
        return 1;
    }
    return 0;
}

/* Decodes three position words from the stream into a network record and clears its byte 0x39. */
s32 func_006ED7B0(NetRecord *rec, u8 *src) {
    s32 pos[3];
    u8 flag = 0;

    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(pos, src, 0, &flag);
    rec->unk10 = pos[0];
    rec->unk14 = pos[1];
    rec->unk18 = pos[2];
    rec->unk39 = 0;
    return 0;
}
