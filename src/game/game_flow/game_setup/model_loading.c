/* BOTH GAMES | game > game flow > game setup > model_loading.c */
/* Loading and releasing the models of the characters, the NPCs, the enemies and the room.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "gamedecl.h"
#include "thing.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "vu0.h"
#include "enemy.h"
#include "src/game/game_flow/game_setup/event_messages.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "enemy_ai.h"
#include "game_setup.h"
#include "engine_files_and_disc_decls.h"
#include "game_game_flow_game_setup_decls.h"

typedef struct {
    u8 room;            /* 0x00: the room (and its two sub-numbers) loaded */
    u8 sub1;
    u8 sub2;
    u8 unk3;
    struct {
        u8 kind;        /* 0xFF: none */
        u8 high;
    } slot[8];          /* 0x04 */
} LoadedChars;

typedef struct {
    u8 *buf;
    u8 pad[0x1468 - 4];
} SlotBufView;

extern LoadedChars D_0070E4D0;
extern Slot1468 gCharacterModelSlots[];
extern u8 D_003BB520[][0x824];

#ifdef VERSION_F2
extern u8 gCharacterMotionSets[][0x1F48];
#else
extern u8 gCharacterMotionSets[][0x1F44];
#endif

extern SlotBufView D_0047FCD8[];    /* gCharacterModelSlots[].buf (0x808) */

extern u8 D_0038E774[];       /* the room's geometry, when it isn't the one loaded */

extern DrawObjFull *gEnemyList;     /* the things in use */
void release_active_model_record(u8 *held);
void release_char_motion_record(u8 *p);
void release_model_parts_keep_motion(void *m);
void release_model_and_node_ownership(void *model);
void Npc_ModelLoadHook(u8 slot, u8 model, u8 a);

/* Frees a character slot's model and the 8 pieces the loader filed it under (its "asset keys": numbers that
   label loaded data, here 8 per slot starting at slot x 8 + tex; tex is 0x1000, or 0x1100 when the slot holds the
   character's other model, form 1), hides the character and empties the memory that held its model.
   CharModel_EnsureSlot and CharModel_ClearSlot call it when a character's model must change.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void CharModel_ReleaseSlotAssets(s32 slot, DrawObjFull *obj, s32 tex) {
    u8 **buf = &D_0047FCD8[slot].buf;

    if (*buf != NULL) {
        destroy_model_nodes_and_parts(&gCharacterModelSlots[slot]);
    }
    if (tex == 0x1100) {
        release_active_model_record(D_003BB520[slot]);
        release_assets_by_key_range(slot * 8 + 0x1100, 8);
    } else {
        release_assets_by_key_range(slot * 8 + 0x1000, 8);
    }
    obj->visible = 0; /* not drawn */
    *buf = NULL;
}

/* Frees the motion set (the character's animations) of character kind.
   Name: worked out from what it does.
   How the games differ: File 2's motion sets are 4 bytes longer each (0x1F48 against 0x1F44).
   Games: Both games.
   Versions: Japanese. */
void CharModel_ReleaseMotionSet(s32 kind) {
    release_char_motion_record(gCharacterMotionSets[kind]);
}

