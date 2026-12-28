// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > starting up > frame.c */
/* The game's frame: the work done once for every picture shown. On the first call the system is set up; after that the
   main loop runs one frame each time round: the game's tasks, then the flip (the finished picture swaps onto the screen
   while the next is drawn behind it, so you never see one half-drawn), then the controllers, sound and movie. A
   vertical blank (v-blank) is the moment the TV finishes one picture and starts the next. Also the developers' debug
   text (printf-style lines drawn on screen in a small font; nothing in the finished game shows them to the player) and
   a helper that draws a model's axes.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/render_state.h"
#include "capcom/ee_stdarg.h"
#include "system.h"
#include "options.h"
#include "ps2mem.h"
#include "libgraph.h"
#include "task.h"

#include "object.h"
#include "sprite2d.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "engine_controllers_and_keyboard_decls.h"
#include "engine_decls.h"
#include "engine_memory_decls.h"
#include "engine_models_and_animation_decls.h"
#include "engine_not_sorted_yet_decls.h"
#include "engine_sound_decls.h"
#include "engine_starting_up_decls.h"
#include "engine_text_decls.h"
#include "cri/adx_ps2.h"
#include "cri/cri_mwsfd_ob.h"
#include "cri/stdio_2.h"
#include "engine_starting_up_types.h"
#include "game_sound_decls.h"

void draw_unit_axes(u32 m, f32 scale);

typedef struct {
    f32 x, y, z;
} Xyz;

double get_frame_seconds(void);
s32 constant_zero_leaf_1AF5C0(void);
void Frame_RunSystemFrames(s32 frames);

s32 flFlip(s32 unused);
s32 read_vblank_counter(void);
void func_001B97C0(void);
void DrawList_SendFrame(void);
void func_001B28C0(void);
void Fade_DrawFullAndArea(void);
void start_dma_send(void);
void flPS2DrawPreparation(void);
#define T0_COUNT 0x10000000
#define T0_MODE 0x10000010
s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);
#ifdef VERSION_F2_PAL
#define SCREEN_WIDTH 512
#else
#define SCREEN_WIDTH 640
#endif

/* The main loop's one call per frame. The first time it starts the graphics at 640 by 448 dots (trying until it works),
   sets up the game's memory and systems and starts the boot task. Every time after that it runs one frame of system
   work (Frame_RunSystemFrames), counts the frame (gFrameCounter) and runs the game's tasks. Answers 0. Name: worked out
   from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 run_system_frame_step(void) {
    switch (gFrameStepPhase) {
    case 0:
        while (flInitialize(SCREEN_WIDTH, 448) == 0) {
        }
        allocate_game_system_memory();
        start_boot_systems();
        Tsk_Execute(run_boot_task, 0);
        gFrameStepPhase++;
        break;
    case 1:
        /* One frame of system work; keep a copy of the paused flag (D_0023BBA8) and the last frame's time in seconds
           (D_0023BB60, always 0 in this build); the back-to-menus check never fires (it always answers 0). */
        Frame_RunSystemFrames(1);
#if defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
        if (gOptions.unkCE == 1) {
            gOptions.unkCF++;
            gOptions.unkCF = gOptions.unkCF % 5;
        }
#endif
        D_0023BBA8 = gGamePaused;
        gFrameCounter++;
        D_0023BB60 = get_frame_seconds();
        if (constant_zero_leaf_1AF5C0() != 0) {
            return_to_front_end();
        }
        run_frame_tasks();
        break;
    }
    return 0;
}


/* Ends a movie: finishes Sofdec (CRI's movie player) and, when a movie was playing, stops the jobs ("threads") that
   CRI's ADX sound manager runs beside the game to read the movie and its sound from the disc. Runs when a movie ends
   or is cut short. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void end_movie_playback(void) {
    mwPlyFinishSfdFx();
    if (gDiscLockOn != 0) {
        ADXM_ShutdownThrd();
        gDiscLockOn = 0;
    }
}

/* Runs CRI's ADX sound manager's work for the v-blank (the TV's 60-a-second signal between pictures), while a movie
   plays and its disc-reading jobs run. Runs at each v-blank. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void service_adx_vblank(void) {
    if (gDiscLockOn != 0) {
        ADXM_ExecVint(0);
    }
}
#if defined(VERSION_F2) || defined(VERSION_F1_US)   /* the US games of File 1 have File 2's delay */
s32 Sound_SendRequests(s32 a);     /* File 2's sound control (not_sorted_yet/stubs_f2.c) */
#define SOUND_CONTROL Sound_SendRequests
void tick_sync_counter(void);      /* File 2: asks for the swap unless D_0024AC1C (File 2's swap counter) counts
   down (not_sorted_yet/own1_f2.c) */

