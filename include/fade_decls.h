/* BOTH GAMES | include > fade_decls.h */
#ifndef FADE_DECLS_H
#define FADE_DECLS_H

#include "common.h"
#include "engine_types.h"
#include "message.h"
#include "sprite2d.h"

extern u32 gFadeColours[2]; /* fade colours */
extern LevelFade gLevelFade;
extern Rect2D gBackdropRect;
extern u8 gBackdrop[0x18]; /* the message backdrop's state (the rectangle at +0xC) */
extern MsgAction *gBackdropColourKey; /* the message backdrop's colour now (a kind-2 message action) */
#ifdef VERSION_F2
extern u8 D_48BF88[];
void draw_fade_overlay(void); /* File 2's full-screen overlay, which differs */
#endif
typedef struct {
    u8 state;
    u8 pad1[3];
    s32 toColour;

    s32 unk8;
    u32 color;
    u8 alpha;
    u8 pad11[3];
    f32 level;
    f32 speed;
} Fade;
typedef struct {
    u8 unk0;
    u8 colorIndex;
    u8 pad2[2];
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u8 from;
    u8 to;
    s16 frames;
} FadeArea;
typedef struct {
    u8 state;
    u8 pad1[3];
    s16 active;
    s16 mode;
    u8 pad8[4];
    u32 color;
    s16 step;
    s16 frames;
    FadeArea *target;
} AlphaFade;
typedef struct {
    u8 mode;
    s32 timer;
    s32 duration;
    Rect2D top;
    Rect2D bottom;
} Letterbox;
extern Fade gFullscreenFade;
extern AlphaFade gAlphaFade;
extern FadeArea gFadeAreas[];
extern Letterbox gLetterbox;

#endif
