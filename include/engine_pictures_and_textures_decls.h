/* BOTH GAMES | include > engine_pictures_and_textures_decls.h */
#ifndef ENGINE_PICTURES_AND_TEXTURES_DECLS_H
#define ENGINE_PICTURES_AND_TEXTURES_DECLS_H

#include "common.h"
#include "fltex.h"
#include "tim2.h"

void decode_effect_movie_picture(void);
u32 flCreateTextureFromBMP_mem(u8 *bmp, u32 flag);
void flFCVSetBaseAddress(void *p);
s32 flPS2DeleteAllVramList(void);
s32 flPS2DeleteVramList(FlTexture *t);
u128 * flPS2DmaAddCallTag(u128 *p, s32 qwc, u32 addr, s32 irq, s32 unused);
u128 * flPS2DmaAddCntTag(u128 *p, s32 qwc, s32 irq, s32 unused);
u128 * flPS2DmaAddNextTag(u128 *p, s32 qwc, u128 *next, s32 irq, s32 unused);
u128 * flPS2DmaAddRetTag(u128 *p, s32 qwc, s32 irq, s32 unused);
s16 flPS2GetTextureBuffWidth(s16 width);
s16 flPS2GetTextureVramBlock(FlTexture *t);
s32 flPS2ReloadTexture(s32 n, s32 *handles);
u128 * flPS2VIF1CodeAddDirectHL(u128 *p, s32 n);
u128 * flPS2VIF1CodeAddMscnt(u128 *p);
u32 * flPS2VIF1CodeAddUnpackr(u128 *p, s32 qwc, s32 addr);
s32 flReleasePaletteHandle_NOWAITDMA(u32 pal);
s32 flRetrieveTextureInfo(PixFormat *fmt, s32 handle);
void load_effect_movie(s32 id);
void release_effect_movie(void);
void release_vram_block(u32 addr);
extern s32 gTexCount; /* textures registered */
extern s32 gPalCount; /* palettes registered */
s32 flPS2GetSystemMemoryHandle(u32 size, s32 unused);
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);
s32 flPS2Conv4_8_32(s32 w, s32 h, u8 *src, u8 *dst, s32 is8bit);
void flPS2VramTrans(FlTexture *t);
s32 flPS2DmaTerminate(void);
extern void *gMotionData;
extern char gTextureBitDepthMsg[]; /* "Not supported texture bit depth @flPS2ConvertTextureFromContext" */
extern u8 gPaletteEntryOrder[32]; /* a 256-colour palette's entry order in GS memory (CSM1) */
extern char D_00223AF0[]; /* the report when the picture is not "BM" */
extern char D_00223B30[]; /* the report when it is not 24-bit */
extern char gEffectMovieFileFmt[];

#endif
