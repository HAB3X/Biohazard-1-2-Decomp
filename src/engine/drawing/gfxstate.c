/* BOTH GAMES | engine > drawing > gfxstate.c */
/* The drawing settings every part of the game changes before it draws: which picture to paint with, how see-through
   things blend, the fog, the lights and the matrices (the tables of numbers that turn 3D places into places on screen).
   Render_ApplyState(cmd, arg) sets one setting and Render_GetState(cmd) reads it back. cmd is an RS_* number from
   capcom/render_state.h; arg is a number, a float's bits or a pointer (the place in memory of a table), by cmd. The
   numbers with no name yet (0-3, 8-11, 18-21, 93, 98, 101-104 and a few more) set bits of flSystemRenderState and are
   written as numbers here.

   The flPS2SendRenderState_* functions write a setting to the graphics chip (the GS): each builds a short packet (a
   list of register writes with a header saying how long it is) and queues it to be sent by DMA (the console copying
   memory to the chip by itself). A "context" is one of the GS's two sets of settings: 0, 1, or 2 for both. Matrices
   live in the scratchpad, a small fast memory (0x70003700-0x70003FFF).

   SetFilterMode, at the end, is from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67
   and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/main/font/fs1_01.c.

   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "ps2mem.h"
#include "system.h"
#include "model.h"
#include "vu0.h"
#include "options.h"
#include "scene.h"
#include "capcom/render_state.h"
#include "actor_step.h"
#include "engine_decls.h"
#include "engine_drawing_decls.h"
#include "menus_title_screen_decls.h"
#include "gfxstate_decls.h"
s32 flReloadTexture();


s32 flPS2SendRenderState_ALPHA(u32 flags, u32 context);
s32 flPS2SendRenderState_FOGCOL(u32 v);
void Render_SetClearColour(u32 v);
s32 flPS2SendRenderState_TEST(u32 flags, u32 context);
s32 flPS2SendRenderState_ZBUF(u32 flags, u32 context);

#define SPR_MATRIX 0x70003700   /* 32 matrices */

s32 Render_GetClearColour(s32 cmd);
s32 Render_GetState(u8 cmd);

