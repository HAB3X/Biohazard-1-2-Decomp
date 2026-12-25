// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > rooms > lights > lights.c */
/* GAME.BIN: the scene's lights, fog and camera defaults.

   How the game lights a scene: the renderer (the graphics library that draws each frame) takes up to three lights at
   a time (render states 0x5A, 0x5B and 0x5C; FLRENDER_LIGHT0 to LIGHT2 in Capcom's own names), an ambient colour
   (0xE, FLRENDER_AMBIENT: the light that reaches everything), and fog (0xF the fog colour, 0x10 and 0x11 where the
   fog starts and ends, in game units). gSceneLights (scene.h) holds two sets of three lights, a[] and b[], and the
   colours for three lighting modes:
     mode 0  the lights a[] pointed by angles, with fog (publish_primary_scene_light_directions)
     mode 1  the colour color1 as ambient and light a[0] (Lights_ApplyPrimaryColour)
     mode 2  the colour color2 as ambient and the lights b[] (Lights_ApplySecondSet)
   Each light is 26 numbers (0x68 bytes): w[1] to w[3] its colour (red, green, blue, 0 to 1), w[9] to w[11] a second
   colour, w[13] to w[15] the way it points, w[16] to w[18] where it is, w[20] how far it reaches; the others are not
   worked out yet. enable[] says, for each light (a[0] to a[2], then b[0] to b[2]), 0 off, 1 on and pointed by
   angles each time, 2 on as it was set.
   The room's own lights are two lists of 64 (RoomLight): D_007131A0, the room's lights for the scenery, and
   D_007123A0, the "second set" of lights that light characters and items (lamps, flashes, a burning enemy).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "scene.h"
#include "object.h"
#include "model.h"
#include "enemy.h"
#include "camera.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "effect_parts.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "collection_f2.h"
#include "hit_shapes.h"
#include "room_change_decls.h"
#include "shared_decls.h"
#include "queen_leech_actions.h"
#include "lights_decls.h"

/* A light of the room (0x38 bytes): one entry of either list of 64. */
typedef struct {
    u8 on;              /* 0x00 */
    u8 group;           /* 0x01: 0: any */
    u8 kind;            /* 0x02: (the second set) 0 point, 2 off, 3/4 ... */
    u8 pad3;
    f32 color[4];       /* 0x04 */
    f32 unk14[4];       /* 0x14 */
    f32 pos[3];         /* 0x24 */
    f32 range;          /* 0x30: its falloff (0: off) */
    f32 reach;          /* 0x34: (the second set) how far it reaches */
} RoomLight;

/* Clears n bytes (the game's inline loop). */
#define CLEAR(p, n)                                                                         \
    {                                                                                       \
        u8 *q_ = (u8 *)(p);                                                                 \
        s32 n_ = (n);                                                                       \
        if (q_ != NULL) {                                                                   \
            do {                                                                            \
                *q_++ = 0;                                                                  \
            } while (--n_ != 0);                                                            \
        }                                                                                   \
    }

/* The parts of the current room's data (D_00470090) the lights read: for each of the room's 24 groups (parts of the
   room drawn together), a group number for the lights (groupArg) and a point (groupPos) where its light is judged. */
typedef struct {
    u8 unk0[0x2B38];
    u8 groupArg[0x18];      /* 0x2B38 */
    f32 groupPos[0x18][3];  /* 0x2B50 */
} RoomGroups;

extern s8 D_0023BF64;                /* how many of D_007131A0 are in use */
extern s8 gLightSlotsUsed;
extern RoomLight D_007131A0[64];
extern RoomLight D_007123A0[64];     /* the second set (the two strongest light the characters) */
extern u8 gRoomLights[0x80];

extern RoomGroups D_00470090;

f32 score_light_payload(f32 *l, f32 *p);
void select_top_two_eligible_lights(f32 *p, s32 group);
void publish_global_light_parameter_blocks(void);

