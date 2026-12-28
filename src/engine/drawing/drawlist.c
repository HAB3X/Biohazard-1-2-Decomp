/* BOTH GAMES | engine > drawing > drawlist.c */
/* Sending each frame's draw lists to the GS (the Graphics Synthesizer, the PlayStation 2's drawing chip). A draw list
   is a block of memory holding the drawing commands for one frame. There are two: the main list, which the text and the
   flat 2D shapes are added to as the frame is drawn, and a second list that GAME.BIN fills. Each frame the main one is
   closed with an end mark, queued on the VIF1 channel (the path that feeds the drawing chips) and flipped to its other
   buffer, so the next frame can be written while this one is sent (DrawList_PublishMain); the second one, when it is
   on, goes straight to the GIF (the GS's own input) through DMA channel 2 (DMA: hardware that copies memory while the
   processor does other work). The function that sends the frame picks which of these happens.

   Also one text helper: turning single-byte letters into their double-byte (full-width) forms.

   Games: Both games.
   Versions: Japanese. */
#include "system.h"
#include "capcom/render_state.h"
#include "ps2mem.h"
#include "drawlist.h"
#include "options.h"
#include "capcom/draw_helpers.h"
#include "engine_drawing_decls.h"
#include "drawlist_decls.h"
/* File 2's symbol list still names this function by its address; frame.c, its caller, does the same. */
#ifdef VERSION_F2
#define DrawList_SendFrame func_001B5920
#endif

#define D2_CHCR 0x1000A000       /* DMA channel 2 (GIF) */

void Text_WidenToDoubleByte(u8 *src, u8 *dst);

/* Chooses the list that text and shapes are added to: 0 the main list, anything else the second one. Runs each frame
   while the second list is built (DrawList_BuildSecond) and when the font code sets up its lists.
   Name: worked out from what it does.

   match: kept in this file, before DrawList_BuildSecond, as in the original, so the compiler lays that function out
   the same way.

   Games: Both games.
   Versions: Japanese. */
static void select_draw_list(s32 alt) {
    if (alt == 0) {
        gTextDrawList = &gDrawList;
    } else {
        gTextDrawList = &gFontDrawList;
    }
}

/* Closes the main draw list (the frame's text and flat shapes, as drawing commands) with an end mark, queues it for the
   copier's lane to the graphics chip (the VIF1 channel) when it holds anything, and flips it to its other half (each
   list has two blocks of memory: one filled while the other is sent). It does nothing until the font is loaded or the
   options byte gOptions.unk2A (not named yet) is set. Runs once a frame from DrawList_SendFrame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void DrawList_PublishMain(void) {
    DrawList *dl;
    u32 *p;

    if (gOptions.fontReady != 0 || gOptions.unk2A != 0) {
        dl = &gDrawList;
        /* A list with commands: drawing settings (fully clear dots left out; the depth note, the distance the chip
           keeps per dot to hide what is behind, written only when the list's unkA0, not named yet, asks for it), the
           end mark 0xF0000000 (the copier's "end of list" heading), then queue it. */
        if (dl->count != 0) {
            Render_ApplyState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
            Render_ApplyState(RS_ALPHA_REF, 0);
            if (dl->unkA0 != 0) {
                Render_ApplyState(RS_ZWRITE, 1);
            } else {
                Render_ApplyState(RS_ZWRITE, 0);
            }
            p = dl->ptr;
#ifdef VERSION_F2_PAL
            *p++ = 0xF0000000;
            *p++ = 0;
            *p++ = 0;
            *p++ = 0;
#else
            p[0] = 0xF0000000;
            p[1] = 0;
            p[2] = 0;
            p[3] = 0;
#endif
            flPS2DmaAddQueue(dl->head[dl->cur] & 0x0FFFFFFF, &flPs2VIF1Control);
        }
        /* Flip to the other buffer and start it empty. */
        dl->cur ^= 1;
        dl->ptr = dl->buf[dl->cur];
        dl->lastCount = dl->count;
        dl->count = 0;
    }
}
#ifdef VERSION_F2_PAL
/* Builds the second list, as the copy below does for the other releases.
   Games: File 2 only.
   Versions: The PAL release only. */
void DrawList_BuildSecond(void) {
    if (gDrawList.unk88 == 0) {
        gDrawList.unk88++;
    }
    func_6AC010();
}
#else

/* Builds the second list: a function of the game program GAME.BIN (func_6AC010, not named yet) adds its commands to it,
   then it is closed with an end mark. Text goes back to the main list afterwards. Runs once a frame from
   DrawList_SendFrame when the second list is in use.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
void DrawList_BuildSecond(void) {
    DrawList *gl = &gFontDrawList;
    u32 *p;

    /* unk88 (not named yet): counts up from 0 once, on the first frame the lists are used. */
    if (gDrawList.unk88 == 0) {
        gDrawList.unk88++;
    }
