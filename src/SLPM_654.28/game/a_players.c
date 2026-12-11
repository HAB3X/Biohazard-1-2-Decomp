/* GAME.BIN (File 1): the per-frame reset of a player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"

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
