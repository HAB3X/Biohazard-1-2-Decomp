/* FILE 2 ONLY | include > char_send_update_f2.h */
#ifndef CHAR_SEND_UPDATE_F2_H
#define CHAR_SEND_UPDATE_F2_H

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "camera.h"
#include "ctrl.h"
#include "message.h"
#include "map_state.h"
#include "enemy.h"
#include "job.h"
#include "savedtarget.h"
#include "motion_bind_and_door_walk_decls.h"
#include "enums/actor_type.h"
#include "enums/condition.h"
#include "actord.h"
#include "actor_f2.h"
#include "char_update_msg.h"

extern f32 D_00726F9C[][17];     /* per weapon: [0] its chance of double damage */
extern RoomObjRec gRoomObjects[];

/* match: declared here with a whole result, as the original's caller saw it. */
s32 roll_eight_chances(ActorD *o, u16 weapon, f32 v);
s32 get_session_mode_byte(void);

#endif
