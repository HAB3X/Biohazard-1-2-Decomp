/* FILE 2 ONLY | game > rooms > lights > lights_drafts_f2.c */
/* File 2 behaviour drafts: readable C that does what the original does but is not byte-identical. Build with
   -DNON_MATCHING to compile them; the matching build ignores them. Today it holds File 2's LightKey_Bind, which does
   rebuild the original and is built as usual.

   Games: File 2 only.
   Versions: Japanese. */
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
#ifdef NON_MATCHING

#endif

/* A cutscene light's key record, and the block of values its light work starts from (0x34 bytes). */
typedef struct LightKey {
    u8 pad0[0x1 - 0x0];
    u8 unk1; /* 0x01 */
    u16 time; /* 0x02 */
    s16 flags; /* 0x04 */
    s16 list; /* 0x06 */
    f32 pos[3]; /* 0x08 */
    f32 unk14[3]; /* 0x14 */
    f32 unk20; /* 0x20 */
    u8 colorA[3]; /* 0x24 */
    u8 pad27[0x28 - 0x27];
    u8 colorB[3]; /* 0x28 */
    u8 pad2B[0x2C - 0x2B];
    f32 unk2C; /* 0x2C */
} LightKey;

typedef struct LightStart {
    f32 colorA[4];
    f32 colorB[4];
    f32 pos[3];
    f32 unk2C;
    f32 unk20;
} LightStart;

extern LightKey *D_0035FE60[][2]; /* per light: the key record of each of its two lists */
extern u8 *D_007122A0[32]; /* the light works */

/* Takes a cutscene's light key m for light i (File 2's copy of File 1's LightKey_Bind in lights_f1.c). A key is a
   light's setting at a time in the scene (its two colours, place, falloff and reach); each light has two lists of keys
   (D_0035FE60). A key of list 0 is remembered and, when given, put straight into the light: light i of the 32 the
   room keeps for its scenes (D_007122A0) gets its colours (turned from 0 to 255 into 0 to 1), place, reach (unk20,
   the key's number at byte 0x20) and falloff (unk2C, at byte 0x2C; File 2 sets the falloff to 0 when the key's byte 1,
   unk1, is 0), its group of the room (byte 1: the floor's sub-kind under it) and its kind (byte 2: 2 or 3, by mark 1
   of the key's flags). A key of list 1 is only remembered (the light is moved towards it later).
   What the player sees: a cutscene's lights change as its script says.
   When the game runs it: as a message scene (a cutscene) reaches a light change (Msg_RunLightChanges).
   Name: worked out from what it does (first given by a fan's label list).
   Code note: match: (kept this way to rebuild the original exactly) the place's address is kept in a variable, as the
   original works it out once for the copy and the floor test.

   Games: File 2 only.
   Versions: Japanese. */
void LightKey_Bind(LightKey *m, s8 i) {
    LightStart start;
    f32 *pos;
    u8 floorClass;
    u8 **slot;

    if (m->list == 0) {
        D_0035FE60[i][0] = m;
        if (m != NULL && D_007122A0 != NULL) {
            start.colorA[0] = m->colorA[0] / 255.0f;
            start.colorA[1] = m->colorA[1] / 255.0f;
            start.colorA[2] = m->colorA[2] / 255.0f;
            start.colorA[3] = 0.0f;
            start.colorB[0] = m->colorB[0] / 255.0f;
            start.colorB[1] = m->colorB[1] / 255.0f;
            start.colorB[2] = m->colorB[2] / 255.0f;
            start.colorB[3] = 0.0f;
            pos = start.pos;
            *(Vec3 *)pos = *(Vec3 *)m->pos;
            start.unk20 = m->unk20;
            start.unk2C = m->unk2C;
            if ((s8)m->unk1 == 0) {
                start.unk2C = 0.0f;
            }
            Coll_GetFloorSubKind(pos, &floorClass, 0xFF);
            slot = &D_007122A0[i & 0x1F];
            memcpy(*slot + 4, &start, 0x34);
            (*slot)[1] = floorClass;
            (*slot)[2] = (m->flags & 1) + 2;
        }
    } else {
        D_0035FE60[i][1] = m;
    }
}
#ifdef NON_MATCHING
#include "message.h"
#endif