/* Waits for the v-blank and swaps the shown picture, at the end of every frame. File 2 first sends the frame's sound
   requests (Sound_SendRequests). When the frame finished within its v-blank budget it waits until the swap is done;
   otherwise it waits for one v-blank only. While a movie streams from the disc it lets the movie player work (instead
   of a plain v-blank wait). It notes which half of the TV picture is being shown (bit 13 of the GS's status register,
   GS_CSR: the TV draws odd and even lines in turn). Name: from Monster Hunter 1's decomp (flmw01.c flmwFlip, the same
   steps).
   Games: Both games.
   Versions: Japanese; File 1's USA releases only. */
void flmwFlip(void) {
    SOUND_CONTROL(1);
    if (flPs2State.vcount <= flPs2State.swapWait) {
        u64 csr = HW_REG64(GS_CSR);
        flPs2State.vsync = (csr >> 13) & 1;
        tick_sync_counter();
        do {
            if (gDiscLockOn != 0) {
                mwPlySwitchToIdle();
            } else {
                sceGsSyncV(0);
            }
        } while (flPs2State.swapRequest != 0);
    } else {
        tick_sync_counter();
        if (gDiscLockOn != 0) {
            mwPlySwitchToIdle();
        } else {
            sceGsSyncV(0);
        }
    }
}
#else
/* Waits for the v-blank and swaps the shown picture, at the end of every frame. It first sends the frame's sound
   requests (flSndControll) and asks for the swap. When the frame finished within its v-blank budget it waits until the
   swap is done; otherwise it waits for one v-blank only. While a movie streams from the disc it lets the movie player
   work (instead of a plain v-blank wait). It notes which half of the TV picture is being shown (bit 13 of the GS's
   status register, GS_CSR: the TV draws odd and even lines in turn). Name: from Monster Hunter 1's decomp (flmw01.c
   flmwFlip, the same steps).
   Games: File 1 only.
   Versions: Japanese; not in the USA releases. */
void flmwFlip(void) {
    flSndControll(1);
    if (flPs2State.vcount <= flPs2State.swapWait) {
        u64 csr = HW_REG64(GS_CSR);
        flPs2State.swapRequest = 1;
        flPs2State.vsync = (csr >> 13) & 1;
        do {
            if (gDiscLockOn != 0) {
                mwPlySwitchToIdle();
            } else {
                sceGsSyncV(0);
            }
        } while (flPs2State.swapRequest != 0);
    } else {
        flPs2State.swapRequest = 1;
        if (gDiscLockOn != 0) {
            mwPlySwitchToIdle();
        } else {
            sceGsSyncV(0);
        }
    }
}
#endif

/* Answers 0: the frame step's check for going back to the front end never fires. Its name is its address and that it
   calls nothing else ("leaf"). Name: worked out from what it does (first given by a fan's label list).
   Called every frame (run_system_frame_step).
   Games: Both games.
   Versions: Japanese. */
s32 constant_zero_leaf_1AF5C0(void) {
    return 0;
}

/* Answers how many seconds the last frame took: always 0 in this build. Name: worked out from what it does.
   Called every frame (run_system_frame_step).
   Games: Both games.
   Versions: Japanese. */
double get_frame_seconds(void) {
    return 0.0;
}

/* A debug text print that prints nothing (its body was left empty) and answers 1. Name: worked out from what it does
   (first given by a fan's label list).
   Called by the lobby's camera and figures each frame (a debug print left in).
   Games: Both games.
   Versions: Japanese. */
s32 disabled_positioned_debug_text_sink(s32 a, s32 b, s32 c, ...) {
    return 1;
}


/* Runs `frames` frames of system work, each one a whole frame (flFlip), then keeps the v-blank count in D_003065C4.
   Runs once a frame (run_system_frame_step, with 1). Name: worked out from what it does.

   How the games differ: only File 2 clears D_0024AC1C (its swap counter, see tick_sync_counter) while in play.

   Games: Both games.
   Versions: Japanese. */
void Frame_RunSystemFrames(s32 frames) {
    s32 i;

    for (i = 0; i < frames; i++) {
#if defined(VERSION_F2) || defined(VERSION_F1_US)
        if (gOptions.inGame) {
            D_0024AC1C = 0;
        }
#endif
        flFlip(0);
    }
    D_003065C4[0] = read_vblank_counter();
}