#if defined(VERSION_F1_US_V2_00) || defined(VERSION_F1_PAL)
    if (gOptions.unk3 != 2) {
        select_draw_list(1);
        func_6AC010();
        p = gl->ptr;
        p[0] = 0xF0000000;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        select_draw_list(0);
    } else {
        func_6AC010();
    }
#else
    select_draw_list(1);
    func_6AC010();
    p = gl->ptr;
    p[0] = 0xF0000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    select_draw_list(0);
#endif
}
#endif
#ifdef VERSION_F2_PAL
/* PAL File 2 draws all its text through the one list, so the second list only gets its packet ended here.
   Games: File 2 only.
   Versions: The PAL release only. */
void DrawList_SendFrame(void) {
    DrawList *l = &gDrawList;
    u32 *p;

    if (gOptions.fontTbp == 0) {
        return;
    }
    if (l->sendNow != 0) {
        l->bytesLeft = l->bufferBytes;
        goto flip;
    }
    if (l->mode == 7) {
        DrawList_PublishMain();
        return;
    }
    if (gOptions.fontReady == 0 && gOptions.unk2A == 0) {
        return;
    }
    Render_ApplyState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
    Render_ApplyState(RS_ALPHA_REF, 0);
    Render_ApplyState(RS_ZWRITE, 0);
    if (l->unk88 > 0) {
        if (gOptions.unk2A != 0) {
            if (flPs2VIF1Control.count[0] != 0 || flPs2VIF1Control.count[1] != 0) {
                flPS2DmaWait();
            }
            DrawList_BuildSecond();
            if (l->count != 0) {
                p = l->ptr;
                *p++ = 0xF0000000;
                *p++ = 0;
                *p++ = 0;
                *p++ = 0;
                flPs2State.dmaChan[2]->chcr.TTE = 1;
                flPs2State.dmaChan[2]->chcr.TIE = 1;
                FlushCache(0);
                while (HW_REG32(D2_CHCR) & 0x100) {
                }
                sceDmaSend(flPs2State.dmaChan[2], (void *)l->head[l->cur]);
            }
        } else if (l->count != 0) {
            p = l->ptr;
            *p++ = 0xF0000000;
            *p++ = 0;
            *p++ = 0;
            *p++ = 0;
            flPS2DmaAddQueue(l->head[l->cur] & 0x0FFFFFFF, &flPs2VIF1Control);
            Render_ApplyState(RS_ZWRITE, 1);
        }
    flip:
        l->cur ^= 1;
        l->start = l->ptr = l->buf[l->cur];
        l->lastCount = l->count;
        l->count = 0;
        Loading_Request();
        return;
    }
    if (gOptions.unk2A == 0 && gDrawList.unk88 == 0) {
        gDrawList.unk88++;
    }
    Loading_Request();
}
#else

