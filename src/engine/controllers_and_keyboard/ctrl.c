/* BOTH GAMES | engine > controllers and keyboard > ctrl.c */
/* Each player's controls as the game reads them (a Ctrl record): the buttons held, pressed and let go this frame, the
   last three frames' buttons, the two sticks as positions (-127 to 127), how far they are pushed and their angles (in
   the game's angle units, 0x10000 a full turn), and the menus' auto-repeat. The button layout the player chose
   (gOptions.buttonType) decides which pad buttons are confirm, cancel and the like.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "pad.h"
#include "options.h"
#include "ctrl.h"
#include "object.h"
#include "game_setup.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "engine_starting_up_decls.h"
#include "ctrl_decls.h"
#include "ctrl_bits.h"

extern Ctrl gCtrl[4];

/* Confirm/cancel/... buttons for each button layout (three words a layout, each read through its own symbol). */
typedef struct {
    u32 v;
    u8 pad[8];
} BtnMapWord;

extern BtnMapWord D_002168C0[], D_002168C4[], D_002168C8[];

/* The pads' words and halfwords (D_00306410's fields, stride 0x30) through their own symbols. */
typedef struct {
    u32 v;
    u8 pad[0x2C];
} PadWord;

typedef struct {
    s16 v;
    u8 pad[0x2E];
} PadHalf;

extern PadWord D_00306418[];

extern PadHalf D_00306430[], D_00306432[], D_00306434[], D_00306436[], D_00306438[], D_0030643A[], D_0030643C[],
    D_0030643E[];

/* Turns an angle in radians into the game's angle units (0x10000 a full turn, so 0x4000 is a quarter turn), always 0 or
   more. The controls use it for the sticks' angles every frame.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00173320
u32 flConvertRtoS(f32 rad) {
    f32 deg = (180.0f * rad) / gSinCosPi;

    if (deg < 0.0f) {
        deg += 360.0f;
    }
    return kDegreesToAngle * deg;
}

/* Gives player i's three stick dead zones (how far a stick may move before it counts; flPADConfigSetACRtoXX stored
   them). apply_stick_dead_zone asks it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void get_player_dead_zones(s32 i, s16 *x, s16 *y, s16 *z) {
    *x = gPadDeadZones[i].x;
    *y = gPadDeadZones[i].y;
    *z = gPadDeadZones[i].z;
}

/* Answers one stick position with the dead zone taken off: 0 inside it, else the distance past it times scale, so a
   full push still reaches 127, with its sign kept. apply_stick_dead_zone uses it for x and y.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s16 rescale_axis_past_dead_zone(f32 scale, s16 v, s16 dead) {
    s16 sign = 1;

    if (v) {
        if (v < 0) {
            v = -v;
            sign = -1;
        }
        if (v < dead) {
            v = 0;
        }
        if (v) {
            v = (s32)(scale * (v - (dead - 1)));
        }
        v *= sign;
    }
    return v;
}

/* Gives a copy of player's stick which (0 the right, 1 the left) with the player's dead zone taken off its push and its
   x and y. update_player_ctrls asks it each frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void apply_stick_dead_zone(s32 player, s32 which, PadStick *out) {
    s16 unused;
    s16 dead;
    s16 dead2;
    f32 scale;
    s32 d;

    *out = (&gPadInputs[player].right)[which];
    get_player_dead_zones(player, &unused, &dead, &dead2);
    if (which != 0) {
        dead = dead2;
    }
    d = dead - 1;
    /* The scale that stretches what is left past the dead zone back to 0 to 127. */
    scale = 127.0f / (127.0f - d);
    if (out->mag != 0) {
        out->mag = (u32)(scale * ((s16)(s32)out->mag - d));
    }
    out->x = rescale_axis_past_dead_zone(scale, out->x, dead);
    out->y = rescale_axis_past_dead_zone(scale, out->y, dead);
}

/* Clears a controller's buttons, stick magnitudes, angles and positions. A macro, not an inline function: the original
   reads its arguments again at every use. */