/* Changes one drawing setting: cmd says which, arg is the new value. Everything that draws calls it (through
   flSetRenderState) before drawing. Most settings the graphics chip holds are sent to it only when they change; the
   picture smoothing (RS_TEX_FILTER) is sent every time. The commands' names are in capcom/render_state.h (RS_...); the
   bare numbers below carry their name beside them. The matrices go into the scratchpad (the console's small fast
   memory, at 0x70000000). Out: always 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Render_ApplyState(u8 cmd, u32 arg) {
    s32 n;
    s32 i;
    u32 v;
    u32 a;

    /* 0x1A-0x39: one of 32 matrices, copied into the scratchpad. */
    if (cmd >= 0x1A && cmd < 0x3A) {
        if (arg != 0) {
            i = cmd - 0x1A;
            ((Mat44 *)PS2_SPR(SPR_MATRIX))[i] = *(Mat44 *)arg;
        }
        return 1;
    }
    /* 0x3A-0x59: one of 32 materials (a surface's colours). */
    if (cmd >= 0x3A && cmd < 0x5A) {
        i = cmd - 0x3A;
        gRsMaterials[i] = *(Material *)arg;
        return 1;
    }
    /* 0x5A-0x5C: one of three lights: its direction made one unit long, and 1 over its reach kept for fading the light
       with distance. */
    if (cmd >= 0x5A && cmd < 0x5D) {
        n = cmd - 0x5A;
        flLIGHT[n] = *(Light *)arg;
        flvecNormalize(&flLIGHT[n].w[13]);  /* the direction, at +0x34 */
        flLIGHT[n].w[4] = 0;                /* two of the light's numbers (16 and 32 bytes in) start at 0 */
        flLIGHT[n].w[8] = 0;
        flPS2ATTENUATION1[n] = 1.0f / flLIGHT[n].w[20];  /* the light's reach, 80 bytes in */
        return 1;
    }
    switch (cmd) {
    case 0x00: /* RS_CULL in capcom/render_state.h (the flags 0x60) */
        /* Commands 0 to 2 each set a group of the drawing flags (flSystemRenderState). */
        flSystemRenderState &= ~0x60;
        flSystemRenderState |= arg;
        break;
    case 0x03: /* not used */
        break;
    case 0x01: /* RS_LIGHTING: how models are lit (the flags 0xF00) */
        flSystemRenderState &= ~0xF00;
        switch (arg) {
        case 0x200:
            flSystemRenderState |= 0x200;
            break;
        case 0x100:
            flSystemRenderState |= 0x100;
            break;
        case 0x300:
            flSystemRenderState |= 0x300;
            break;
        case 0x400:
            flSystemRenderState |= 0x400;
            break;
        case 0x500:
            flSystemRenderState |= 0x500;
            break;
        case 0x600:
            flSystemRenderState |= 0x600;
            break;
        case 0x700:
            flSystemRenderState |= 0x700;
            break;
        case 0x800:
            flSystemRenderState |= 0x800;
            break;
        case 0:
            break;
        }
        break;
    case 0x02: /* RS_SPECULAR: shine (the flags 0x1C) */
        flSystemRenderState &= ~0x1C;
        if (arg == 0) {
            break;
        }
        switch (arg) {
        case 0x04:
        case 0x08:
        case 0x0C:
        case 0x10:
        case 0x14:
        case 0x18:
            flSystemRenderState |= arg;
            break;
        }
        break;
    case RS_TEXTURE:
        /* The picture to paint with (four stages; stage 0 is loaded and sent to the chip at once). */
    case RS_TEXTURE_1:
    case RS_TEXTURE_2:
    case RS_TEXTURE_3:
        v = arg;
        if (cmd == 4) {
            flReloadTexture(1, &v);
            Gs_SendTexRegisters(v);
            gCurrentTexture = v;
        }
        i = cmd - 4;
        (&flTextureStage)[i] = v;
        break;
    case 0x08: /* 0x08 to 0x0B: not used */
    case 0x09:
    case 0x0A:
    case 0x0B:
        break;
    case RS_SCISSOR:
        /* Clipping on or off. */
        flSystemRenderState &= ~0x80;
        if (arg == 1) {
            flSystemRenderState |= 0x80;
        }
        break;
    case RS_BLEND_OP:
        /* How see-through drawing blends: the operation, the mix and on or off. */
        if ((flSystemRenderOperation & RF_BLEND_OP_MASK) != arg) {
            flSystemRenderOperation &= ~RF_BLEND_OP_MASK;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_ALPHA(flSystemRenderOperation, 0);
        }
        break;
    case RS_BLEND:
        if ((flSystemRenderOperation & RF_BLEND_MASK) != arg) {
            flSystemRenderOperation &= ~RF_BLEND_MASK;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_ALPHA(flSystemRenderOperation, 0);
        }
        break;
    case RS_BLEND_ON:
        if ((flSystemRenderOperation & RF_BLEND_ON) != arg) {
            flSystemRenderOperation &= ~RF_BLEND_ON;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_ALPHA(flSystemRenderOperation, 0);
        }
        break;
    case RS_COLOR:
        /* The ambient light (the light on everything): its red, green and blue as 0 to 1, its strength as 0 to 128 (the
           chip's full). */
        gAmbientColour = arg;
        a = gAmbientColour;   /* match: read back from the s32 global, not forwarded from arg (a u32) */
        flPS2Ambient[0] = ((a >> 16) & 0xFF) / 255.0f;
        flPS2Ambient[1] = ((a >> 8) & 0xFF) / 255.0f;
        flPS2Ambient[2] = (a & 0xFF) / 255.0f;
        a = (a >> 24) & 0xFF;
        if (a == 0xFF) {
            flPS2Ambient[3] = 128.0f;
        } else if (a != 0) {
            a >>= 1;
            if (a == 0) {
                a = 1;
            }
            flPS2Ambient[3] = a;
        } else {
            flPS2Ambient[3] = 0.0f;
        }
        break;
    case RS_FOG_COLOR:
        /* The fog's colour, and where it starts and ends. */
        if (flFogColor != arg) {
            flFogColor = arg;
            flPS2SendRenderState_FOGCOL(arg);
        }
        break;
    case RS_FOG_NEAR:
        flFogStart = *(f32 *)&arg;
        break;
    case RS_FOG_FAR:
        flFogEnd = *(f32 *)&arg;
        break;
    case 0x12: /* RS_FOG_ON: fog on (0x8000) or off */
        flSystemRenderState &= ~0x18000;
        if (arg == 0x8000) {
            flSystemRenderState |= 0x8000;
        }
        break;
    case 0x13: /* not used */
        break;
    case RS_BG_COLOR:
        /* The colour the screen is cleared to. */
        Render_SetClearColour(arg);
        break;
    case 0x15: /* RS_MATERIAL_STATE: surface colours on (2) or off */
        flSystemRenderState &= ~3;
        if (arg != 0 && arg == 2) {
            flSystemRenderState |= 2;
        }
        break;
    case RS_VIEW_MTX:
        /* The camera's matrix, and the projection matrix (with the screen matrices worked out from it). */
        *(Mat44 *)PS2_SPR(0x70003F40) = *(Mat44 *)arg;
        break;
    case RS_PROJ_MTX:
        *(Mat44 *)PS2_SPR(0x70003F00) = *(Mat44 *)arg;
        flmatMul(flPS2VIEWPROJ, PS2_SPR(0x70003F00), PS2_SPR(0x70003F80));
        flmatMul(gProjViewportMatrix, PS2_SPR(0x70003F00), flACRVIEWPORT);
        break;
    case RS_ORTHO:
        flmatrMakeViewport(0x22, ((s32 *)arg)[0], ((s32 *)arg)[1], ((s32 *)arg)[2], ((s32 *)arg)[3], ((f32 *)arg)[4],
                      ((f32 *)arg)[5]);
        break;
    case RS_UV_MTX:
        *(Mat44 *)PS2_SPR(0x70003FC0) = *(Mat44 *)arg;
        break;
    case 0x5D: /* RS_SHADER: the drawing kind, in the flags' top byte */
        flSystemRenderState &= 0xFFFFFF;
        flSystemRenderState |= arg;
        break;
    case RS_ALPHA_TEST:
        /* The alpha test (skip pixels by how see-through they are): 0-7 turned into the flag's bits. */
        switch (arg) {
        case 2:
            arg = RF_ATEST(2);
            break;
        case 5:
            arg = RF_ATEST(5);
            break;
        case 4:
            arg = RF_ATEST(4);
            break;
        case 6:
            arg = RF_ATEST(6);
            break;
        case 0:
            arg = 0;
            break;
        case 7:
            arg = RF_ATEST_MASK;
            break;
        case 1:
            arg = RF_ATEST(1);
            break;
        case 3:
            arg = RF_ATEST(3);
            break;
        }
        if ((flSystemRenderOperation & RF_ATEST_MASK) != arg) {
            flSystemRenderOperation &= ~RF_ATEST_MASK;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_TEST(flSystemRenderOperation, 0);
        }
        break;
    case RS_ALPHA_REF:
        /* The see-through level the alpha test compares with. */
        if (arg != gAlphaReference) {
            gAlphaReference = arg;
            flPS2SendRenderState_TEST(flSystemRenderOperation, 0);
        }
        break;
    case 0x62: /* RS_UV_SCROLL: pictures that scroll across their model */
        flSystemRenderState &= ~0x4000;
        if (arg != 0) {
            flSystemRenderState |= 0x4000;
        }
        break;
    case RS_TEX_FILTER:
        /* Pictures smooth or sharp, and repeating or clamped at their edges. */
        flSystemRenderOperation &= ~RF_TEX_NEAREST;
        if (arg == RF_TEX_NEAREST) {
            flSystemRenderOperation |= RF_TEX_NEAREST;
        }
        Gs_QueueTexFilter(flSystemRenderOperation, 0);
        break;
    case RS_TEX_CLAMP:
        flSystemRenderOperation &= ~RF_TEX_CLAMP_MASK;
        if (arg != 0 && arg == RF_TEX_CLAMP) {
            flSystemRenderOperation |= RF_TEX_CLAMP;
        }
        break;
    case 0x65: /* not used */
        break;
    case 0x66: /* RS_FADE_ON: the fade colour on (1) or off */
        flSystemRenderState &= ~0x20000;
        if (arg == 1) {
            flSystemRenderState |= 0x20000;
        }
        break;
    case RS_COLOR2:
        /* The fade colour, as 0 to 1 each. */
        gFadeColour = arg;
        flPS2FadeColor[0] = ((arg >> 16) & 0xFF) / 255.0f;
        flPS2FadeColor[1] = ((arg >> 8) & 0xFF) / 255.0f;
        flPS2FadeColor[2] = (arg & 0xFF) / 255.0f;
        flPS2FadeColor[3] = ((arg >> 24) & 0xFF) / 255.0f;
        break;
    case 0x68: /* not used */
        break;
    case RS_TEX_LOD_L:
        /* The mipmap settings (smaller copies of a picture for far away). */
        gMipmapL = arg;
        break;
    case RS_TEX_LOD_K:
        gMipmapK = arg;
        break;
    case RS_MIPMAP:
        if ((flSystemRenderOperation & RF_MIPMAP_MASK) != arg) {
            flSystemRenderOperation &= ~RF_MIPMAP_MASK;
            flSystemRenderOperation |= arg;
        }
        break;
    case RS_ZWRITE:
        /* Depth writing (whether drawn pixels hide later ones) and the depth test. */
        arg = (arg == 1) ? RF_ZWRITE : 0;
        if ((flSystemRenderOperation & RF_ZWRITE) != arg) {
            flSystemRenderOperation &= ~RF_ZWRITE;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_ZBUF(flSystemRenderOperation, 0);
        }
        break;
    case RS_ZTEST:
        switch (arg) {
        case 0:
            arg = 0;
            break;
        case 7:
            arg = RF_ZTEST_MASK;
            break;
        case 1:
            arg = RF_ZTEST(1);
            break;
        case 3:
            arg = RF_ZTEST(3);
            break;
        case 2:
        case 4:
        case 5:
        case 6:
            break;
        }
        if ((flSystemRenderOperation & RF_ZTEST_MASK) != arg) {
            flSystemRenderOperation &= ~RF_ZTEST_MASK;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_TEST(flSystemRenderOperation, 0);
        }
        break;
    }
    return 1;
}

