/* BOTH GAMES | include > game_scripts_f2_decls.h */
#ifndef GAME_SCRIPTS_F2_DECLS_H
#define GAME_SCRIPTS_F2_DECLS_H

#include "common.h"
#include "actor_f2.h"
#include "job.h"
#include "zone.h"

struct Enemy;

/* The arguments of the item script ops: each value sits in the low half of a four byte slot. */
extern u32 D_007251E0[];
void kill_player_actor(s32 a);
extern u16 gOptionsRoom[];
void Char_SaveStart(DrawObjFull *o);
void Char_StartReaction(DrawObjFull *o);
void create_periodic_effect_task(Zone *z);
void func_7D7050(f32 *out, s32 room, s32 place);
s32 func_7D9630(s32 room, s32 place);
s32 Partner_TakeWayToRoom(DrawObjFull *o, s32 a);
void Partner_EnterOrLeaveRoom(DrawObjFull *p, s32 a);
void func_7E9040(DrawObjFull *obj, u8 item, s16 count);
extern s16 D_24A2F8[4];
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
s32 Enemy_IsRunHere(ActorF2 *a);
u8 resolve_resource_byte_id_table32(u8 id);
void Job_Clear(Job *t);
extern u8 gRoomCamerasCurrent[]; /* the camera in use */
void Model_ClearSlotFlag(u8 slot);
extern s16 D_0074CC14[][3];
extern u8 D_0074C908[][5];
extern s16 gSharedLoopCounter;
extern struct Enemy *D_24B298;
void func_006D47F0(struct Enemy *t, s32 motion, u8 set, f32 start, f32 blend);

#endif