void Lights_Init(void);
/* Sets up the scene's lighting and fog to the game's starting values, and empties the room's light lists. No light of
   a room is lit until the room's own light sets are loaded.
   What the player sees: nothing by itself; it gives every room the same plain start (white and grey lights, dark
   fog) before the room's own lighting is put in.
   When the game runs it: when a game starts and every part of the game is cleared (Game_ClearAllSubsystems).
   What it sets (the lines below keep the original's own order, which mixes the lights):
     a[0]  colour white (1, 1, 1), second colour grey (0.2), reach 100 game units, the rest 0; on as set (enable 2)
     a[1], a[2]  colour grey (0.2), second colour 0.01, pointing straight back (0, 0, -1); on, pointed by angles
     b[0]  colour grey (0.2), second colour 0.01, pointing straight back; on, pointed by angles
     b[1]  colour white, second colour 0.1, pointing straight back, at the place (1785, 132, 340), reach 0.01; on as set
     b[2]  colour white, no second colour, pointing straight back, at 0, reach 0.01; on as set
     the renderer's ambient colour: grey 0x80 (render state 0xE)
     fog: colour black, from 100 to 4300 game units; ambient[] (mode 0's fog colour, see below) 7, 10, 20, 0x80
     color1 (mode 1's ambient) white 0xFF; color2 (mode 2's ambient) grey 0x80; every offset, unk304 and unk310 0
     both lists of 64 lights and their counts emptied; gRoomLights (the room's light sets) emptied
     mode -1 (none sent to the renderer yet), unk31D and unk31E -1, unk32C 1, flags 0 (the second set does not follow
     the camera), unk320, unk324 and unk328 0 (what those six hold is not worked out yet)
   Name: worked out from what it does.
   Code note: not yet rebuilt exactly (NON_MATCHING): 58 of the original's 325 compiled instructions differ; the values
   are the same, but the original works out the numbers (0x4304, 0x6F9 as decimals) and writes the colours in another
   order, so the game uses the original's own code.

   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING
void Lights_Init(void) {
    gSceneLights.a[0].w[7] = 0;
    gSceneLights.a[0].w[6] = 0;
    gSceneLights.a[0].w[3] = 1.0f;
    gSceneLights.a[0].w[20] = 100.0f;
    gSceneLights.a[0].w[2] = 1.0f;
    gSceneLights.a[0].w[1] = 1.0f;
    gSceneLights.a[0].w[5] = 0;
    gSceneLights.a[0].w[0] = 0;
    gSceneLights.a[0].w[18] = 0;
    gSceneLights.b[1].w[17] = 132.0f;
    gSceneLights.a[0].w[17] = 0;
    gSceneLights.b[1].w[18] = 340.0f;
    gSceneLights.a[0].w[16] = 0;
    gSceneLights.a[0].w[19] = 0;
    gSceneLights.a[0].w[21] = 0;
    gSceneLights.b[1].w[16] = 1785;
    gSceneLights.a[1].w[7] = 0;
    gSceneLights.a[1].w[6] = 0;
    gSceneLights.a[1].w[5] = 0;
    gSceneLights.a[1].w[13] = 0;
    gSceneLights.a[1].w[14] = 0;
    gSceneLights.a[1].w[15] = -1.0f;
    gSceneLights.a[1].w[0] = 0;
    gSceneLights.a[2].w[7] = 0;
    gSceneLights.a[2].w[6] = 0;
    gSceneLights.a[2].w[5] = 0;
    gSceneLights.a[2].w[13] = 0;
    gSceneLights.a[2].w[14] = 0;
    gSceneLights.a[2].w[15] = -1.0f;
    gSceneLights.a[2].w[0] = 0;
    gSceneLights.enable[0] = 2;
    gSceneLights.enable[2] = 1;
    gSceneLights.enable[1] = 1;
    gSceneLights.enable[3] = 1;
    gSceneLights.b[0].w[7] = 0;
    gSceneLights.b[0].w[6] = 0;
    gSceneLights.b[0].w[5] = 0;
    gSceneLights.b[0].w[13] = 0;
    gSceneLights.b[0].w[14] = 0;
    gSceneLights.b[0].w[15] = -1.0f;
    gSceneLights.b[0].w[0] = 0;
    gSceneLights.b[1].w[3] = 1.0f;
    gSceneLights.b[1].w[2] = 1.0f;
    gSceneLights.b[1].w[1] = 1.0f;
    gSceneLights.b[1].w[7] = 0;
    gSceneLights.b[1].w[6] = 0;
    gSceneLights.b[1].w[5] = 0;
    gSceneLights.b[1].w[13] = 0;
    gSceneLights.b[1].w[14] = 0;
    gSceneLights.b[1].w[15] = -1.0f;
    gSceneLights.b[2].w[15] = -1.0f;
    gSceneLights.b[1].w[0] = 0;
    gSceneLights.a[1].w[19] = 0;
    gSceneLights.a[1].w[21] = 0;
    gSceneLights.b[2].w[11] = 0;
    gSceneLights.b[2].w[10] = 0;
    gSceneLights.b[2].w[9] = 0;
    gSceneLights.b[2].w[3] = 1.0f;
    gSceneLights.b[2].w[2] = 1.0f;
    gSceneLights.b[2].w[1] = 1.0f;
    gSceneLights.b[2].w[7] = 0;
    gSceneLights.b[2].w[6] = 0;
    gSceneLights.b[2].w[5] = 0;
    gSceneLights.b[2].w[13] = 0;
    gSceneLights.b[2].w[14] = 0;
    gSceneLights.b[2].w[0] = 0;
    gSceneLights.b[2].w[18] = 0;
    gSceneLights.b[2].w[17] = 0;
    gSceneLights.b[2].w[16] = 0;
    gSceneLights.b[2].w[19] = 0;
    gSceneLights.b[2].w[21] = 0;
    gSceneLights.enable[5] = 2;
    gSceneLights.enable[4] = 2;
    gSceneLights.a[0].w[11] = 0.2f;
    gSceneLights.a[0].w[10] = 0.2f;
    gSceneLights.a[0].w[9] = 0.2f;
    gSceneLights.a[1].w[11] = 0.01f;
    gSceneLights.a[1].w[10] = 0.01f;
    gSceneLights.a[1].w[9] = 0.01f;
    gSceneLights.a[1].w[3] = 0.2f;
    gSceneLights.a[1].w[2] = 0.2f;
    gSceneLights.a[1].w[1] = 0.2f;
    gSceneLights.a[2].w[11] = 0.01f;
    gSceneLights.a[2].w[10] = 0.01f;
    gSceneLights.a[2].w[9] = 0.01f;
    gSceneLights.a[2].w[3] = 0.2f;
    gSceneLights.a[2].w[2] = 0.2f;
    gSceneLights.a[2].w[1] = 0.2f;
    gSceneLights.b[0].w[11] = 0.01f;
    gSceneLights.b[0].w[10] = 0.01f;
    gSceneLights.b[0].w[9] = 0.01f;
    gSceneLights.b[0].w[3] = 0.2f;
    gSceneLights.b[0].w[2] = 0.2f;
    gSceneLights.b[0].w[1] = 0.2f;
    gSceneLights.b[1].w[11] = 0.1f;
    gSceneLights.b[1].w[10] = 0.1f;
    gSceneLights.b[1].w[9] = 0.1f;
    gSceneLights.b[1].w[20] = 0.01f;
    gSceneLights.b[2].w[20] = 0.01f;
    flSetRenderState(0xE, 0xFF808080);
    gSceneLights.fogColor[0] = 0;
    gSceneLights.unk31D = -1;
    gSceneLights.fogNear = 100.0f;
    gSceneLights.fogColor[1] = 0;
    gSceneLights.fogColor[2] = 0;
    gSceneLights.ambient[0] = 7;
    gSceneLights.ambient[1] = 0xA;
    gSceneLights.ambient[2] = 0x14;
    gSceneLights.ambient[3] = 0x80;
    gSceneLights.color1[0] = 0xFF;
    gSceneLights.fogFar = 4300;
    gSceneLights.color1[1] = 0xFF;
    gSceneLights.color1[2] = 0xFF;
    gSceneLights.color1[3] = 0xFF;
    gSceneLights.color2[3] = 0xFF;
    gSceneLights.color2[0] = 0x80;
    gSceneLights.color2[1] = 0x80;
    gSceneLights.color2[2] = 0x80;
    memset(&gSceneLights.offset1, 0, sizeof(gSceneLights.offset1));
    memset(&gSceneLights.offset2, 0, sizeof(gSceneLights.offset2));
    memset(&gSceneLights.unk310, 0, sizeof(gSceneLights.unk310));
    memset(&gSceneLights.unk304, 0, sizeof(gSceneLights.unk304));
    memset(&gSceneLights.offset0, 0, sizeof(gSceneLights.offset0));
    memset(D_007131A0, 0, sizeof(D_007131A0));
    D_0023BF64 = 0;
    memset(D_007123A0, 0, sizeof(D_007123A0));
    gLightSlotsUsed = 0;
    D_0023BF5C = 0;
    memset(gRoomLights, 0, sizeof(gRoomLights));
    gSceneLights.unk328 = 0;
    gSceneLights.unk31E = -1;
    gSceneLights.mode = -1;
    gSceneLights.unk32C = 1;
    gSceneLights.unk324 = 0;
    gSceneLights.unk320 = 0;
    gSceneLights.flags = 0;
}
#endif

/* Adds a value to one part of a colour (red, green, blue or alpha, each 0 to 255) and keeps the result within 0 to
   255 (a sum below 0 becomes 0, above 255 becomes 255). The three lighting modes use it to add a room's colour
   offsets before they hand a colour to the renderer.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline s16 clamp_color(s16 c, s16 add) {
    s16 v;

    v = c + add;
    return v < 0 ? 0 : v > 0xFF ? 0xFF : v;
}

static void add_rgb_vectors(Vec3 *out, Vec3 *v, Vec3 *a);

/* Lighting mode 0: points the lights from their angles and hands the fog to the renderer.
   For each of the three lights of each set that is on and pointed by angles (enable 1): the light points the way its
   angles turn the base direction (D_006EC0C8, the way a light points at angle 0). The second set's lights (b[0] to
   b[2]) all follow the camera instead (they point the way the camera looks) while flag 1 of gSceneLights is set and
   no message scene plays. Then it sends the fog: ambient[] plus offset0[] as the fog colour (render state 0xF), the
   fog's start and end (0x10, 0x11; the end is moved 1 game unit on when both are the same), the fade colour 0x67 set
   to white, and fogColor[] as the colour behind everything (0x14, FLRENDER_BACKCOLOR).
   What the player sees: the room's light directions and its fog.
   When the game runs it: when the drawing code asks for mode 0 (Lights_SetMode) and another mode was current.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void publish_primary_scene_light_directions(void) {
    Mat44 m;
    f32 v[3];
    s32 i;
    s16 r;
    s16 g;
    s16 b;
    s16 a;
    f32 far;

    for (i = 0; i < 3; i++) {
        if (gSceneLights.enable[i] == 1) {
            Mtx_SetAngles(gSceneLights.angA[i].x, gSceneLights.angA[i].y, gSceneLights.angA[i].z, &m);
            flvecApplyMat33((Vec3 *)v, &D_006EC0C8, &m);
            gSceneLights.a[i].w[13] = v[0];
            gSceneLights.a[i].w[14] = v[1];
            gSceneLights.a[i].w[15] = v[2];
        }
        if (gSceneLights.enable[i + 3] == 1) {
            if ((gSceneLights.flags & 1) && gGame.msgPlaying == 0) {
                Vec3_Sub((Vec3 *)v, &gCamera.target, &gCamera.pos);
                flvecNormalize((Vec3 *)v);
            } else {
                Mtx_SetAngles(gSceneLights.angB[i].x, gSceneLights.angB[i].y, gSceneLights.angB[i].z, &m);
                flvecApplyMat33((Vec3 *)v, &D_006EC0C8, &m);
            }
            gSceneLights.b[i].w[13] = v[0];
            gSceneLights.b[i].w[14] = v[1];
            gSceneLights.b[i].w[15] = v[2];
        }
    }
    /* the fog colour: ambient[] plus its offsets, each part kept within 0 to 255 */
    r = clamp_color(gSceneLights.ambient[0], gSceneLights.offset0[0]);
    g = clamp_color(gSceneLights.ambient[1], gSceneLights.offset0[1]);
    b = clamp_color(gSceneLights.ambient[2], gSceneLights.offset0[2]);
    a = clamp_color(gSceneLights.ambient[3], gSceneLights.offset0[3]);
    flSetRenderState(0xF, b | (g << 8 | (a << 24 | r << 16))); /* FLRENDER_FOGCOLOR */
    flSetRenderState(0x10, *(u32 *)&gSceneLights.fogNear); /* FLRENDER_FOGSTART: where the fog begins */
    far = gSceneLights.fogFar;
    if (gSceneLights.fogNear == far) { /* the fog may not start and end at one place */
        far += 1.0f;
    }
    flSetRenderState(0x11, *(u32 *)&far); /* FLRENDER_FOGEND: where it is thickest */
    flSetRenderState(0x67, -1); /* FLRENDER_FADECOLOR: white, fully seen */
    /* FLRENDER_BACKCOLOR: the colour behind everything, from fogColor[] */
    flSetRenderState(0x14, gSceneLights.fogColor[2] |
                               ((gSceneLights.fogColor[0] << 16) | 0xFF000000 | (gSceneLights.fogColor[1] << 8)));
}