/* Reads back one drawing setting (the commands of Render_ApplyState). Out: its value, or 0 for one it does not keep.
   Name: worked out from what it does.

   match: the cases are kept in the original's order, so the code builds the same bytes.

   Games: Both games.
   Versions: Japanese. */
s32 Render_GetState(u8 cmd) {
    s32 r = 0;

    switch (cmd) {
    default:
        return 0;
    case 0x00: /* RS_CULL in capcom/render_state.h (the flags 0x60) */
    case 0x03: /* not used */
        break;
    case 0x01: /* RS_LIGHTING: how models are lit (the flags 0xF00) */
        return flSystemRenderState & 0xF00;
    case 0x02: /* RS_SPECULAR: shine (the flags 0x1C) */
        return flSystemRenderState & 0x1C;
    case RS_TEXTURE:
    case RS_TEXTURE_1:
    case RS_TEXTURE_2:
    case RS_TEXTURE_3:
        return (&flTextureStage)[(s32)(cmd - 4)];
    case 0x08: /* 0x08 to 0x0B: not used */
    case 0x09:
    case 0x0A:
    case 0x0B:
        break;
    case RS_SCISSOR:
        if ((flSystemRenderState & 0x80) == 0x80) {
            r = 1;
        }
        break;
    case RS_BLEND_OP:
        return flSystemRenderOperation & 0xC00;
    case RS_COLOR:
        return gAmbientColour;
    case RS_FOG_COLOR:
        return flFogColor;
    case RS_FOG_NEAR:
    case RS_FOG_FAR:
        break;
    case 0x12: /* RS_FOG_ON: fog on (0x8000) or off */
        if ((flSystemRenderState & 0x18000) == 0x8000) {
            r = 1;
        }
        break;
    case 0x13: /* not used */
        break;
    case RS_BG_COLOR:
        return Render_GetClearColour(0x14);
    case 0x15: /* RS_MATERIAL_STATE: surface colours on (2) or off */
        r = flSystemRenderState & 3;
        if (r == 0) {
            return 0;
        }
        if (r == 2) {
            return 2;
        }
        break;
    case RS_LIGHT(0):
    case RS_LIGHT(1):
    case RS_LIGHT(2):
        return (s32)&flLIGHT[cmd - 0x5A];
    case 0x5D: /* RS_SHADER: the drawing kind, in the flags' top byte */
        return flSystemRenderState & 0xFF000000;
    case RS_BLEND:
        return (u8)flSystemRenderOperation;
    case RS_ALPHA_TEST:
        switch (flSystemRenderOperation & RF_ATEST_MASK) {
        case 0:
            break;
        default:
            return 0;
        case RF_ATEST(1):
            return 1;
        case RF_ATEST(2):
            return 2;
        case RF_ATEST(3):
            return 3;
        case RF_ATEST(4):
            return 4;
        case RF_ATEST(5):
            return 5;
        case RF_ATEST(6):
            return 6;
        case RF_ATEST_MASK:
            r = 7;
            break;
        }
        break;
    case RS_ALPHA_REF:
        return gAlphaReference;
    case RS_BLEND_ON:
        /* 0x01000000: the "blending on" flag. */
        if ((flSystemRenderOperation & 0x01000000) == 0x01000000) {
            r = 1;
        }
        break;
    case 0x62: /* RS_UV_SCROLL: pictures that scroll across their model */
        if ((flSystemRenderState & 0x4000) == 0x4000) {
            r = 1;
        }
        break;
    case RS_TEX_FILTER:
        return flSystemRenderOperation & 0x10000;
    case RS_TEX_CLAMP:
        return flSystemRenderOperation & RF_TEX_CLAMP_MASK;
    case 0x65: /* not used */
        break;
    case 0x66: /* RS_FADE_ON: the fade colour on (1) or off */
        if ((flSystemRenderState & 0x20000) == 0x20000) {
            r = 1;
        }
        break;
    case 0x68: /* not used */
        break;
    case 0x69: /* RS_TEX_LOD_L */
        return gMipmapL;
    case 0x6A: /* RS_TEX_LOD_K */
        return gMipmapK;
    case 0x6B: /* RS_MIPMAP */
        return flSystemRenderOperation & RF_MIPMAP_MASK;
    case 0x6C: /* RS_ZWRITE */
        if ((flSystemRenderOperation & 0x8000) == 0x8000) {
            r = 1;
        }
        break;
    case 0x6D: /* RS_ZTEST */
        switch (flSystemRenderOperation & RF_ZTEST_MASK) {
        case 0:
            break;
        case 0x1000:
            return 1;
        case 0x2000:
            return 2;
        case 0x3000:
            return 3;
        case 0x4000:
            return 4;
        case 0x5000:
            return 5;
        case 0x6000:
            return 6;
        case 0x7000:
            r = 7;
            break;
        }
        break;
    }
    return r;
}