#ifdef VERSION_F2   /* File 2's names for what draw_frame and service_after_frame call */
#define func_001B97C0 func_001BA950
#define DrawList_SendFrame func_001B5920
#define func_001B28C0 func_001B3450
#define Fade_DrawFullAndArea draw_screen_effects_f2
#define service_sound_bank_queue func_001AC9C0
#define Movie_DecodeFrame run_movie_step_if_mode_one
#endif

/* Draws the frame's picture: starts the render pass, sends the draw lists (every model and sprite queued this frame),
   draws the screen effects (fades) and ends the pass. Two empty steps sit around the draw lists (func_001B97C0,
   func_001B28C0). Nothing happens before the system is set up. Runs once a frame (flFlip). Name: worked out from what
   it does.

   How the games differ: only File 2 calls func_001AC0E0 after the pass (what it does is not worked out yet).

   Games: Both games.
   Versions: Japanese. */
void draw_frame(void) {
    if (gFrameStepPhase != 0) {
        begin_render_pass_once();
        func_001B97C0();
        DrawList_SendFrame();
        func_001B28C0();
        Fade_DrawFullAndArea();
        end_render_pass();
#ifdef VERSION_F2
        func_001AC0E0();
#endif
    }
}

/* The work after each frame is sent: sound volume ramps (fades of the music), an empty step (func_001B28A0), the
   first controller port's pad (poll_port0_pad), all the controllers, the sound bank queue and the movie's next
   picture. Nothing happens before the system is set up. Runs once a frame, at the end of flFlip. Name: worked out
   from what it does.
   Games: Both games.
   Versions: Japanese. */
void service_after_frame(void) {
    if (gFrameStepPhase != 0) {
        service_stream_volume_ramps();
        func_001B28A0();
        poll_port0_pad();
        update_all_controllers();
        service_sound_bank_queue();
        Movie_DecodeFrame();
    }
}

#ifdef VERSION_F2   /* the definitions below keep their File 1 names */
#undef func_001B97C0
#undef func_001B28C0
#endif

/* flFlip: fl stands for Capcom's low-level library.
   One frame, start to end: draws it (draw_frame), waits for the graphics data to finish sending and for the swap
   (flmwFlip), restarts timer 0 (it counts the TV's lines, to time the next frame), counts the frame (D_0023BA98),
   sends the new frame's data, clears the frame's scratch memory, prepares the next picture (flPS2DrawPreparation),
   resets two drawing values (flPs2State.unk3F0 to 0, unk3EC to -1; their use is not known yet) and does the work
   after the frame. Answers 1. Name: from Monster Hunter 1's decomp (flsys02.c flFlip, the same steps).
   Runs once a frame, every frame the game runs (30 a second; 60 in File 2's COLLECTION).
   Games: Both games.
   Versions: Japanese. */
s32 flFlip(s32 unused) {
    draw_frame();
    flPS2DmaWait();
    flmwFlip();
    HW_REG32(T0_MODE) = 0x83; /* timer 0: count the TV's horizontal lines (clock choice 3), counting on (0x80) */
    HW_REG32(T0_COUNT) = 0;
    flPs2State.vcount = 0;
    D_0023BA98++;
    start_dma_send();
    flPS2SystemTmpBuffFlush();
    flPS2DrawPreparation();
    flPs2State.unk3F0 = 0;
    flPs2State.unk3EC = -1;
    service_after_frame();
    return 1;
}

/* Answers how many v-blanks (the TV's 60 pictures a second) have passed since the game started. Name: worked out from
   what it does (first given by a fan's label list).
   The game uses it to time frames and room loading.
   Games: Both games.
   Versions: Japanese. */
s32 read_vblank_counter(void) {
    return ps2_v_counter;
}

/* Does nothing: an empty step of draw_frame, before the draw lists are sent (its name is still its address, as it
   holds nothing to name it by).
   Called every frame.
   Games: Both games.
   Versions: Japanese. */
void func_001B97C0(void) {
}

/* Does nothing: an empty step of draw_frame, after the draw lists are sent (its name is still its address, as it
   holds nothing to name it by).
   Called every frame.
   Games: Both games.
   Versions: Japanese. */
void func_001B28C0(void) {
}

/* Sony's libgraph.h macros that pack GS register values (sdk/libgraph_5.h, which cannot be included beside
   libgraph.h here; its u_long is the 64-bit u64). */
#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
#define SCE_GS_SET_XYZ(x, y, z) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1) \
    ((u64)(scax0) | ((u64)(scax1) << 16) | ((u64)(scay0) << 32) | ((u64)(scay1) << 48))

