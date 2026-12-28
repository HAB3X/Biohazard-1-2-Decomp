/* BOTH GAMES | include > char_start_through_door_decls.h */
#ifndef CHAR_START_THROUGH_DOOR_DECLS_H
#define CHAR_START_THROUGH_DOOR_DECLS_H

#include "common.h"
#include "world_state.h"
#include "object.h"
#include "clearbytes.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "thing.h"
#include "vu0.h"
#include "room_model_keys.h"
#include "collection_f2.h"
#include "crow_actions.h"
#include "engine_maths_decls.h"
#include "engine_sound_decls.h"
#include "game_types.h"
#include "game_enemies_scissortail_decls.h"
#include "game_enemies_placement_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "game_enemies_type_58_decls.h"
#include "alpha_hunter_actions.h"
#include "not_sorted_yet_f1_decls.h"
#include "contact_damage_f1.h"
#include "enums/condition.h"
#include "enums/character.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"
#include "ctrl.h"

/* A door's trigger zone as the door-approach code reads it (an entry of the zone list, kind 0). */
typedef struct DoorTrigger {
    u8 pad0[0x28];
    struct DoorTrigger *next;   /* 0x28 */
    u8 pad2C[4];
    u8 kind;                    /* 0x30: 0 for a door */
    u8 pad31[0x40 - 0x31];
    s32 id;                     /* 0x40: the door's switch */
    s32 room2;                  /* 0x44: the room on the other side */
    s32 id2;                    /* 0x48: its switch there */
    s32 model;                  /* 0x4C: whose matrix (D_00470090) */
    s32 shape;                  /* 0x50: its entry in D_0023A8F0, gDoorStandOffsets */
    s32 type;                   /* 0x54 */
    s32 yaw;                    /* 0x58 */
    u8 pad5C[4];
    s32 state;                  /* 0x60: 0-3 */
} DoorTrigger;
/* A character or enemy as the door-approach code sees it. */
typedef struct {
    u8 pad0[2];
    u8 type;                    /* 0x02: 0 walking through, 1 waiting, 2 other kinds that open doors */
    u8 character;               /* 0x03 */
    u8 pad4[0x38 - 4];
    f32 pos[3];                 /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                    /* 0x092 */
    u8 pad94[0xAB8 - 0x94];
    u8 atDoor;                  /* 0xAB8 */
    u8 motion;                  /* 0xAB9 */
    u8 padABA;
    s8 doorModel;               /* 0xABB */
    f32 startPos[3];            /* 0xABC: where it was when it reached the door */
    s32 doorYaw;                /* 0xAC8 */
    f32 reach;                  /* 0xACC */
} DoorActor;
extern DoorTrigger *gZoneList;
extern u8 D_00470090[];
extern u8 gDoorOpen[];
extern f32 gDoorStandOffsets[][3];
extern f32 gDoorWalkOffsets[][3];
void RoomCamera_SetOverride(s8 s);
#define DOOR_MATRIX(d) ((f32 *)(D_00470090 + ((d)->model << 6) + 0xB20))
#define DOOR_REACH 168.0f
/* Gives the bits of `mask` that are on in the flags `set`: not 0 when any is.
   match: a helper, not a plain "&": it gives the original's operand order.
   Games: Both games.
   Versions: Japanese. */
static inline s32 IsFlagged(u16 set, s32 mask) {
    return set & mask;
}
#ifdef VERSION_F2
extern f32 D_00719580[][3];
extern f32 gDoorEnemyOffsets[][3];
#endif

#endif
