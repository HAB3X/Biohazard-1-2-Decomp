/* FILE 1 ONLY | game > rooms > lights > lights_f1.c */
/* File 1's short-lived lights (a flash where something hits or breaks, a light that follows an enemy) and the binding
   of a cutscene's light keys.

   Words used here (see lights.c): a light of the "second set" (D_007123A0) lights characters and items; a light of the
   room's own list (D_007131A0) lights the scenery. A preset (LightDef) is a light's colours, falloff and reach kept in
   the game's data. A task is a small job the game runs once a frame; the light tasks here (Task_FadeOutRoomLights and
   func_005A7D70) keep their lights for a moment and then free them. A group of the room is the floor sub-kind under a
   point (Coll_GetFloorSubKind) or the one an actor stands in (its byte 0x175): it says which part of the room a light
   lights. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "uiscreen.h"
#include "job.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "game_rooms_lights_f1_decls.h"
#include "room_lights.h"

extern LightDef D_006EC1B0;
s32 allocate_lighting_primary_record(LightDef *def, u8 group, u8 kind);
extern LightDef D_006EC1F0;
s32 allocate_lighting_auxiliary_record(LightDef *def, u8 group);
extern LightDef D_006EC130;
typedef struct {
    u8 pad[0x175];
    u8 group;
} GroupView;
extern LightDef D_006EC0F0;

extern s8 gRoomLightsUsed;




/* Lights a short flash at pos for actor t: the preset D_006EC0F0 placed there becomes both a light of the second set
   (in the actor's group of the room, byte 0x175) and one of the room's lights (in the group of the floor the actor
   stands on), and a light task (Task_FadeOutRoomLights) keeps the two for a moment and then frees them.
   What the player sees: a flash lights the character and the room around it.
   When the game runs it: when a character is hit at a door (Char_StepDoorHit).
   Name: a fan's label list: "dual pool" is the two lists of lights, "transient" that it lasts only a moment. */
void construct_positioned_dual_pool_transient(Thing *t, f32 *pos) {
    LightDef l = D_006EC0F0;
    u8 *task;

    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, Task_FadeOutRoomLights)) != NULL) {
        /* match: (kept this way to rebuild the original exactly) the two groups are read in two different ways; read
           one way for both, the game would read the byte only once. The task keeps the second set's light at byte
           0x28 and the room's light at byte 0x24. */
        *(s32 *)(task + 0x28) = allocate_lighting_primary_record(&l, ((GroupView *)t)->group, 0);
        *(s32 *)(task + 0x24) = allocate_lighting_auxiliary_record(&l, t->floorSubKind);
    }
}

/* Lights a short white flash at pos: the preset D_006EC130 placed there becomes both a light of the second set and one
   of the room's lights, in the group of the floor under pos, and a light task (Task_FadeOutRoomLights) keeps the two
   for a moment and then frees them. As Light_SpawnBlueAt, with the white preset.
   What the player sees: a white flash lights the characters and the room around that point.
   When the game runs it: when a shot flies and is replaced (Shot_FlyStraightThenReplace) and when enemy type 58
   breaks (Enemy58_BreakWithLight, Enemy58_BreakWithLightAndVanish).
   Name: from a fan's label list. */
void Light_SpawnWhiteAt(f32 *pos) {
    LightDef l = D_006EC130;
    u8 *task;
    u8 sub;

    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, Task_FadeOutRoomLights)) != NULL) {
        /* the group: the floor's sub-kind under pos; the task keeps the two lights at bytes 0x28 and 0x24 */
        Coll_GetFloorSubKind(pos, &sub, 0xFF);
        *(s32 *)(task + 0x28) = allocate_lighting_primary_record(&l, sub, 0);
        *(s32 *)(task + 0x24) = allocate_lighting_auxiliary_record(&l, sub);
    }
}

/* Lights an orange light at pos that goes with actor t: the preset D_006EC1B0 placed there becomes a light of the
   second set, in the group of the floor the actor stands on, and a light task (func_005A7D70, which runs
   Task_FlickerThenFadeLight) keeps it, with the actor at byte 0x24 of the task.
   What the player sees: an orange flickering glow at the enemy as it appears.
   When the game runs it: as enemy type 60 appears (Enemy60_AppearStep).
   Name: a fan's label list; "surface tagged" is the floor's group. */
