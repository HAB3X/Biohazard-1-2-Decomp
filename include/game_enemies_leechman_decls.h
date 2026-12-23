/* BOTH GAMES | include > game_enemies_leechman_decls.h */
#ifndef GAME_ENEMIES_LEECHMAN_DECLS_H
#define GAME_ENEMIES_LEECHMAN_DECLS_H

#include "common.h"
#include "game_enemies_leechman_file_types.h"
#include "object.h"
#include "thing.h"

extern f32 *gLeechmanRoomPoints[];
s32 Leechman_IsRoomClosed(u8 flag, u16 room);
extern s8 gRoomLeechmanPointCounts[];

s32 Leechman_ShouldLeaveRoom(Thing *t);
s32 Motion_PassesFrame(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
extern void (*jtbl_006D6F90[])(Thing *t);
extern void (*jtbl_23A890)(Thing *t);
extern void (*jtbl_006D6F80[])(Thing *t);
extern void (*jtbl_006D6FB0[])(Thing *t);

extern ActorV3 D_006D7008;

#endif
