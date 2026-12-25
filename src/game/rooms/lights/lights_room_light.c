/* BOTH GAMES | game > rooms > lights > lights_room_light.c */
/* The room's lighting setups and the room's light lists (both games).

   A room has up to 16 lighting setups (D_003ACD80, LightSet below, read from the room's light file): each holds the
   fog's start and end (in game units), the colours (the mode 0 fog colour, the ambient colours of modes 1 and 2), the
   shadow setting, the direction of a light, and the scene's first light of the second set, b[0]. One of them is the
   room's at a time (RoomLight_SetCurrent); the camera and the cutscenes change it. See lights.c for the lights
   themselves.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "gamedecl.h"
#include "scene.h"
#include "ver.h"
#include "options.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "collection_f2.h"
#include "game_rooms_lights_decls.h"

typedef struct {
    s32 used;           /* 0x00 */
    f32 fogNear;        /* 0x04 */
    f32 fogFar;         /* 0x08 */
    u32 ambient;        /* 0x0C: 0xRRGGBB */
    u32 colorA;         /* 0x10 */
    u32 colorB;         /* 0x14 */
    u32 unk18;          /* 0x18: Scene.unk32C (low byte; not worked out yet) and the shadow setting (high half) */
    u16 rx;             /* 0x1C */
    u8 pad1E[2];
    u16 ry;             /* 0x20 */
    u8 pad22[2];
    u8 unk24[0x10];     /* 0x24: light b[0]'s colour */
    u8 unk34[0x10];     /* 0x34: light b[0]'s second colour */
    u8 unk44[0x10];     /* 0x44: light b[0]'s words 5 to 8 (not worked out yet) */
    s32 unk54;          /* 0x54: light b[0]'s angle up and down */
    s32 unk58;          /* 0x58: light b[0]'s angle round */
    s32 unk5C;          /* 0x5C: the scene's flags (1: the second set follows the camera) */
} LightSet;             /* 0x60 */

typedef struct {
    s32 version;        /* 2 */
    s32 n;
    s32 offs[1];
} LightFile;

extern LightSet D_003ACD80[16];

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);

extern u8 D_007131A0[];
extern s8 D_0023BF64;
extern void *D_007122A0[];
extern void *D_0023BF58;
void *allocate_lighting_primary_record(void *def, u8 group, u8 kind);
typedef struct {
    s32 a;
    s32 b;
} LightPair;
extern LightPair D_0035FE60[32];

/* Makes lighting setup n (one of the room's 16, D_003ACD80) the room's, unless it already is: its fog's start and end,
   its fog colour (mode 0's, kept in ambient[]), its two ambient colours (color1 and color2, red, green, blue, fully
   seen), unk32C and the shadow setting, the scene's light direction unk320 (the light's base direction D_006EC0D8
   turned by the setup's two angles), light b[0]'s colours and words 5 to 8, its two angles, and the scene's flags.
   A setup that is not there (n of 16 or more, or one not in use) changes nothing, but n is still noted as the
   current one (unk31D).
   What the player sees: the room's fog, light and shadows change (for example when the camera moves to another part
   of the room).
   When the game runs it: when the room's light file is loaded (RoomLight_Load, setup 0), when the room's default
   lights are switched on, when the camera changes (RoomCam_ChooseAndUpdate), and from cutscenes (Msg_RunRoomLights,
   Msg_RunSectionMoves) and the fog flash (Effect_UpdateFogFlash).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RoomLight_SetCurrent(u8 n) {
    LightSet *l;
    f32 m[16];
    Vec3 dir = D_006EC0D8;

    l = &D_003ACD80[n];
    if (gSceneLights.unk31D == n) {
        return;
    }
    if (n < 16 && l->used != 0) {
        /* the colours come as one number each: red in the third byte, green in the second, blue in the first */
        gSceneLights.fogNear = l->fogNear;
        gSceneLights.fogFar = l->fogFar;
        gSceneLights.ambient[0] = l->ambient >> 16;
        gSceneLights.ambient[1] = l->ambient >> 8;
        gSceneLights.ambient[2] = l->ambient;
        gSceneLights.color1[0] = l->colorA >> 16;
        gSceneLights.color1[1] = l->colorA >> 8;
        gSceneLights.color1[2] = l->colorA;
        gSceneLights.color1[3] = 0xFF;
        gSceneLights.color2[0] = l->colorB >> 16;
        gSceneLights.color2[1] = l->colorB >> 8;
        gSceneLights.color2[2] = l->colorB;
        gSceneLights.color2[3] = 0xFF;
        gSceneLights.unk32C = (u8)l->unk18;
        gSceneLights.shadows = l->unk18 >> 16; /* how each kind of character casts its shadow */
        /* the scene's light direction: the base direction turned by the setup's two angles */
        Mtx_SetAngles(l->rx, l->ry, 0, (Mat44 *)m);
        flvecApplyMat33((f32 *)&gSceneLights.unk320, &dir.x, m);
        /* light b[0]: its colour, second colour and words 5 to 8 (16 bytes each), then its two angles */
        memcpy(&gSceneLights.b[0].w[1], l->unk24, 0x10);
        memcpy(&gSceneLights.b[0].w[9], l->unk34, 0x10);
        memcpy(&gSceneLights.b[0].w[5], l->unk44, 0x10);
        gSceneLights.angB[0].x = l->unk54;
        gSceneLights.angB[0].y = l->unk58;
        gSceneLights.flags = l->unk5C;
    }
    gSceneLights.unk31D = n;
}

