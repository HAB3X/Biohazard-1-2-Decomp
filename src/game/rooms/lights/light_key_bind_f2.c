/* FILE 2 ONLY | game > rooms > lights > light_key_bind_f2.c */
/* File 2's LightKey_Bind: a cutscene's light keys put into its lights (File 1's copy is in lights_f1.c). */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "message.h"
#include "thing.h"
#include "motionm.h"
#include "room_lights.h"




/* Takes a cutscene's light key m for light i (File 2's copy of File 1's LightKey_Bind in lights_f1.c). A key is a
   light's setting at a time in the scene (its two colours, place, falloff and reach); each light has two lists of keys
   (D_0035FE60). A key of list 0 is remembered and, when given, put straight into the light: light i of the 32 the room
   keeps for its scenes (D_007122A0) gets its colours (turned from 0 to 255 into 0 to 1), place, reach and falloff (File
   2 sets the falloff to 0 when the key's byte 1, lit, is 0), its group of the room (byte 1: the floor's sub-kind under
   it) and its kind (byte 2: 2 or 3, by mark 1 of the key's flags). A key of list 1 is only remembered (the light is
   moved towards it later).
   What the player sees: a cutscene's lights change as its script says. When the game runs it: as a message scene (a
   cutscene) reaches a light change (Msg_RunLightChanges).
   Name: from a fan's label list.
   Code note: match: (kept this way to rebuild the original exactly) the place's address is kept in a variable, as the
   original works it out once for the copy and the floor test. */
void LightKey_Bind(LightKey *m, s8 i) {
    LightDef start;
    f32 *pos;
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
            pos = start.pos;
            *(Vec3 *)pos = m->pos;
            start.reach = m->reach;
            start.falloff = m->falloff;
            if (m->lit == 0) {
                start.falloff = 0.0f;
            }
            Coll_GetFloorSubKind(pos, &floorClass, 0xFF);
            slot = &D_007122A0[i & 0x1F];
            memcpy((*slot)->color, &start, sizeof(LightDef));
            (*slot)->group = floorClass;
            (*slot)->kind = (m->flags & 1) + 2;
        }
    } else {
        D_0035FE60[i][1] = m;
    }
}
