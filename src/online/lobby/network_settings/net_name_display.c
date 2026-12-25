// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > network settings > net_name_display.c */
/* NETWK.BIN: draws one of the texts on the network settings screens (the connection's name, the user ID, the progress
   and so on). The function sits among network_screens.c's, but only compiler build 3.0.3 gives the game's code for it
   (that file needs 3.0b52), so it has its own file.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "netwk_ver.h"
#include "capcom/types_4.h"
#include "task.h"
#include "pad.h"
#include "engine_starting_up_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "network_screens_decls.h"


/* Draws text number kind of the network settings screens, at the place, size and colour the kind's row of the
   screens' text layout table gives (an x of -1 centres it). Runs every frame for each text the screen shows
   (draw_net_screens). The kinds:
     0  the connection's name          5  the progress, in percent
     1  the user ID                    6  the connection settings' name the player edits (up to 128 letters)
     2  the password, as stars         7  the name typed on the choose-connection screen (up to 20 letters)
     3  whether a proxy is set         8  an error number
     4  the proxy's address            9-11  File 1: a 4-letter code the update steps also keep, shown as one
                                             letter, a dot, three letters
   A proxy is a computer the connection goes through on its way to the server.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   How the games differ: File 2 draws nothing for kinds 9 to 11.

   Code note: the password's length is cut to a 16-bit number as it is read, as the original does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 src/main/net/netname01.c Net_disp_net_name (mh1-xbox, MIT), with Outbreak's texts and font calls
void Net_disp_net_name(u32 kind) {
    char name[20];
    char buf[128];
#ifndef VERSION_F2
    char post[11];
#endif
    char percent[10];
    char proxy[10];
    s32 n;
    s32 i;
    u8 *settings = CNFile;

    memset(buf, 0, 0x80);
    /* Build the text for this kind; half-width letters are widened to full width (Text_WidenToDoubleByte). */
    switch (kind) {
    case 0:
        memset(name, 0, 0x14);
        sprintf(name, gNetNameFmt, net_common_w.unk16);
        Text_WidenToDoubleByte(name, buf);
        break;
    case 1:
        strcpy(buf, (char *)settings + 0x960);
        break;
    case 2:
        n = (s16)strlen((char *)settings + 0x96B);
        if (n != 0) {
            for (i = 0; i < n; i++) {
                buf[i] = '*';
            }
        }
        break;
    case 3:
        if ((s8)net_common_w.unk14 == 0) {
            strcpy(buf, gNetNameTextNone);
        } else {
            strcpy(buf, gNetNameTextSet);
        }
        break;
    case 4:
        if ((s8)net_common_w.unk14 != 0) {
            memset(proxy, 0, 0xA);
            sprintf(proxy, gNetNameFmt, net_common_w.unk23);
            Text_WidenToDoubleByte(proxy, buf);
        }
        break;
    case 5:
        memset(percent, 0, 0xA);
        sprintf(percent, gNetNamePercentFmt, net_common_w.timer);
        Text_WidenToDoubleByte(percent, buf);
        strcat(buf, gNetNamePercentSign);
        break;
    case 6:
        memcpy(buf, net_common_w.unk88, 0x80);
        break;
    case 7:
        memcpy(buf, net_common_w.unk64, 0x15);
        break;
    case 8:
        sprintf(buf, gNetNameErrorFmt, net_common_w.unk80);
        break;
    case 9:
    case 10:
    case 11:
#ifdef VERSION_F2
        return;
#else
        memset(post, 0, 0xB);
        strncpy(post, (char *)D_00639ADC, 1);
        strcat(post, gNetNamePostDot);
        strncpy(post + 2, (char *)D_00639ADC + 1, 3);
        Text_WidenToDoubleByte(post, buf);
        break;
#endif
    }
    /* Draw it with this kind's row of the layout table: x, y, size, colour (a number into the screens' colour list). */
    i = kind * 4;
    set_active_font_render_flag(1);
    set_active_font_draw_order_second_entry(-2);
    set_second_font_clut(0);
    set_second_font_color(gNetNameColors[gNetNameDisp[i + 3]]);
    set_font_glyph_sizes(gNetNameDisp[i + 2], gNetNameDisp[i + 2] - 2);
    if (gNetNameDisp[i] == -1) {
        set_active_font_cursor_xy_second_entry(ncm_center_x((u8 *)buf, gNetNameDisp[i + 2]), gNetNameDisp[i + 1]);
    } else {
        set_active_font_cursor_xy_second_entry(gNetNameDisp[i], gNetNameDisp[i + 1]);
    }
    draw_text_no_shadow(buf);
    set_active_font_render_flag(0);
}

/* Net_disp_net_name's texts. The game keeps each one on an 8-byte boundary; the compiler puts a string literal of 4
   bytes or less on a 4-byte one, so as literals they would not land at the game's addresses. As arrays the code is
   the same (each is loaded by its address). They are defined after the function and declared in the header with no
   size, so the function loads them by their full address, as the game does, and not through the small data pointer.
   match: arrays, not literals, for the placement only. */
char gNetNameFmt[] = "%s";                                 /* the name, the proxy address */
char gNetNameTextNone[] = "\x82\xC8\x82\xB5";              /* "nashi": no proxy */
char gNetNameTextSet[] = "\x82\xA0\x82\xE8";               /* "ari": a proxy is set */
char gNetNamePercentFmt[] = "%3d";                         /* the progress */
char gNetNamePercentSign[] = "\x81\x93";                   /* the full-width percent sign after it */
char gNetNameErrorFmt[] = "\x83\x47\x83\x89\x81\x5B: %d";  /* "eraa: %d", the error number */
#ifndef VERSION_F2
/* Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
char gNetNamePostDot[] = ".";                              /* after the code's first letter */
#endif