/* Lighting mode 1: sends color1 plus its offsets (offset1[], each part kept within 0 to 255) as the renderer's ambient
   colour (render state 0xE), and the first light a[0] as the renderer's first light (0x5A) when it is on.
   What the player sees: models drawn in this mode are lit by that one light and colour.
   When the game runs it: when the drawing code asks for mode 1 (Lights_SetMode) and another mode was current.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Lights_ApplyPrimaryColour(void) {
    s16 r;
    s16 g;
    s16 b;
    s16 a;

    r = clamp_color(gSceneLights.color1[0], gSceneLights.offset1[0]);
    g = clamp_color(gSceneLights.color1[1], gSceneLights.offset1[1]);
    b = clamp_color(gSceneLights.color1[2], gSceneLights.offset1[2]);
    a = clamp_color(gSceneLights.color1[3], gSceneLights.offset1[3]);
    flSetRenderState(0xE, b | (g << 8 | (a << 24 | r << 16))); /* FLRENDER_AMBIENT */
    if (gSceneLights.enable[0] != 0) {
        flSetRenderState(0x5A, (u32)&gSceneLights.a[0]); /* FLRENDER_LIGHT0: light a[0] */
    }
}

/* Lighting mode 2: sends color2 plus its offsets (offset2[]) as the renderer's ambient colour (render state 0xE), and
   the second set's lights as the renderer's three lights (0x5A to 0x5C) when they are on. The first, b[0], is sent
   with unk304 (a colour, red, green and blue) added to both its colours, each part kept within 0 to 1; what sets
   unk304 is not worked out yet.
   What the player sees: models drawn in this mode are lit by the second set's lights.
   When the game runs it: when the drawing code asks for mode 2 (Lights_SetMode) and another mode was current.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Lights_ApplySecondSet(void) {
    Light l;
    s16 r;
    s16 g;
    s16 b;
    s16 a;

    r = clamp_color(gSceneLights.color2[0], gSceneLights.offset2[0]);
    g = clamp_color(gSceneLights.color2[1], gSceneLights.offset2[1]);
    b = clamp_color(gSceneLights.color2[2], gSceneLights.offset2[2]);
    a = clamp_color(gSceneLights.color2[3], gSceneLights.offset2[3]);
    flSetRenderState(0xE, b | (g << 8 | (a << 24 | r << 16))); /* FLRENDER_AMBIENT */
    if (gSceneLights.enable[3] != 0) {
        /* a copy of b[0] with unk304 added to its two colours */
        memcpy(&l, &gSceneLights.b[0], sizeof(Light));
        add_rgb_vectors((Vec3 *)&l.w[1], (Vec3 *)&gSceneLights.b[0].w[1], &gSceneLights.unk304);
        add_rgb_vectors((Vec3 *)&l.w[9], (Vec3 *)&gSceneLights.b[0].w[9], &gSceneLights.unk304);
        flSetRenderState(0x5A, (u32)&l); /* FLRENDER_LIGHT0 */
    }
    if (gSceneLights.enable[4] != 0) {
        flSetRenderState(0x5B, (u32)&gSceneLights.b[1]); /* FLRENDER_LIGHT1 */
    }
    if (gSceneLights.enable[5] != 0) {
        flSetRenderState(0x5C, (u32)&gSceneLights.b[2]); /* FLRENDER_LIGHT2 */
    }
}

