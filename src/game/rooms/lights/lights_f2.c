/* FILE 2 ONLY | game > rooms > lights > lights_f2.c */
/* File 2's room lighting: resetting and loading the room's light sets, and its short-lived lights (flashes).

   Words used here (see lights.c): a light of the "second set" (D_007123A0) lights characters and items; a light of
   the room's own list (D_007131A0) lights the scenery. A preset (LightDef) is a light's colours, falloff and reach
   kept in the game's data. A task is a small job the game runs once a frame; the light tasks here (the code at
   0x005A8F20, 0x005A90B0 and 0x005A92B0, not in C yet) keep their lights for a moment and then free them. A group of
   the room is the floor sub-kind under a point: it says which part of the room a light lights. Feature 0xAE is one
   of File 2's game features that can be switched off (disabled_feature_query_zero): with it off, no flash lights are
   made.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "item.h"
#include "options.h"
#include "vu0.h"
#include "zone.h"
#include "object.h"
#include "game.h"
#include "thing.h"
#include "job.h"
#include "collection_f2.h"
#include "game_rooms_lights_decls.h"
#include "game_rooms_lights_f2_decls.h"

#define D_003134CE (*(s8 *)0x3134CE)
#define D_003134CD (*(s8 *)0x3134CD)
extern u8 gRoomLights[];
extern u8 D_007131A0[];
extern s32 D_007122A0[];

/* A light as the light records take it; only its position is set here. */
typedef struct {
    f32 head[8]; /* 0x00 */
    Vec3 pos; /* 0x20 */
    f32 tail[2]; /* 0x2C */
} LightDef;

/* The light tasks' records (a Job): the auxiliary light, or the actor the light belongs to, and the primary one. */
typedef struct {
    u8 pad0[0x24];
    void *aux; /* 0x24 */
    s32 primary; /* 0x28 */
} LightTask;

/* A list of gRoomLightSets: its id, how many entries it has and the entries of 0x34 bytes. */
typedef struct {
    s16 id; /* 0x00 */
    u16 count; /* 0x02 */
    u8 items[0x684]; /* 0x04 */
} ItemListF2;
extern LightDef D_0072DA80;
extern LightDef D_0072DAC0;
extern ItemListF2 gRoomLightSets[];
s32 allocate_lighting_primary_record(LightDef *def, u8 group, u8 kind);
void RoomLights_Reset(void);
extern LightDef D_0072D980;
extern LightDef D_0072DA40;

extern s8 D_0023BF64;

