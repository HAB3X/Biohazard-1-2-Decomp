/* FILE 2 ONLY | include > npc_turn_then_act_f2.h */
#ifndef NPC_TURN_THEN_ACT_F2_H
#define NPC_TURN_THEN_ACT_F2_H

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "message.h"
#include "actor_f2.h"
#include "cri.h"
#include "sce.h"
#include "job.h"
#include "vu0.h"
#include "actor_motion_step.h"
#include "char_action_steps.h"
#include "effect_pool.h"
#include "enemy_set_routes_f2.h"
#include "gamma_hunter_f1.h"
#include "caterpillar_init_f1.h"
#include "game_enemies_common_update_decls.h"
#include "regis_licker.h"
#include "room_model_turn.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "enums/scenario.h"
#include "enums/actor_type.h"
#include "not_sorted_yet_f2_decls.h"

/* An NPC, as far as what it was asked to do. */
typedef struct {
    u8 unk0[0xFE8];
    u8 scriptKind;      /* 0xFE8 */
    u8 unkFE9[0x189];
    s16 pressed;        /* 0x1172 */
} NpcTurnView;





void Npc_TurnThenAct(ActorF2 *o);

#endif
