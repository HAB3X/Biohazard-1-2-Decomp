// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2
/* BOTH GAMES | engine > drawing > flps2math.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/sf33rd/AcrSDK/ps2/flps2math.c. The function below compiles to the same bytes as Outbreak's. Its name
   stays in the code; the game's symbol lists give the asm the same name. flmatMakeViewport, from the same donor file,
   is built in projection.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/flps2math.h"
#include "cri/common_11.h"
#include "capcom/flps2render.h"
#include "capcom/foundaps2.h"
#include "capcom/structs_3.h"
#include "vu0.h"

/* flPS2MakeClipViewport: Capcom's PS2 hardware code, make clip viewport.
   Works out the numbers that turn a 3D point into a place on the screen.

   The game runs it when it sets up the camera's picture. After the camera's sums, a point's place runs from -1 to 1
   across, down and in depth. The "viewport" is the part of the screen being drawn to. This fills the table
   flPS2VIEWPORT (a 4 by 4 grid of 16 numbers, a "matrix", read in rows: f[0] to f[3] the first row) so that -1 to 1
   becomes the viewport's dots. In: two unused values (the viewport's corner), then its width and height in dots
   and its nearest and farthest depth.
   Name: from Monster Hunter 1's symbols.

   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2math.c flPS2MakeClipViewport
void flPS2MakeClipViewport(s32  , s32  , s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz) {
    f32 width = dwWidth / 2;
    f32 height = dwHeight / 2;

    /* Start from the grid that changes nothing (flmatInit), then: across scaled by half the width (f[0]); down by
       half the height, made negative because screen rows count downwards (f[5]). */
    flmatInit(&flPS2VIEWPORT);
    flPS2VIEWPORT.f[0] = width;
    flPS2VIEWPORT.f[5] = -height;
    /* Depth (f[10]): the depth range scaled by minus half the largest value the depth record holds (ZBuffMax: the
       graphics chip's note of how near each dot is), made negative; f[15] stays 1. */
    flPS2VIEWPORT.f[0xA] = dvMaxz - dvMinz;
    flPS2VIEWPORT.f[0xF] = 1.0f;
    flPS2VIEWPORT.f[0xA] *= 0.5f * -flPs2State.ZBuffMax;
    /* The shift (f[12] to f[14]): the viewport's centre across and down, and the middle of the depth range. */
    flPS2VIEWPORT.f[0xC] = flViewportCX;
    flPS2VIEWPORT.f[0xD] = flViewportCY;
    flPS2VIEWPORT.f[0xE] = 0.5f * flPs2State.ZBuffMax;
}