/* Sets the colour the screen is cleared to each frame (0xAARRGGBB: see-through, red, green, blue).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Render_SetClearColour(u32 v) {
    flPs2State.clearColor = v;
}

/* Gives the colour the screen is cleared to. It ignores its argument (the state reader passes the command number).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Render_GetClearColour(s32 cmd) {
    return flPs2State.clearColor;
}

/* One quadword of a GIF packet. */
typedef union {
    u64 ud[2];
    u32 uw[4];
} PktQw;

#define GS_SCISSOR(x0, x1, y0, y1) \
    ((u64)(x0) | ((u64)(x1) << 16) | ((u64)(y0) << 32) | ((u64)(y1) << 48))

/* The head of a packet of `n` quadwords of GS register writes: the DMA tag, the VIF codes (FLUSHA,
   DIRECT) and the GIF tag (packed, A+D). */
#ifdef VERSION_F2_PAL
#define GS_AD_PACKET_HEAD(p, n)                                     \
    (p)->ud[0] = ((n) + 0x70000000) | 0x80000000;                   \
    (p)->uw[2] = 0x13000000;                                        \
    (p)->uw[3] = (n) | 0x50000000;                                  \
    (p)++;                                                          \
    (p)->ud[0] = (u64)((n) - 1) | 0x8000 | ((u64)0x10000000 << 32); \
    (p)->ud[1] = 0xE;                                               \
    (p)++
#define GS_AD 0
#else
#define GS_AD_PACKET_HEAD(p, n)                                       \
    (p)[0].ud[0] = ((n) + 0x70000000) | 0x80000000;                   \
    (p)[0].uw[2] = 0x13000000;                                        \
    (p)[0].uw[3] = (n) | 0x50000000;                                  \
    (p)[1].ud[0] = (u64)((n) - 1) | 0x8000 | ((u64)0x10000000 << 32); \
    (p)[1].ud[1] = 0xE
#define GS_AD 2
#endif

