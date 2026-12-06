/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/yn/yn_main.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gDmaQueue flPs2VIF1Control
#define Yn_AlignAddress yn_dialog_font_ip_sub
#define Yn_DrawTextField yn_adname_font_sub
#define Yn_StrCopy yn_strcpy

#define Yn_CenterXSjis func_005CCD50
#define YnCard_GetSlot yn_mc_get_current
#include "mh2/common.h"
#include "mh2/sif.h"
#include "mh2/texture.h"
#include "mh2/stream.h"
extern s8 gNetLanMode;
extern s32 gNetNetmask;
extern s32 gNetIpAddr;
extern s32 gNetGateway;
extern s32 gNetDns2;
extern s32 gNetDns1;
extern u16 gFrameTick;
#include "mh2/pad.h"
#include "mh2/yn.h"
#include "mh2/net_save.h"
#include "mh2/syssave.h"
#include "mh2/dma.h"
#include "mh2/render_state.h"
#include "mh2/text.h"
#include "mh2/engine_math.h"
#include "mh2/frame.h"
#include "mh2/mem_util.h"
#include "mh2/netcnfif.h"
#include "netwk_yn.h"
/* MH2's name for D_0023C224, which netwk_yn.h types as ObYnWork */
#define gYnWork ((YnWork *)D_0023C224)

#pragma optimization_level 4

s32 printf(char *fmt, ...);
s32 strlen(char *s);
char *strchr(char *s, s32 c);
char *strncpy(char *dst, char *src, u32 n);
void *memset(void *dst, s32 c, u32 n);
s32 sprintf(char *dst, char *fmt, ...);
char *strcpy(char *dst, char *src);
char *strcat(char *dst, char *src);

s32 Sjis_CharBytes(u8 *s);
void Font_SetSpacing(u8 a, u8 b);
void Font_SetPos(s16 x, s16 y);
void Font_Printf(char *fmt, ...);
void Font_SetSize(f32 scale);
void Font_SetColorIndex(s16 c);
void Font_SetHalfWidth(s8 mode);
s32 Str_Length(char *text);
void Font_ResetState(void);
s32 net_inet_addr2(char *addr);

void Font_DrawPage(s32 layer);

extern char gNetAuthKey[256];
extern char gNetAuthName[256];
extern char gNetDomain[256];
extern char gNetPppAuthText[16];
extern char gNetPppConfBuf[240];
extern char D_59DD00[256];
extern char gHttpsProxy[272];
extern char gHttpProxy[272];
void Window_DrawTextAlpha();
s32 Prim_FillRect(PrimLine *rect);
void Hud_DrawButtonIcon(s16 id, s16 x, s16 y, s16 depth, u32 color, f32 scale);

void Menu_DrawGlowBar(s16 x, s16 y, s16 w, s16 h, u32 color);
s16 Font_GetAdvance(void);
s16 Font_GetCharH(void);
void sceCdInit(s32 a);
void func_11DD10(char *path, s32 argc, char **argv);
void sceGsSyncPath(s32 mode, u16 timeout);
void *sceGsSyncVCallback(void *func);

extern u8 gYnWorkBuf[0x40500];
extern u8 gYnSetupGuideArg[304];

extern YnWindow gYnWindows[4];
extern YnWindow gYnProxyWindows[3];
extern char *gYnStorageNames[4];
extern char *gYnHelpBarLabels[12];
extern char *gYnEtherModeTexts[8];