/* Sets the lighting mode (0, 1 or 2, see the top of this file) unless it is already set, so the renderer is told only
   when the mode changes.
   What the player sees: the right lighting for what is drawn next: the room, the characters, effects.
   When the game runs it: as each frame is drawn, before each kind of model (Ingame_RenderFrame, Effect_Draw and
   others).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Lights_SetMode(s32 mode) {
    if (gSceneLights.mode != mode) {
        switch (mode) {
        case 0:
            publish_primary_scene_light_directions();
            break;
        case 1:
            Lights_ApplyPrimaryColour();
            break;
        case 2:
            Lights_ApplySecondSet();
            break;
        }
        gSceneLights.mode = mode;
    }
}

#ifdef VERSION_F2
extern u8 Character_DrawBlobShadow[];
#endif
/* Draws a blob shadow (a round dark patch) under character o: on the floor below its shadow point, 3 game units above
   the floor, when that floor is less than 10 game units below the character's feet (the floor is looked for from 50
   game units above them). Nothing is drawn while a message scene plays (D_0048BF88 set), or when the character has no
   shadow definition (unk1A8, its shadow's points or size) or a size of 0 (the second of its two-byte numbers).
   What the player sees: the round shadow under a character's feet.
   When the game runs it: as each character's shadow is drawn (choose_actor_auxiliary_geometry), when the scene asks
   for a blob.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void queue_ground_projected_effect(DrawObjFull *o) {
    f32 p[3];
    u8 kind;

    /* it has a shadow definition with a size above 0, and no message scene plays */
    if (o->unk1A8 != 0 && (f32)((s16 *)o->unk1A8)[1] > 0.0f && D_0048BF88[0] == 0) {
        set_shadow_from_shadow_def(o); /* where its shadow point is this frame */
        p[0] = o->shadowX;
        p[2] = o->shadowZ;
        p[1] = 50.0f + o->pos[1];
        p[1] = Coll_GetFloorHeight(p, &kind, 0xFF);
        if (p[1] < 10.0f + o->pos[1]) {
            p[1] += 3.0f;
#ifdef VERSION_F2
            DrawCb_AddByCameraDistance(Character_DrawBlobShadow, o, p);
#else
            DrawCb_AddByCameraDistance(Character_DrawBlobShadow, o, p);
#endif
        }
    }
}

/* The task that holds a light record with the actor it follows. */
typedef struct {
    u8 pad0[0x24];
    Thing *owner;     /* 0x24 */
    RoomLight *light; /* 0x28 */
} LightTask;

/* The surface group byte of an actor. */
typedef struct {
    u8 pad0[0x175];
    u8 surfaceGroup; /* 0x175 */
} SurfaceGroupView;

RoomLight *allocate_lighting_primary_record(void *def, u8 group, u8 kind);