/* Puts out every light of the room and empties the lighting tables, ready for a new room's lights (File 2's copy of
   File 1's RoomLightSet_Reset): no light set picked or in use (D_003134CE and D_003134CD, -1: none), both lists of 64
   lights emptied with their counts (D_007131A0 and D_24B1BC, the room's own lights; D_007123A0 and D_24B1B8, the
   second set), the lights made from the light sets forgotten (gRoomLights), the 32 lights kept for cutscenes
   forgotten (D_007122A0), the cutscene light work cleared (D_24B1B0), and D_24B1B4, D_3134A0, D_3134AC, D_003062A4 and
   D_003062B0 cleared (lighting values whose use is not worked out yet). It also sets the four players' countdowns
   D_3134E4 (used by the owner timer task, OwnerTimer_Task) to -1, none running, and their four marks D_3134E8 to 0.
   What the player sees: the room goes dark until its own lights are put in.
   When the game runs it: as a room's light sets are loaded (RoomLightSets_Load), before the new sets are used.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void RoomLights_Reset(void) {
    s32 i;

    D_003134CE = -1;
    D_24B1B4 = 0;
    memset(gRoomLights, 0, 0x80);
    memset(D_007131A0, 0, 0xE00);
    D_24B1BC = 0;
    memset(D_007123A0, 0, 0xE00);
    D_003134CD = -1;
    D_24B1B8 = 0;
    memset(D_3134A0, 0, 8);
    memset(D_3134AC, 0, 8);
    memset(D_003062B0, 0, 0xC);
    memset(D_003062A4, 0, 0xC);
    for (i = 31; i >= 0; i--) {
        D_007122A0[i] = 0;
    }
    D_3134E4[3] = -1;
    D_24B1B0 = 0;
    D_3134E4[2] = -1;
    D_3134E4[1] = -1;
    D_3134E4[0] = -1;
    D_3134E8[3] = 0;
    D_3134E8[2] = 0;
    D_3134E8[1] = 0;
    D_3134E8[0] = 0;
}

/* Loads the room's light sets from the room's light set file (File 2's copy of RoomLightSet_Load): a light set is a
   group of lights the room's script can switch on and off together. It empties gRoomLightSets (0x1A20 bytes: four
   sets of 0x684 bytes each), and, for a file of version 4, copies each set's mark (id), its count of lights and its
   lights (0x34 bytes each: colours, place, falloff and reach; they start 0x74 bytes into the set's record in the
   file); then it resets the room's lights (RoomLights_Reset).
   What the player sees: nothing at once; the room's lights come from these sets.
   When the game runs it: as each room loads, when its lighting is read.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void RoomLightSets_Load(s32 *data) {
    s32 i;
    s32 j;
    s32 count;
    s32 *offsets;
    u8 *src;
    ItemListF2 *list;

    list = gRoomLightSets;
    memset(list, 0, 0x1A20);
    count = data[1];
    offsets = data + 2;
    if (data[0] == 4) {
        for (i = 0; i < count; i++, list++, offsets++) {
            j = 0;
            src = (u8 *)data + *offsets;
            list->id = *(s32 *)src;
            list->count = *(s32 *)(src + 4);
            for (; j < list->count; j++) {
                memcpy(list->items + j * 0x34, src + j * 0x34 + 0x74, 0x34);
            }
        }
        RoomLights_Reset();
    }
}

/* Lights a short flash at pos for actor a: the preset D_0072D980 placed there becomes both a light of the second set
   and one of the room's lights, in the group of the floor the actor stands on, and a light task (the code at
   0x005A8F20) keeps the two for a moment and then frees them. Nothing happens while feature 0xAE is off.
   What the player sees: the flash of the shot lights the character and the room around it.
   When the game runs it: when a character fires (the shooting code at 0x00631EE0, not in C yet, which then calls
   Shot_Fire): the shot's muzzle flash.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Light_SpawnFlash(ActorF2 *a, Vec3 *pos) {
    LightDef def;
    LightTask *task;

    def = D_0072D980;
    if (disabled_feature_query_zero(0xAE) == 0) {
        def.pos = *pos;
        if ((task = create_callback_task(NULL, Light_StepTwoFrameFlash)) != NULL) {
            task->primary = allocate_lighting_primary_record(&def, a->floorSubKind, 0);
            task->aux = allocate_lighting_auxiliary_record(&def, a->floorSubKind);
        }
    }
}

/* Lights a flash at pos that goes with actor a: the preset D_0072DA40 placed there becomes a light of the second set,
   in the group of the floor the actor stands on, and a light task (the code at 0x005A90B0) keeps it with the actor
   (at byte 0x24 of the task) for a moment and then frees it. Nothing happens while feature 0xAE is off.
   What the player sees: a light that stays with the character for a moment.
   When the game runs it: from the code at 0x00553460 and 0x006D6AF0 (not in C yet; what for is not worked out yet).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Light_SpawnFollowFlash(ActorF2 *a, Vec3 *pos) {
    LightDef def;
    LightTask *task;

    def = D_0072DA40;
    if (disabled_feature_query_zero(0xAE) == 0) {
        def.pos = *pos;
        if ((task = create_callback_task(NULL, func_005A90B0)) != NULL) {
            task->primary = allocate_lighting_primary_record(&def, a->floorSubKind, 0);
            task->aux = a;
        }
    }
}

/* Lights a short flash at pos: the preset D_0072DA80 placed there becomes both a light of the second set and one of
   the room's lights, in the group of the floor under pos, and a light task (the code at 0x005A8F20) keeps the two for
   a moment and then frees them. Nothing happens while feature 0xAE is off.
   What the player sees: a flash lights the characters and the room around that point.
   When the game runs it: from the code at 0x005B22E0 (not in C yet; what for is not worked out yet).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Light_SpawnFlashAtPos(Vec3 *pos) {
    LightDef def;
    LightTask *task;
    u8 group;

    def = D_0072DA80;
    if (disabled_feature_query_zero(0xAE) == 0) {
        def.pos = *pos;
        if ((task = create_callback_task(NULL, Light_StepTwoFrameFlash)) != NULL) {
            Coll_GetFloorSubKind((f32 *)pos, &group, 0xFF);
            task->primary = allocate_lighting_primary_record(&def, group, 0);
            task->aux = allocate_lighting_auxiliary_record(&def, group);
        }
    }
}

/* Lights a flash at pos for actor a while it uses an item (action 2, step 0x12; which item is not worked out yet),
   or for no actor: the preset D_0072DAC0 placed there becomes a light of the second set, in the group of the floor
   the actor stands on, and a light task (the code at 0x005A92B0) keeps it with the actor. An actor in any other step
   gets no light, and nothing happens while feature 0xAE is off.
   What the player sees: a flash at the character as the item is used.
   When the game runs it: from the code at 0x00628FB0 (not in C yet; what for is not worked out yet).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Light_SpawnActionFlash(ActorF2 *a, Vec3 *pos) {
    LightDef def;
    LightTask *task;

    def = D_0072DAC0;
    if (disabled_feature_query_zero(0xAE) == 0) {
        if (a != NULL) {
            if (a->act[0] == 2) {
                if (a->act[1] != 0x12) {
                    return;
                }
            } else {
                return;
            }
        }
        def.pos = *pos;
        if ((task = create_callback_task(NULL, Task_FlickerLightThenFade)) != NULL) {
            task->primary = allocate_lighting_primary_record(&def, a->floorSubKind, 0);
            task->aux = a;
        }
    }
}

/* Frees light p of the room's own list (one 0x38-byte light of D_007131A0): clears it and counts it off
   (D_0023BF64), when it is there and in use. Out: 1 when it was freed, else 0. File 2's copy of func_006808F0.
   What the player sees: that light of the room goes out.
   When the game runs it: when a light task ends and frees its lights (the code at 0x005A8F20, not in C yet).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0068E550(u8 *p) {
    if (D_0023BF64 <= 0) {
        return 0;
    }
    if (p != NULL && *p != 0) {
        memset(p, 0, 0x38);
        D_0023BF64--;
        return 1;
    }
    return 0;
}