/* Sends the frame's draw lists, once a frame at the end of drawing (draw_frame, Frame_RunSystemFrames). Two lanes reach
   the graphics chip: the copier's queue (VIF1, filled through flPS2DmaAddQueue) and a direct lane (the GIF, channel 2)
   the second list is sent down at once. In the order the code tests:

   - the main list's sendNow set: only its buffers flip (its room is reset), nothing is sent; then it asks for the
   loading picture (Loading_Request);
   - the main list's mode 7: only DrawList_PublishMain runs;
   - otherwise the drawing settings are set, and nothing more happens until the font is loaded (or gOptions.unk2A);
   - unk88 above 0 (it counts up from the first frame): with unk2A set, both games wait for the copier's queue to empty,
   build the second list and send it down the direct lane; File 2 then asks for the loading picture, File 1 does not.
   Without unk2A, the main list is closed, queued and flipped, and the loading picture is asked for;
   - unk88 at 0: with unk2A set, the second list is built and sent the same way (only File 2 waits for the queue first);
   otherwise unk88 goes to 1. Either way the loading picture is asked for.

   What unk88 and unk2A stand for is not known yet.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
void DrawList_SendFrame(void) {
    DrawList *l;
    u32 *p;

    l = &gDrawList;
    /* Send now: reset the list's room and only flip. */
    if (gDrawList.sendNow != 0) {
        l->bytesLeft = l->bufferBytes;
        goto flip;
    }
    /* Mode 7: just the main list. */
    if (l->mode == 7) {
        DrawList_PublishMain();
        return;
    }
    /* Drawing settings; nothing more before the font is loaded. */
    Render_ApplyState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
    Render_ApplyState(RS_ALPHA_REF, 0);
    Render_ApplyState(RS_ZWRITE, 0);
    if (gOptions.fontReady == 0 && gOptions.unk2A == 0) {
        return;
    }
    if (l->unk88 > 0) {
#if defined(VERSION_F1_US_V2_00) || defined(VERSION_F1_PAL)
        if (gOptions.unk2A != 0) {
            if (flPs2VIF1Control.count[0] != 0 || flPs2VIF1Control.count[1] != 0) {
                flPS2DmaWait();
            }
            if (gOptions.unk3 != 2) {
                l = &gFontDrawList;
                DrawList_BuildSecond();
                flPs2State.dmaChan[2]->chcr.TTE = 1;
                flPs2State.dmaChan[2]->chcr.TIE = 1;
                FlushCache(0);
                while (HW_REG32(D2_CHCR) & 0x100) {
                }
                sceDmaSend(flPs2State.dmaChan[2], (void *)l->head[l->cur]);
                l->cur ^= 1;
                l->ptr = l->buf[l->cur];
                l->lastCount = l->count;
                l->count = 0;
                return;
            }
            DrawList_BuildSecond();
            if (l->count != 0) {
                p = l->ptr;
                p[0] = 0xF0000000;
                p[1] = 0;
                p[2] = 0;
                p[3] = 0;
                flPs2State.dmaChan[2]->chcr.TTE = 1;
                flPs2State.dmaChan[2]->chcr.TIE = 1;
                FlushCache(0);
                while (HW_REG32(D2_CHCR) & 0x100) {
                }
                sceDmaSend(flPs2State.dmaChan[2], (void *)l->head[l->cur]);
            }
            goto flip;
        }
#else
        /* The second list: wait for the copier's queue, build it, wait for the direct lane (channel 2) to be free (its
           control word's 0x100 is "still sending"), send it, flip it. */
        if (gOptions.unk2A != 0) {
            l = &gFontDrawList;
            if (flPs2VIF1Control.count[0] != 0 || flPs2VIF1Control.count[1] != 0) {
                flPS2DmaWait();
            }
            DrawList_BuildSecond();
            flPs2State.dmaChan[2]->chcr.TTE = 1;
            flPs2State.dmaChan[2]->chcr.TIE = 1;
            FlushCache(0);
            while (HW_REG32(D2_CHCR) & 0x100) {
            }
            sceDmaSend(flPs2State.dmaChan[2], (void *)l->head[l->cur]);
            l->cur ^= 1;
            l->ptr = l->buf[l->cur];
            l->lastCount = l->count;
            l->count = 0;
#ifdef VERSION_F2
            Loading_Request();
#endif
            return;
        }
#endif
        /* Else the main list: end mark, queue, then flip (below). */
        if (l->count != 0) {
            p = l->ptr;
            p[0] = 0xF0000000;
            p[1] = 0;
            p[2] = 0;
            p[3] = 0;
            flPS2DmaAddQueue(l->head[l->cur] & 0x0FFFFFFF, &flPs2VIF1Control);
            Render_ApplyState(RS_ZWRITE, 1);
        }
    flip:
        l->cur ^= 1;
        l->ptr = l->buf[l->cur];
        l->lastCount = l->count;
        l->count = 0;
        Loading_Request();
        return;
    }
    /* unk88 at 0: the second list, sent the same way. */
    if (gOptions.unk2A != 0) {
        l = &gFontDrawList;
#ifdef VERSION_F2
        if (flPs2VIF1Control.count[0] != 0 || flPs2VIF1Control.count[1] != 0) {
            flPS2DmaWait();
        }
#endif
        DrawList_BuildSecond();
        flPs2State.dmaChan[2]->chcr.TTE = 1;
        flPs2State.dmaChan[2]->chcr.TIE = 1;
        FlushCache(0);
        while (HW_REG32(D2_CHCR) & 0x100) {
        }
        sceDmaSend(flPs2State.dmaChan[2], (void *)l->head[l->cur]);
        l->cur ^= 1;
        l->ptr = l->buf[l->cur];
        l->lastCount = l->count;
        l->count = 0;
    } else if (gDrawList.unk88 == 0) {
        gDrawList.unk88++;
    }
    Loading_Request();
}
#endif

/* Copies Shift-JIS text (the Japanese text code: one byte for plain letters, two for kana and kanji) to dst, turning
   each one-byte letter into its two-byte, full-width form (gDoubleByteForms), and ends dst with 0. The mail screens and
   the message lines use it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Text_WidenToDoubleByte(u8 *src, u8 *dst) {
    u8 *p;
    s32 c;

    while (*src != 0) {
        /* match: the byte is read again and kept to 0 to 255 (& 0xFF), as the original does. */
        c = *(s8 *)src & 0xFF;
        /* A first byte from 0x80 to 0x9F or 0xE0 to 0xFF starts a two-byte letter: copy both. */
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            dst[0] = src[0];
            dst[1] = src[1];
            src += 2;
            dst += 2;
        } else {
            /* A one-byte letter: its full-width form from the table. */
            p = &gDoubleByteForms[*src * 2];
            src++;
            dst[0] = p[0];
            dst[1] = p[1];
            dst += 2;
        }
    }
    *dst = 0;
}