extern const char gYnSpaceText[2];
extern const char gYnEmptyText[1];
extern char *gYnFieldHeaders[6];
extern char *gYnHttpsTexts[2];
extern char *gYnDeviceTexts[2];
extern char *gYnUserIdTexts[2];
extern char *gYnHostIpTexts[2];
extern char *gYnNetmaskTexts[2];
extern char *gYnDnsTexts[2];
extern char *gYnYesNoTexts[2];
extern char *gYnNoTexts[4];
extern char *gYnOtherPs2Lines[6];
extern char *gYnNoCardLines[3];
extern char *gYnNoSettingsLines[3];
extern YnItem gYnScreenNoneItems[1];
extern YnItem gYnScreenListItems[4];
extern YnItem gYnScreenItems_02[4];
extern YnItem gYnScreenItems_03[2];
extern YnItem gYnScreenItems_04[2];
extern YnItem gYnScreenItems_05[2];
extern YnItem gYnScreenItems_06[2];
extern YnItem gYnScreenItems_07[2];
extern YnItem gYnScreenItems_08[6];
extern YnItem gYnScreenItems_09[4];
extern YnItem gYnScreenItems_0A[6];
extern YnItem gYnScreenItems_0B[4];
extern YnItem gYnScreenItems_0C[4];
extern YnItem gYnScreenItems_0D[4];
extern YnItem gYnScreenItems_0E[2];
extern YnItem gYnScreenItems_0F[4];
extern YnItem gYnScreenItems_10[2];
extern YnItem gYnScreenItems_11[2];
extern YnItem gYnScreenItems_12[2];
extern YnItem gYnScreenItems_15[2];
extern YnItem gYnScreenProxyUseItems[4];
extern YnItem gYnScreenProxyFieldsItems[6];
extern YnItem gYnScreenItems_18[2];
extern YnItem *gYnScreenItems[28];
extern s8 gYnScreenItemCounts[32];
extern YnItem gYnMsgItems_00[2];
extern YnItem gYnMsgItems_01[4];
extern YnItem gYnMsgItems_02[6];
extern YnItem gYnMsgItems_03[6];
extern YnItem gYnMsgDeviceUnknownItems[4];
extern YnItem gYnMsgDeviceAbsentItems[4];
extern YnItem gYnMsgItems_06[2];
extern YnItem gYnMsgItems_07[2];
extern YnItem gYnMsgItems_08[6];
extern YnItem gYnMsgItems_09[2];
extern YnItem gYnMsgItems_0A[6];
extern YnItem gYnMsgItems_0B[4];
extern YnItem gYnMsgItems_0C[2];
extern YnItem gYnMsgItems_0D[2];
extern YnItem gYnMsgItems_0E[4];
extern YnItem gYnMsgItems_0F[2];
extern YnItem gYnMsgItems_10[4];
extern YnItem gYnMsgItems_11[4];
extern YnItem gYnMsgItems_12[4];
extern YnItem gYnMsgItems_13[1];
extern YnItem gYnMsgItems_14[1];
extern YnItem gYnMsgItems_15[1];
extern YnItem gYnMsgItems_16[1];
extern YnItem gYnMsgItems_17[4];
extern YnItem gYnMsgProxyConfirmItems[3];
extern YnItem gYnMsgEntryDetailsItems[1];
extern YnItem gYnMsgQuitAskItems[4];
extern YnItem gYnMsgDialUpItems[2];
extern YnItem gYnMsgItems_1C[4];
extern YnItem gYnMsgFileErrorItems[4];
extern YnItem gYnMsgItems_1E[2];
extern YnItem gYnMsgItems_1F[6];
extern YnItem gYnMsgItems_20[4];
extern YnItem gYnMsgItems_21[4];
extern YnItem gYnMsgItems_22[4];
extern YnItem gYnMsgItems_23[4];
extern YnItem gYnMsgItems_24[4];
extern YnItem gYnMsgItems_25[8];
extern YnItem gYnMsgItems_26[6];
extern YnItem gYnMsgItems_27[6];
extern YnItem gYnMsgItems_28[6];
extern YnItem gYnMsgItems_29[6];
extern YnItem gYnMsgItems_2A[4];
extern YnItem gYnMsgItems_2B[4];
extern YnItem gYnMsgItems_2C[2];
extern YnItem gYnMsgItems_2D[4];
extern YnItem gYnMsgItems_2E[6];
extern YnItem gYnMsgItems_2F[4];
extern YnItem gYnMsgItems_30[6];
extern YnItem gYnMsgItems_31[6];
extern YnItem gYnMsgProxySavedItems[2];
extern YnItem gYnMsgNoNameItems[4];
extern YnItem gYnMsgConnectedItems[4];
extern YnItem gYnMsgItems_35[6];
extern YnItem gYnMsgItems_36[4];
extern YnItem gYnMsgItems_37[6];
extern YnItem gYnMsgItems_38[4];
extern YnItem gYnMsgItems_39[2];
extern YnItem *gYnMsgItems[60];
extern s8 gYnMsgItemCounts[64];
extern YnItem gYnHelpItems_00[2];
extern YnItem gYnHelpListItems[2];
extern YnItem gYnHelpItems_02[4];
extern YnItem gYnHelpItems_03[2];
extern YnItem gYnHelpItems_04[4];
extern YnItem gYnHelpItems_05[2];
extern YnItem gYnHelpItems_06[2];
extern YnItem gYnHelpItems_07[2];
extern YnItem gYnHelpItems_08[2];
extern YnItem gYnHelpItems_0D[4];
extern YnItem gYnHelpItems_0E[2];
extern YnItem gYnHelpItems_0F[2];
extern YnItem gYnHelpItems_10[2];
extern YnItem gYnHelpItems_11[2];
extern YnItem gYnHelpItems_12[1];
extern YnItem gYnHelpItems_13[1];
extern YnItem gYnHelpItems_14[2];
extern YnItem gYnHelpItems_15[2];
extern YnItem gYnHelpItems_16[2];
extern YnItem gYnHelpItems_17[2];
extern YnItem gYnHelpItems_18[4];
extern YnItem gYnHelpItems_19[4];
extern YnItem gYnHelpItems_1A[2];
extern YnItem gYnHelpItems_1C[2];
extern YnItem gYnHelpItems_1D[2];
extern YnItem gYnHelpProxyUseItems[2];
extern YnItem gYnHelpProxyHostItems[1];
extern YnItem gYnHelpProxyPortItems[1];
extern YnItem gYnHelpProxyHttpsItems[4];
extern YnItem gYnHelpItems_24[4];
extern YnItem *gYnHelpItems[40];
extern s8 gYnHelpItemCounts[40];