/* match: this one function was built at optimization level 4 (the order of each OR in the value) */
#pragma push
#pragma optimization_level 4
/* flPS2SendRenderState_SCISSOR: flPS2 stands for Capcom's PS2 hardware code. Clips drawing to a rectangle on the screen
   (x, y, width, height, in screen dots), kept inside the screen. The graphics chip keeps two full sets of drawing
   settings (contexts), so two kinds of drawing can switch quickly; context 0 or 1 picks one, 2 sets both. Capcom's
   name: "send render state, scissor". Runs when the drawing settings are first set up (Gs_InitRenderState) and when the
   viewport is set (flmatrMakeViewport).
   Name: from Street Fighter III 3rd Strike's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: sf3-3s-decomp flps2render.c flPS2SendRenderState_SCISSOR
s32 flPS2SendRenderState_SCISSOR(s32 dx, s32 dy, s32 dw, s32 dh, u32 context) {
    s32 dx2;
    s32 dy2;
    u32 qwc;
    u32 keep;
    PktQw *p;

    /* Keep the rectangle on the screen; note its last column and row. */
    if (dx < 0) {
        dx = 0;
    }
    if (dx + dw > flWidth) {
        dw = flWidth - dx;
    }
    dx2 = dx + dw - 1;
    if (dy < 0) {
        dy = 0;
    }
    if (dy + dh > flHeight) {
        dh = flHeight - dy;
    }
    dy2 = dy + dh - 1;
    /* Room for the packet (a block of commands for the chip): one write, or two for both contexts. */
    if (context != 2) {
        p = (PktQw *)flPS2GetSystemTmpBuff(0x30, 0x10);
        qwc = 2;
    } else {
        p = (PktQw *)flPS2GetSystemTmpBuff(0x40, 0x10);
        qwc = 3;
    }
    keep = (u32)p;
    GS_AD_PACKET_HEAD(p, qwc);
    /* Note the rectangle and write it to the context's clip setting (the chip's SCISSOR register: setting 0x40 for
       context 0, 0x41 for context 1). */
    switch (context) {
    case 0:
        flPs2State.scissor1Rect[0] = dx;
        flPs2State.scissor1Rect[1] = dy;
        flPs2State.scissor1Rect[2] = dx2;
        flPs2State.scissor1Rect[3] = dy2;
        flPs2State.scissor1 = GS_SCISSOR(dx, dx2, dy, dy2);
        p[GS_AD].ud[0] = GS_SCISSOR(dx, dx2, dy, dy2);
        p[GS_AD].ud[1] = 0x40;
        break;
    case 1:
        flPs2State.scissor2Rect[0] = dx;
        flPs2State.scissor2Rect[1] = dy;
        flPs2State.scissor2Rect[2] = dx2;
        flPs2State.scissor2Rect[3] = dy2;
        flPs2State.scissor2 = GS_SCISSOR(dx, dx2, dy, dy2);
        p[GS_AD].ud[0] = GS_SCISSOR(dx, dx2, dy, dy2);
        p[GS_AD].ud[1] = 0x41;
        break;
    case 2:
        flPs2State.scissor1Rect[0] = dx;
        flPs2State.scissor1Rect[1] = dy;
        flPs2State.scissor1Rect[2] = dx2;
        flPs2State.scissor1Rect[3] = dy2;
        flPs2State.scissor1 = GS_SCISSOR(dx, dx2, dy, dy2);
        flPs2State.scissor2Rect[0] = dx;
        flPs2State.scissor2Rect[1] = dy;
        flPs2State.scissor2Rect[2] = dx2;
        flPs2State.scissor2Rect[3] = dy2;
        flPs2State.scissor2 = GS_SCISSOR(dx, dx2, dy, dy2);
        p[GS_AD].ud[0] = GS_SCISSOR(dx, dx2, dy, dy2);
        p[GS_AD].ud[1] = 0x40;
        p[3].ud[0] = GS_SCISSOR(dx, dx2, dy, dy2);
        p[3].ud[1] = 0x41;
        break;
    }
    /* Queue the packet for the chip. */
    DmaQueue_AddChain(0, keep & 0x0FFFFFFF, (u32 *)keep, &flPs2VIF1Control);
    return 1;
}
#pragma pop

/* Turns depth writing on or off for context 0, 1 or 2 (both; a context is one of the graphics chip's two sets of
   drawing settings): whether what is drawn records how far away it is, so that things behind it are hidden. Depth
   writing is on when state holds the flag 0x8000. Runs when the drawing settings are first set up (Gs_InitRenderState)
   and when Render_ApplyState changes depth writing.
   Name: from Street Fighter III 3rd Strike's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: sf3-3s-decomp flps2render.c flPS2SendRenderState_ZBUF
s32 flPS2SendRenderState_ZBUF(u32 state, u32 context) {
    u32 qwc;
    u32 keep;
    s32 zmsk;
    u64 zbuf;
    PktQw *p;

    /* The chip's depth setting packs three things into one number: the depth buffer's place in the chip's memory (zbp
       >> 5, in blocks of 8 KB), from the first digit; how each depth is stored (zPsm), from digit 24; and the write
       switch (1: do not write), at digit 32 (digits here are binary on-off digits, bits). */
    zmsk = (state & 0x8000) != 0x8000;
    zbuf = (u64)(s32)(flPs2State.zbp >> 5) | (u64)((s64)flPs2State.zPsm << 24) | ((u64)zmsk << 32);
    if (context != 2) {
        p = (PktQw *)flPS2GetSystemTmpBuff(0x30, 0x10);
        qwc = 2;
    } else {
        p = (PktQw *)flPS2GetSystemTmpBuff(0x40, 0x10);
        qwc = 3;
    }
    keep = (u32)p;
    GS_AD_PACKET_HEAD(p, qwc);
    /* Note it and write it to the context's depth setting (the chip's ZBUF register: 0x4E for context 0, 0x4F for
       context 1); then queue the packet. */
    switch (context) {
    case 0:
        p[GS_AD].ud[0] = flPs2State.zbuf[0] = zbuf;
        p[GS_AD].ud[1] = 0x4E;
        break;
    case 1:
        p[GS_AD].ud[0] = flPs2State.zbuf[1] = zbuf;
        p[GS_AD].ud[1] = 0x4F;
        break;
    case 2:
        p[GS_AD].ud[0] = flPs2State.zbuf[1] = flPs2State.zbuf[0] = zbuf;
        p[GS_AD].ud[1] = 0x4E;
        p[3].ud[0] = zbuf;
        p[3].ud[1] = 0x4F;
        break;
    }
    DmaQueue_AddChain(0, keep & 0x0FFFFFFF, (u32 *)keep, &flPs2VIF1Control);
    return 1;
}