/* Loads character obj's model into slot slot from single files: it files the loaded pieces under the slot's numbers
   (from slot x 8 + 0x1000; see CharModel_ReleaseSlotAssets), then loads the list of pictures (textures) and the model
   for its character and costume.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void CharModel_LoadSlot(s32 slot, DrawObjFull *obj) {
    set_current_asset_registry_key(slot * 8 + 0x1000);
    select_actor_texture_list(obj, obj->character, obj->costume);
    load_character_model(obj, obj->character, obj->costume);
    initialize_or_restore_actor_slot_models(obj, obj->character);
}

/* Loads the character's motion set, if it is not loaded yet, unless a message (cutscene) is playing.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void CharModel_LoadMotionsUnlessMsg(DrawObjFull *obj) {
    if (gGame.msgPlaying == 0) {
        load_character_motion_set_if_empty(obj->character);
    }
}

/* Makes sure slot slot holds character obj's model when a scenario starts or a room reloads: keeps it when the
   character and its form (which of the character's models it uses) match what the slot holds, else frees the slot and
   loads the model again: from separate files, or from the packed files of many models (archives) when
   gOptions.useArchives is set. Motions are loaded only when no other slot holds the same character.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void CharModel_EnsureSlot(s32 slot, DrawObjFull *obj) {
    LoadedChars *p;
    s32 shared;
    u8 *kind;
    s32 i;
    s32 tex;

    p = &D_0070E4D0;
    shared = 0;
    for (i = 0; i < 8; i++) {
        if (p->slot[i].kind == obj->character) {
            shared = 1;
            break;
        }
    }
    kind = (u8 *)((slot << 1) + (s32)p + 4);
    if (*kind != 0xFF) {
        if (*kind != obj->character || p->slot[slot].high != obj->form) {
            if (p->slot[slot].high == 1) {
                tex = 0x1100;
            } else {
                tex = 0x1000;
            }
            CharModel_ReleaseSlotAssets(slot, obj, tex);
            CharModel_ReleaseMotionSet(*kind);
            flCompact();
        } else {
            initialize_or_restore_actor_slot_models(obj, obj->character);
            return;
        }
    }
    if (gOptions.useArchives == 0) {
        CharModel_LoadSlot(slot, obj);
        if (shared == 0) {
            CharModel_LoadMotionsUnlessMsg(obj);
        }
    } else {
        load_actor_nbd_textures_and_model(slot, obj);
        if (shared == 0) {
            CharModel_LoadMotionsUnlessMsg(obj);
        }
    }
    *kind = obj->character;
    p->slot[slot].high = obj->form;
    flCompact();
}

/* When the room to show differs from the one loaded: frees the old room models and the room's loaded pieces (those
   filed under the numbers 0x1800 to 0x1FFF), then loads the room's pictures, objects, effects and the shapes that
   stop movement (collision). Its three numbers are the scenario, room and variant (as in the room files' names,
   r%03d%02d%02d; the first parameter is named room but takes the scenario). Room_ReloadResources and the message
   (cutscene) loader call it; you see the new room after the loading screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Room_LoadResourcesIfChanged(u8 room, u8 a, u8 b) {
    LoadedChars *p;

    p = &D_0070E4D0;
    if (D_0070E4D0.room != room || p->sub1 != a || p->sub2 != b) {
        release_model_parts_keep_motion(D_004700F0);
        release_model_parts_keep_motion(D_0038E774);
        release_assets_by_key_range(0x1800, 0x800);
        flCompact();
        p->room = room;
        p->sub1 = a;
        p->sub2 = b;
        if (gOptions.useArchives == 0) {
            load_room_texture_list(room, a, b);
            flCompact();
            load_room_objects(room, a, b);
            flCompact();
            load_room_effects(room, a, b);
            flCompact();
        } else {
            load_room_nbd_bundle(room, a, b);
            load_room_effects(room, a, b);
            flCompact();
        }
        room_collision_load_adapter(room, a, b);
    }
}

#ifdef NON_MATCHING /* 9 words: the inner 'no detail' test fuses into one branch and one add has its operands swapped */
/* Frees the model and the motion set held in a character slot and marks the slot empty. The slot's record sits in
   the table of loaded characters (D_0070E4D0): two bytes per slot from byte 4, the character's number (0xFF for
   none) and its form. The pieces are freed from 0x1100 for form 1, else 0x1000. The cutscene start and end code
   calls it.
   Code note: an unfinished draft that does not yet rebuild the original exactly, so the game uses the original's
   code.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void CharModel_ClearSlot(s32 slot, DrawObjFull *obj) {
    u8 *base = (u8 *)&D_0070E4D0;
    u8 *high;
    s32 o = slot * 2;
    u8 *kind;
    s32 t;

    if (D_0070E4D4[o] != 0xFF) {
        high = &(o + base)[5];
        if (*high != 0xFF) {
            if (*high == 1) {
                t = 0x1100;
            } else {
                t = 0x1000;
            }
            CharModel_ReleaseSlotAssets(slot, obj, t);
            kind = (u8 *)(o + (s32)base) + 4;
            CharModel_ReleaseMotionSet(*kind);
            *kind = 0xFF;
            *high = 0xFF;
        } else {
            return;
        }
    }
}
#endif

/* When the room is left: frees the model of every enemy in the enemy list (only when called with a 1 and b 1 or -1;
   its one caller, Room_ReleaseModelsForChange, always passes 1 and -1), then empties the enemy pool, the store of
   enemy motions, and the enemy pool once more (the original does it twice).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Room_ReleaseEnemyModels(s32 a, s32 b) {
    DrawObjFull *o = gEnemyList;

    if (a == 1 && (b == 1 || b == -1)) {
        for (; o != NULL; o = o->next) {
            if (o->model != NULL) {
                release_model_and_node_ownership(o->model);
            }
        }
    }
    Enemy_EmptyPool();
    release_motion_store_pairs();
    Enemy_EmptyPool();
}

/* When the room is left (Room_ClearForLeaving): frees the enemy models, then clears the cached models and pictures:
   with a 0 the wider clear (func_005BB110 mode 4, groups 1 and 4, and the enemy motions), else the narrower one
   (mode 1, group 1 only). Which models each group holds is not known yet.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Room_ReleaseModelsForChange(s32 a) {
    Room_ReleaseEnemyModels(1, -1);
    if (a == 0) {
        func_005BB110(4, 1);
    } else {
        func_005BB110(1, 1);
    }
}

/* Loads the model of partner (NPC) slot slot: its model number and two more numbers the loaders take (a and b, not
   known yet). Before and after, it packs the used memory together. The NPC pool calls it when a computer-run character
   is made.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Npc_LoadModelSlot(u8 slot, u8 model, u8 a, u8 b) {
    flCompact();
    Npc_ModelLoadHook(slot, model, a);
    load_slot_character_model(slot, model, a, b);
    flCompact();
}

/* At the end of a room's loading (Room_FinishLoading): starts our player's entry into the room, the door walk-in or
   lift start that was waiting, through Char_StartDoorOrPose. The game record keeps which kind of entry (gGame.unk37)
   and which door (gGame.unk35). It runs only when an entry is waiting (gGame.unk2B not 0) and no message is playing.
   When gGame.unk64 is set (not known yet) it uses entry kind 1 at door 0. The kind is then cleared. You see your
   character walk in through the door.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Player_RunPendingInteraction(void) {
    DrawObjFull *p;

    if (gGame.unk2B != 0 && gGame.state != GAME_PHASE_PLAY_MESSAGE) {
        p = &gPlayers[gGame.playerNo];
        if (gGame.unk64 != 0) {
            gGame.unk35 = 0;
            gGame.unk37 = 1;
        }
        Char_StartDoorOrPose(gGame.unk37, gGame.unk35, p);
        gGame.unk37 = 0;
    }
}
