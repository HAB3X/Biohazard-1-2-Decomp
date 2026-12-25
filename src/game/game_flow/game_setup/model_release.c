/* BOTH GAMES | game > game flow > game setup > model_release.c */
/* Giving back memory when a room is left: the room's models, the NPC models and the model and texture caches.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "game_setup.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "shot.h"
#include "savedtarget.h"
#include "motion.h"
#include "model.h"
#include "relation.h"
#include "room.h"
#include "engine_models_and_animation_decls.h"
#include "game_game_flow_game_setup_decls.h"

/* One slot of the model table at D_003B9490: the flag that says its model has parts loaded (at 0x80C). */
typedef struct {
    u8 pad0[0x80C];
    s32 loaded;
    u8 pad810[0x824 - 0x810];
} ModelSlot;

extern u8 D_0038E774[];
void release_model_parts_keep_motion(void *m);
extern Npc gNpcPool[10];
extern ModelSlot D_003B9490[];
void release_model_alt_status_gate(void *model);
extern u8 D_0039A3D0[];
extern u8 D_0070E4D0[];

/* Frees the room's model and the model of its objects (D_004700F0 and D_0038E774), then the room's loaded pieces (those
   filed under the numbers 0x1800 to 0x1FFF), as the players leave a room (Room_ClearForLeaving).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Room_ReleaseModels(void) {
    release_model_parts_keep_motion(D_004700F0);
    release_model_parts_keep_motion(D_0038E774);
    release_assets_by_key_range(0x1800, 0x800);
}

/* Frees the models of the 10 NPCs (and the models of what the held ones carry), assets 0x1600 to 0x17FF and the
   model caches, then packs memory. keepOne 0 clears the wider set of cached models (func_005BB110 mode 4: groups 1 and
   4), else group 1 only (mode 1). Runs as
   the players leave a room (Room_ClearForLeaving) and before the next message's (cutscene's) data loads
   (Msg_ReleaseForNext).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Npcs_ReleaseModels(s32 keepOne) {
    Npc *npc = gNpcPool;
    s32 i;
    ModelSlot *slot;

    for (i = 0; i < 10; i++, npc++) {
        if (npc->model != 0) {
            release_model_alt_status_gate(npc->model);
        }
        if (npc->form == 1) {
            if (npc->held != 0xFF && npc->active != 0) {
                slot = &D_003B9490[npc->held];
                if (slot->loaded != 0) {
                    release_model_parts_keep_motion((u8 *)slot + 4);
                    release_auxiliary_actor_attachment_slot(npc->held);
                }
            }
        }
    }
    release_assets_by_key_range(0x1600, 0x200);
    NpcPool_Clear();
    if (keepOne == 0) {
        func_005BB110(4, 2);
    } else {
        func_005BB110(1, 2);
    }
    release_unused_npc_models();
    flCompact();
}

/* Frees cached models and pictures (textures) by group, then packs memory: mode 1 frees group 1 (flags 1), mode 4
   groups 1 and 4 (flags 5), mode 2 groups 1, 2 and 4 (flags 7); modes 4 and 2 also free the enemy motions; other modes
   do nothing. Which models each group holds is not known yet. a is passed on to the two cache clears. Runs as a room is
   left or a scene's caches are cleared.
   Games: Both games.
   Versions: Japanese. */
void func_005BB110(s32 mode, s32 a) {
    u8 flags;

    switch (mode) {
    case 1:
        flags = 1;
        break;
    case 4:
        flags = 5;
        break;
    case 2:
        flags = 7;
        break;
    default:
        return;
    }
    modelcache_bulk_clear_by_flags(flags, a);
    texset_bulk_clear_by_flags(flags, a);
    if (mode == 4 || mode == 2) {
        release_all_enemy_motion_slots();
    }
    flCompact();
}

/* Only when the debug setting D_0023BB98 ("debug checks") is 1: frees the room's model, the model of its objects and
   one more model (D_0039A3D0), the room's loaded pieces (0x1800 to 0x1FFF), packs memory and marks the loaded room's
   three numbers empty (0xFF, D_0070E4D0 to D_0070E4D2), so the next load reads the room again. Msg_LoadResources calls
   it before a message's (cutscene's) resources load.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Room_ReleaseSpecialModels(void) {
    if (D_0023BB98 == 1) {
        release_model_parts_keep_motion(D_004700F0);
        release_model_parts_keep_motion(D_0038E774);
        release_model_parts_keep_motion(D_0039A3D0);
        release_assets_by_key_range(0x1800, 0x800);
        flCompact();
        D_0070E4D2[0] = 0xFF;
        D_0070E4D1[0] = 0xFF;
        D_0070E4D0[0] = 0xFF;
    }
}
