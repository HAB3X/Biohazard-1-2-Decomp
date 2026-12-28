/* BOTH GAMES | include > font_decls.h */
#ifndef FONT_DECLS_H
#define FONT_DECLS_H

#include "common.h"

extern u32 D_00239F78[2]; /* DMA addresses of the two packet buffers */
extern u8 D_002C0FC0[0x24170];
extern u8 D_0029CE40[0x24170];
extern char *D_00216C20[]; /* font file names */
extern s32 gFrameCallbackCount;
extern u8 D_48C024[]; /* (SUBMAIN.BIN) */
extern char D_00231CB8[]; /* "<p >" */
extern char D_00231CC0[]; /* "<c >" */
/* utf82unicode: the library copy at lib/sf3/.../knjsub_scan.c (flfntGetUTF8 in Auto Modellista): the character at
*str, moving str on; -1 for a bad sequence. */
extern u32 D_00216980[]; /* colours for <c n> */
extern u32 D_0021699C[]; /* default colour */
u32 sjis2jis_nec(u32 sj);
extern u32 D_00239F70[2]; /* DMA addresses of the second list's two packet buffers */
extern u8 D_002EE2C0[0x9180];
extern u8 D_002E5140[0x9180];
extern u16 gOptionsFontTbp[];
extern u8 D_003065BA[];
extern u8 gOptionsFontLoaded[];
typedef struct {
s32 encoding;
s32 glyphSize;
s32 packed;
s32 unk14;
s32 uploadBytes;
u8 *clutData;
s32 cluts;
s32 glyphs;
s32 glyphBytes;
s32 fontSize;
s32 glyphCount;     /* 0x28: with a Unicode font only (the US and PAL discs): see DrawList */
s32 pages;          /* 0x2C */
s32 unicode;        /* 0x30 */
} FontInfo;
typedef struct {
s16 used;
s16 x;
s16 y;
s16 timer;
u8 size;
s8 fade;
u8 color;
u8 prio;
u8 text[0x80];
} TextLine;
typedef struct {
u8 unk0[0x10];
TextLine line[32];
} TextLines;
typedef struct {
u32 cw;
u32 ch;
u32 col;
u32 row;
u32 z;
u32 color;
s32 keepColumn;
u8 unk1C[0x44 - 0x1C];
u64 *packet;
u32 max;
u32 count;
} DebugFont;
extern FontInfo D_00216A80[];
extern TextLines gTextLines;
extern DebugFont gDebugFont;
#ifdef VERSION_F2
extern s32 D_0024AD48; /* the second font's memory handle */
extern char *D_0021C4E0[]; /* font file names */
#endif

#endif
