// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 ONLY | game > rooms > lights > lights_light_sets_f1.c */
/* GAME.BIN: the room's four light sets: groups of up to 32 lights the room's script switches on and off together
   (script ops such as Scr_LightOn). See lights.c for the lights themselves.

   File 2's copies are in lights_f2.c and lights_light_sets_f2.c. */

#include "common.h"
#include "options.h"
#include "item.h"
#include "object.h"
#include "gamedecl.h"
#include "thing.h"
#include "roomslot.h"
#include "collection_f2.h"
#include "game_rooms_lights_decls.h"
#include "scene.h"
#include "room_lights.h"




typedef struct {
    s32 version;        /* 0x0: 4 */
    s32 n;              /* 0x4 */
    s32 offs[1];        /* 0x8 */
} RoomSetFile;

extern s32 D_0023BF58;
extern u8 gLightSlotsUsed;
extern u8 gRoomLightsUsed;
extern void *gRoomLights[32];   /* the lights made from the entries */
extern u8 D_007131A0[];

void RoomLightSet_LightOff(u8 i);
void *allocate_lighting_primary_record(void *def, u8 group, u8 kind);
s32 Light_FreeSlot();

/* Puts out every light of the room and empties the lighting tables, ready for a new room's lights: no light set picked
   or in use (gSceneLights.pickedSet and lightSet, -1: none), both lists of 64 lights emptied with their counts
   (D_007131A0 and gRoomLightsUsed, the room's own lights; D_007123A0 and gLightSlotsUsed, the second set), the lights
   made from the light sets forgotten (gRoomLights), the 32 lights kept for cutscenes forgotten (D_007122A0), the
   cutscene light work cleared (D_0023BF58), and the offsets added to the scene's colours and lights cleared.
   What the player sees: the room goes dark until its own lights are put in.
   When the game runs it: as a room's light sets are loaded (RoomLightSet_Load), before the new sets are used. */
void RoomLightSet_Reset(void) {
    s32 i;

    gSceneLights.pickedSet = -1;
    D_0023BF5C = 0;
    memset(gRoomLights, 0, 0x80);
    memset(D_007131A0, 0, 0xE00);
    gRoomLightsUsed = 0;
    memset(D_007123A0, 0, 0xE00);
    gSceneLights.lightSet = -1;
    gLightSlotsUsed = 0;
    memset(gSceneLights.offset1, 0, sizeof(gSceneLights.offset1));
    memset(gSceneLights.offset2, 0, sizeof(gSceneLights.offset2));
    memset(&gSceneLights.nearLightOffset, 0, sizeof(gSceneLights.nearLightOffset));
    memset(&gSceneLights.mainLightOffset, 0, sizeof(gSceneLights.mainLightOffset));
    for (i = 31; i >= 0; i--) {
        D_007122A0[i] = 0;
    }
    D_0023BF58 = 0;
}

/* Loads the room's light sets from the room's light set file f, then resets the room's lights (RoomLightSet_Reset). A
   light set is a group of up to 32 lights the room's script can switch on and off together (and the room has up to
   four sets). For each set in the file: its mark (unk0, not 0 when the set is there), its count of lights (n), two
   blocks of settings whose use is not worked out yet (unk4, 0x34 bytes, and unk38, 0x38 bytes), and its lights (0x34
   bytes each: colours, place, falloff and reach). Only a file of version 4 is taken.
   What the player sees: nothing at once; the room's lights come from these sets.
   When the game runs it: as each room loads, when its lighting is read (load_room_lighting, before RoomLight_Load). */
void RoomLightSet_Load(RoomSetFile *f) {
    s32 i;
    s32 j;
    s32 n;
    s32 *off;
    RoomSetDef *d;
    RoomSet *s;

    s = gRoomLightSets;
    memset(s, 0, sizeof(gRoomLightSets));
    n = f->n;
    off = f->offs;
    if (f->version == 4) {
        for (i = 0; i < n; i++, s++, off++) {
            d = (RoomSetDef *)((u8 *)f + *off);
            /* the set's mark (not 0: there), its count of lights, two blocks of settings, then its lights */
            s->unk0 = d->unk0;
            s->n = d->n;
            memcpy(s->unk4, d->unk8, 0x34);
            memcpy(s->unk38, d->unk3C, 0x38);
            for (j = 0; j < s->n; j++) {
                memcpy(&s->entries[j], &d->entries[j], sizeof(LightDef));
            }
        }
        RoomLightSet_Reset();
    }
}

/* Picks the room's light set n (0 to 3) as the one RoomLightSet_LightOn and RoomLightSet_LightOff work on, when the set
   is there (gSceneLights.pickedSet).
   When the game runs it: as the room's default lights are switched on (instantiate_default_lighting_handles), and when
   a room script picks a light set (Scr_SelectLightSet). */
void RoomLightSet_Select(u8 n) {
    if (n < 4 && gRoomLightSets[n].unk0 != 0) { /* unk0: not 0 when the set is there */
        gSceneLights.pickedSet = n;
    }
}

/* Switches on light i of the picked light set: it becomes a light of the second set (the lights that light characters
   and items; kind 1, a light from a light set, in group 0, all of the room), kept in gRoomLights[i], and its mark goes
   on in the set's lit (one bit for each of its lights). A light that was already on is put out first; a light with no
   falloff (range 0 or less) is skipped, and nothing happens when no set is picked.
   What the player sees: a lamp of the room comes on and lights the characters.
   When the game runs it: as the room's default lights are switched on (instantiate_default_lighting_handles), and when
   a room script switches lights on (Scr_LightOn, Scr_AllLightsOn). */
void RoomLightSet_LightOn(u8 i) {
    RoomSet *s = &gRoomLightSets[gSceneLights.pickedSet];
    LightDef l;

    if (gSceneLights.pickedSet < 0 || s->unk0 == 0) {
        return;
    }
    if (s->entries[i].falloff <= 0.0f) {
        return;
    }
    RoomLightSet_LightOff(i);
    memcpy(l.color, s->entries[i].color, 0x10);
    memcpy(l.colorB, s->entries[i].colorB, 0x10);
    memcpy(l.pos, s->entries[i].pos, 0xC);
    l.falloff = s->entries[i].falloff;
    l.reach = s->entries[i].reach;
    gRoomLights[i] = allocate_lighting_primary_record(&l, 0, 1); /* group 0 (the whole room), kind 1 */
    s->lit |= 1 << i; /* light i of the set is on */
}

/* Switches off light i of the picked light set: its light of the second set is freed (Light_FreeSlot) and its mark in
   the set's lit is cleared.
   What the player sees: that lamp of the room goes out.
   When the game runs it: when a room script switches a light off (Scr_LightOff), and before a light is switched on
   again (RoomLightSet_LightOn). */
void RoomLightSet_LightOff(u8 i) {
    RoomSet *s = &gRoomLightSets[gSceneLights.pickedSet];

    if (gRoomLights[i] != NULL) {
        Light_FreeSlot(gRoomLights[i]);
    }
    s->lit &= ~(1 << i);
}
