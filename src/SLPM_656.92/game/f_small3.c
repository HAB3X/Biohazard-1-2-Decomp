#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

extern u8 D_00476DD0[];
extern u8 D_003E8230[];
extern u32 D_0048AD90[];
extern ActorF2 *D_24AFAC;
extern void (*D_0073E780[])(ActorF2 *);
void apply_three_signed_angles_to_selected_model_node_matrix40(ActorF2 *t, u8 node, s16 *ang);
void request_bank_one_sound_with_optional_position_and_zero_owner_candidate(void *p, s32 a);
void request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(u16 msg, s32 a, s32 b);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorF2 *t, s32 a);
s32 get_first_room_owner_with_local_room_fallback_candidate(u16 room);

/* Applies the actor's two stored angle triples (at 0xD2C and 0xD3E) to the model nodes they name, or clears both when byte 0xD51 is zero. */
void func_00702B90(ActorF2 *a) {
    if (a->unkD51 == 0) {
        a->unkD2C = 0;
        a->unkD3E = 0;
        return;
    }
    if (a->unkD2C != 0) {
        apply_three_signed_angles_to_selected_model_node_matrix40(a, a->unkD3D, &a->unkD2C);
        apply_three_signed_angles_to_selected_model_node_matrix40(a, 4, &a->unkD2C);
    }
    if (a->unkD3E != 0) {
        apply_three_signed_angles_to_selected_model_node_matrix40(a, a->unkD4F, &a->unkD3E);
    }
}

/* Same as func_00702B90, for another kind. */
void func_00709220(ActorF2 *a) {
    if (a->unkD51 == 0) {
        a->unkD2C = 0;
        a->unkD3E = 0;
        return;
    }
    if (a->unkD2C != 0) {
        apply_three_signed_angles_to_selected_model_node_matrix40(a, a->unkD3D, &a->unkD2C);
        apply_three_signed_angles_to_selected_model_node_matrix40(a, 4, &a->unkD2C);
    }
    if (a->unkD3E != 0) {
        apply_three_signed_angles_to_selected_model_node_matrix40(a, a->unkD4F, &a->unkD3E);
    }
}

/* When bit 0x8000 of the word at 0x490034 is set, requests sound 0x29 and the text 0x21 once (flag 0x800 of the word at 0x48FE7C), then runs func_005436F0. */
void func_00713A40(void *task) {
    if (*(s32 *)0x490034 & 0x8000) {
        request_bank_one_sound_with_optional_position_and_zero_owner_candidate(0, 0x29);
        if (!(*(s32 *)0x48FE7C & 0x800)) {
            *(s32 *)0x48FE7C |= 0x800;
            request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(0x21, 0x3C, 1);
        }
        func_005436F0(task);
    }
}

/* Looks up the floor height 500 units above the actor and stores it at 0xD60; sets the field at 0xC when the floor kind there is 0x81. */
void func_006A8960(ActorF2 *a) {
    u8 kind;
    Vec3 pos;

    a->unkC = 0;
    pos = *(Vec3 *)a->pos;
    pos.y += 500.0f;
    a->unkD60 = Coll_GetFloorHeight(&pos.x, &kind, 0x81);
    if (kind == 0x81) {
        a->unkC = 1;
    }
}

/* Sets the actor's value at 0x546 to 0x17 and bits 0x203 of its flags word at 0xCB0, runs the handler of its current action and sends its record. */
void func_006B2E80(ActorF2 *a) {
    a->unk546 = 0x17;
    a->unkC54 = 0;
    a->unkCB0 |= 0x201;
    a->unk32 = 0xFF;
    a->unkCB0 |= 2;
    a->unkBBD = 1;
    D_0073E780[a->act[0]](a);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(a, (s8)a->unkC54);
}

/* Clears the actor's value at 0x540 when this player owns the room it is in and the bit for its byte 0xBCC is set in D_0048AD90. */
void func_006B50A0(ActorF2 *a) {
    u8 me = *(u8 *)0x4912BD;
    u8 id;

    if (me == get_first_room_owner_with_local_room_fallback_candidate(a->unk1E2)) {
        id = a->unkBCC;
        if (id != 0) {
            u32 word = D_0048AD90[id >> 5];

            if (word & (1 << (id & 0x1F))) {
                a->unk540 = 0;
            }
        }
    }
}

/* For each of the 8 slots in use with byte 0xBB4 set, stores 2, 1 or 0 at 0x10D0 for args[0] of 2, 1 or anything else. */
s32 func_006D97F0(s32 *args) {
    u8 *row;
    s32 i;
    s32 mode = args[0];

    for (i = 0; i < 8; i++) {
        row = D_00476DD0 + i * 0x1100;
        if (*(s8 *)row != 0 && ((ActorF2 *)row)->unkBB4 != 0) {
            if (mode != 2) {
                if (mode != 1) {
                    ((ActorF2 *)row)->unk10D0 = 0;
                } else {
                    ((ActorF2 *)row)->unk10D0 = 1;
                }
            } else {
                ((ActorF2 *)row)->unk10D0 = 2;
            }
        }
    }
    return 0;
}

/* Points the actor at its owner: a player slot (id & 3) or, when bit 0x80 of the id is set, one of ten entries of the table at D_003E8230. */
void func_006EFF00(ActorF2 *a, s32 slot) {
    s32 id = slot & 0xFF;

    a->unkC43 = id & ~0x80;
    if (id & 0x80) {
        a->unkC42 = 1;
        a->target = D_003E8230 + (a->unkC43 % 10) * 0x1180;
    } else {
        a->unkC42 = 0;
        a->target = D_00476DD0 + (a->unkC43 & 3) * 0x1100;
    }
}

/* Looks up the first live actors of kind 0xF and 0x2A in the actor list and stores them at 0xD38 and 0xD3C when not set yet. */
void func_0070EBA0(ActorLinksF2 *a) {
    ActorF2 *p;

    if (a->unkD38 == NULL) {
        for (p = D_24AFAC; p != NULL; p = p->next) {
            if (p->active != 0 && p->kind == 0xF) {
                a->unkD38 = p;
                break;
            }
        }
    }
    if (a->unkD3C == NULL) {
        for (p = D_24AFAC; p != NULL; p = p->next) {
            if (p->active != 0 && p->kind == 0x2A) {
                a->unkD3C = p;
                return;
            }
        }
    }
}