/* Lights an orange light at pos for actor t: a light of the second set built from the orange preset (File 1's
   D_006EC170, File 2's D_0072DA00: its colours and reach), in the actor's group of the room (byte 0x175 of the actor),
   and a task (a small job the game runs once a frame) that keeps it with the actor (the code at 0x005A7D30, not in C
   yet). An actor that is not in step 0xB of its action 2 (using an item; which item makes the orange light is not
   worked out yet) gets no light, and in File 2 none is made while game feature 0xAE is switched off (one of the
   features disabled_feature_query_zero tests).
   What the player sees: an orange glow around the character for the moment.
   When the game runs it: from the orange light effect (Effect_StepOrangeLight).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void create_orange_light_task(Thing *t, Vec3 *pos) {
    /* Each game has its own copy of the orange preset. */
#ifdef VERSION_F2
    LightDef l = D_0072DA00;
#else
    LightDef l = D_006EC170;
#endif
    LightTask *task;

#ifdef VERSION_F2
    if (disabled_feature_query_zero(0xAE) != 0) {
        return;
    }
#endif
    if (t != NULL && (t->act[0] != 2 || t->act[1] != 0xB)) {
        return;
    }
    *(Vec3 *)l.pos = *pos;
    if ((task = create_callback_task(0, func_005A7D30)) != NULL) {
        task->light = allocate_lighting_primary_record(&l, ((SurfaceGroupView *)t)->surfaceGroup, 0);
        task->owner = t;
    }
}

/* Draws o's shadow the way the scene says for its kind: the model's own shape cast on the floor (queue_drop_shadow;
   only when the model has its shadow data, unk1460 at 0x1460 of the model) or a blob (queue_ground_projected_effect).
   The scene's shadows setting (gSceneLights.shadows) has two bits, a number 0 to 3, for each kind: bits 1 and 2 our
   own player and the computer-controlled partners, bits 4 and 8 the other players, bits 0x10 and 0x20
   the NPCs (type 1), bits 0x40 and 0x80 the enemies (type 2). For each: 0 the model's own shadow, 2 a blob, 1 and 3
   none. An enemy kind with no shadow data gets a blob instead.
   What the player sees: the shadows under characters and enemies.
   When the game runs it: as each character, NPC and enemy is drawn (draw_object_shadow, draw_enemy_shadow).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void choose_actor_auxiliary_geometry(DrawObjFull *o) {
    s32 m;

    switch (o->type) {
    case 0:
        if (o->npcModel != 0) {
            m = gSceneLights.shadows & 3;
            if (m == 0 || m == 2) {
                queue_ground_projected_effect(o);
            }
        } else if (o->kind == gGame.playerNo) {
            m = gSceneLights.shadows & 3;
            if (m == 0) {
                if (((Slot1468 *)o->model)->unk1460 != NULL) {
                    queue_drop_shadow(o);
                }
            } else if (m == 2) {
                queue_ground_projected_effect(o);
            }
        } else {
            m = (gSceneLights.shadows & 0xC) >> 2;
            if (m == 0) {
                if (((Slot1468 *)o->model)->unk1460 != NULL) {
                    queue_drop_shadow(o);
                }
            } else if (m == 2) {
                queue_ground_projected_effect(o);
            }
        }
        break;
    case 1:
        if (((Slot1468 *)o->model)->unk1460 != NULL) {
            m = (gSceneLights.shadows & 0x30) >> 4;
            if (m == 0) {
                queue_drop_shadow(o);
            } else if (m == 2) {
                queue_ground_projected_effect(o);
            }
        }
        break;
    case 2:
        m = (gSceneLights.shadows & 0xC0) >> 6;
        if (m == 0) {
#ifdef VERSION_F2
            if (gThingKinds[o->kind].defs[FIELD(o, u16, 0xBD2)].hasData == 0
                    || ((Slot1468 *)o->model)->unk1460 == NULL) {
#else
            if (gThingKinds[o->kind].defs[o->virusHold3].hasData == 0 || ((Slot1468 *)o->model)->unk1460 == NULL) {
#endif
                queue_ground_projected_effect(o);
            } else {
                queue_drop_shadow(o);
            }
        } else if (m == 2) {
            queue_ground_projected_effect(o);
        }
        break;
    }
}

/* Makes room light i (D_007131A0[i]) the renderer's first light: its colours, place and reach go into light a[0],
   which is sent as render state 0x5A when a[0] is on; a number outside 0 to 63, or a light that is off, clears a[0]
   instead (no light). Then no mode is current, so the next Lights_SetMode sends its lights again.
   What the player sees: the nearest bright lamp of the room lights what is drawn next.
   When the game runs it: when the room's brightest light at a point is picked (scan_sixty_four_auxiliary_lights).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void publish_selected_auxiliary_light_payload(s32 i) {
    RoomLight *l;

    if (i >= 0 && i < 64) {
        l = &D_007131A0[i];
        if (l->on) {
            /* its colour (four numbers, 16 bytes), second colour (16 bytes) and place (three numbers, 12 bytes) */
            memcpy(&gSceneLights.a[0].w[1], l->color, 0x10);
            memcpy(&gSceneLights.a[0].w[9], l->unk14, 0x10);
            memcpy(&gSceneLights.a[0].w[16], l->pos, 0xC);
            gSceneLights.a[0].w[20] = l->range;
        } else {
            memset(&gSceneLights.a[0], 0, 0x68); /* off: the whole light (0x68 bytes) cleared */
        }
    } else {
        memset(&gSceneLights.a[0], 0, 0x68);
    }
    if (gSceneLights.enable[0] != 0) {
        flSetRenderState(0x5A, (u32)&gSceneLights.a[0]); /* FLRENDER_LIGHT0 */
    }
    gSceneLights.mode = -1;
}

