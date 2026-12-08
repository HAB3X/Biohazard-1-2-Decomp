/* GAME.BIN (File 1): player character actions that tell the other players about the character's state. */

#include "common.h"
#include "object.h"
#include "gamedecl.h"
#include "item.h"

s32 is_locally_controlled_actor(DrawObjFull *o);
void request_room_owner_by_session_mode(u8 player);
void Char_SaveStart(DrawObjFull *o);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void send_local_player_actor_full_or_auxiliary_state_event_candidate(DrawObjFull *o, s32 kind);


/* A character as the facing test sees it. */
typedef struct {
    u8 pad0[0x92];
    s16 yaw;                /* 0x092 */
    u8 pad94[0xBA3 - 0x94];
    u8 statusByte;          /* 0xBA3: the top byte of the status word */
    u8 padBA4[0xD18 - 0xBA4];
    f32 quat[4];            /* 0xD18 */
} FacingActor;

extern Vec3 D_006DBDA0;
void flQuatCnv(f32 *q, f32 *m);
s32 func_00346C50(const f32 *a, const f32 *b);

/* For a character whose status byte is 2, turns a fixed direction by its yaw and its quaternion and returns the angle
   from the origin to the result; every other character returns its yaw. */
s16 get_oriented_heading(FacingActor *a) {
    Vec3 dir = D_006DBDA0;
    Vec3 target = {0.0f, 0.0f, 0.0f};
    Mat44 mat;

    switch (a->statusByte) {
    case 2:
        flvecRotY((f32 *)&dir, D_00239D30 * (s32)(u16)a->yaw / 65536.0f);
        flQuatCnv(a->quat, (f32 *)&mat);
        flvecApplyMat33_2((f32 *)&dir, (f32 *)&mat);
        return func_00346C50((f32 *)&target, (f32 *)&dir);
    }
    return a->yaw;
}

/* The members of a roaming character that the roam step reads. */
typedef struct {
    u8 pad0[8];
    u8 act[4];              /* 0x008 */
    s16 timerC;             /* 0x00C: the wait before the next target check */
    s16 timerE;             /* 0x00E */
    u8 pad10[0xB9D - 0x10];
    s8 routeSlot;           /* 0xB9D */
    u8 padB9E[0xBA1 - 0xB9E];
    u8 motionRow;           /* 0xBA1: the row of D_006F4DC0 its animation speed comes from */
    u8 padBA2[0xBDA - 0xBA2];
    s16 turnStep;           /* 0xBDA */
    u8 padBDC[0xC44 - 0xBDC];
    f32 goal[3];            /* 0xC44: the point it turns toward */
    u8 padC50[0xC86 - 0xC50];
    u8 timerRow;            /* 0xC86 */
} RoamActor;

extern f32 D_006F4DC0[][3];
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(RoamActor *a, s32 motion);
void activate_actor_animation_track_banks(void *o);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(RoamActor *a, s32 mode, s8 slot);
void turn_actor_toward_xyz_via_signed_heading_error_and_bounded_step_candidate(RoamActor *a, f32 *pos, s16 step);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(RoamActor *a);
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(RoamActor *a);
s32 Thing_PickTarget(RoamActor *a, s32 range);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
s8 tick_actor_animation_tracks_candidate(RoamActor *a, f32 speed);


void ItemSlot_MakeArea(void *rec);
DrawObjFull *func_00651300(s32 n);
extern DrawObjFull D_00476DD0[];


