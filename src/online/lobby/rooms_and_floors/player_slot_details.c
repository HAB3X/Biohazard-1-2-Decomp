// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > rooms and floors > player_slot_details.c */
/* NETWK.BIN: the text on one player's card on the game start screen (the screen that shows the room's players just
   before the game starts). It sits in the middle of game_start.c's functions, but only compiler build 3.0.3 rebuilds
   the game's code for it (the rest of that file needs 3.0b52), so it has its own file.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_ver.h"
#include "common.h"
#include "netwk_widget.h"
#include "netwk_yn.h"
#include "netwk_message_boxes.h"
#include "capcom/lbnet_proto.h"
#include "gamedecl.h"
#include "keyboard_functions.h"
#include "mcjob.h"
#include "netwk_f2_screens.h"
#include "online_decls.h"
#include "online_game_session_decls.h"
#include "lobby_accounts_and_records_decls.h"
#include "online_lobby_decls.h"
#include "shared_decls.h"
#include "engine_drawing_decls.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "game_start_decls.h"


/* Draws one player's card text on the game start screen, every frame while the screen is up (a widget: a small object
   the screen runs each frame; w->index is the player's place). The card shows, in big text, the scenario (with its
   letter: none, B, C, D or E) or the character's other name, then the player's name, their id, "RESULT POINT" and their
   points (up to 12 digits). Where each line goes, and whether it is centred, depends on how many players there are (1
   to 4). The game start screen's widget table starts one per player.
   Name: worked out from what it does.

   Code note: the player count is read twice, as the original does, to rebuild its instructions.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PlayerSlot_DrawDetails(NetWidget *w) {
    NetListedView *v = (NetListedView *)gNetFront;
    NetMiniData *m;
    s32 centred;
    NetCardPos *p;
    char buf[64];
    s32 n;

    /* Step map (w->step): 0 place the card; 1 draw it; 2 remove the widget. */
    switch (w->step) {
    case 0:
        /* Step 0: a place beyond the player count has no card: remove it. Else take the card's spot from the table for
           this place and player count (x widened by 1.25 for the screen), then run on into step 1. */
        w->step++;
        n = gNetFrontVars.playerCount;
        if (w->index >= n) {
            w->drawn = 0;
            release_overlay_callback_record(w);
            return;
        }
        w->x = D_005ECBE0[w->index * 8 + (n - 1) * 2];
        w->x = 1.25f * w->x;
        w->y = D_005ECBE2[w->index * 8 + (gNetFrontVars.playerCount - 1) * 2];
    case 1:
        /* Step 1: the line positions for this player count, and which cards are centred (1 player: none; 2: the first;
           3: the third; 4: the first and third). */
        switch (gNetFrontVars.playerCount) {
        case 1:
            centred = 0;
            p = D_005ECC20;
            break;
        case 2:
            p = D_005ECC40;
            centred = w->index == 0;
            break;
        case 3:
            p = D_005ECC70;
            centred = w->index == 2;
            break;
        case 4:
            p = D_005ECCB0;
            centred = !(w->index & 1);
            break;
        default:
            release_overlay_callback_record(w);
            break;
        }
        p += w->index;
        /* The top line, 28 dots high: when the entry names a scenario (its kind is 0), the scenario's name and its
           letter; otherwise the character's other name, blank when the character is not listed. */
        m = (NetMiniData *)v->match[w->index].info;
        ui_draw_set_size(0x1C);
        ui_draw_set_color(0);
        if (m->kind == 0) {
            sprintf(buf, D_005FE678, get_scenario_name(m->id), D_005DE358[m->sub]);
        } else {
            s32 i = lookup_id_to_index(m->id);

            if (i < 0) {
                sprintf(buf, D_005FE680);
            } else {
                char *n = get_alternate_character_name(i);

                if (n != 0) {
                    sprintf(buf, D_005FE688, n);
                } else {
                    sprintf(buf, D_005FE680);
                }
            }
        }
        draw_big_text(buf, p->pos[0], p->pos[1], centred, 0x1C);
        /* The smaller lines, 16 dots high: name, id (turned into full-width letters, the wide form Japanese text
           uses), "RESULT POINT", the points. */
        ui_draw_set_size(0x10);
        sprintf(buf, v->match[w->index].name);
        draw_big_text(buf, p->pos[2], p->pos[3], centred, 0x10);
        Text_WidenToDoubleByte(v->match[w->index].unk288, buf);
        draw_big_text(buf, p->pos[4], p->pos[5], centred, 0x10);
        sprintf(buf, D_005FE690);
        draw_big_text(buf, p->pos[6], p->pos[7], centred, 0x10);
        sprintf(buf, D_005FE6A0, m->unk4);
        draw_big_text(buf, p->pos[8], p->pos[9], centred, 0x10);
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* A text this file uses. */
char D_005FE678[] = "%s%s";