void Yn_ResetStreams(void);

s32 Yn_Init(s32 arg);

s32 Yn_Update(void);

void Yn_Draw(void);

void Yn_Quit(void);

s32 Yn_ScanCards(void);

s32 Yn_ScanCardsForConnect(void);

s32 Yn_Connect(void);

void Yn_ResetNameScroll(void);

void Yn_UpdateNameScroll(void);

s32 Yn_UpdateEntryList(void);

s32 Yn_IsCardGone(void);

s32 Yn_IsCurrentCardGone(void);

void Yn_PreDraw(void);

void Yn_DrawScreen(void);

void Yn_DrawItems(void);

void Yn_DrawChoiceItems(s32 sel, s32 color);

extern const char gYnFmtString[3];

void Yn_DrawEntryList(void);

void Yn_DrawPort(u16 *value, s16 x, s16 y);

/*
 * Prints text at (x, y) cut to w bytes (Yn_CopyForPrint), or label
 * instead when text is empty.
 */
extern char *D_005EBD50[];
void Yn_Print(s16, s16, char *);
#ifdef VERSION_F2
void func_005C42D0(s16, s16, char *);
#endif

extern s8 D_005EC070[];
extern YnLine *D_005EC000[];
s16 func_005CCD50(char *, s32);

#ifdef VERSION_F2   /* File 2 prints this with func_005C42D0 */
#define Yn_Print func_005C42D0
#endif
void func_005CB7B0(void) {
    YnLine *l;
    s8 n;
    s8 i;

    l = D_005EC000[*((s8 *)D_0023C224 + 0x4D)];
    n = D_005EC070[*((s8 *)D_0023C224 + 0x4D)];
    for (i = 0; i < n; i++, l++) {
        s16 x = l->x;

        if (x == -1) {
            x = func_005CCD50(l->text, 0x16);
        }
        Yn_Print(x, l->y, l->text);
    }
}
#ifdef VERSION_F2
#undef Yn_Print
#endif

void func_005CBBA0(void) {
    s8 i;

    for (i = 0; i < 3; i++) {
        Yn_Print(0x65, i * 0x1C + 0xC4, D_005EBD50[*(s8 *)((u8 *)D_0023C224 + 0x1C) + i]);
    }
}

void str_outmode(u32);
void convert_three_byte_font_tokens_to_shifted_two_byte_codes(char *, char *);
void Yn_CopyForPrint(char *dst, u8 *src, s32 max);
extern char D_005FDDC8[], D_005FDD48[];

extern char *D_005EBD18[];

void func_005CBC20(void) {
    s8 i;

    for (i = 0; i < 2; i++) {
        if (*((u8 *)D_0023C224 + 0x25) & (1 << i)) {
            str_outmode(0x80808080);
        } else {
            str_outmode(0x80404040);
        }
        Yn_Print(0xCF, i * 0x38 + 0xC4, D_005EBD18[i + 1]);
    }
    str_outmode(0x80808080);
}