/* flPS2SendRenderState_TEST: flPS2 stands for Capcom's PS2 hardware code. Sends the alpha test and the depth test to
   the chip for context 0, 1 or 2 (both; a context is one of the graphics chip's two sets of drawing settings). The
   alpha test skips dots by how see-through they are, compared with a set level (the alpha reference, 0 to 255); the
   depth test skips dots behind what is already drawn. Runs when the drawing settings are first set up and when
   Render_ApplyState changes the alpha or depth test.
   Name: from Street Fighter III 3rd Strike's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: sf3-3s-decomp flps2render.c flPS2SendRenderState_TEST
s32 flPS2SendRenderState_TEST(u32 state, u32 context) {
    u32 qwc;
    u32 keep;
    s32 atst;
    s32 aref;
    s32 ztst;
    u64 test;
    PktQw *p;

    /* The reference in the chip's scale (0 to 128). */
    aref = gAlphaReference;
    if (aref == 0xFF) {
        aref = 0x80;
    } else if (aref != 0) {
        aref = aref >> 1;
        if (aref == 0) {
            aref = 1;
        }
    }
    /* The game's alpha test number to the chip's. */
    switch (state & RF_ATEST_MASK) {
    case 0x0:
        atst = 0;
        break;
    case RF_ATEST_MASK:
        atst = 1;
        break;
    case 0x80000:
        atst = 2;
        break;
    case RF_ATEST(3):
        atst = 3;
        break;
    case RF_ATEST(2):
        atst = 4;
        break;
    case RF_ATEST(6):
        atst = 5;
        break;
    case RF_ATEST(4):
        atst = 6;
        break;
    case RF_ATEST(5):
        atst = 7;
        break;
    }
    /* The game's depth test number to the chip's. */
    switch (state & RF_ZTEST_MASK) {
    case 0x1000:
        ztst = 3;
        break;
    case 0x3000:
        ztst = 2;
        break;
    case 0x7000:
        ztst = 1;
        break;
    case 0x0:
        ztst = 0;
        break;
    case 0x2000:
    case 0x5000:
    case 0x4000:
    case 0x6000:
        ztst = 1;
        break;
    }
    /* The chip's test setting (its TEST register), packed: alpha test on (1, in the first digit), how to compare (atst,
       from digit 1), the alpha reference (aref, from digit 4), depth test on (0x10000) and how to compare depth (ztst,
       from digit 17). */
    test = (u64)((s64)aref << 4) | ((u64)((s64)atst << 1) | 1) | 0x10000 | (u64)((s64)ztst << 17);
    if (context != 2) {
        p = (PktQw *)flPS2GetSystemTmpBuff(0x30, 0x10);
        qwc = 2;
    } else {
        p = (PktQw *)flPS2GetSystemTmpBuff(0x40, 0x10);
        qwc = 3;
    }
    keep = (u32)p;
    GS_AD_PACKET_HEAD(p, qwc);
    /* Note it and write it to the context's test setting (0x47 for context 0, 0x48 for context 1); then queue the
       packet. */
    switch (context) {
    case 0:
        p[GS_AD].ud[0] = flPs2State.test[0] = test;
        p[GS_AD].ud[1] = 0x47;
        break;
    case 1:
        p[GS_AD].ud[0] = flPs2State.test[1] = test;
        p[GS_AD].ud[1] = 0x48;
        break;
    case 2:
        p[GS_AD].ud[0] = flPs2State.test[1] = flPs2State.test[0] = test;
        p[GS_AD].ud[1] = 0x47;
        p[3].ud[0] = test;
        p[3].ud[1] = 0x48;
        break;
    }
    DmaQueue_AddChain(0, keep & 0x0FFFFFFF, (u32 *)keep, &flPs2VIF1Control);
    return 1;
}

/* The chip's blend: the colour drawn = (a - b) times c / 128, plus d. For a, b and d: 0 the new dot's colour, 1 the
   colour already on screen, 2 nothing (0). For c: 0 the new dot's alpha (see-through level), 1 the alpha on screen, 2
   the fixed number fix (128 is full). So GS_ALPHA(0, 1, 0, 1, 0) mixes new and old by the new dot's alpha, and
   GS_ALPHA(0, 2, 2, 2, 128) draws the new colour as it is. */
#define GS_ALPHA(a, b, c, d, fix) \
    ((u64)(a) | ((u64)(b) << 2) | ((u64)(c) << 4) | ((u64)(d) << 6) | ((u64)(fix) << 32))

