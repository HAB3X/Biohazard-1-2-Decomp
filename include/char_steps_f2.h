/* FILE 2 ONLY | include > char_steps_f2.h */
#ifndef CHAR_STEPS_F2_H
#define CHAR_STEPS_F2_H

#include "common.h"
#include "motion_ref.h"
#include "options.h"
#include "game.h"
#include "vu0.h"
#include "actor_f2.h"
#include "item.h"
#include "player_head_look_f2.h"

/* An NPC's record, as far as its flags. */
typedef struct {
    u8 unk0[3];
    u8 state;           /* 0x03 */
    u8 unk4[3];
    u8 flags;           /* 0x07 */
    u8 unk8[0x70];
} NpcRecordFlags;

/* What a character starts with. */
typedef struct {
    u16 item;
    u16 count;
} StartingItem;

/* One layer of motion. */
typedef struct {
    f32 frame;          /* 0x00 */
    u8 unk4[0xC];
    s32 unk10;
    f32 weight;         /* 0x14 */
    s16 unk18;
    u8 unk1A[6];
} MotionTrackF2;

/* A character, as far as its motion layers. */
typedef struct {
    u8 unk0[0x1E4];
    MotionTrackF2 track[8];     /* 0x200 */
    u8 unk2E4[0x4E4 - 0x2E4];
    Vec3 rootMove;      /* 0x500 */
    u8 unk4F0[0xC];
    Vec3 keptMove;      /* 0x518 */
    u8 unk508[0x522 - 0x508];
    u8 layers;          /* 0x53E */
    u8 unk523[0xBE0 - 0x523];
    s16 pitch;          /* 0xBFC */
} TrackedCharF2;

extern DrawObjFull gPlayers[];
extern s32 gCharacterCount;
extern struct {
    u32 flags;
    u8 unk4[0x10FC];
} D_47C8E8[];    /* by player: gPlayers' flag word at 0xBB8 */
extern NpcRecordFlags gNpcRecords[];
extern Vec3 gRoomGrid;
extern s8 gRoomObjectsActive;
extern StartingItem D_00730410[];    /* by character, then by NPC */
extern MotRef D_0071DEF8[];
extern MotRef D_0071DF00[];
extern u16 D_0071DEFE[];
extern u16 D_0071DF06[];
extern MotRef D_0071E000[];

void func_007133F0();
void func_007134E0();
void func_007135B0();
void Npc_EnterIdle();
void func_007131C0();
void func_00713260();
void Npc_Hide();
f32 flAbs(f32 x);
s32 world_position_to_grid_cell(s32 *out, f32 *pos);
s8 Grid_FindOccupant(s8 x, s8 y);
f32 func_0068B270(u8 idx);
s32 Char_GetItemRoom();
ItemSlot *ItemSlot_New(s8 a, u16 place, u16 id);
void Char_AddItem();
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void func_7E97D0();
void or_primary_motion_track_flags_82();
void Char_StartMotionRef(DrawObjFull *o, f32 a, f32 b, MotRef *m);
void Actor_RunMotionEvents(DrawObjFull *o, f32 speed);
s8 Actor_AdvanceTrackAndEvaluate(DrawObjFull *o, u16 layer, f32 speed, s32 which);
void Actor_BlendTracks(DrawObjFull *o, u16 layer, f32 w, f32 inv);
s32 Char_TakeMotionChange();
void request_random_actor_sound_variant();
void Char_SaveStart();
void Char_FallByHitSide();

void Char_TurnRootMoveToStick(Character *o);
s32 Char_StartMotionGroup20(DrawObjFull *o, s16 motion, f32 start, f32 blend);
u8 Char_AdvanceWithAimTrack(TrackedCharF2 *o, f32 speed);
void Char_StepMotionKind144(ActorF2 *o);
void Players_GiveStartItems(void);
s32 Grid_FindOccupantUnder(s8 *out, f32 *pos);
void Npc_StandByThenHide(ActorF2 *o);
void Npc_RunPhaseHandler(ActorF2 *o);
s32 Script_CallForPlayers(s32 *w);

#endif