void construct_actor_surface_tagged_orange(Thing *t, f32 *pos) {
    LightDef l = D_006EC1B0;
    u8 *task;

    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, func_005A7D70)) != NULL) {
        *(s32 *)(task + 0x28) = allocate_lighting_primary_record(&l, t->floorSubKind, 0);
        *(Thing **)(task + 0x24) = t;
    }
}

/* Lights a short blue flash at pos: the preset D_006EC1F0 placed there becomes both a light of the second set and one
   of the room's lights, in the group of the floor under pos (its sub-kind), and a light task
   (Task_FadeOutRoomLights) keeps the two for a moment and then frees them.
   What the player sees: a blue flash lights the characters and the room around that point.
   When the game runs it: when a room job starts a shot effect with its light (Job_SpawnShotEffectAndLight).
   Name: from a fan's label list. */
void Light_SpawnBlueAt(f32 *pos) {
    LightDef l = D_006EC1F0;
    u8 *task;
    u8 sub;

    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, Task_FadeOutRoomLights)) != NULL) {
        /* the group: the floor's sub-kind under pos; the task keeps the two lights at bytes 0x28 and 0x24 */
        Coll_GetFloorSubKind(pos, &sub, 0xFF);
        *(s32 *)(task + 0x28) = allocate_lighting_primary_record(&l, sub, 0);
        *(s32 *)(task + 0x24) = allocate_lighting_auxiliary_record(&l, sub);
    }
}

/* Frees light p of the room's own list (one 0x38-byte light of D_007131A0): clears it and counts it off
   (gRoomLightsUsed), when it is there and in use. Out: 1 when it was freed, else 0. The room-list partner of
   Light_FreeSlot.
   What the player sees: that light of the room goes out.
   When the game runs it: when a light task ends and frees its lights (Task_FadeOutRoomLights). */
s32 func_006808F0(u8 *p) {
    if (gRoomLightsUsed <= 0) {
        return 0;
    }
    if (p != NULL && *p != 0) {
        memset(p, 0, 0x38);
        gRoomLightsUsed--;
        return 1;
    }
    return 0;
}

/* Takes a cutscene's light key m for light i. A key is a light's setting at a time in the scene (its two colours,
   place, falloff and reach); each light has two lists of keys (D_0035FE60). A key of list 0 is remembered and, when
   given, put straight into the light: light i of the 32 the room keeps for its scenes (D_007122A0) gets its colours
   (turned from 0 to 255 into 0 to 1), place, falloff and reach, its group of the room (byte 1: the floor's sub-kind
   under it) and its kind (byte 2: 2 or 3, by mark 1 of the key's flags; what each kind does for a room light is not
   worked out yet). A key of list 1 is only remembered (LightKey_Interpolate moves the light towards it).
   What the player sees: a cutscene's lights change as its script says.
   When the game runs it: as a message scene (a cutscene) reaches a light change (Msg_RunLightChanges).
   Name: from a fan's label list. */
void LightKey_Bind(LightKey *m, s8 i) {
    LightDef start;
    u8 floorClass;
    RoomLight **slot;

    if (m->list == 0) {
        D_0035FE60[i][0] = m;
        if (m != NULL && D_007122A0 != NULL) {
            start.color[0] = m->colorA[0] / 255.0f;
            start.color[1] = m->colorA[1] / 255.0f;
            start.color[2] = m->colorA[2] / 255.0f;
            start.color[3] = 0.0f;
            start.colorB[0] = m->colorB[0] / 255.0f;
            start.colorB[1] = m->colorB[1] / 255.0f;
            start.colorB[2] = m->colorB[2] / 255.0f;
            start.colorB[3] = 0.0f;
            *(Vec3 *)start.pos = m->pos;
            start.reach = m->reach;
            start.falloff = m->falloff;
            Coll_GetFloorSubKind(start.pos, &floorClass, 0xFF);
            slot = &D_007122A0[i & 0x1F];
            memcpy((*slot)->color, &start, sizeof(LightDef));
            (*slot)->group = floorClass;
            (*slot)->kind = (m->flags & 1) + 2;
        }
    } else {
        D_0035FE60[i][1] = m;
    }
}