/* Picks the brightest of the room's 64 lights (D_007131A0) at point p and makes it the renderer's first light
   (publish_selected_auxiliary_light_payload). Only lights that are on and have a falloff (range) count, and only those
   of this group of the room: a group of 0 (asked or the light's own) matches any. Brightness is score_light_payload's.
   What the player sees: a part of the room is lit by the lamp nearest it.
   When the game runs it: as the room's parts are drawn (draw_room_parts), and for each group of the room when the
   caller does not light it itself (route_global_light_publication).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void scan_sixty_four_auxiliary_lights(f32 *p, s32 group) {
    RoomLight *l;
    f32 max;
    f32 v;
    s16 best;
    s16 i;

    best = -1;
    i = 0;
    max = 0.0f;
    for (; i < 64; i++) {
        l = &D_007131A0[i];
        if (l->on == 0 || l->range == 0.0f) {
            continue;
        }
        if (group != 0 && l->group != 0 && (group & 0xFF) != (l->group & 0xFF)) {
            continue;
        }
        v = score_light_payload(l->color, p);
        if (max < v) {
            max = v;
            best = i;
        }
    }
    publish_selected_auxiliary_light_payload(best);
}

/* Takes a free light of the second set (D_007123A0, the 64 lights that light characters and items), marks it on and
   counts it in gLightSlotsUsed. Out: the light, or none (NULL, a pointer to nothing) when all 64 (0x40) are in use.
   When the game runs it: whenever a light of the second set is made (allocate_lighting_primary_record).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
RoomLight *Light_AllocSlot(void) {
    s32 i;
    RoomLight *l;
    RoomLight *r = NULL;

    if (gLightSlotsUsed >= 0x40) {
        return r;
    }
    for (i = 0; i < 64; i++) {
        l = &D_007123A0[i];
        if (l->on == 0) {
            r = l;
            l->on = 1;
            gLightSlotsUsed++;
            break;
        }
    }
    return r;
}

/* Frees light l of the second set: clears it and counts it off. Out: 1 when it was on, else 0.
   What the player sees: that light goes out.
   When the game runs it: when a lamp, flash or burning light ends (Task_FlickerThenFadeLight, Task_PlaceDoorLight)
   and when a script turns a light of the room's light sets off (RoomLightSet_LightOff).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Light_FreeSlot(RoomLight *l) {
    if (gLightSlotsUsed <= 0) {
        return 0;
    }
    if (l != NULL && l->on != 0) {
        memset(l, 0, sizeof(RoomLight));
        gLightSlotsUsed--;
        return 1;
    }
    return 0;
}

/* Makes a light of the second set (Light_AllocSlot): def, when given, fills it from its colour on (0x34 bytes: its
   colours, place, falloff and reach), and the light gets its group of the room and its kind (0 a point light, 2 off,
   3 and 4 two other kinds, see select_top_two_eligible_lights). Out: the light, or none when all are in use.
   When the game runs it: when something lights up: the orange, white and blue lights, the flashes, the door lights and
   the room's light sets (RoomLightSet_LightOn).
   Name: worked out from what it does (first given by a fan's label list; "primary" is the second set's light, the one
   that lights characters).

   Games: Both games.
   Versions: Japanese. */
RoomLight *allocate_lighting_primary_record(void *def, u8 group, u8 kind) {
    RoomLight *l;

    if ((l = Light_AllocSlot()) != NULL) {
        if (def != NULL) {
            memcpy(l->color, def, 0x34);
        }
        l->group = group;
        l->kind = kind;
    }
    return l;
}

/* How bright light l is at point p: the brightest of its red, green and blue, divided by the distance times the light's
   falloff (l[11], its range); at a distance of 0 it is multiplied by 0.001 instead (D_00239CA8). l is the light from
   its colour on, so l[8] to l[10] is its place. Out: the brightness, or -1 when either is missing.
   When the game runs it: for each room light, as scan_sixty_four_auxiliary_lights picks the brightest.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
f32 score_light_payload(f32 *l, f32 *p) {
    f32 k;
    f32 d;
    f32 m;

    if (l == NULL || p == NULL) {
        return -1.0f;
    }
    d = flvecCalcDistance(l + 8, p);
    if (d == 0.0f) {
        k = D_00239CA8;
    } else {
        k = 1.0f / (l[11] * d);
    }
    m = l[0];
    if (m < l[1]) {
        m = l[1];
    }
    if (m < l[2]) {
        m = l[2];
    }
    return k * m;
}

/* How bright light l is at point p: its brightest of red, green and blue, times a share that falls smoothly from 1 at
   the light to 0 at its reach (l[12]): the cosine of a quarter turn times the share of the reach (D_00239CDC turns
   that share into an angle), so it fades slowly near the light and faster further out. Beyond the reach, or with no
   reach, 0. l is the light from its colour on (l[8] to l[10] its place). Out: the brightness, or -1 when either is
   missing.
   When the game runs it: for each light of the second set, as select_top_two_eligible_lights picks the two strongest.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
f32 evaluate_cosine_radial_light_weight(f32 *l, f32 *p) {
    f32 r = 0.0f;
    f32 d;
    f32 m;

    if (l == NULL || p == NULL) {
        return -1.0f;
    }
    if (l[12] == 0.0f) {
        return r;
    }
    d = flvecCalcDistance(l + 8, p);
    if (d <= l[12]) {
        r = flCos(D_00239CDC * (d / l[12]));
        m = l[0];
        if (m < l[1]) {
            m = l[1];
        }
        if (m < l[2]) {
            m = l[2];
        }
        r *= m;
    }
    return r;
}
/* Picks the two strongest lights of the second set (D_007123A0) at point p and makes them the renderer's second and
   third lights (b[1] and b[2]), then sends those two (render states 0x5B and 0x5C) when they are on. Only lights that
   are on, have a falloff (range above 0) and are of this group of the room count (a group of 0 matches any). Strength:
   kind 2 counts not at all; kind 4 always 1; kind 0 by evaluate_cosine_radial_light_weight, but a kind 0 light whose
   falloff is above D_00239CE0 (a number kept in the game's data; its value is not read yet) counts 0.5 wherever it
   reaches; the others by evaluate_cosine_radial_light_weight.
   A light of kind 0, 3 or 4 is copied as it is (its colours, place and falloff). Any other kind has its two colours
   scaled by its strength (over its brightest part) and then unk310 (a colour, red, green and blue) added to each,
   each part kept within 0 to 1, and the result stored in that light b[i + 1]; what sets unk310 is not worked out
   yet. With fewer than two lights, the rest of b[1] and b[2] is cleared. Then no mode is current.
   What the player sees: a character or item is lit by the two nearest lamps or flashes.
   When the game runs it: as each character, enemy and item is drawn (Actor_DrawByKind, draw_enemy_shadow,
   RoomItem_DrawLit and others).
   Name: worked out from what it does (first given by a fan's label list).
   Code note: not yet rebuilt exactly (NON_MATCHING): the compiler keeps the numbers in other places and works out the
   lights' places in the list another way, so the game uses the original's own code.

   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* register allocation and the lights' address arithmetic */
