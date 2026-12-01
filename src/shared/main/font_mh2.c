/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/font.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gDmaQueue flPs2VIF1Control
#define gDispWidth flWidth
#define gDispHeight flHeight

#include "mh2/common.h"
#include "mh2/syswork.h"
#include "mh2/syssettings.h"
#include "mh2/texture.h"
#include "mh2/render_state.h"
#include "mh2/hw_regs.h"
#include "mh2/text.h"
#include "mh2/font.h"
#include "mh2/engine_math.h"
#include "mh2/file_load.h"
#include "mh2/packet_tim2.h"

#pragma optimization_level 4

#define FONT_PAGES 7                /* the text pages, drawn in order (a run's page comes from its size: Font_SelectPage) */
#define FONT_PAGE_RUNS 128          /* text runs per page (2560 bytes of TextRun each) */
#define FONT_TEXT_SIZE 32768        /* bytes of the runs' strings, all pages together */
#define FONT_GLYPH_CODES 7808       /* glyph indices (Font_GlyphIndex): FontCache.slot's length */
#define FONT_SLOT_NONE 0xFFFF       /* FontCache.slot: the glyph is not cached */
#define FONT_PAL_SIZE 64            /* bytes per palette in FontCache.palPixels */
#define FONT_FILE_ID 5906           /* the compressed file of the glyph bits (LoadCompressedFile) */

typedef struct FontCache {
    s32 font;                   /* 0x0000: the index in gFontDescs */
    s32 unk04;                  /* 0x0004: copied (FontDesc.unk00) */
    s32 width;                  /* 0x0008: glyph pixels */
    s32 height;                 /* 0x000C */
    s32 unk10;                  /* 0x0010: copied (FontDesc.unk0C) */
    s32 unk14;                  /* 0x0014: copied (FontDesc.unk10) */
    s32 unk18;                  /* 0x0018: copied (FontDesc.unk14) */
    u32 glyphs;                 /* 0x001C: glyphs of the font */
    s32 glyphBytes;             /* 0x0020: bytes per glyph at bits */
    s32 (*palInfo)[4];          /* 0x0024: per palette, 4 words for Font_SetPalette */
    s32 palCount;               /* 0x0028 */
    s32 texCount;               /* 0x002C: pages */
    s32 unk30;                  /* 0x0030: copied (FontDesc.unk30) */
    s32 unk34;                  /* 0x0034: copied (FontDesc.unk34) */
    s32 unk38;                  /* 0x0038: copied (FontDesc.unk38) */
    s32 arenaUsed;              /* 0x003C: bytes of gFontArena in use, to the end of text; nothing reads it */
    s32 loaded;                 /* 0x0040: bits is loaded */
    s32 defAdvance;             /* 0x0044: the font's advance (TextObj_Reset) */
    s32 defCharH;               /* 0x0048: the font cell height (TextObj_Reset) */
    u8 *bits;                   /* 0x004C: the font glyphs, 2 bits a pixel */
    s16 runX;                   /* 0x0050: the position of new runs (Font_SetPos) */
    s16 runY;                   /* 0x0052 */
    f32 size;                   /* 0x0054: of new runs (10.0 by default) */
    s16 x;                      /* 0x0058: the pen */
    s16 y;                      /* 0x005A */
    u8 advance;                 /* 0x005C: of new runs (Font_SetSpacing) */
    u8 charH;                   /* 0x005D: the glyph height of new runs (Font_SetSpacing) */
    u8 lineGapOn;               /* 0x005E: Text_PrintCodes adds lineGap to each new line (Text_PrintfStyled) */
    u8 lineGap;                 /* 0x005F: pixels */
    u8 *palPixels;              /* 0x0060: the palettes, FONT_PAL_SIZE bytes each */
    s32 runCount[FONT_PAGES];   /* 0x0064: per page, its text runs */
    s32 runPrev[FONT_PAGES];    /* 0x0080: runCount of the frame before */
    TextRun *runs[FONT_PAGES];  /* 0x009C: per page, FONT_PAGE_RUNS runs */
    u32 textLen;                /* 0x00B8: bytes used in text (at most FONT_TEXT_SIZE) */
    char *text;                 /* 0x00BC: the runs' strings */
    s32 halfWidth;              /* 0x00C0: one-byte characters advance half a glyph (else 2/3) */
    s32 runPage;                /* 0x00C4: the page of new runs (Font_SelectPage) */
    s32 page;                   /* 0x00C8: the page being filled */
    s32 pageDone[FONT_PAGES];   /* 0x00CC: per page, drawn this frame */
    s32 max;                    /* 0x00E8: slots */
    s32 perPage;                /* 0x00EC: slots per page (texture) */
    f32 scale;                  /* 0x00F0: the display width / 640 */
    s32 clutNew;                /* 0x00F4: of new runs */
    s32 palNew;                 /* 0x00F8: of new runs */
    s32 glyphMode;              /* 0x00FC: new runs take glyph indices, not a string */
    s32 unk100;                 /* 0x0100: set to -1 by Font_BeginPage; nothing reads it */
    s16 pageFirst[FONT_PAGES];  /* 0x0104: per page, its first slot */
    s16 pageEnd[FONT_PAGES];    /* 0x0112: per page, the slot after its last */
    u16 *pageGlyphs[FONT_PAGES]; /* 0x0120: per page, the glyph of each slot */
    u16 slot[FONT_GLYPH_CODES]; /* 0x013C: per glyph (Font_GlyphIndex), its slot or FONT_SLOT_NONE */
    s32 used;                   /* 0x3E3C: slots in use */
    u32 *tex;                   /* 0x3E40: per page, a texture handle */
    u32 *pal;                   /* 0x3E44: palette handles */
    s32 pulse;                  /* 0x3E48: frames of the colour pulse (Text_UpdatePulse) */
    s32 clut;                   /* 0x3E4C: for runs without a palette of the cache */
    u8 *pktBase;                /* 0x3E50 */
    u8 *pkt;                    /* 0x3E54: the next packet */
    s32 sprites;                /* 0x3E58 */
    u32 key;                    /* 0x3E5C: texture | palette << 16 of the packets */
    u32 keySet;                 /* 0x3E60: also the TEX1 filter bits */
} FontCache;

