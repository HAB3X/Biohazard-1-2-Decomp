// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | menus > inventory map and files > loading_text_show_f1.c */
/* The text on File 1's loading screen. File 2's copy is in message_pictures_and_loading_f2.c. */

#include "loading_text_show_f1.h"

/* Notes how many texts the load message file at m has and steps past its 8-byte heading. match: the count is read
   before the step, as in the original.
   Games: File 1 only.
   Versions: Japanese. */
static inline u8 *advance_msg_hdr(u8 *m, TextWindowState *w) {
    s32 c = ((s32 *)m)[1];

    m += 8;
    w->count = c;
    return m;
}
#ifdef VERSION_F1_PAL
extern s32 gLoadTextMemory[];      /* SLES_515.89: the word after gOptions (see load_loading_message) */
#endif

/* Shows a text on the loading screen: mode 0 picks the text of this room and kind from the load message file (shown for
   0x17 frames), any other mode the room's name and line from the map (0x80 frames); mode 2 keeps the memory areas
   load_loading_message set, and mode 1 does nothing while a message (cutscene) plays. Then it runs a frame.
   Runs when the game changes room and when an online message starts.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void LoadingText_Show(u8 room, u8 kind, s32 unused, s32 mode) {
    TextWindowState *w;
    u8 *msg;
    s32 i;
    u8 *r;
    u8 *k;
    s32 n;

    if (mode != 2) {
        D_0023BFCC = 0;
        D_0023BFC8 = 0;
    }
    if (mode == 1 && gGame.msgPlaying != 0) {
        return;
    }
    load_loading_message(mode);
    if (D_0023BFCC == 0 || D_0023BFC8 == 0) {
        return;
    }
    D_007209B0.active = 1;
    w = &D_007209B0;
    D_007209B0.timer = 0x17;
#ifdef VERSION_F1_PAL
    /* SLES_515.89 keeps the font in the load text memory, and shows one line: the name. */
    D_007209B0.speakerGlyphs = set_up_font_over_vram(6, gLoadTextMemory[0] + 0x2000);
#else
    D_007209B0.speakerGlyphs = set_up_font_over_vram(6, gOptions.unk48 + 0x216000);
#endif
    if (mode == 0) {
        msg = (u8 *)D_0023BFC8;
        msg = advance_msg_hdr(msg, w);
        w->rooms = msg;
        msg += w->count;
        w->kinds = msg;
        msg += w->count;
        w->en = (char *)msg;
        msg += w->count * 0x40;
        w->jp = (char *)msg;
        r = w->rooms;
        k = w->kinds;
        n = w->count;
        for (i = 0; i < n; r++, k++, i++) {
            if (*r == room && *k == kind) {
                break;
            }
        }
        if (i >= n) {
            return;
        }
        w->index = i;
        set_window_text_en(w, w->en + w->index * 0x40);
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
        expand_glyph_pictures(w->speaker, (u8 *)w->speakerGlyphs);    /* the US discs show one line too */
#else
        w->textGlyphs = (s32)expand_glyph_pictures(w->speaker, (u8 *)w->speakerGlyphs);
        set_window_text_jp(w, w->jp + w->index * 0x80);
        expand_glyph_pictures(w->text, (u8 *)w->textGlyphs);
#endif
    } else {
        msg = (u8 *)D_0023BFC8;
        r = msg + ((s32 *)msg)[2];
        {
            s32 j = 0;
            while (r[1] != room) {
                j++;
                r += 0x58;
                if (j >= 0x7F) {
                    return;
                }
            }
        }
        for (i = 0; i < 64; i++) {
            w->speaker[i] = 0;
        }
        for (i = 0; i < 128; i++) {
            w->text[i] = 0;
        }
        String_CopyInverted((char *)r + 0x28, w->speaker);
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
        expand_glyph_pictures(w->speaker, (u8 *)w->speakerGlyphs);
#else
        w->textGlyphs = (s32)expand_glyph_pictures(w->speaker, (u8 *)w->speakerGlyphs);
        String_CopyInverted((char *)r + 8, w->text);
        expand_glyph_pictures(w->text, (u8 *)w->textGlyphs);
#endif
        w->timer = 0x80;
    }
    Frame_RunSystemFrames(1);
    gOptions.unk3E = 1;
}
