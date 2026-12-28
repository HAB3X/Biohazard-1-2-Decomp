/* BOTH GAMES | include > motion_step_floor_effects_decls.h */
#ifndef MOTION_STEP_FLOOR_EFFECTS_DECLS_H
#define MOTION_STEP_FLOOR_EFFECTS_DECLS_H

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "zone.h"
#include "gamedecl.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "script.h"
#include "message.h"
#include "job.h"
#include "effect.h"
#include "actor_steps_f2.h"
#include "caterpillar_init_f1.h"
#include "collection_f2.h"
#include "game_phases_decls.h"
#include "script_range_step.h"
#include "game_scripts_decls.h"
#include "shared_decls.h"
#include "neptune_shark.h"
#include "game_items_room_items_decls.h"
#include "scripts_12_f1_decls.h"
#include "thanatos_leap_along_route_decls.h"

/* How his collision sphere grows during a motion: up to what size, and how much a frame. */
typedef struct {
    u16 limit;
    u16 step;
} ThanatosReachGrowth;
extern ThanatosReachGrowth D_00709280[];

#endif
