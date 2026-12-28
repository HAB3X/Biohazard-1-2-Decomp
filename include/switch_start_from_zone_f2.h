/* FILE 2 ONLY | include > switch_start_from_zone_f2.h */
#ifndef SWITCH_START_FROM_ZONE_F2_H
#define SWITCH_START_FROM_ZONE_F2_H

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "model.h"
#include "route_packet.h"
#include "alpha_hunter_actions.h"
#include "crow_actions.h"
#include "game_enemies_zombie_decls.h"
#include "game_rooms_decls.h"
#include "game_types.h"
#include "sliding_model.h"
#include "enemy_set_route_work.h"

/* The zone of a switch. */
typedef struct {
    u8 unk0[0x30];
    u8 kind;            /* 0x30 */
    u8 unk31[0x40 - 0x31];
    s32 id;             /* 0x40 */
    u8 model2;          /* 0x44 */
    u8 unk45[3];
    s32 base2;          /* 0x48 */
    u8 model0;          /* 0x4C */
    u8 unk4D[0x54 - 0x4D];
    s32 base0;          /* 0x54 */
    u8 type2;           /* 0x58 */
    u8 unk59[0x60 - 0x59];
    u8 type0;           /* 0x60 */
    u8 unk61[0x71 - 0x61];
    u8 dir;             /* 0x71 */
} SwitchStartZone;

extern u8 D_00470090[0x6D40];
extern u8 *D_006ED840[];
extern u8 D_006ED780[][2];

void *Zone_FindDoor(u8 id);
void set_door_slot_pose_from_first_key();

void Switch_StartFromZone(u8 n);

#endif
