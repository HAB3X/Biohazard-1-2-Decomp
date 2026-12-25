/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > countdown_and_sprites.c */
/* NETWK.BIN: three small parts of the network screens. The countdown (the seconds left before a message box gives up by
   itself); the two savers of the network settings to the memory card (one with the lobby's message boxes, one with the
   web browser's, as in Monster Hunter); and the browser's flat drawing: rectangles, pictures and triangles. File 1
   still links its own copies of the savers, in cnf_work_f1.c and cnf_work_f2.c.

   Drawing words used here. A packet is a short list of drawing orders for the graphics chip (the GS); each is built in
   the scratchpad (a small, fast memory at 0x70000000) and queued (flPS2psAddQueue). The chip's places are in 16ths of a
   pixel, with the screen in the middle of its 4096-wide area; x is scaled from the 640-wide layout to the screen's real
   width, and y is halved when the screen draws one field (every other line) at a time. Colours are halved first
   (convert_color_to_half_intensity): to the chip 0x80 is full brightness.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "capcom/types_4.h"
#include "common.h"
#include "system.h"
#include "ps2mem.h"
#include "sce.h"
#include "sdk/eetypes.h"
#include "capcom/eestruct.h"
#include "engine_memory_decls.h"
#include "online_lobby_decls.h"
#include "engine_drawing_decls.h"
#include "countdown_and_sprites_decls.h"

void set_second_font_clut(s32, char *);
/* The browser's picture packet: its header and texture settings, copied to the scratchpad before each picture
   (emit_scaled_sprite_with_depth). */
u32 gSpritePacket[20] = {
    0x70000004, 0x00000000, 0x00000000, 0x00000000, 0x00008001,
    0x64000000, 0x00535310, 0x00000000, 0x00000156, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};

/* Counts the network countdown down by one frame and draws the seconds left (one or two large digits, 30 frames a
   second) centred near the bottom of the screen. Runs every frame while a save message box waits for the player. Name:
   worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Net_DrawCountdown(void) {
    char buf[8];
    char *p;
    char *d;
    s32 sec;
    s32 tens;
    s32 ones;
    s16 len;

    if (gNetCountdown[0] > 0) {
        gNetCountdown[0]--;
    }
    /* Frames to seconds, then the tens and the ones as two-byte (full-width) digits. */
    sec = gNetCountdown[0] / 30;
    tens = sec / 10;
    ones = sec % 10;
    p = buf;
    if (tens > 0) {
        d = gCountdownDigits + tens * 2;
        p[0] = d[0];
        p[1] = d[1];
        p += 2;
    }
    d = gCountdownDigits + ones * 2;
    p[0] = d[0];
    p[1] = d[1];
    p[2] = 0;
    /* Draw it in the second font, 22 by 20 pixels a letter, centred across the 640-pixel layout at y 352. */
    set_second_font_clut(0, p);
    set_second_font_color(0x80808080);
    set_font_glyph_sizes(0x16, 0x14);
    set_active_font_draw_order_second_entry(-0x12);
    len = strlen(buf);
    set_active_font_cursor_xy_second_entry((0x280 - len * 0xB) / 2, 0x160);
    draw_formatted_default_font_text(buf);
    set_active_font_draw_order_second_entry(-2);
}