extern FontCache *gFontCache;

extern s32 gDispWidth;
extern s32 gSysFrameMode;
void Font_ClearSlots(void);
void * memset(void *p, s32 c, u32 n);
extern s32 gFontRunCount;

#pragma rodata on
extern char gSjisAsciiTable_0[272];
#pragma rodata off

typedef struct FontDesc {
    s32 unk00;
    s32 width;
    s32 height;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    s32 (*palInfo)[4];          /* per palette, its four colours (Font_SetPalette) */
    s32 palCount;
    s32 texCount;               /* pages of the cache (textures of 256 x 256) */
    s32 glyphs;                 /* glyphs of the font */
    s32 glyphBytes;             /* bytes per glyph, 2 bits a pixel */
    s32 bitsSize;               /* bytes of the glyph bits */
    s32 unk30;
    s32 unk34;
    s32 unk38;
} FontDesc;

extern FontDesc gFontDescs[];
extern u8 gFontArena[];
s32 strlen(char *s);

void Font_Init(s32 unused0);

void Font_SelectPage(void);

void TextObj_Reset(void);

void Font_ClearPage(s32 page);

void Font_ClearSlots(void);

void Font_FlushSlots(void);

void Font_ResetState(void);

void Font_SetPalette(s32 slot, u32 handle, u32 colorA, u32 colorB, u32 colorC, u32 colorD);

void Font_SetSpacing(u8 penStep, u8 lineStep);

void Font_SelectPage(void);

void Font_SetPos(s16 x, s16 y);

void Font_NextPage(s32 unused0, s32 unused1, s32 unused2);

void Font_SetSize(f32 size);

void Font_SetColor(s32 color);

void Font_SetColorRaw(s32 rgb);

extern u32 gTextPulseColor;
extern u32 gFontColors[];

void Font_SetColorIndex(s16 index);

void Font_SetPal(s32 palette);

s32 Font_GetPal(void);

u32 Font_GetColor(void);

void Font_SetHalfWidth(s32 unused);

TextRun *Font_NewRun(void);

s32 Font_GetPage(void);

s16 Font_GetX(void);

s16 Font_GetY(void);

s16 Font_GetAdvance(void);

