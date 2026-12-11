/* GAME.BIN (File 1): the per-frame reset of a player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "game.h"

s32 is_session_submode_1_or_2(void);
void Player_Step(DrawObjFull *o);
void build_rotated_actor_displacement_candidate_0062CA30(void *o);
void Char_UpdateMatrix(DrawObjFull *o);
void *memset(void *p, s32 c, u32 n);

extern s16 D_0023BF0C;
extern s8 D_0048BF88[];
extern u8 D_0048BF7D[];

/* The player members that object.h does not name. */
typedef struct {
    u8 pad0[0x194];
    s32 unk194;
} PlayerFrameView;

/* Clears the transient per-frame fields of a player (draw flags, held item slot, item action, hit counters), gives it a shadow unless the room has none, wipes a remote player's controls, then runs its step, displacement and matrix updates. */
void reset_player_frame_and_step(DrawObjFull *o) {
    D_0023BF0C = 0;
    o->unk190 = 0x1FFFF;
    ((PlayerFrameView *)o)->unk194 = 0;
    o->unkC82 = 0;
    o->unkD92 = 0;
    o->unkB9D[1] = 0;
    o->unk54A = 0;
    o->unkBDC[0] = 0;
    o->unkBDC[1] = 0;
    if (D_0048BF88[0] == 0) {
        o->unk553 = 1;
    }
    if (is_session_submode_1_or_2() == 1) {
        if (o->type == 0 && o->kind != D_0048BF7D[0]) {
            memset(&o->ctrl, 0, 0x30);
        }
    }
    o->unk31[1] = 0;
    Player_Step(o);
    build_rotated_actor_displacement_candidate_0062CA30(o);
    Char_UpdateMatrix(o);
}