#pragma push
#pragma optimization_level 4
/* flPS2DrawPreparation: flPS2 stands for Capcom's PS2 hardware code.
   Starts the next picture: fills in the graphics chip's start packet (the drawing area, a full-screen box in the clear
   colour to wipe the last picture, the depth test and depth buffer and the frame's place in the chip's memory), copies
   it to the frame's scratch memory and queues it to be sent first. flFlip calls it once a frame. Each reg[n] is one
   setting in the packet, in the order the chip reads them; places are given in sixteenths of a dot (hence << 4).
   Name: from Monster Hunter 1's symbols (mh1-xbox).
   match: built at setting 4, with the values packed by Sony's macros in the packet's own order, as the same
   library in Street Fighter III 3rd Strike writes them.

   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x0018D5F0
void flPS2DrawPreparation(void) {
    u32 *dst;

    flPs2DrawStart.reg[1].data = SCE_GS_SET_SCISSOR(0, flWidth - 1, 0, flHeight - 1);
    flPs2DrawStart.reg[4].data =
        SCE_GS_SET_RGBAQ((flPs2State.clearColor >> 16) & 0xFF, (flPs2State.clearColor >> 8) & 0xFF,
                         flPs2State.clearColor & 0xFF, (flPs2State.clearColor >> 24) & 0xFF, 1);
    flPs2DrawStart.reg[5].data = SCE_GS_SET_XYZ(flPs2State.offsetX << 4, flPs2State.offsetY << 4, 0);
    flPs2DrawStart.reg[6].data =
        SCE_GS_SET_XYZ((flPs2State.offsetX + flWidth) << 4, (flPs2State.offsetY + flHeight) << 4, 0);
    flPs2DrawStart.reg[7].data = flPs2State.scissor1;
    flPs2DrawStart.reg[8].data = flPs2State.scissor2;
    flPs2DrawStart.reg[9].data = flPs2State.test[0];
    flPs2DrawStart.reg[10].data = flPs2State.test[1];
    flPs2DrawStart.reg[11].data = flPs2State.zbuf[0];
    flPs2DrawStart.reg[12].data = flPs2State.zbuf[1];
    flPs2DrawStart.reg[13].data = flPs2FBA;
    flPs2DrawStart.reg[14].data = flPs2FBA;
    dst = (u32 *)flPS2GetSystemTmpBuff(sizeof(GsClearPacket), 16);
    flPS2_Mem_move16_16A((u128 *)&flPs2DrawStart, (u128 *)dst, sizeof(GsClearPacket) / 16);
    DmaQueue_AddChain(0, (u32)dst & 0x0FFFFFFF, dst, &flPs2VIF1Control);
}
#pragma pop

/* Gives entry i of model n's list of pictures the picture tex (set_clay_texture), so the model is drawn with it. Name:
   worked out from what it does (first given by a fan's label list).
   Called when an effect is drawn (Effect_Draw).
   Games: Both games.
   Versions: Japanese. */
void bind_render_resource_in_arrays(u32 n, s32 i, s32 tex) {
    set_clay_texture(n, i, tex);
}

/* Sets the debug text's letter size (a wide, b high, in dots), once its font exists. Name: worked out from what it does
   (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_debug_font_cell_width_and_height(s32 a, s32 b) {
    if (gOptionsFontTbp[0] != 0) {
        gDebugFont[0] = a;
        gDebugFont[1] = b;
    }
}

/* Sets the debug text's colour (gDebugFont[5], the debug font's colour) from an RGBA word (red, green, blue and
   see-through, a byte each): each colour is halved (the chip's 0x80 is full brightness) and red and blue swap places;
   the see-through part keeps only its highest bit (128: fully shown or not). Only once the font exists. Name: worked
   out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_debug_text_color(u32 c) {
    if (gOptionsFontTbp[0] != 0) {
        gDebugFont[5] = ((c >> 16 & 0xFF) >> 1) |
                        (((c >> 8 & 0xFF) >> 1) << 8 | ((((c >> 24) & 0x80) << 24) | (((c & 0xFF) >> 1) << 16)));
    }
}

/* Sets where the next debug text goes (a across, b down, in dots), once its font exists. Name: worked out from what it
   does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_debug_text_cursor(s32 a, s32 b) {
    if (gOptionsFontTbp[0] != 0) {
        gDebugFont[2] = a;
        gDebugFont[3] = b;
    }
}

/* Writes a printf-style line (fmt with its values filled in, up to 128 letters) as debug text at the cursor. Name:
   worked out from what it does (first given by a fan's label list).
   Called by the debug text prints; the release shows none of them.
   Games: Both games.
   Versions: Japanese. */
void format_debug_text(const char *fmt, ...) {
    char buf[128];
    char *p;
    va_list ap;

    va_start(ap, fmt);
    p = buf;
    p += vsprintf(p, fmt, ap);
    *p = 0;
    draw_debug_text(buf);
}

