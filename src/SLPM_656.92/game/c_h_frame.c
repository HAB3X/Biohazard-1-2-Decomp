#include "common.h"
#include "ver.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "item.h"
#include "model.h"
#include "effect.h"
#include "gamedecl.h"

extern u16 D_0048AFB4[][6];
extern u16 D_0048AFB6[][6];
extern u8 D_004747C0[][0x60];
void *Zone_FindDoor(u8 id);

/* Returns a number from 0 to 6 for an interaction by the room's masks and its door's state. */
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id) {
    s32 bit = 1 << (u16)id;
    u16 room = D_00306590.unk1C;
    u16 *w;

    w = &D_0048AFB4[room][0];
    if (*w & bit) {
        return 1;
    }
    w = &D_0048AFB0[room][0];
    if (*w & bit) {
        return 2;
    }
    w = &D_0048AFB6[room][0];
    if (*w & bit) {
        return 3;
    }
    if (Zone_FindDoor(id) == NULL) {
        return 0;
    }
    switch (D_004747C0[(u16)id][1]) {
    case 0:
        return 4;
    case 1:
        return 5;
    case 2:
        return 6;
    }
    return 0;
}
