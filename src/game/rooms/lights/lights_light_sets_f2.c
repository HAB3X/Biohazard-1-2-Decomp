// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > rooms > lights > lights_light_sets_f2.c */
/* The room's light sets: switching each light on or off and picking the set (File 2). A light set is a group of up to
   32 lights the room's script can switch on and off together; D_3134CE is the set picked (-1: none). See
   lights_light_sets.c for File 1's copies and lights.c for the lights themselves.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "options.h"
#include "item.h"
#include "object.h"
#include "gamedecl.h"
#include "collection_f2.h"
#include "game_rooms_lights_f2_decls.h"

typedef struct {
    f32 color[4];       /* 0x00 */
    f32 unk10[4];       /* 0x10 */
    f32 pos[3];         /* 0x20 */
    f32 range;          /* 0x2C */
    f32 reach;          /* 0x30 */
} LightDef;
typedef struct {
    u16 unk0;           /* 0x000: (non-zero: present) */
    u16 n;              /* 0x002 */
    LightDef entries[32]; /* 0x004 */
    u32 lit;            /* 0x684: the entries made lights */
} RoomSet;
extern RoomSet gRoomLightSets[4];
extern void *gRoomLights[32];
void RoomLightSet_LightOff(u8 i);
void *allocate_lighting_primary_record(void *def, u8 group, u8 kind);
s32 Light_FreeSlot();

/* Switches on light i of the picked light set: it becomes a light of the second set (the lights that light characters
   and items; kind 1, a light from a light set, in group 0, all of the room), kept in gRoomLights[i], and its mark goes
   on in the set's lit (one bit for each of its lights). A light that was already on is put out first; a light with no
   falloff (range 0 or less) is skipped, and nothing happens when no set is picked.
   What the player sees: a lamp of the room comes on and lights the characters.
   When the game runs it: as the room's starting lights are switched on, and when a room script switches lights on
   (Scr_LightOnF2).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void RoomLightSet_LightOn(u8 i) {
    RoomSet *s = &gRoomLightSets[D_3134CE[0]];
    LightDef l;

    if (D_3134CE[0] < 0 || s->unk0 == 0) {
        return;
    }
    if (s->entries[i].range <= 0.0f) {
        return;
    }
    RoomLightSet_LightOff(i);
    memcpy(l.color, s->entries[i].color, 0x10);
    memcpy(l.unk10, s->entries[i].unk10, 0x10);
    memcpy(l.pos, s->entries[i].pos, 0xC);
    l.range = s->entries[i].range;
    l.reach = s->entries[i].reach;
    gRoomLights[i] = allocate_lighting_primary_record(&l, 0, 1); /* group 0 (the whole room), kind 1 */
    s->lit |= 1 << i; /* light i of the set is on */
}

/* Switches off light i of the picked light set: its light of the second set is freed (Light_FreeSlot) and its mark in
   the set's lit is cleared.
   What the player sees: that lamp of the room goes out.
   When the game runs it: when a room script switches a light off (Scr_LightOffF2), and before a light is switched on
   again (RoomLightSet_LightOn).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void RoomLightSet_LightOff(u8 i) {
    RoomSet *s = &gRoomLightSets[D_3134CE[0]];

    if (gRoomLights[i] != NULL) {
        Light_FreeSlot(gRoomLights[i]);
    }
    s->lit &= ~(1 << i);
}

/* Picks the room's light set n (0 to 3) as the one RoomLightSet_LightOn and RoomLightSet_LightOff work on, when the
   set is there (its mark unk0 not 0); D_3134CE keeps the pick.
   When the game runs it: as the room's starting lights are switched on, and when a room script picks a light set
   (Scr_SelectLightSetF2).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void RoomLightSet_Select(u8 n) {
    if (n < 4 && gRoomLightSets[n].unk0 != 0) {
        D_3134CE[0] = n;
    }
}