void remove_actor_room_owner_by_session_mode(u8 player);
void ItemSlot_ClearReservations(u8 p);
void reset_room_grid_object_request_state(u8 id);
s32 RoomObj_FindUnder(u8 *area, f32 *pos);
void decrement_room_grid_object_capacity(u8 id);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_Recover(DrawObjFull *o, s32 what);
void Char_SaveStart(DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
void request_room_owner_by_session_mode(u8 player);
void send_local_player_actor_full_or_auxiliary_state_event_candidate(DrawObjFull *o, s32 what);

extern u8 D_00477A80[][0x10E0];
extern u32 D_006E6C70[];

/* Takes a player out of play: releases its room ownership and held grid object, then starts its down action (dropping its held items), and announces the state when the player is local. */
void func_00637ED0(DrawObjFull *o) {
    u8 area;

    if (is_locally_controlled_actor(o) == 0) {
        remove_actor_room_owner_by_session_mode(o->kind);
        ItemSlot_ClearReservations(o->kind);
        if (o->unk54F == 8) {
            s32 held = o->unkCB0;
            if (held != 0) {
                u8 me = D_0048BF7D[0];
                u8 *slot = D_00477A80[me];
                if ((u8)held == *slot) {
                    *slot = 0;
                }
                reset_room_grid_object_request_state(o->unkCB0);
                o->unkCB0 = 0;
                o->unkBA0 &= ~0x04000000;
            }
        }
        if (o->unkBA0 & 0x4000) {
            o->unkBA0 &= ~0x4000;
            o->unkCB0 = 0;
            if (o->unk1E2 == D_00306590.unk1C) {
                if (RoomObj_FindUnder(&area, o->unk38) != 0) {
                    decrement_room_grid_object_capacity(area);
                }
            }
        }
    }
    if (!(o->unkBA0 & 4)) {
        o->unkBA0 &= ~0x18;
        Char_Recover(o, 5);
        o->unkBA0 &= ~0x80;
        o->unkBA0 |= 0x40000020;
        o->unkBA0 |= 4;
        o->unkBAC = D_006E6C70[o->unkB98];
        if (is_locally_controlled_actor(o) == 0) {
            Char_DropHeldItems(o, 1);
        }
        if (o->unk1E2 == D_00306590.unk1C) {
            if (o->unkBA4 & 0x100) {
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            } else {
                o->unkBA0 |= 0x1000;
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 8;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->unkBA0 |= 0x1000;
            }
        } else {
            switch (o->act[0]) {
            case 1:
                switch (o->act[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 21:
                    Char_DropHeldItems(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                    break;
                default:
                    o->unkBA0 |= 0x1000;
                    Char_DropHeldItems(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 8;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                    o->unkBA0 |= 0x1000;
                    break;
                }
                break;
            case 4:
                break;
            default:
                o->unkBA0 |= 0x1000;
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 8;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->unkBA0 |= 0x1000;
                break;
            }
        }
        if (is_locally_controlled_actor(o) == 1) {
            request_room_owner_by_session_mode(o->kind);
            send_local_player_actor_full_or_auxiliary_state_event_candidate(o, 1);
            send_local_player_actor_full_or_auxiliary_state_event_candidate(o, 7);
        }
    }
}
/* The play record: distance moved and frames spent in each condition. */
typedef struct {
    s32 dist;           /* 0x00 */
    u8 unk4[0x18 - 4];
    s32 fine;           /* 0x18 */
    s32 caution;        /* 0x1C */
    s32 danger;         /* 0x20 */
    s32 status1;        /* 0x24 */
    s32 status2;        /* 0x28 */
} PlayRecord;

extern DrawObjFull D_00476DD0[];
extern PlayRecord D_00389650;

s32 is_idle(void);
void Zone_CheckFloorSwitches(void *o);
void remap_actor_substate_after_surface_type_change_candidate(void *o);
void Char_UpdateHeldItem(void *o);
void Char_ReadHeadTurn(DrawObjFull *p, s32 a);
void Char_UpdateHeadLook(DrawObjFull *p, u8 mode);
void Char_UpdateFace(void *o);
s32 is_locally_controlled_actor(DrawObjFull *p);
f32 flAbs(f32 x);

/* Once a frame, after the players' update: their motions, and the play record. */
void postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate(void);
#ifdef NON_MATCHING   /* not matching: 224 vs 225 words; the original leaves a nop in the delay slot of each branch and call where this fills it, and reloads a0 before Char_UpdateFace */
void postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate(void) {
    DrawObjFull *p;
    f32 h;
    u32 i;

    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        if (p->active == 0) {
            continue;
        }
        if (is_idle() == 1) {
            D_0048BF60.unk1D = p->kind;
        }
        p->unkBA4 &= ~0x80;
        if (p->unkBA0 & 0x80000000) {
            Char_UpdateHeldItem(p);
        }
        if (p->unk1E2 != D_00306590.unk1C) {
            continue;
        }
        Zone_CheckFloorSwitches(p);
        remap_actor_substate_after_surface_type_change_candidate(p);
        if (p->type == 0) {
            if (p->act[0] == 1 && !(p->unkBA0 & 0x80)) {
                switch (p->unk54F) {
                case 0:
                    if (p->act[1] != 0) {
                        Char_ReadHeadTurn(p, 1);
                    } else {
                        Char_UpdateHeadLook(p, 1);
                    }
                    break;
                case 1:
                case 3:
                case 25:
                    Char_UpdateHeadLook(p, 1);
                    break;
                case 2:
                    switch (p->unk520) {
                    default:
                        Char_UpdateHeadLook(p, 1);
                        break;
                    case 0x2011:
                    case 0x2014:
                        Char_ReadHeadTurn(p, 1);
                        break;
                    }
                    break;
                default:
                    Char_ReadHeadTurn(p, 1);
                    break;
                }
            } else {
                Char_ReadHeadTurn(p, 1);
            }
        }
        Char_UpdateFace(p);
        if (is_locally_controlled_actor(p) == 1 && !(p->unkBA0 & 4)) {
            D_00389650.dist += flAbs(*(f32 *)&p->unk4E4[2]);
            if (p->unkBA0 & 1) {
                D_00389650.status1++;
            } else if (p->unkBA0 & 2) {
                D_00389650.status2++;
            } else {
                h = (f32)p->unk544 / (f32)(p->unk546 < p->unk544 ? p->unk544 : p->unk546);
                if (h >= 0.75f) {
                    D_00389650.fine++;
                } else if (h >= 0.5f) {
                    D_00389650.caution++;
                } else if (h >= 0.25f) {
                    D_00389650.caution++;
                } else {
                    D_00389650.danger++;
                }
            }
        }
    }
    if (is_idle() == 1) {
        D_0048BF60.unk1D = 0;
    }
}
#endif
