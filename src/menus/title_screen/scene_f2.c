/* FILE 2 ONLY | menus > title screen > scene_f2.c */
/* File 2's demo copy of a lighting mode of GAME.BIN's (Lights_ApplySecondSet).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/render_state.h"
#include "scene.h"
#include "actor_step.h"


/* clamp_color: adds an amount to one part of a colour (red, green, blue or see-through) and keeps the answer between
   0 and 255, the range a colour part can hold. In: c, the colour part; add, the amount (it may be negative).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s16 clamp_color(s16 c, s16 add) {
    s16 v;

    v = c + add;
    return v < 0 ? 0 : v > 0xFF ? 0xFF : v;
}

/* publish_secondary_scene_color: hands the scene's second set of lighting to the drawing code, for the 3D models
   shown in the title screen's demo.

   It takes the second light colour, adds the scene's colour shift to each part, packs the four parts into one number
   and sets it as the drawing colour. Then it gives the drawing code the scene's three lights as they are. The game
   proper has the same function (Lights_ApplySecondSet, mode 2), which can also move the lights.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void publish_secondary_scene_color(void) {
    s16 r;
    s16 g;
    s16 b;
    s16 a;

    r = clamp_color(gSceneLights.color2[0], gSceneLights.offset2[0]);
    g = clamp_color(gSceneLights.color2[1], gSceneLights.offset2[1]);
    b = clamp_color(gSceneLights.color2[2], gSceneLights.offset2[2]);
    a = clamp_color(gSceneLights.color2[3], gSceneLights.offset2[3]);
    flSetRenderState(RS_COLOR, b | (g << 8 | (a << 24 | r << 16)));
    flSetRenderState(RS_LIGHT(0), (u32)&gSceneLights.b[0]);
    flSetRenderState(RS_LIGHT(1), (u32)&gSceneLights.b[1]);
    flSetRenderState(RS_LIGHT(2), (u32)&gSceneLights.b[2]);
}
