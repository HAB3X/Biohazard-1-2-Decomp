// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2
/* FILE 1 ONLY | engine > drawing > flps2render_f1.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/sf33rd/AcrSDK/ps2/flps2render.c. The function below compiles to the same bytes as Outbreak's. Its
   name stays in the code; the game's symbol lists give the asm the same name. */
#include "capcom/flps2render.h"
#include "cri/common_11.h"
#include "capcom/flps2debug.h"
#include "capcom/flps2dma.h"
#include "capcom/flps2etc.h"
#include "capcom/flps2math.h"
#include "capcom/flps2ps.h"
#include "capcom/flps2vram.h"
#include "capcom/foundaps2.h"

/* Gs_InitRenderState: graphics chip, set up render state.
   Puts the drawing settings (the "render state": how the graphics chip draws, such as how see-through things mix
   and what hides what) back to their starting values.

   What the player sees: nothing by itself; it is why the first picture after start-up, or after the screen mode
   changes, is drawn correctly.
   When the game runs it: when the picture is first switched on and whenever the graphics are set up again.
   The "GS" is the PlayStation 2's graphics chip. The name in the original code is flPS2InitRenderState.
   In: nothing. Out: always 1.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2render.c flPS2InitRenderState
s32 Gs_InitRenderState() {
    s32 wk0;

    /* Mark the graphics set-up as under way (flInitPhaseStarted; flInitPhaseFinished below marks it done, and the
       drawing code waits for that). */
    flInitPhaseStarted();
    /* Send the chip the settings the game keeps (flSystemRenderOperation, the game's record of its drawing
       settings): how see-through things mix with what is behind them, which dots are left out, the depth test (what
       is in front of what), the area that may be drawn on (the whole screen), the fog colour and how pictures are
       smoothed. The chip keeps two sets of settings, one for each of two drawing jobs it can switch between; the 2
       given to the first four calls is "both sets". */
    flPS2SendRenderState_ALPHA(flSystemRenderOperation, 2);
    flPS2SendRenderState_TEST(flSystemRenderOperation, 2);
    flPS2SendRenderState_ZBUF(flSystemRenderOperation, 2);
    flPS2SendRenderState_SCISSOR(0, 0, flWidth, flHeight, 2);
    flPS2SendRenderState_FOGCOL(flFogColor);
    Gs_QueueTexFilter(flSystemRenderOperation, 0U);
    /* No forced see-through value on the dots drawn (flPs2FBA, the chip's FBA setting: 0 is off). */
    flPs2FBA = 0;
    flInitPhaseFinished();

    /* The chip can only hold pictures whose sides are powers of two (64, 128, 256, 512...). Find the smallest such
       size the screen fits in (640 wide fits in 1024) and keep how much of it the screen fills (640 / 1024), across
       and then down. Drawing the whole screen as a picture uses these two numbers. */
    for (wk0 = 0; flWidth > (1 << wk0); wk0++) {}
    flPS2FrameTexScaleX = (f32)flWidth / (f32)(1 << wk0);
    for (wk0 = 0; flHeight > (1 << wk0); wk0++) {}
    flPS2FrameTexScaleY = (f32)flHeight / (1 << wk0);
    /* Fill in the "identity matrix": the table of 16 numbers (1 down the diagonal, 0 elsewhere) that moves, turns
       and scales nothing. Other code copies it when it wants to start from "no change". */
    flPS2INITMATRIX.m._11 = 1.0f;
    flPS2INITMATRIX.m._12 = 0.0f;
    flPS2INITMATRIX.m._13 = 0.0f;
    flPS2INITMATRIX.m._14 = 0.0f;
    flPS2INITMATRIX.m._21 = 0.0f;
    flPS2INITMATRIX.m._22 = 1.0f;
    flPS2INITMATRIX.m._23 = 0.0f;
    flPS2INITMATRIX.m._24 = 0.0f;
    flPS2INITMATRIX.m._31 = 0.0f;
    flPS2INITMATRIX.m._32 = 0.0f;
    flPS2INITMATRIX.m._33 = 1.0f;
    flPS2INITMATRIX.m._34 = 0.0f;
    flPS2INITMATRIX.m._41 = 0.0f;
    flPS2INITMATRIX.m._42 = 0.0f;
    flPS2INITMATRIX.m._43 = 0.0f;
    flPS2INITMATRIX.m._44 = 1.0f;

    return 1;
}