void func_005CC080(u8 *src, s32 n, s16 x, s16 y, s32 len) {
    char text[0x100];
    char line[0x100];

    if (src == 0) {
        str_outmode(0x80000080);
        strcpy(text, D_005FDDC8);
        sprintf(line, D_005FDD48, n + 1, text);
        Yn_Print(x, y, line);
        str_outmode(0x80808080);
    } else {
        Yn_CopyForPrint(line, src, len);
        convert_three_byte_font_tokens_to_shifted_two_byte_codes(text, line);
        sprintf(line, D_005FDD48, n + 1, text);
        Yn_Print(x, y, line);
    }
}

// src: MH2 0x00ACCB70
// src: MH1 0x00539140
void Yn_DrawTextField(u8 *text, char *label, s16 x, s16 y, s32 w) {
    char buf[64];

    if (*text == 0) {
        Yn_Print(x, y, label);
        return;
    }
    Yn_CopyForPrint(buf, text, w);
    Yn_Print(x, y, buf);
}

void Yn_DrawMessageWindow(void);

void Yn_DrawMessage(void);

void Yn_DrawMessageText(void);

void Yn_DrawEntryDetails(void);

/*
 * Copies the dotted address src to dst with each of its four numbers
 * right-aligned in three characters (padded with spaces).
 */
extern s8 D_005EC830[];
extern YnLine *D_005EC740[];

#ifdef VERSION_F2   /* File 2 prints this with func_005C42D0 */
#define Yn_Print func_005C42D0
#endif
void func_005CC450(void) {
    YnLine *l;
    s8 n;
    s8 i;

    l = D_005EC740[(u8)D_0023C224->unk4E];
    n = D_005EC830[(u8)D_0023C224->unk4E];
    for (i = 0; i < n; i++, l++) {
        s16 x = l->x;

        if (x == -1) {
            x = func_005CCD50(l->text, 0x16);
        }
        Yn_Print(x, l->y, l->text);
    }
}
#ifdef VERSION_F2
#undef Yn_Print
#endif

// src: MH2 0x00ACD840
// src: MH1 0x00539B60
void Yn_AlignAddress(u8 *dst, u8 *src) {
    u8 num[4];
    s32 i;
    s32 n;
    s32 j;

    for (i = 0; i < 4; i++) {
        n = 0;
        while (*src != '.' && *src != 0) {
            num[n++] = *src++;
        }
        for (j = n; j < 3; j++) {
            *dst++ = ' ';
        }
        for (j = 0; j < n; j++) {
            *dst++ = num[j];
        }
        *dst++ = *src++;
    }
    *dst = 0;
}

void Yn_DrawHelp(void);

void Yn_Print(s16 x, s16 y, char *text);

void Yn_SetColor(s8 color);

void Yn_SetFontSize(s32 w, s32 height);

void Yn_SetGlyphSize(f32 scale);

void Yn_SetTextMode(s8 mode);

s32 Yn_GetTextMode(void);

s16 Yn_CenterX(char *text, s32 w);

extern s8 D_005ECAC0[];
extern YnLine *D_005ECA20[];

void func_005CCBD0(void) {
    YnLine *l;
    s8 n;
    s8 i;

    l = D_005ECA20[*((s8 *)D_0023C224 + 0x4F) + *((s8 *)D_0023C224 + 0x50)];
    n = D_005ECAC0[*((s8 *)D_0023C224 + 0x4F) + *((s8 *)D_0023C224 + 0x50)];
    for (i = 0; i < n; i++, l++) {
        s16 x = l->x;

        if (x == -1) {
            x = func_005CCD50(l->text, 0x16);
        }
        Yn_Print(x, l->y, l->text);
    }
}

/* Copies src to dst for printing: doubles each % sign, keeps two-byte characters whole and, when src is over max
   bytes, cuts it near max - 3 and ends it with dots: File 1 fills up to max, File 2 (as in MH2) puts two. A NULL
   src gives an empty dst. */
// src: MH2 0x00ACDBF0
void Yn_CopyForPrint(char *dst, u8 *src, s32 max) {
    s32 cut;
    s32 n;
    s32 ch;
#ifdef VERSION_F2
    s32 i;
#endif

    if (src != NULL) {
        cut = 0;
        if ((u32)strlen((char *)src) > max) {
            cut = 1;
        }
        n = 0;
        while ((ch = *src) != 0) {
            if (ch >= 128) {
                dst[0] = ch;
                n += 2;
                dst[1] = src[1];
                src += 2;
                dst += 2;
            } else {
                if (ch == '%') {
                    *dst++ = '%';
                }
                n++;
                *dst++ = *src++;
            }
            if (cut != 0 && n > max - 3) {
#ifdef VERSION_F2
                for (i = 0; i < 2; i++) {
                    *dst++ = '.';
                }
#else
                while (n < max) {
                    *dst++ = '.';
                    n++;
                }
#endif
                *dst = 0;
                return;
            }
        }
    }
    *dst = 0;
}