#define CTRL_CLEAR(c)   \
    (c).cur = 0;        \
    (c).pressed = 0;    \
    (c).released = 0;   \
    (c).rmag = 0;       \
    (c).lmag = 0;       \
    (c).rangle = 0;     \
    (c).langle = 0;     \
    (c).rx = 0;         \
    (c).ry = 0;         \
    (c).lx = 0;         \
    (c).ly = 0;

/* Shifts the controller's button history and copies the new input into it; the angles turn from radians into the
   game's units, a quarter turn back. A macro for the same reason as CTRL_CLEAR. */
#define CTRL_UPDATE(c, in)                                                  \
    (c).prev[2] = (c).prev[1];                                              \
    (c).prev[1] = (c).prev[0];                                              \
    (c).prev[0] = (c).cur;                                                  \
    (c).cur = (in).cur;                                                     \
    (c).pressed = (in).pressed;                                             \
    (c).released = (in).released;                                           \
    (c).rx = (in).right.x;                                                  \
    (c).ry = (in).right.y;                                                  \
    (c).lx = (in).left.x;                                                   \
    (c).ly = (in).left.y;                                                   \
    (c).rmag = (in).right.mag;                                              \
    (c).lmag = (in).left.mag;                                               \
    (c).rangle = (flConvertRtoS((in).right.rad) & 0xFFFF) - 0x4000;         \
    (c).langle = (flConvertRtoS((in).left.rad) & 0xFFFF) - 0x4000;

#pragma push
/* match: the function needs -O4 (as padread.c's pad readers); at -O3 the input's index is not kept across the
   if. */
#pragma optimization_level 4
/* Updates every player's controls from the pads, every frame (charload.c, misc2.c). A pad that is not connected is
   cleared first, but its fields are written again from the empty port right after, so only the button history ends up
   zero. The two apply_stick_dead_zone calls fill a local array that nothing reads (an oddity of the original, kept for
   the match).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void update_player_ctrls(void) {
    s32 i;
    PadStick sticks[2];
    PadStick *left = &sticks[1];

    for (i = 0; i < gPlayerCount; i++) {
        /* No pad: clear both of this player's records. */
        if (gPadInputPorts[i].status != 1) {
            CTRL_CLEAR(gCtrl[i]);
            CTRL_CLEAR(D_00306410[i]);
        }
        /* The player's controls from the port, then the second record (D_00306410) from the pad's own input. */
        CTRL_UPDATE(gCtrl[i], gPadInputPorts[i]);
        apply_stick_dead_zone(i, 0, &sticks[0]);
        apply_stick_dead_zone(i, 1, left);
        CTRL_UPDATE(D_00306410[i], gPadInputs[i]);
    }
}
#pragma pop

/* The menus' auto-repeat for the directions (pad bits 0xF000F: the d-pad and the stick's directions): a press counts at
   once, then a held direction counts again after 13 frames and every 3 frames after that. Other buttons count only when
   pressed (bits 0x8FF0). build_menu_input_snapshot runs it every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void repeat_menu_directions(Ctrl *c) {
    c->repeat = 0;
    /* A new press: it counts, and the 13-frame wait starts. */
    if (c->pressed & 0xF000F) {
        c->repeatTimer = 12;
        c->repeat = c->pressed;
        return;
    }
    /* Held: count again each time the wait runs out (every 3 frames); let go, the wait starts again. */
    if (c->cur & 0xF000F) {
        if (--c->repeatTimer < 0) {
            c->repeatTimer = 2;
            c->repeat = c->cur;
        }
    } else {
        c->repeatTimer = 12;
    }
    c->repeat = c->repeat | (c->pressed & 0x8FF0);
}