void select_top_two_eligible_lights(f32 *p, s32 group) {
    s8 idx[2];
    f32 best[2];
    f32 c2[4];
    f32 c1[4];
    RoomLight *l;
    f32 *c;
    f32 v;
    f32 m;
    s32 i;

    CLEAR(best, 8); /* both strengths 0 */
    *(s16 *)idx = D_0023AE8C; /* both picks -1 (none), from the pair kept in the game's data */
    if (p == NULL) {
        return;
    }
    for (i = 0; i < 64; i++) {
        l = &D_007123A0[i];
        if (l->on == 0 || l->range <= 0.0f) {
            continue;
        }
        if (group != 0 && l->group != 0 && (group & 0xFF) != (l->group & 0xFF)) {
            continue;
        }
        c = l->color;
        if (l->kind == 2) {
            continue;
        }
        if (l->kind == 0) {
            v = evaluate_cosine_radial_light_weight(c, p);
            if (v > 0.0f && c[11] > D_00239CE0) {
                v = 0.5f;
            }
        } else if (l->kind == 4) {
            v = 1.0f;
        } else {
            v = evaluate_cosine_radial_light_weight(c, p);
        }
        if (!(v <= best[0])) {
            best[1] = best[0];
            idx[1] = idx[0];
            best[0] = v;
            idx[0] = i;
        } else if (!(v <= best[1])) {
            best[1] = v;
            idx[1] = i;
        }
    }
    /* the two picks become lights b[1] and b[2] */
    for (i = 0; i < 2; i++) {
        if (idx[i] >= 0) {
            l = &D_007123A0[idx[i]];
            c = l->color;
            if (l->kind == 0 || l->kind == 3 || l->kind == 4) { /* copied as it is */
                memcpy(&gSceneLights.b[i + 1].w[1], c, 0x10);
                memcpy(&gSceneLights.b[i + 1].w[9], c + 4, 0x10);
                memcpy(&gSceneLights.b[i + 1].w[16], c + 8, 0xC);
                gSceneLights.b[i + 1].w[20] = c[11];
            } else {
                /* scaled: its strength over its brightest part */
                m = c[0];
                if (m < c[1]) {
                    m = c[1];
                }
                if (m < c[2]) {
                    m = c[2];
                }
                best[i] = best[i] / m;
                c1[0] = c[0] * best[i];
                c1[1] = c[1] * best[i];
                c1[2] = c[2] * best[i];
                c2[0] = c[4] * best[i];
                c2[1] = c[5] * best[i];
                c2[2] = c[6] * best[i];
                add_rgb_vectors((Vec3 *)&gSceneLights.b[i + 1].w[1], (Vec3 *)c1, &gSceneLights.unk310);
                add_rgb_vectors((Vec3 *)&gSceneLights.b[i + 1].w[9], (Vec3 *)c2, &gSceneLights.unk310);
                memcpy(&gSceneLights.b[i + 1].w[16], c + 8, 0xC);
                gSceneLights.b[i + 1].w[20] = c[11];
            }
        } else {
            memset(&gSceneLights.b[i + 1], 0, sizeof(Light));
        }
    }
    if (gSceneLights.enable[4] != 0) {
        flSetRenderState(0x5B, (u32)&gSceneLights.b[1]);
    }
    if (gSceneLights.enable[5] != 0) {
        flSetRenderState(0x5C, (u32)&gSceneLights.b[2]);
    }
    gSceneLights.mode = -1;
}
#endif