/* flPS2SendRenderState_ALPHA: flPS2 stands for Capcom's PS2 hardware code. Sends how see-through drawing blends with
   what is already on screen, for context 0, 1 or 2 (both; a context is one of the graphics chip's two sets of drawing
   settings). Three groups of state's digits say how: 0xC00 the operation (add, or another), 0xF0 how much of what is on
   screen counts, 0xF how much of the new dot counts; without the flag 0x1000000 blending is off. Out: 1, or 0 for a mix
   there is no blend for. Runs when the drawing settings are first set up, when Render_ApplyState changes the blend and
   when the drop shadows are drawn (queue_drop_shadow).
   Name: from Street Fighter III 3rd Strike's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: sf3-3s-decomp flps2render.c flPS2SendRenderState_ALPHA
s32 flPS2SendRenderState_ALPHA(u32 state, u32 context) {
    u32 qwc;
    u32 keep;
    u64 alpha;
    PktQw *p;
    u32 blend_ope;

    if (context != 2) {
        p = (PktQw *)flPS2GetSystemTmpBuff(0x30, 0x10);
        qwc = 2;
    } else {
        p = (PktQw *)flPS2GetSystemTmpBuff(0x40, 0x10);
        qwc = 3;
    }
    keep = (u32)p;
    GS_AD_PACKET_HEAD(p, qwc);
    /* Pick the chip's blend for the operation, source and destination. */
    blend_ope = state & 0xC00;

    if (blend_ope == 0) {
        switch (state & 0xF) {
        case 0x1:
            switch (state & 0xF0) {
            case 0x10:
                alpha = GS_ALPHA(0, 2, 2, 1, 128);
                break;
            case 0x0:
                alpha = GS_ALPHA(0, 2, 2, 2, 128);
                break;
            case 0x20:
                alpha = GS_ALPHA(1, 2, 0, 0, 0);
                break;
            case 0x30:
                alpha = GS_ALPHA(2, 1, 0, 0, 0);
                break;
            case 0x40:
                alpha = GS_ALPHA(1, 2, 1, 0, 0);
                break;
            case 0x50:
                alpha = GS_ALPHA(2, 1, 1, 0, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x0:
            switch (state & 0xF0) {
            case 0x10:
                alpha = GS_ALPHA(2, 2, 2, 1, 128);
                break;
            case 0x0:
                alpha = GS_ALPHA(2, 2, 2, 2, 128);
                break;
            case 0x20:
                alpha = GS_ALPHA(1, 2, 0, 2, 0);
                break;
            case 0x30:
                alpha = GS_ALPHA(2, 1, 0, 1, 0);
                break;
            case 0x40:
                alpha = GS_ALPHA(1, 2, 1, 2, 0);
                break;
            case 0x50:
                alpha = GS_ALPHA(2, 1, 1, 1, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x2:
            switch (state & 0xF0) {
            case 0x10:
                alpha = GS_ALPHA(0, 2, 0, 1, 0);
                break;
            case 0x0:
                alpha = GS_ALPHA(0, 2, 0, 2, 0);
                break;
            case 0x30:
                alpha = GS_ALPHA(0, 1, 0, 1, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x3:
            switch (state & 0xF0) {
            case 0x0:
                alpha = GS_ALPHA(2, 0, 0, 0, 0);
                break;
            case 0x20:
                alpha = GS_ALPHA(1, 0, 0, 0, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x4:
            switch (state & 0xF0) {
            case 0x10:
                alpha = GS_ALPHA(0, 2, 1, 1, 0);
                break;
            case 0x0:
                alpha = GS_ALPHA(0, 2, 1, 2, 0);
                break;
            case 0x50:
                alpha = GS_ALPHA(0, 1, 1, 1, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x5:
            switch (state & 0xF0) {
            case 0x0:
                alpha = GS_ALPHA(2, 0, 1, 0, 0);
                break;
            case 0x40:
                alpha = GS_ALPHA(1, 0, 1, 0, 0);
                break;
            default:
                return 0;
            }
            break;
        default:
            return 0;
        }
    } else if (blend_ope == 0x400) {
        switch (state & 0xF) {
        case 0x1:
            switch (state & 0xF0) {
            case 0x10:
                alpha = GS_ALPHA(0, 9, 8, 0, 128);
                break;
            case 0x0:
                alpha = GS_ALPHA(2, 10, 2, 0, 128);
                break;
            default:
                return 0;
            }
            break;
        case 0x0:
            switch (state & 0xF0) {
            case 0x10:
                alpha = GS_ALPHA(2, 9, 8, 0, 128);
                break;
            case 0x0:
                alpha = GS_ALPHA(2, 10, 8, 0, 128);
                break;
            case 0x20:
                alpha = GS_ALPHA(2, 1, 0, 2, 0);
                break;
            case 0x40:
                alpha = GS_ALPHA(2, 1, 1, 2, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x2:
            switch (state & 0xF0) {
            case 0x0:
                alpha = GS_ALPHA(0, 2, 0, 2, 0);
                break;
            case 0x20:
                alpha = GS_ALPHA(0, 1, 0, 2, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x3:
            switch (state & 0xF0) {
            case 0x0:
                alpha = GS_ALPHA(2, 0, 0, 0, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x4:
            switch (state & 0xF0) {
            case 0x0:
                alpha = GS_ALPHA(0, 2, 1, 2, 0);
                break;
            case 0x40:
                alpha = GS_ALPHA(0, 1, 1, 2, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x5:
            switch (state & 0xF0) {
            case 0x0:
                alpha = GS_ALPHA(2, 1, 1, 1, 0);
                break;
            default:
                return 0;
            }
            break;
        default:
            return 0;
        }
    } else if (blend_ope == 0x800) {
        switch (state & 0xF) {
        case 0x1:
            switch (state & 0xF0) {
            case 0x10:
                alpha = GS_ALPHA(1, 0, 2, 2, 128);
                break;
            case 0x0:
                alpha = GS_ALPHA(2, 0, 2, 2, 128);
                break;
            default:
                return 0;
            }
            break;
        case 0x0:
            switch (state & 0xF0) {
            case 0x10:
                alpha = GS_ALPHA(1, 2, 2, 2, 128);
                break;
            case 0x0:
                alpha = GS_ALPHA(2, 2, 2, 2, 128);
                break;
            case 0x20:
                alpha = GS_ALPHA(1, 2, 0, 2, 0);
                break;
            case 0x30:
                alpha = GS_ALPHA(2, 1, 0, 1, 0);
                break;
            case 0x40:
                alpha = GS_ALPHA(1, 2, 1, 2, 0);
                break;
            case 0x50:
                alpha = GS_ALPHA(2, 1, 1, 1, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x2:
            switch (state & 0xF0) {
            case 0x0:
                alpha = GS_ALPHA(2, 0, 0, 2, 0);
                break;
            case 0x20:
                alpha = GS_ALPHA(1, 0, 0, 2, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x4:
            switch (state & 0xF0) {
            case 0x0:
                alpha = GS_ALPHA(2, 0, 1, 2, 0);
                break;
            case 0x40:
                alpha = GS_ALPHA(1, 0, 1, 2, 0);
                break;
            default:
                return 0;
            }
            break;
        default:
            return 0;
        }
    }

    /* Blending off: draw as it is. */
    if (!(state & 0x01000000)) {
        alpha = GS_ALPHA(0, 2, 2, 2, 128);
    }

    /* Write it to the context's blend setting (the chip's ALPHA register: 0x42 for context 0, 0x43 for context 1); then
       queue the packet. */
    switch (context) {
    case 0:
        p[GS_AD].ud[0] = alpha;
        p[GS_AD].ud[1] = 0x42;
        break;
    case 1:
        p[GS_AD].ud[0] = alpha;
        p[GS_AD].ud[1] = 0x43;
        break;
    case 2:
        p[GS_AD].ud[0] = alpha;
        p[GS_AD].ud[1] = 0x42;
        p[3].ud[0] = alpha;
        p[3].ud[1] = 0x43;
        break;
    }
    DmaQueue_AddChain(0, keep & 0x0FFFFFFF, (u32 *)keep, &flPs2VIF1Control);
    return 1;
}

/* Sends the fog's colour (0xRRGGBB: red, green and blue, 0 to 255 each) to the chip, queued for the chip. Runs when the
   drawing settings are first set up (Gs_InitRenderState) and when the fog colour changes (Render_ApplyState).
   Name: from Street Fighter III 3rd Strike's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: sf3-3s-decomp flps2render.c flPS2SendRenderState_FOGCOL
s32 flPS2SendRenderState_FOGCOL(u32 fogcol) {
    PktQw *p;
#ifdef VERSION_F2_PAL
    u32 keep;

    p = (PktQw *)flPS2GetSystemTmpBuff(0x30, 0x10);
    keep = (u32)p;
    p->ud[0] = (2 + 0x70000000) | 0x80000000;
    p->uw[2] = 0x13000000;
    p->uw[3] = 2 | 0x51000000;
    p++;
    p->ud[0] = (u64)1 | 0x8000 | ((u64)0x10000000 << 32);
    p->ud[1] = 0xE;
    p++;
    p->ud[0] = (u64)((fogcol >> 16) & 0xFF) | ((u64)((fogcol >> 8) & 0xFF) << 8) | ((u64)(fogcol & 0xFF) << 16);
    p->ud[1] = 0x3D;
    DmaQueue_AddChain(0, keep & 0x0FFFFFFF, (u32 *)keep, &flPs2VIF1Control);
#else

    p = (PktQw *)flPS2GetSystemTmpBuff(0x30, 0x10);
    /* The packet's headings: the copier's (0x70000000 "end", 2 units long, 0x80000000 "signal when done"); the data
       gate's 0x13000000 (FLUSHA: wait for the chip) and 0x51000000 + 2 (DIRECT: pass 2 units on); then the chip's own
       (0x10000000 << 32: one setting follows, 0x8000: the last; 0xE: as address and data). */
    p[0].ud[0] = (2 + 0x70000000) | 0x80000000;
    p[0].uw[2] = 0x13000000;
    p[0].uw[3] = 2 | 0x51000000;
    p[1].ud[0] = (u64)1 | 0x8000 | ((u64)0x10000000 << 32);
    p[1].ud[1] = 0xE;
    p[GS_AD].ud[0] = (u64)((fogcol >> 16) & 0xFF) | ((u64)((fogcol >> 8) & 0xFF) << 8) | ((u64)(fogcol & 0xFF) << 16);
    p[GS_AD].ud[1] = 0x3D; /* setting 0x3D: the fog colour (FOGCOL) */
    DmaQueue_AddChain(0, (u32)p & 0x0FFFFFFF, (u32 *)p, &flPs2VIF1Control);
#endif
    return 1;
}

/* Sets how pictures are smoothed: mode picks an entry of the list filter_mode_265 (smooth or sharp), applied only when
   it changes. Runs when flat pictures are drawn: effects' pictures, the on-screen keyboard and the timer a script shows
   (draw_picture_with_texture, DispSoftkeyboard, ScriptOp_DrawTickTimer).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00161500
void SetFilterMode(int mode) {
    if (gOptions.filter != mode) {
        gOptions.filter = mode;
        flSetRenderState(RS_TEX_FILTER, filter_mode_265[mode]);
    }
}