s16 Font_GetCharH(void);

s32 Font_GetHalfWidth(void);

s32 Font_IsLineGapOn(void);

s32 Font_GetLineGap(void);

void Font_SetLineGapOn(u8 value);

void Font_SetLineGap(s32 value);

s32 Str_Length(char *str);

#include "mh2/ee_stdarg.h"
s32 vsprintf(char *buf, const char *fmt, va_list ap);

void Font_Printf(char *fmt, ...);

void Font_DrawPage(s32 idx);

void Font_DrawAllPages(void);

void Font_DrawAndClearPages(void);

extern Image gFontImage;
extern Image gFontClutImage;

void Font_CreateHandles(void);

void Text_DrawString(TextRun *run);

void Text_DrawRun(TextRun *run);

s32 Sjis_CharBytes(u8 *str);

#define GS_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld)                     \
    ((u64)(tbp) | ((u64)(tbw) << 14) | ((u64)(psm) << 20) | ((u64)(tw) << 26) |                 \
     ((u64)(th) << 30) | ((u64)(tcc) << 34) | ((u64)(tfx) << 35) | ((u64)(cbp) << 37) |         \
     ((u64)(cpsm) << 51) | ((u64)(csm) << 55) | ((u64)(csa) << 56) | ((u64)(cld) << 61))

extern u32 gPacketEnd;

void Font_SetTexRegs(u32 key);

extern s32 gDispHeight;

void Font_AddGlyphSprite(s32 slot, u32 clut, s16 glyphW, s16 glyphH);

void Font_DrawGlyph(s32 glyph, TextRun *run);

extern s32 gPacketCur;

void Font_BeginPage(void);

extern DmaQueue gDmaQueue;

void Font_EndFrame(void);

static inline s32 Jis_Low(s32 jis) {
    return jis & 0xFF;
}

s32 Font_GlyphIndex(u32 code);


/*
 * Shift JIS to JIS X 0208: the first byte (0x81-0x9F, 0xE0-0xEF) gives the row pair, the
 * trail byte (0x40-0x7E, 0x80-0x9E, 0x9F-0xFC) the column and the odd/even row.
 * The second lead-byte case, the second trail-byte case and the sum are done in 64 bits
 * (daddiu, then dsll32/dsra32): `lead` is the first byte as a long, computed by the same
 * expression as jisHigh (MWCC shares the andi, so lead needs no masking or extension).
 */
// src: MH2 0x002E7B80
s32 Font_SjisToJis(u32 sjis) {
    s32 jisHigh = (sjis >> 8) & 0xFF;
    MWCC_LONG lead = (sjis >> 8) & 0xFF;
    u32 jisLow = sjis & 0xFF;
    MWCC_LONG trail;

    if (jisHigh >= 129 && jisHigh < 160) {
        jisHigh -= 129;
    } else if (jisHigh >= 224 && jisHigh < 240) {
        jisHigh = lead - 193;
    }
    trail = jisLow;
    jisHigh <<= 1;
    if (trail >= 64 && trail < 127) {
        jisLow -= 64;
    } else if (trail >= 128 && trail < 159) {
        jisLow = trail - 65;
    } else if (trail >= 159 && trail < 253) {
        jisLow -= 159;
        jisHigh++;
    }
    return (((MWCC_LONG)(u32)jisHigh + 1) << 8) + (MWCC_LONG)jisLow + 8225;
}

void Font_UploadGlyphs(void);

void Font_Expand2To4(u8 *src, u8 *dst);

s16 Font_MaxPageEnd(void);

void Font_CachePage(void);

s32 Font_CacheGlyph(u16 code);

s32 Sjis_FromAscii(u8 ascii);

extern u8 *gSjisAsciiTable;

void Sjis_Widen(char *text, char *out);

extern char gSjisDigits[];
char *strncpy(char *dst, const char *src, u32 n);

void Sjis_PutDigits3(char *dst, s32 n);

void Text_UpdatePulse(void);

extern s32 gFontPalColors[4][4];
extern FontDesc gFontDescs[4];
extern u32 gFontColors[16];
extern Image gFontImage;
extern Image gFontClutImage;
extern u8 *gSjisAsciiTable;
extern char gSjisDigits[32];
