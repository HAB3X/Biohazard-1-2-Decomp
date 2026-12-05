// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2 -DDEBUG
/* Capcom's flPS2 maths functions. */
#include "sf3/sf33rd/AcrSDK/ps2/flps2math.h"
#include "sf3/common.h"
#include "sf3/sf33rd/AcrSDK/ps2/flps2render.h"
#include "sf3/sf33rd/AcrSDK/ps2/foundaps2.h"
#include "sf3/structs.h"

void flmatCopy(MTX* dst, const MTX* src);
void flPS2MakeClipViewport(s32 /* unused */, s32 /* unused */, s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz);
void flmatInit(MTX* lpmat);

// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2math.c flmatMakeViewport
void flmatMakeViewport(MTX* lpmat, s32 dwx, s32 dwy, s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz) {
    f32 width;
    f32 height;
    f32 cwidth;
    f32 cheight;

    width = dwWidth / 2;
    height = dwHeight / 2;
    flmatInit(&flACRVIEWPORT);
    flACRVIEWPORT.f[0] = width;
    flACRVIEWPORT.f[5] = -height;
    flACRVIEWPORT.f[0xA] = dvMaxz - dvMinz;
    flACRVIEWPORT.f[0xC] = dwx + width;
    flACRVIEWPORT.f[0xD] = dwy + height;
    flACRVIEWPORT.f[0xE] = dvMinz;
    flACRVIEWPORT.f[0xF] = 1.0f;

    if (flPs2State.InterlaceMode == 0) {
        dwy /= 2;
        dwHeight /= 2;
    }

    width = dwWidth / 2;
    height = dwHeight / 2;
    flmatInit(lpmat);
    lpmat->f[0] = width;
    lpmat->f[5] = -height;
    lpmat->f[0xA] = dvMaxz - dvMinz;
    lpmat->f[0xC] = dwx + width;
    lpmat->f[0xD] = dwy + height;
    lpmat->f[0xF] = 1.0f;
    lpmat->f[0xA] *= 0.5f * -flPs2State.ZBuffMax;
    lpmat->f[0xC] = (0x800 - (flWidth >> 1)) + lpmat->f[0xC];
    lpmat->f[0xD] = (0x800 - (flHeight >> 1)) + lpmat->f[0xD];
    lpmat->f[0xE] = 0.5f * flPs2State.ZBuffMax;
    flViewportCX = lpmat->f[0xC];
    flViewportCY = lpmat->f[0xD];
    flViewportDX = dwx;
    flViewportDY = dwy;
    flViewportDW = dwWidth;
    flViewportDH = dwHeight;
    flViewportLX = 2048.0f - flViewportCX;

    if (flViewportLX < 0.0f) {
        flViewportLX *= -1.0f;
    }

    flViewportLX = 2048.0f - flViewportLX;
    flViewportLY = 2048.0f - flViewportCY;

    if (flViewportLY < 0.0f) {
        flViewportLY *= -1.0f;
    }

    flViewportLY = 2048.0f - flViewportLY;
    cwidth = flViewportLX;
    cheight = flViewportLY;
    flPS2MakeClipViewport(0, 0, cwidth, cheight, dvMinz, dvMaxz);
}

void flPS2MakeClipViewport(s32  , s32  , s32 dwWidth, s32 dwHeight, f32 dvMinz, f32 dvMaxz);

void flmatInit(MTX* lpmat);

void flmatCopy(MTX* dst, const MTX* src);