/* strcpy that gives an empty dst when src is NULL. */
// src: MH2 0x00ACDD00
// src: MH1 0x0053A100
void Yn_StrCopy(char *dst, char *src) {
    if (src == NULL) {
        *dst = 0;
        return;
    }
    strcpy(dst, src);
}

void Yn_BeginNumberEdit(u16 *value);

void Yn_UpdatePadRepeat(PadState *pad);

void Yn_OpenKeyboard(s32 mode, char *str);

s32 Yn_PollKeyboard(void);

void Yn_PreUpdate(void);

void Yn_DrawTextLayer(void);

extern s16 D_0059DCF0;
extern s32 D_0059DCF8;
extern s8 gProxyMode;
extern u8 gNetPppLineModeFirst;
extern u8 gNetPhyMode;
extern u8 gNetPppFlagSaved;
extern u8 D_0059DE00;

void Yn_ExportSettings(NetcnfData *data);

void Yn_ApplyEntry(NetcnfData *data);

void Yn_LoadProxy(void);

void Yn_StoreProxy(void);

extern s16 gYnListBarYs[4];
extern PrimLine gYnBackgroundRect;

void Yn_DrawBackground(void);

extern char *gYnGuideArgv[4];
extern s32 gSysExiting;
extern s32 gDmaGsIntcId;
extern DmaQueue gDmaQueue;

void Yn_LaunchSetupGuide(void);

void Yn_DrawChoiceCursor(void);

void Yn_DrawIcon(f32 scale, s32 id, s32 x, s32 y, s32 blink);

extern s16 gYnProxyBarYs[4];
extern s16 gYnProxyChoiceYs[4];

void Yn_DrawProxy(void);

s32 Yn_UpdateProxy(void);

extern s8 gYnHelpHints[7][2];
extern YnHelpBar gYnHelpBars[8];

void Yn_DrawHelpBar(s32 type);

/*
 * Returns the x that centres the Shift-JIS string str on the 640-pixel
 * screen: w pixels per two-byte character, w / 2 per one-byte character.
 */
s16 func_005CCD50(char *str, s32 w)
{
    u8 *text;
    s32 i;
    s32 half;
    s32 full;

    text = (u8 *)str;
    half = 0;
    full = 0;
    for (i = 0; i < 256; i++) {
        if (*text == 0) {
            break;
        }
        if (*text >= 128) {
            text++;
            full++;
        } else {
            half++;
        }
        text++;
    }
    return (640 - w * full - w * half / 2) / 2;
}

/*
 * Prints the current message's lines; line sel is a format that gets the
 * memory card slot's number (1 or 2).
 */
#ifdef VERSION_F2
void func_005CC640(s32 sel)
{
    s8 count;
    YnItem *item;
    s8 i;
    s16 x;

    item = (YnItem *)D_005EC740[(*((u8 *)gYnWork + 0x4E))];
    count = D_005EC830[(*((u8 *)gYnWork + 0x4E))];
    for (i = 0; i < count; i++, item++) {
        x = item->x;
        if (x == -1) {
            x = Yn_CenterXSjis(item->text, 22);
        }
        func_005C42D0(x, item->y, item->text);
    }
}
#else
void func_005CC640(s32 sel)
{
    char buf[256];
    s8 count;
    YnItem *item;
    s8 i;
    s16 x;

    item = (YnItem *)D_005EC740[(*((u8 *)gYnWork + 0x4E))];
    count = D_005EC830[(*((u8 *)gYnWork + 0x4E))];
    for (i = 0; i < count; i++, item++) {
        x = item->x;
        if (x == -1) {
            x = Yn_CenterXSjis(item->text, 22);
        }
        if (i == sel) {
            sprintf(buf, item->text, YnCard_GetSlot((void *)((u8 *)gYnWork + 4312)) + 1);
            Yn_Print(x, item->y, buf);
        } else {
            Yn_Print(x, item->y, item->text);
        }
    }
}
#endif