/* Draws the three axes of model matrix m (the model's position and turn) as three lines, red, green and blue, each
   fading to a lighter shade of its colour at its far end (red to pink). The lines come from the table D_00216930;
   only each line's start is multiplied by scale. A debug drawing. Name: worked out from what it does (first given by
   a fan's label list).
   Called by draw_actor_node_axes, a debug drawing.
   Games: Both games.
   Versions: Japanese. */
void draw_unit_axes(u32 m, f32 scale) {
    WorldLine l;
    Mat44 world;
    u32 i;

    flSetRenderState(RS_ZWRITE, 1);
    Mat_CopySlot(&world, 0);
    flSetRenderState(RS_MTX_SLOT(0), m);
    /* Each axis: a line from the table D_00216930, its start scaled, in its colour. */
    for (i = 0; i < 3; i++) {
        *(Xyz *)l.v0 = *(Xyz *)D_00216930[i].v0;
        l.v0[0] *= scale;
        l.v0[1] *= scale;
        l.v0[2] *= scale;
        *(Xyz *)l.v1 = *(Xyz *)D_00216930[i].v1;
        switch (i) {
        case 0:
            l.color[0] = l.color[1] = 0x80FF0000;
            break;
        case 1:
            l.color[0] = l.color[1] = 0x8000FF00;
            break;
        case 2:
            l.color[0] = l.color[1] = 0x800000FF;
            break;
        }
        l.color[1] |= 0x7F7F7F;
        project_and_emit_gouraud_line(&l);
    }
    /* Put the world matrix back. */
    flSetRenderState(RS_MTX_SLOT(0), (u32)&world);
}

/* Draws the axes of every bone of a character's model (each 20 game units long), for debugging. Name: worked out from
   what it does (first given by a fan's label list).
   Called when a character is drawn (Actor_DrawByKind), for debugging.
   Games: Both games.
   Versions: Japanese. */
void draw_actor_node_axes(DrawObjFull *o) {
    u32 i;
    u32 n = *(u16 *)((u8 *)o->model + 0x816); /* the model's bone count (byte 0x816); its bones' matrices from 0x820 */

    for (i = 0; i < n; i++) {
        draw_unit_axes(*(u32 *)((u8 *)o->model + i * 4 + 0x820), 20.0f);
    }
}

/* Writes a printf-style line at x, y (dots) in colour color, in the 8 by 12 dot letters, then sets the debug text back
   to 8 by 8 and white. The line is built in a text buffer (D_0029B480). The offline mode's debug lines use it. Name:
   worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void draw_debug_text_colored(s32 x, s32 y, s32 color, const char *fmt, ...) {
    va_list ap;

    va_start(ap, fmt);
    vsprintf(D_0029B480, fmt, ap);
    set_debug_text_color(color);
    set_debug_font_cell_width_and_height(8, 12);
    set_debug_text_cursor(x, y);
    format_debug_text(D_0029B480);
    set_debug_font_cell_width_and_height(8, 8);
    set_debug_text_color(-1);
}

/* Writes a printf-style line at x, y (dots) in colour color, in letter size number `size` (a table of sizes, each a
   width and height in dots), then sets the debug text back to 8 by 8 and white. Name: worked out from what it does.
   Called when a room's effects load (load_room_effects), a debug print.
   Games: Both games.
   Versions: Japanese. */
void printf_at_in_color(s32 x, s32 y, s32 size, s32 color, const char *fmt, ...) {
    va_list ap;

    va_start(ap, fmt);
    vsprintf(D_0029BC80, fmt, ap);
    set_debug_text_color(color);
    set_debug_font_cell_width_and_height(D_00239F68[size * 2], D_00239F69[size * 2]);
    set_debug_text_cursor(x, y);
    format_debug_text(D_0029BC80);
    set_debug_font_cell_width_and_height(8, 8);
    set_debug_text_color(-1);
}

/* Writes a printf-style line at x, y (dots) in white, in the 8 by 12 dot letters, then sets the size back to 8 by 8.
   "At cursor": it puts the debug text's cursor at x, y first. The line is built in a text buffer (D_0029C480).
   Called when a network game message is handled, a debug print.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void draw_debug_text_at_cursor(s32 x, s32 y, const char *fmt, ...) {
    va_list ap;

    va_start(ap, fmt);
    vsprintf(D_0029C480, fmt, ap);
    set_debug_text_color(-1);
    set_debug_font_cell_width_and_height(8, 12);
    set_debug_text_cursor(x, y);
    format_debug_text(D_0029C480);
    set_debug_font_cell_width_and_height(8, 8);
}