/* Saves the network settings (CNFile, the file of connection settings and friend lists) to the memory card from the
   lobby, one step a frame, with the lobby's own message boxes. Runs every frame while the lobby saves, for example
   after the player adds a friend. Out: 1 once saved, -1 when the player gave up or the time ran out, 0 while it runs.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Name: from Monster Hunter 1's decomp.
     Step map (net_common_w.dialogStep):
     0     copy the settings to a spare buffer and show "checking the card" (message 0x1D)
     1     start the card job that checks the card for the save
     2     the check's answer (card job results, mcjob.h): ready (0, or a save of the wrong size, -251) goes on; no card
           (-255) to 0x1E; a broken card (-256) to 0x3C; no room, no save or not formatted (-252 to -254) to 0x46
     3, 4  "saving" (message 0x31): write the settings and wait for the card job
     5, 6  "saved" (message 0x32); a failure goes to 0x3C
     7     the "saved" box stays 150 frames (5 seconds); after the first 30 frames confirm closes it; then done (0x5A)
     0x1E  "insert a card" (message 0x2C) with the countdown: when the card check answers, start again at 0; confirm
           or the time running out gives up
     0x3C  "the card is broken" (message 0x23): confirm or the time running out gives up
     0x46  no room or not formatted (message 0x72): taking the card out goes to the insert-a-card wait (0x1F);
           confirm or the time running out gives up
     0x5A  done: answer 1; 0x5B and 0x5C: gave up: answer -1
     0x64 to 0x83  the message box helpers: dialog_open_set sends here to show a box (8 frames, and a countdown of
           930 frames: 31 seconds), dialog_close_set to shut it (3 frames); both then go on to the step they noted
   Steps 0x32 and the yes/no helper 0x78 are not reached from here.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0028A3D0
s32 SaveNetFile_ForLobby(void) {
    s32 result;

    result = 0;
    switch (net_common_w.dialogStep) {
    case 0:
        /* Step 0: copy the settings (0x1BEC bytes) to a spare buffer to save from, and show "checking the card". */
        net_common_w.dialogStep++;
        net_common_w.unk3 = 0;
        Net_McWorkInit();
        net_common_w.unk79 = net_common_w.unkD;
        memset((void *)(gMainLoadBuffer[0] + NET_SAVE_FILE_COPY), 0, 0x1BEC);
        memcpy((void *)(gMainLoadBuffer[0] + NET_SAVE_FILE_COPY), CNFile, 0x1BEC);
        dialog_open_set(1, 0x1D);
        break;
    case 1:
        /* Step 1: once the box is up, load the save's card icon and start the card check. */
        if (func_00593730(0) != 0) {
            net_common_w.unk3 = 0;
            net_common_w.timer = 10;
            net_common_w.dialogStep++;
            init_card_work();
            net_common_w.unk7A = load_network_card_icon_asset((void *)(gMainLoadBuffer[0] + NET_SAVE_ICONS));
            net_common_w.timer = 10;
            net_common_w.unkA = 0;
            start_card_save(gMainLoadBuffer[0] + NET_SAVE_FILE_COPY);
        }
        break;
    case 2:
        /* Step 2: the check's answer. */
        net_common_w.unkA = run_card_job();
        switch (net_common_w.unkA) {
        case -251:
        case 0:
            dialog_close_set(3);
            break;
        case -1:
            break;
        case -256:
            dialog_close_set(0x3C);
            break;
        case -255:
            dialog_close_set(0x1E);
            break;
        case -252:
        case -253:
        case -254:
            dialog_close_set(0x46);
            break;
        }
        break;
    case 3:
        /* Step 3: show "saving" and start writing the settings. */
        dialog_open_set(4, 0x31);
        save_net_settings((void *)(gMainLoadBuffer[0] + NET_SAVE_FILE_COPY));
        break;
    case 4:
        /* Step 4: wait for the write (-1 while it runs). */
        net_common_w.unkA = run_card_job();
        if (net_common_w.unkA != -1) {
            dialog_close_set(5);
        }
        break;
    case 5:
        /* Step 5: written: show "saved"; else the card is taken as broken. */
        switch (net_common_w.unkA) {
        case 0:
            dialog_open_set(6, 0x32);
            break;
        default:
            net_common_w.dialogStep = 0x3C;
            net_common_w.nextStep = 0;
            break;
        }
        break;
    case 6:
        /* Steps 6 and 7: the "saved" box stays 150 frames; after the first 30, confirm closes it early. Step 6 runs on
           into step 7. */
        net_common_w.dialogStep++;
        net_common_w.timer = 150;
    case 7:
        if (--net_common_w.timer < 121) {
            if (net_common_w.timer == 0 || net_shot_ok_ck(0) != 0) {
                dialog_close_set(0x5A);
            }
        }
        break;
    case 0x1E:
        /* No card: ask for one, with the countdown, and check the card each frame; when the check answers, start
           again. */
        dialog_open_set(0x1F, 0x2C);
        McActCheckSet();
        break;
    case 0x1F:
        Net_DrawCountdown();
        if (step_card_check() != 0) {
            dialog_close_set(0);
        } else if (net_shot_ok_ck(0) != 0 || net_common_w.wait == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x28:
        /* Step 0x28: the same wait, entered with a fresh card check (not reached from this function's own steps). */
        dialog_open_set(0x29, 0x2D);
        start_card_check();
        break;
    case 0x29:
        Net_DrawCountdown();
        if (step_card_check() == 0) {
            net_common_w.dialogStep = 0x1F;
        } else if (net_shot_ok_ck(0) != 0 || net_common_w.wait == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x32:
        /* Step 0x32: message 0x68 with the countdown (not reached from here). */
        dialog_open_set(0x33, 0x68);
        break;
    case 0x33:
        Net_DrawCountdown();
        if (net_shot_ok_ck(0) != 0) {
            dialog_close_set(0x5B);
        } else if (net_common_w.wait == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x3C:
        /* The card is broken: say so (message 0x23) and wait in step 0x33. */
        dialog_open_set(0x33, 0x23);
        break;
    case 0x46:
        /* No room, no save or not formatted: say so (message 0x72) and wait in step 0x29. */
        dialog_open_set(0x29, 0x72);
        McActCheckSet();
        break;
    case 0x5A:
        /* Done: saved (1). Steps 0x5B and 0x5C give up (-1) through the same end. */
        result = 1;
    finish:
        net_common_w.nextStep = 0;
        net_common_w.dialogStep = 0;
        break;
    case 0x5B:
        result = -1;
        goto finish;
    case 0x5C:
        result = -1;
        goto finish;
    case 0x64:
        /* The message box helpers. 0x64: show the box; 0x65: wait its frames, then go on. */
        net_common_w.dialogStep++;
        create_predefined_modal_text_callback(net_common_w.message);
        break;
    case 0x65:
        if (--net_common_w.timer == 0) {
            net_common_w.dialogStep = net_common_w.nextStep;
            net_common_w.nextStep = 0;
        }
        break;
    case 0x6E:
        /* 0x6E: shut the box; 0x6F: wait 3 frames, then go on. */
        net_common_w.dialogStep++;
        net_common_w.timer = 3;
        request_modal_close_by_id_or_all_marker(net_common_w.message);
        break;
    case 0x6F:
        if (--net_common_w.timer == 0) {
            net_common_w.dialogStep = net_common_w.nextStep;
            net_common_w.nextStep = 0;
        }
        break;
    case 0x78:
        /* 0x78: a yes/no box; 0x79: wait, then go on. 0x82 and 0x83: wait, then shut the box. */
        net_common_w.dialogStep++;
        create_modal_with_choice_cursor(net_common_w.message, &net_common_w.yesNo);
        break;
    case 0x79:
        if (--net_common_w.timer == 0) {
            net_common_w.dialogStep = net_common_w.nextStep;
            net_common_w.nextStep = 0;
        }
        break;
    case 0x82:
        net_common_w.dialogStep++;
        break;
    case 0x83:
        if (--net_common_w.timer == 0) {
            net_common_w.dialogStep = 0x6E;
        }
        break;
    }
    return result;
}

/* Saves the network settings (CNFile) to the memory card from the lobby's web browser, one step a frame, with the
   browser's message box. Runs every frame while the browser saves (Account_SaveChanged, after the player changes the
   kept login). Out: 1 once saved, -1 when the player gave up or the time ran out, 0 while it runs. The steps are
   SaveNetFile_ForLobby's; the differences are below. Name: from Monster Hunter 1's decomp.

   How it differs from SaveNetFile_ForLobby: the settings are not copied first; the save goes through the end of the
   options work memory, or the main load buffer when the browser's own work sits there; the check's answer goes to its
   step without a box to shut; the broken card waits in 0x3D and the full card in 0x47; the box shows the browser's
   error text for the message (mc_bs_chg); and the end clears the timers.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0028AB30
s32 SaveNetFileBr(void) {
    s32 result;

    result = 0;
    switch (net_common_w.dialogStep) {
    case 0:
        /* Step 0: show "checking the card" and choose the buffer to save through. */
        net_common_w.unk3 = 0;
        Net_McWorkInit();
        net_common_w.unk79 = net_common_w.unkD;
        dialog_open_set(1, 0x1D);
        /* the save goes through the end of the options work memory, unless the browser's work sits there */
        if ((s32)gBrowserWork == gOptionsWorkMemory[0] + 0x2FF000) {
            D_0023C0D8 = gMainLoadBuffer[0];
        } else {
            D_0023C0D8 = gOptionsWorkMemory[0] + 0x2FF000;
        }
        break;
    case 1:
        /* Step 1: load the save's card icon and start the card check. */
        if (func_00593730(0) != 0) {
            net_common_w.nextStep = 0;
            net_common_w.dialogStep++;
            init_card_work();
            net_common_w.unk7A = load_network_card_icon_asset((void *)(D_0023C0D8 + NET_SAVE_ICONS));
            start_card_save(D_0023C0D8 + NET_SAVE_FILE_COPY);
        }
        break;
    case 2:
        /* Step 2: the check's answer: ready goes on; no card, a broken card or a full card each to its own step. */
        net_common_w.unkA = run_card_job();
        switch (net_common_w.unkA) {
        case -251:
        case 0:
            net_common_w.dialogStep++;
            break;
        case -256:
            net_common_w.dialogStep = 0x3C;
            break;
        case -255:
            net_common_w.dialogStep = 0x1E;
            break;
        case -252:
        case -253:
        case -254:
            net_common_w.dialogStep = 0x46;
            break;
        }
        net_common_w.nextStep = 0;
        break;
    case 3:
        /* Steps 3 and 4: show "saving", write and wait. */
        dialog_open_set(4, 0x31);
        save_net_settings((void *)(D_0023C0D8 + NET_SAVE_FILE_COPY));
        break;
    case 4:
        net_common_w.unkA = run_card_job();
        if (net_common_w.unkA != -1) {
            dialog_close_set(5);
        }
        break;
    case 5:
        /* Step 5: written: show "saved"; else the card is taken as broken. */
        switch (net_common_w.unkA) {
        case 0:
            dialog_open_set(6, 0x32);
            break;
        default:
            net_common_w.dialogStep = 0x3C;
            net_common_w.nextStep = 0;
            break;
        }
        break;
    case 6:
        /* Steps 6 and 7: the "saved" box stays 150 frames; after the first 30, confirm closes it early. Step 6 runs on
           into step 7. */
        net_common_w.dialogStep++;
        net_common_w.timer = 150;
    case 7:
        if (--net_common_w.timer < 121) {
            if (net_common_w.timer == 0 || is_confirm_pressed() != 0) {
                dialog_close_set(0x5A);
            }
        }
        break;
    case 0x1E:
        /* No card: ask for one, with the countdown; when the card check answers, start again at 0. */
        dialog_open_set(0x1F, 0x2C);
        start_card_check();
        break;
    case 0x1F:
        Net_DrawCountdown();
        if (step_card_check() != 0) {
            dialog_close_set(0);
        } else if (is_confirm_pressed() != 0 || net_common_w.wait == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x3C:
        /* The card is broken: say so and wait for confirm or the time. */
        dialog_open_set(0x3D, 0x23);
        break;
    case 0x3D:
        Net_DrawCountdown();
        if (is_confirm_pressed() != 0) {
            dialog_close_set(0x5B);
        } else if (net_common_w.wait == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x46:
        /* No room, no save or not formatted: say so; taking the card out goes to the insert-a-card wait. */
        dialog_open_set(0x47, 0x72);
        start_card_check();
        break;
    case 0x47:
        Net_DrawCountdown();
        if (step_card_check() == 0) {
            dialog_close_set(0x1F);
        } else if (is_confirm_pressed() != 0 || net_common_w.wait == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x5A:
        /* Done: saved (1). Steps 0x5B and 0x5C give up (-1) through the same end. */
        result = 1;
    finish:
        net_common_w.nextStep = 0;
        net_common_w.dialogStep = 0;
        net_common_w.timer = 0;
        net_common_w.wait = 0;
        break;
    case 0x5B:
        result = -1;
        goto finish;
    case 0x5C:
        result = -1;
        goto finish;
    case 0x64:
        /* The message box helpers, as in SaveNetFile_ForLobby; here the box is the browser's (its error number from
           mc_bs_chg). */
        net_common_w.dialogStep++;
        func_005D5B30(mc_bs_chg(net_common_w.message));
        break;
    case 0x65:
        if (--net_common_w.timer == 0) {
            net_common_w.dialogStep = net_common_w.nextStep;
            net_common_w.nextStep = 0;
        }
        break;
    case 0x6E:
        net_common_w.dialogStep++;
        net_common_w.timer = 3;
        do_nothing_b();
        net_common_w.message = 0;
        break;
    case 0x6F:
        if (--net_common_w.timer == 0) {
            net_common_w.dialogStep = net_common_w.nextStep;
            net_common_w.nextStep = 0;
        }
        break;
    case 0x78:
        net_common_w.dialogStep++;
        break;
    case 0x79:
        if (--net_common_w.timer == 0) {
            net_common_w.dialogStep = net_common_w.nextStep;
            net_common_w.nextStep = 0;
        }
        break;
    case 0x82:
        net_common_w.dialogStep++;
        net_common_w.message = 0;
        break;
    case 0x83:
        if (--net_common_w.timer == 0) {
            net_common_w.dialogStep = 0x6E;
        }
        break;
    }
    return result;
}


/* Draws one picture as a flat rectangle on the browser's screen: s gives its place, size and the part of the texture
   (u0, v0 to u1, v1: the texture is the image drawn onto the rectangle), at depth z (how far into the screen: 0 is
   the farthest, negative wraps to the near end), with the given packet header (a packet is the short block of numbers
   the graphics chip reads as one drawing order; its header is the fixed start). Nothing is drawn while drawing is
   off. Name: worked out from what it does.
   Called by the two picture drawers below (emit_scaled_sprite_with_depth, Sprite_DrawScaledAlt), every frame a picture
   is drawn.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static inline void emit_scaled_sprite(Sprite2D *s, s32 z, u32 *packet) {
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    f32 sx;
    u32 c;

    /* Work out the screen's middle in the chip's area and the width scale. */
    if (flPs2State.drawOff == 0) {
        ox = (0x1000 - flPs2State.width) / 2 * 16;
        oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
        sx = flPs2State.width / 640.0f;
        x = 16.0f * (s->x * sx);
        y = s->y * 16;
        w = 16.0f * (s->w * sx);
        h = s->h * 16;
        if (flPs2State.field == 0) {
            y >>= 1;
            h >>= 1;
        }
        x += ox;
        y += oy;
        /* Build the packet in the scratchpad: the header, the texture settings, the colour, then the two corners with
           their texture places, and queue it. */
        flPS2_Mem_move16_16A((u128 *)packet, (u128 *)PS2_SPR(0x70000000), 3);
        *(u64 *)PS2_SPR(0x70000018) = 0x535310;
        c = convert_color_to_half_intensity(s->color, 0);
        *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        *(u64 *)PS2_SPR(0x70000030) = (s64)(s->u0 * 16 + 8) | ((s64)(s->v0 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)z << 32) | ((s64)x | ((s64)y << 16));
        *(u64 *)PS2_SPR(0x70000040) = (s64)(s->u1 * 16 + 8) | ((s64)(s->v1 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000048) = ((u64)(u32)z << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
}

/* Draws a browser picture at depth z with the browser's own picture packet (gSpritePacket: the fixed start of the
   drawing order sent to the graphics chip). Name: worked out from what it does (first given by a fan's label list).
   Called every frame for each picture of the lobby's windows, the keyboard and the browser.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void emit_scaled_sprite_with_depth(Sprite2D *s, s32 z) {
    emit_scaled_sprite(s, z, gSpritePacket);
}

/* An untextured rectangle from (x0, y0) to (x1, y1) in the colour, x scaled to the screen's width. */
typedef struct {
    s16 x0, y0, x1, y1;
    s32 color;
} NetRectDesc;

/* Draws a rectangle in one colour on the browser's screen, from (x0, y0) to (x1, y1) at depth z (0 is the far plane,
   negative wraps to the near end); boxes and bars of the lobby's pages use it.
   Called every frame for the keyboard's key boxes, the candidate window and the lobby's dark overlays.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Browser_EmitSolidRect(NetRectDesc *r, s32 z) {
    s32 ox;
    s32 oy;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    f32 sx;
    u32 c;

    /* Scale and place both corners as for a picture. */
    if (flPs2State.drawOff == 0) {
        ox = (0x1000 - flPs2State.width) / 2 * 16;
        oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
        sx = flPs2State.width / 640.0f;
        x0 = 16.0f * (r->x0 * sx);
        y0 = r->y0 * 16;
        x1 = 16.0f * (r->x1 * sx);
        y1 = r->y1 * 16;
        if (flPs2State.field == 0) {
            y0 >>= 1;
            y1 >>= 1;
        }
        x0 += ox;
        x1 += ox;
        y0 += oy;
        y1 += oy;
        /* Build the drawing order for the graphics chip (its fixed start, D_005E6BC0, then the colour and the two
           corners) and queue it. */
        flPS2_Mem_move16_16A((u128 *)D_005E6BC0, (u128 *)PS2_SPR(0x70000000), 3);
        c = convert_color_to_half_intensity(r->color, 1);
        *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        *(u64 *)PS2_SPR(0x70000030) = ((u64)(u32)z << 32) | ((s64)x0 | ((s64)y0 << 16));
        *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)z << 32) | ((s64)x1 | ((s64)y1 << 16));
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
}

/* A flat triangle in the colour (Prim_Tri; BsDrawTriangle fills it in). */
typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    u32 color;
} NetTriDesc;

/* Draws a triangle in one colour on the browser's screen at the far plane (zMax), x scaled to the screen's width. Out:
   always 1. Name: from Monster Hunter 2's decomp.
   Called every frame for each plain box or triangle the browser draws.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Prim_Tri(NetTriDesc *t) {
    s32 x0;
    s32 y0;
    s32 ox;
    s32 oy;
    s32 x1;
    s32 y1;
    s32 x2;
    s32 y2;
    f32 sx;
    u32 c;

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    /* Build the drawing order for the graphics chip (its fixed start, D_005E6C00) and its colour. */
    flPS2_Mem_move16_16A((u128 *)D_005E6C00, (u128 *)PS2_SPR(0x70000000), 3);
    c = convert_color_to_half_intensity(t->color, 1);
    *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                   ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
    /* Scale and place the three corners, then queue the packet. */
    ox = (0x1000 - flPs2State.width) / 2 * 16;
    oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
    sx = flPs2State.width / 640.0f;
    x0 = 16.0f * (t->x0 * sx);
    y0 = t->y0 * 16;
    x1 = 16.0f * (t->x1 * sx);
    y1 = t->y1 * 16;
    x2 = 16.0f * (t->x2 * sx);
    y2 = t->y2 * 16;
    if (flPs2State.field == 0) {
        y0 >>= 1;
        y1 >>= 1;
        y2 >>= 1;
    }
    x0 += ox;
    y0 += oy;
    x1 += ox;
    y1 += oy;
    x2 += ox;
    y2 += oy;
    *(u64 *)PS2_SPR(0x70000030) = SCE_GS_SET_XYZ(x0, y0, (u32)flPs2State.zMax);
    *(u64 *)PS2_SPR(0x70000038) = SCE_GS_SET_XYZ(x1, y1, (u32)flPs2State.zMax);
    *(u64 *)PS2_SPR(0x70000040) = SCE_GS_SET_XYZ(x2, y2, (u32)flPs2State.zMax);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

#ifndef VERSION_F2
/* Draws a browser picture at depth z with the second picture packet (gSpritePacketAlt, the fixed start of the drawing
   order sent to the graphics chip); only File 1 has this copy.
   Called every frame of the network choice screen (NetSelect_DrawPictures).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Sprite_DrawScaledAlt(Sprite2D *s, s32 z) {
    emit_scaled_sprite(s, z, gSpritePacketAlt);
}
#endif