/* Loads the room's lighting setups from the room's light file f (version 2 only): up to 16 setups of 0x60 bytes
   each, then, after them, the colour behind everything (fogColor: one number, red in its third byte, green in the
   second, blue in the first). Then setup 0 becomes the room's (RoomLight_SetCurrent).
   What the player sees: the room's first fog and lighting.
   When the game runs it: as each room loads, when its lighting is read (load_room_lighting, after the light sets).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RoomLight_Load(LightFile *f) {
    s32 version;
    s32 i;
    s32 n;
    s32 *off;
    LightSet *l;
    u32 w;

    off = (s32 *)f;
    version = f->version;
    n = f->n;
    l = D_003ACD80;
    off += 2;
    memset(l, 0, sizeof(D_003ACD80));
    if (version == 2) {
        if (n == 0) {
            return;
        }
    } else {
        return;
    }
    for (i = 0; i < n; i++, off++, l++) {
        memcpy(l, (u8 *)f + *off, sizeof(LightSet));
    }
    memcpy(&w, (u8 *)off + n * sizeof(LightSet), 4);
    gSceneLights.fogColor[2] = w;
    gSceneLights.fogColor[0] = w >> 16;
    gSceneLights.fogColor[1] = w >> 8;
    RoomLight_SetCurrent(0);
}

/* Takes a free light of the room's own list (D_007131A0, the 64 lights that light the scenery: 0x38 bytes each),
   marks it in use (its first byte 1) and counts it in D_0023BF64. Out: the light, or none (NULL, a pointer to
   nothing) when all 64 are in use.
   When the game runs it: whenever a light of the room's list is made (allocate_lighting_auxiliary_record).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u8 *Light_AllocRecord(void) {
    s32 i;
    u8 *e;
    u8 *r = NULL;

    if (D_0023BF64 >= 0x40) {
        return r;
    }
    for (i = 0; i < 64; i++) {
        e = &D_007131A0[i * 0x38];
        if (*e == 0) {
            r = e;
            *e = 1;
            D_0023BF64++;
            break;
        }
    }
    return r;
}

/* Switches on the room's starting lights: picks light set 0 and switches on all 32 of its lights (the room's lamps),
   makes lighting setup 0 the room's, then makes 32 lights of the second set (kind 3, group 0) for the room's
   cutscenes to move (D_007122A0, which LightKey_Bind fills) and one light of the room's list for the cutscene light
   work (D_0023BF58).
   What the player sees: the room's lamps come on as it appears.
   When the game runs it: as each room loads, after its light files are read (load_room_lighting).
   Name: worked out from what it does (first given by a fan's label list; the "handles" are the lights it makes).

   Games: Both games.
   Versions: Japanese. */
void instantiate_default_lighting_handles(void) {
    s32 i;

    RoomLightSet_Select(0);
    for (i = 0; i < 32; i++) {
        RoomLightSet_LightOn(i);
    }
    RoomLight_SetCurrent(0);
    for (i = 0; i < 32; i++) {
        D_007122A0[i] = allocate_lighting_primary_record(0, 0, 3);
    }
    D_0023BF58 = allocate_lighting_auxiliary_record(0, 0);
}

/* Forgets the cutscene's light keys: for each of the 32 cutscene lights, the key it starts from and the key it moves
   towards (D_0035FE60, two for each light; see LightKey_Bind).
   What the player sees: nothing by itself; a new cutscene starts with no light changes left over.
   When the game runs it: as a message scene (a cutscene) loads its resources (Msg_LoadResources).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void clear_light_pairs(void) {
    s32 i;
    LightPair *p;

    for (i = 0; i < 32; i++) {
        p = &D_0035FE60[i];
        p->a = 0;
        p->b = 0;
    }
}

/* Lights what is drawn at point p by the two strongest lights of the second set there
   (select_top_two_eligible_lights), in the group of the room of the floor under p (its sub-kind,
   Coll_GetFloorSubKind).
   What the player sees: an enemy is lit by the lamps near it.
   When the game runs it: as each enemy's shadow is drawn (draw_enemy_shadow).
   Name: worked out from what it does (first given by a fan's label list; the "sector" is the floor's group).

   Games: Both games.
   Versions: Japanese. */
void sample_position_sector(f32 *p) {
    u8 sub;

    Coll_GetFloorSubKind(p, &sub, 0xFF);
    select_top_two_eligible_lights(p, sub);
}
