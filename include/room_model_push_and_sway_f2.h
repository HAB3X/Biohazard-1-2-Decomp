/* FILE 2 ONLY | include > room_model_push_and_sway_f2.h */
#ifndef ROOM_MODEL_PUSH_AND_SWAY_F2_H
#define ROOM_MODEL_PUSH_AND_SWAY_F2_H

#include "common.h"
#include "game.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

/* The matrices of the room's models. */
typedef struct {
    u8 unk0[0xB20];
    Mat44 at[64];
} RoomModelMats;

/* A key: how high at which frame. */
typedef struct {
    f32 y;
    s32 frame;
} SwayKey;

/* A task that moves a model of the room by keys. */
typedef struct {
    u8 unk0[4];
    u8 unk4;
    u8 unk5;
    u8 slot;            /* 0x06 */
    u8 unk7;
    u8 act[4];          /* 0x08 */
    s16 timer0;         /* 0x0C */
    s16 timer1;         /* 0x0E */
    u8 unk10[0x20];
    Mat44 mtx;          /* 0x30 */
} SwayTask;

/* The model of a thing of the room. */
typedef struct {
    u8 unk0;
    u8 visible;         /* 0x01 */
    u8 unk2[3];
    u8 dir;             /* 0x05 */
    u8 unk6[2];
    u8 step;            /* 0x08 */
    u8 unk9[0x1E7];
    Vec3 drawnAt;       /* 0x1F0 */
    u8 unk1FC[4];
    Vec3 at;            /* 0x200 */
    u8 unk20C[0x30];
    s32 flags;          /* 0x23C */
    u8 slot;            /* 0x240 */
} PushedModel;

extern DrawObjFull gPlayers[];
extern PlayerWord D_47C8E8[];
extern u8 gOptionsHalfRate[];
extern RoomModelMats D_00470090;
extern RoomObjRec gRoomObjects[];
extern u32 D_0024AFCC;    /* how many players there are */
extern f32 D_00729410[];    /* by character */
extern PlayerByte D_47BD33[];
extern PlayerByte D_47C9F0[];
extern s8 D_0024B1A0;
extern SwayKey *D_0024A3B4;

s32 get_session_mode_byte(void);
void request_bank2_sound_remapped();
s32 Task_Free();
void bind_model_slot_to_pose();
u8 func_0068C420(u8 a);
void request_bank2_sound_unremapped();
void Grid_UpdatePositionRecord();
void Grid_GetFootprintCorners();
void send_local_player_actor_full_or_auxiliary_state_event_candidate();
void Grid_GetSideAreaQuads();
void Grid_BuildFootprintQuad();
void Model_ClearSlotFlag();

void RoomModel_UpdatePushed(PushedModel *t);
void RoomModel_StepPushed(ActorF2 *t, RoomObjRec *s);
void ModelTask_MoveByKeys(SwayTask *t);

#endif
