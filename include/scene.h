/* BOTH GAMES | include > scene.h */
#ifndef SCENE_H
#define SCENE_H

#include "common.h"

/* The scene's lighting and fog (main's data at 0x305FA0), set up by GAME.BIN's Lights_Init and
   handed to the renderer by Lights_SetMode's three modes. */

typedef struct {
    f32 w[26];          /* +0x04 and +0x24: vectors; +0x34: direction (mode 0 sets it from angles) */
} Light;                /* 0x68: what renderer commands 0x5A-0x5C take */

typedef struct {
    s32 x, y, z, pad;
} Angles;

typedef struct {
    Light a[3];         /* 0x000: mode 0 */
    Light b[3];         /* 0x138: mode 2 */
    f32 fogNear;        /* 0x270 */
    f32 fogFar;         /* 0x274 */
    u8 fogColor[4];     /* 0x278: mode 0, plus offset0[] (FLRENDER_FOGCOLOR) */
    Angles angA[3];     /* 0x27C */
    Angles angB[3];     /* 0x2AC */
    u8 backColor[3];    /* 0x2DC: the colour behind everything (FLRENDER_BACKCOLOR) */
    u8 unk2DF;
    u16 enable[6];      /* 0x2E0: a[0..2], b[0..2] */
    u8 color1[4];       /* 0x2EC: mode 1 */
    s16 offset1[4];     /* 0x2F0 */
    u8 color2[4];       /* 0x2F8: mode 2 */
    s16 offset2[4];     /* 0x2FC */
    /* a colour the room's colour lights add (ColorProg_TickGlobal), */
    Vec3 mainLightOffset;   /* 0x304: to both colours of the main light b[0] */
    Vec3 nearLightOffset;   /* 0x310: to both colours of the near lights b[1] and b[2] */
    s8 mode;            /* 0x31C: the mode handed to the renderer, -1 none */
    s8 lightSet;        /* 0x31D: the room's lighting setup in use, -1 none (RoomLight_SetCurrent) */
    s8 pickedSet;       /* 0x31E: the light set picked by RoomLightSet_Select, -1 none */
    u8 flags;           /* 0x31F */
    s32 unk320;
    s32 unk324;
    s32 unk328;
    s16 unk32C;
    u16 shadows;        /* 0x32E: 2 bits per kind (own player, other players, NPCs, enemies): 0 the
                           model's shadow (when it has character data), 2 a blob */
    s8 offset0[4];      /* 0x330: extra light: red, green, blue, added to fogColor[] */
#ifdef VERSION_F2
    s8 pulseFramesLeft[4]; /* 0x334: by player: the frames left of their pulse, -1 none (OwnerTimer_Task) */
    u8 pulseColour[4];  /* 0x338: by player: the pulse's colour */
#endif
} Scene;                /* 0x334 (File 1), 0x33C (File 2) */

extern Scene gSceneLights;

#endif
