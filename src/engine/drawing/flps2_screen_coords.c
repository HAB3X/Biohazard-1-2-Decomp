/* BOTH GAMES | engine > drawing > flps2_screen_coords.c */
/* Capcom's flPS2 screen-coordinate helpers: keeping a UV inside a texture, and screen y to GS y (the screen's y offset
   taken off, then halved in field mode, where each field holds every other line). The file keeps Monster Hunter's
   donor file name in the credit below, flr05.c.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/fl/flr05.c.
   Games: Both games.
   Versions: Japanese. */
#include "system.h"

/* flPS2CheckUV: keeps a position inside a picture. In: t, the picture; u and v, a position across and down in it,
   changed in place: a value past the picture's edge is pulled back to the edge. Used when a picture's triangle is drawn
   flat on the screen (Sprite2D_DrawTexTriGame).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00179B80
void flPS2CheckUV(FlTexture *t, u16 *u, u16 *v) {
    if (t->width < *u) {
        *u = t->width;
    }
    if (t->height < *v) {
        *v = t->height;
    }
}

/* flPS2ConvScreenY: turns a height on the screen into the line the graphics chip uses. It takes off the screen's own
   offset (how far down the picture starts, kept in flPs2State.unk3B0, not named yet). Then, when the TV picture is
   drawn as two half-pictures of every other line ("fields"), it halves the answer. In: y, the height. Out: the line.
   Used each time a flat rectangle, triangle or picture is drawn on the screen (Sprite2D_DrawRectGame and the others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00179BE0
int flPS2ConvScreenY(int y) {
    /* Take off the offset (only its first two bytes are read, as a whole number from -32,768 to 32,767). */
    y = (s16)(y - *(s16 *)&flPs2State.unk3B0);
    if (flPs2State.field == 0) {
        /* Drawn as half-pictures (field 0): half as many lines, so halve the answer. */
        y = (s16)(y >> 1);
    }
    return y;
}

/* flPS2ConvScreenFY: the same as flPS2ConvScreenY for a height with a decimal point: takes off the screen's offset
   (flPs2State.unk3B0, not named yet), and halves the answer when the TV picture is drawn as half-pictures. In: y, the
   height. Out: the line. Used each time a sprite, line or triangle placed in the 3D world is drawn
   (project_and_emit_flat_sprite and the others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00179C40
f32 flPS2ConvScreenFY(f32 y) {
    y = y - (f32)flPs2State.unk3B0;
    if (flPs2State.field == 0) {
        y = y * 0.5f;
    }
    return y;
}