/* Copies a character's controls for this frame from its pad into the character's Ctrl, with confirm, cancel and the
   other mapped buttons (pad bits 0x100, 0x10 and 0x20) swapped for the ones of the player's button layout. Online
   (session mode 1) only the player's own character is driven, from pad 0. Offline, characters use pad 0 and computer
   partners are skipped. In any other mode the pad comes from the table gCharacterPads (-1 is none). Runs every frame
   for each character (player_room_start.c, online_front_end_small.c).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void copy_mapped_input_to_actor(DrawObjFull *p) {
    Ctrl *c;
    u32 cur;
    u32 mapped;
    u32 act100;
    u32 act10;
    u32 act20;
    s8 pad;
    s32 n;

    /* Which pad drives this character, if any. */
    pad = 0;
    if (get_session_mode_byte() == 1) {
        if (p->kind != gGamePlayerNo[0]) {
            return;
        }
    } else if (is_session_offline() == 0) {
        pad = gCharacterPads[p->kind];
    } else if (p->isNpc) {
        return;
    }
    n = pad;
    if (n == -1) {
        return;
    }
    /* Shift the button history and map the three buttons by the layout. */
    c = &p->ctrl;
    c->prev[2] = c->prev[1];
    c->prev[1] = c->prev[0];
    c->prev[0] = c->cur;
    cur = D_00306418[n].v;
    mapped = 0;
    act100 = D_002168C0[gOptions.buttonType].v;
    act10 = D_002168C4[gOptions.buttonType].v;
    act20 = D_002168C8[gOptions.buttonType].v;
    if (cur & 0x100) {
        mapped |= act100;
    }
    if (cur & 0x10) {
        mapped |= act10;
    }
    if (cur & 0x20) {
        mapped |= act20;
    }
    c->cur = (cur & ~0x130) | mapped;
    /* Pressed and let go this frame, then the sticks. */
    c->pressed = c->cur & ~c->prev[0];
    c->released = c->prev[0] & ~c->cur;
    c->rx = D_00306434[n].v;
    c->ry = D_00306436[n].v;
    c->lx = D_0030643C[n].v;
    c->ly = D_0030643E[n].v;
    c->rmag = D_00306430[n].v;
    c->lmag = D_00306438[n].v;
    c->rangle = D_00306432[n].v;
    c->langle = D_0030643A[n].v;
}

/* Builds the menus' controls (gMenuPad) from player 1's: three frames of history, pressed and let go, the sticks, the
   auto-repeat; then folds the stick's direction bits (16 to 19) into the d-pad bits, and writes the menu button word at
   D_48C020 (SUBMAIN.BIN) with the three mapped buttons swapped by the button layout. Runs every frame (misc2.c).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void build_menu_input_snapshot(void) {
    u32 v;
    u32 pressed;
    u32 t2;
    u32 t0;
    u32 t1;

    gMenuPad.prev[2] = gMenuPad.prev[1];
    gMenuPad.prev[1] = gMenuPad.prev[0];
    gMenuPad.prev[0] = gMenuPad.cur;
    gMenuPad.cur = gCtrl[0].cur;
    gMenuPad.rx = gCtrl[0].rx;
    gMenuPad.ry = gCtrl[0].ry;
    gMenuPad.pressed = gMenuPad.cur & ~gMenuPad.prev[0];
    gMenuPad.released = gMenuPad.prev[0] & ~gMenuPad.cur;
    gMenuPad.lx = gCtrl[0].lx;
    gMenuPad.ly = gCtrl[0].ly;
    gMenuPad.rmag = gCtrl[0].rmag;
    gMenuPad.lmag = gCtrl[0].lmag;
    gMenuPad.rangle = gCtrl[0].rangle;
    gMenuPad.langle = gCtrl[0].langle;
    /* The auto-repeat, then the stick's directions count as the d-pad's. */
    repeat_menu_directions(&gMenuPad);
    gMenuPad.pressed |= (gMenuPad.pressed & 0xF0000) >> 16;
    gMenuPad.cur |= (gMenuPad.cur & 0xF0000) >> 16;
    pressed = gMenuPad.pressed;
    gMenuPad.repeat |= (gMenuPad.repeat & 0xF0000) >> 16;
    /* The menu word: the pressed buttons with the three mapped ones swapped by the layout. */
    t0 = D_002168C0[gOptions.buttonType].v;
    t1 = D_002168C4[gOptions.buttonType].v;
    t2 = D_002168C8[gOptions.buttonType].v;
    v = 0;
    if (pressed & 0x100) {
        v |= t0;
    }
    if (pressed & CTRL_RUN) {
        v |= t1;
    }
    if (pressed & CTRL_CONFIRM) {
        v |= t2;
    }
    D_48C020[0] = (pressed & ~0x130) | v;
}