/* Adds two colours, a and b (three numbers each: red, green, blue, 0 to 1), into out, and keeps each part within 0 to
   1. The lighting code uses it to add a room's colour shift (unk304, unk310) to a light.
   When the game runs it: as lights are handed to the renderer (Lights_ApplySecondSet, publish_base_lighting_block,
   publish_global_light_parameter_blocks, select_top_two_eligible_lights).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
static void add_rgb_vectors(Vec3 *out, Vec3 *a, Vec3 *b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    out->x = out->x < 0.0f ? 0.0f : out->x > 1.0f ? 1.0f : out->x;
    out->y = out->y < 0.0f ? 0.0f : out->y > 1.0f ? 1.0f : out->y;
    out->z = out->z < 0.0f ? 0.0f : out->z > 1.0f ? 1.0f : out->z;
}

/* Hands the renderer the scene's own lights, those that are on: the first light (render state 0x5A) is b[0] with
   unk304 added to its two colours (as in Lights_ApplySecondSet), the second and third (0x5B, 0x5C) are a[1] and a[2]
   as they are. Then no mode is current, so the next Lights_SetMode sends its lights again.
   What the player sees: models drawn next are lit by the scene's own lights, not by the room's lamps.
   When the game runs it: for a group of the room whose caller lights it itself (route_global_light_publication).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void publish_global_light_parameter_blocks(void) {
    Light l;

    if (gSceneLights.enable[3] != 0) {
        memcpy(&l, &gSceneLights.b[0], sizeof(Light));
        add_rgb_vectors((Vec3 *)&l.w[1], (Vec3 *)&gSceneLights.b[0].w[1], &gSceneLights.unk304);
        add_rgb_vectors((Vec3 *)&l.w[9], (Vec3 *)&gSceneLights.b[0].w[9], &gSceneLights.unk304);
        flSetRenderState(0x5A, (u32)&l);
    }
    if (gSceneLights.enable[1] != 0) {
        flSetRenderState(0x5B, (u32)&gSceneLights.a[1]);
    }
    if (gSceneLights.enable[2] != 0) {
        flSetRenderState(0x5C, (u32)&gSceneLights.a[2]);
    }
    gSceneLights.mode = -1;
}

/* Gives the renderer its first light again (render state 0x5A): b[0] with unk304 added to its two colours (a colour
   shift, red, green and blue; what sets it is not worked out yet), each part kept within 0 to 1.
   What the player sees: after a model lit by a lamp, the next is lit by the scene's main light again.
   When the game runs it: after an item, a crowd figure or a character has been drawn with its own light
   (RoomItem_DrawLit, RoomItems_DrawAll, CrowdProp_DrawSwayGroup, Actor_DrawByKindF2).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void publish_base_lighting_block(void) {
    Light l;

    memcpy(&l, &gSceneLights.b[0], sizeof(Light));
    add_rgb_vectors((Vec3 *)&l.w[1], (Vec3 *)&gSceneLights.b[0].w[1], &gSceneLights.unk304);
    add_rgb_vectors((Vec3 *)&l.w[9], (Vec3 *)&gSceneLights.b[0].w[9], &gSceneLights.unk304);
    flSetRenderState(0x5A, (u32)&l);
}

/* Lights group g of the room for drawing: with own 1, by the scene's own lights
   (publish_global_light_parameter_blocks); otherwise by the brightest of the room's 64 lights at the group's point
   (scan_sixty_four_auxiliary_lights, with the group's point and number from the room's data, D_00470090).
   What the player sees: that part of the room, or the effect, is lit by the right light.
   When the game runs it: as effects and enemy shadows are drawn (Effect_Draw, draw_enemy_shadow).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void route_global_light_publication(u8 g, u8 own) {
    if (own == 1) {
        publish_global_light_parameter_blocks();
        return;
    }
    scan_sixty_four_auxiliary_lights(D_00470090.groupPos[g], D_00470090.groupArg[g]);
}

/* Makes a light of the room's own list (Light_AllocRecord: one of the 64 lights of D_007131A0, which light the
   scenery): src, when given, fills it from its colour on (0x34 bytes, the light's colours, place, falloff and reach,
   placed 4 bytes in), and b becomes its group of the room (byte 1). Out: the light, or none (NULL) when all are in use.
   What the player sees: the room around that place is lit by the new light.
   When the game runs it: when a flash or lamp lights its surroundings as well as the characters (the white, blue and
   flash lights, the room's default lights).
   Name: worked out from what it does (first given by a fan's label list; "auxiliary" is the room's list).

   Games: Both games.
   Versions: Japanese. */
void *allocate_lighting_auxiliary_record(void *src, s32 b) {
    u8 *e;

    if ((e = Light_AllocRecord()) != NULL) {
        if (src != NULL) {
            memcpy(e + 4, src, 0x34);
        }
        e[1] = b;
    }
    return e;
}

/* Starts one of the held gun's own animations (its moving parts, from the weapon's motion
   file, loaded into the player's 0x800-byte area D_00713FC0) and sets it back to its first frame. The area starts
   with a list of ten animations: by which (0 to 3) and, for 0, whether the gun is loaded, and by the character's
   shared animation set (unkB99, byte 0xB99: which of the two sets it uses): which 0 takes entry 0 or 1 when loaded, 8
   or 9 when empty; which 1 takes 2 or 3; 2 takes 4 or 5; 3 takes 6 or 7. Each entry is a distance from the start of
   the area, so its place is worked out at the end. Only players have weapon animations; an empty entry stops them.
   What the player sees: the gun's own moving parts animate.
   When the game runs it: as a character's animation passes a weapon event (MotEvent_SelectWeaponMotionSet). It sits in
   this file because the original program has it at this place.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Weapon_SelectMotionSet(DrawObjFull *o, s32 which) {
    ItemObj *w;
    s32 **hdr;

    if (o->handItem == 0) {
        return;
    }
    w = gRoomItems[o->handItem].obj;
    if (w == NULL) {
        return;
    }
    if (o->type == 0) {
        w->anim = 1;
        hdr = (s32 **)D_00713FC0[o->kind];
        w->animData = (u8 *)hdr;
    } else {
        w->anim = 0;
        return;
    }
    if (which == 0) {
        if (gRoomItems[o->handItem].count != 0) {
            if (*(u8 *)&o->unkB99 == 0) {
                w->animTbl = hdr[0];
            } else {
                w->animTbl = hdr[1];
            }
        } else {
            if (*(u8 *)&o->unkB99 == 0) {
                w->animTbl = hdr[8];
            } else {
                w->animTbl = hdr[9];
            }
        }
    } else if (which == 1) {
        if (*(u8 *)&o->unkB99 == 0) {
            w->animTbl = hdr[2];
        } else {
            w->animTbl = hdr[3];
        }
    } else if (which == 2) {
        if (*(u8 *)&o->unkB99 == 0) {
            w->animTbl = hdr[4];
        } else {
            w->animTbl = hdr[5];
        }
    } else {
        if (*(u8 *)&o->unkB99 == 0) {
            w->animTbl = hdr[6];
        } else {
            w->animTbl = hdr[7];
        }
    }
    if (w->animTbl == NULL) {
        w->anim = 0;
        return;
    }
    w->frame = 0;
    w->done[0] = 0;
    w->done[1] = 0;
    w->done[2] = 0;
    w->done[3] = 0;
    w->done[4] = 0;
    w->done[5] = 0;
    w->unk3E[0] = 0;
    w->animTbl = (s32 *)((u32)w->animTbl + (u32)w->animData); /* the entry's distance plus the area's start */
}
