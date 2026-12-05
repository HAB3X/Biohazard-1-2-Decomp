// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2 -DDEBUG
/* Capcom's flPS2 render state functions. */
#define flInitPhaseFinished func_001A0970
#include "sf3/sf33rd/AcrSDK/ps2/flps2render.h"
#include "sf3/common.h"
#include "sf3/sf33rd/AcrSDK/ps2/flps2debug.h"
#include "sf3/sf33rd/AcrSDK/ps2/flps2dma.h"
#include "sf3/sf33rd/AcrSDK/ps2/flps2etc.h"
#include "sf3/sf33rd/AcrSDK/ps2/flps2math.h"
#include "sf3/sf33rd/AcrSDK/ps2/flps2ps.h"
#include "sf3/sf33rd/AcrSDK/ps2/flps2vram.h"
#include "sf3/sf33rd/AcrSDK/ps2/foundaps2.h"

void flPS2SetClearColor(u32 col);
s32 flPS2SendTextureRegister(u32 th);

// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2render.c flPS2InitRenderState
s32 Gs_ResetState() {
    s32 wk0;

    flInitPhaseStarted();
    flPS2SendRenderState_ALPHA(flSystemRenderOperation, 2);
    flPS2SendRenderState_TEST(flSystemRenderOperation, 2);
    flPS2SendRenderState_ZBUF(flSystemRenderOperation, 2);
    flPS2SendRenderState_SCISSOR(0, 0, flWidth, flHeight, 2);
    flPS2SendRenderState_FOGCOL(flFogColor);
    flPS2SendRenderState_TEX1(flSystemRenderOperation, 0U);
    flPs2FBA = 0;
    flInitPhaseFinished();

    for (wk0 = 0; flWidth > (1 << wk0); wk0++) {}
    flPS2FrameTexScaleX = (f32)flWidth / (f32)(1 << wk0);
    for (wk0 = 0; flHeight > (1 << wk0); wk0++) {}
    flPS2FrameTexScaleY = (f32)flHeight / (1 << wk0);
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

void flPS2SetClearColor(u32 col);

s32 flPS2SendTextureRegister(u32 th);
