/* FILE 1 JP/US ONLY | online > lobby > menus > ranking_line_f1.c */
/* NETWK.BIN, File 1: one line of the online ranking list. The list screen makes one widget for each slot and part;
   Lobby_RunRankingLine is their task. The ranking list shows each record's profile name, its rank (1st, 2nd, 3rd,
   then "nth", or OUT OF RANKING), the character played and either the points (view 2) or the time (the other view). */
#include "netwk_ranking.h"

#define RANK_TEXT_SIZE 64
#define RANK_SLOT_BELOW 4           /* the slot after the rows shown at once */
#define RANK_SLOT_ABOVE 5           /* the slot above the chosen row (slots 0 to 3: the chosen row and those after) */
#define RANK_PART_DRAWS 0           /* the part of a line that draws; the other parts only follow the line's position */
#define RANK_VIEW_POINTS 2          /* the widget's unk2 for the points view; any other value is the time view */
#define RANK_NAME_ABOVE 24          /* the name sits this far above the line's y */
#define RANK_RANK_X 16
#define RANK_RANK_Y 30
#define RANK_CHAR_X 258
#define RANK_ROW_Y 32               /* the character, flag word and value sit this far below the name's line */
#define RANK_POINTS_FLAG_X 338
#define RANK_POINTS_X 428
#define RANK_TIME_FLAG_X 362
#define RANK_TIME_X 452
#define RANK_CHAR_OTHER 8           /* character ids from 8 on are the extra characters, looked up by id minus 8 */
#define RANK_SCALE_SHIFT 88.0f      /* how far the lines move at 100 percent scale */
#define FRAMES_PER_SECOND 30

/* The drawing job (a task the lobby runs every frame for an on-screen piece) of one line of the online ranking list.
   Each line piece has a place number: 0 to 3 are the rows from the chosen one on, 4 the row after the rows shown, 5 the
   row above the chosen one. The line follows the list's chosen row and its zoom; a line is made of several pieces, and
   only the first draws, the others only follow. It draws the record's profile name, its rank, the character played and,
   by the screen's view, the points (view 2) or the time. A character id of 8 or more is an extra character, named from
   the extra characters' list; below 8 it is named from the game's list of eight names (get_scenario_name, whose texts
   are not settled yet). A row with no record shows "NO RECORD" (func_005C0490).
   Runs every frame while the ranking list is up; you see the line scroll with the cursor.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Lobby_RunRankingLine(NetWidget *w) {
    char buf[RANK_TEXT_SIZE];
    char *nm;
    s32 i;
    s32 a;
    s32 sec;
    s32 t;
    s16 x;
    s16 y;
    NetRankView *v = gNetFront;

    switch (w->step) {
    case 0:
        /* Step 0: set the line up at its slot's place, then go straight on to step 1. */
        w->step++;
        w->flags |= 0x200;
        w->unk3C = D_23B818[w->index];
        w->unk3E = 8;
        w->x = 32;
        w->y = gRankLineY[(u8)w->unk38][w->index];
        w->unk39 = v->choice;
        w->unk44 = v->scale;
    case 1:
        /* Follow the chosen row and the scale (at 100 percent the lines move 88 pixels). */
        if (w->unk39 != v->choice) {
            w->y = gRankLineY[(u8)w->unk38][w->index];
            w->unk39 = v->choice;
        }
        if (w->unk44 != v->scale) {
            w->y = (s16)(RANK_SCALE_SHIFT * ((f32)v->scale / 100.0f)) + gRankLineY[(u8)w->unk38][w->index];
            w->unk44 = v->scale;
        }
        t = w->index;
        if (t != RANK_PART_DRAWS) {
            return;
        }
        /* Which record this slot shows; none past the list's ends. */
        if ((u8)w->unk38 == RANK_SLOT_ABOVE) {
            /* Code note: tested before it is stored, as in the original. */
            if (v->choice - 1 < 0) {
                return;
            }
            i = v->choice - 1;
        } else if ((u8)w->unk38 == RANK_SLOT_BELOW) {
            a = v->shown;
            if (v->choice > v->total - a - 1) {
                return;
            }
            i = v->choice + a;
        } else {
            i = v->choice + (u8)w->unk38;
        }
        if (i >= v->total) {
            return;
        }
        /* A record with nothing in this view goes to func_005C0490. */
        if (w->channel == RANK_VIEW_POINTS) {
            if (v->row[i].points == 0) {
                func_005C0490(&v->row[i], w, i, (s8)t);
                return;
            }
        } else if (v->row[i].flag == 0 && v->row[i].frames == 0) {
            func_005C0490(&v->row[i], w, i, (s8)t);
            return;
        }
        ui_draw_set_color(0);
        ui_draw_set_size(24);
        x = w->x;
        y = w->y - RANK_NAME_ABOVE;
        /* The profile name, 24 pixels above the line. */
        nm = resolve_profile_record_name(v->name[i]);
        if (nm != NULL) {
            draw_lobby_text(x, y, 0, nm);
        } else {
            func_005C0490(&v->row[i], w, i, w->index);
            return;
        }
        /* Points view: the rank (1st, 2nd, 3rd, then "nth", or OUT OF RANKING), the character, the flag word and the
           points. */
        if (w->channel == RANK_VIEW_POINTS) {
            ui_draw_set_size(24);
            ui_draw_set_color(10);
            if (v->row[i].pointsRank != 0) {
                switch (v->row[i].pointsRank) {
                case 1:
                    sprintf(buf, gRankFormat1st, v->row[i].pointsRank);
                    break;
                case 2:
                    sprintf(buf, gRankFormat2nd, v->row[i].pointsRank);
                    break;
                case 3:
                    sprintf(buf, gRankFormat3rd, v->row[i].pointsRank);
                    break;
                default:
                    sprintf(buf, gRankFormatOther, v->row[i].pointsRank);
                    break;
                }
                draw_lobby_text(x + RANK_RANK_X, y + RANK_RANK_Y, 0, buf);
            } else {
                draw_lobby_text(x + RANK_RANK_X, y + RANK_RANK_Y, 0, gRankNone);
            }
            ui_draw_set_size(20);
            ui_draw_set_color(0);
            if (v->row[i].pointsChar >= RANK_CHAR_OTHER) {
                nm = get_alternate_character_name(lookup_id_to_index(v->row[i].pointsChar - RANK_CHAR_OTHER));
                if (nm != NULL) {
                    draw_lobby_text(x + RANK_CHAR_X, y + RANK_ROW_Y, 0, nm);
                }
            } else {
                draw_lobby_text(x + RANK_CHAR_X, y + RANK_ROW_Y, 0,
                                      get_scenario_name(v->row[i].pointsChar));
            }
            if (v->row[i].flag != 0) {
                draw_lobby_text(x + RANK_POINTS_FLAG_X, y + RANK_ROW_Y, 0, *D_005DE2E8[0]);
            } else {
                draw_lobby_text(x + RANK_POINTS_FLAG_X, y + RANK_ROW_Y, 0, *D_005DE2EC[0]);
            }
            sprintf(buf, gPointsFormat, v->row[i].points);
            draw_lobby_text(x + RANK_POINTS_X, y + RANK_ROW_Y, 0, buf);
            return;
        }
        /* Time view: the same, with the time. */
        ui_draw_set_size(24);
        ui_draw_set_color(10);
        if (v->row[i].timeRank != 0) {
            switch (v->row[i].timeRank) {
            case 1:
                sprintf(buf, gRankFormat1st, v->row[i].timeRank);
                break;
            case 2:
                sprintf(buf, gRankFormat2nd, v->row[i].timeRank);
                break;
            case 3:
                sprintf(buf, gRankFormat3rd, v->row[i].timeRank);
                break;
            default:
                sprintf(buf, gRankFormatOther, v->row[i].timeRank);
                break;
            }
            draw_lobby_text(x + RANK_RANK_X, y + RANK_RANK_Y, 0, buf);
        } else {
            draw_lobby_text(x + RANK_RANK_X, y + RANK_RANK_Y, 0, gRankNone);
        }
        ui_draw_set_size(20);
        ui_draw_set_color(0);
        if (v->row[i].timeChar >= RANK_CHAR_OTHER) {
            nm = get_alternate_character_name(lookup_id_to_index(v->row[i].timeChar - RANK_CHAR_OTHER));
            if (nm != NULL) {
                draw_lobby_text(x + RANK_CHAR_X, y + RANK_ROW_Y, 0, nm);
            }
        } else {
            draw_lobby_text(x + RANK_CHAR_X, y + RANK_ROW_Y, 0,
                                  get_scenario_name(v->row[i].timeChar));
        }
        if (v->row[i].flag != 0) {
            draw_lobby_text(x + RANK_TIME_FLAG_X, y + RANK_ROW_Y, 0, *D_005DE2E8[0]);
        } else {
            draw_lobby_text(x + RANK_TIME_FLAG_X, y + RANK_ROW_Y, 0, *D_005DE2EC[0]);
        }
        /* The time is in frames, 30 a second: show it as hours, minutes and seconds. */
        sec = (s16)((u32)v->row[i].frames / FRAMES_PER_SECOND);
        sprintf(buf, gTimeFormat, (s16)(sec / 3600), (s16)(sec / 60 % 60), (s16)(sec % 60));
        draw_lobby_text(x + RANK_TIME_X, y + RANK_ROW_Y, 0, buf);
        break;
    }
}

#pragma push
/* match: built at optimisation level 4 (a compiler setting), as the original was; the default level gives other
   code. */
#pragma optimization_level 4
/* The drawing job of one line of the full ranking list, placed as Lobby_RunRankingLine's lines are. It draws the
   record's profile name, its rank (or OUT OF RANKING), the character, the points (view 3) or the time, and under them
   up to three other players: a word by their state, their character, "HN:" with the handle (on-screen name) and "ID:"
   with the id. A row with no record shows "NO RECORD" (func_005C0E70). Runs every frame while the full ranking list is
   up.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_005C04F0(NetWidget *w) {
    s32 value;
    char buf[64];
    char *nm;
    s32 i;
    s32 a;
    s16 x;
    s16 y;
    s32 rank;
    s32 chr;
    s32 j;
    NetRankRow *row;
    u8 st;
    NetRankView *v = gNetFront;

    switch (w->step) {
    case 0:
        /* Step 0: set the line up at its slot's place, then go straight on to step 1. */
        w->step++;
        w->flags |= 0x200;
        w->unk3C = D_23B820[w->index];
        w->unk3E = 8;
        w->x = D_23B828[w->index];
        w->y = D_005E9FB0[(u8)w->unk38][w->index];
        w->unk39 = v->choice;
        w->unk44 = v->scale;
    case 1:
        /* Follow the chosen row and the scale (at 100 percent the lines move 144 pixels). */
        if (w->unk39 != v->choice) {
            w->y = D_005E9FB0[(u8)w->unk38][w->index];
            w->unk39 = v->choice;
        }
        if (w->unk44 != v->scale) {
            w->y = (s16)(144.0f * ((f32)v->scale / 100.0f)) + D_005E9FB0[(u8)w->unk38][w->index];
            w->unk44 = v->scale;
        }
        if (w->index != 0) {
            break;
        }
        /* Which record this slot shows (5 the row above, 4 the row after those shown). */
        if ((u8)w->unk38 == 5) {
            if (v->choice - 1 < 0) {
                break;
            }
            i = v->choice - 1;
        } else if ((u8)w->unk38 == 4) {
            a = v->shown;
            if (v->choice > v->total - a - 1) {
                break;
            }
            i = v->choice + a;
        } else {
            i = v->choice + (u8)w->unk38;
        }
        if (i >= v->total) {
            break;
        }
        /* A record with nothing in this view goes to func_005C0E70. */
        if (v->view == 3) {
            if (v->fullRow[i].points == 0) {
                func_005C0E70(&v->fullRow[i], w, i, v->view);
                break;
            }
        } else if (v->fullRow[i].flag == 0 && v->fullRow[i].frames == 0) {
            func_005C0E70(&v->fullRow[i], w, i, v->view);
            break;
        }
        ui_draw_set_color(0);
        ui_draw_set_size(24);
        x = w->x;
        y = w->y - 24;
        nm = resolve_profile_record_name(v->name[i]);
        if (nm != NULL) {
            draw_lobby_text(x, y, 0, nm);
        } else {
            func_005C0E70(&v->fullRow[i], w, i, v->view);
            break;
        }
        ui_draw_set_color(10);
        ui_draw_set_size(24);
        if (v->view == 3) {
            /* Take this view's rank, value and character. */
            rank = v->fullRow[i].pointsRank;
            value = v->fullRow[i].points;
            chr = v->fullRow[i].pointsChar;
        } else {
            rank = v->fullRow[i].timeRank;
            value = v->fullRow[i].frames;
            chr = v->fullRow[i].timeChar;
        }
        if (rank != 0) {
            switch (rank) {
            case 1:
                sprintf(buf, gRankFormat1st, rank);
                break;
            case 2:
                sprintf(buf, gRankFormat2nd, rank);
                break;
            case 3:
                sprintf(buf, gRankFormat3rd, rank);
                break;
            default:
                sprintf(buf, gRankFormatOther, rank);
                break;
            }
            draw_lobby_text(x, y + 77, 0, buf);
        } else {
            draw_lobby_text(x + 21, y + 47, 0, D_005FAB30);
            draw_lobby_text(x + 16, y + 77, 0, D_005FAB38);
        }
        ui_draw_set_size(20);
        ui_draw_set_color(0);
        if (chr >= 8) {
            nm = get_alternate_character_name(lookup_id_to_index(chr - 8));
            if (nm != NULL) {
                draw_lobby_text(x + 144, y + 32, 0, nm);
            }
        } else {
            draw_lobby_text(x + 144, y + 32, 0, get_scenario_name(chr));
        }
        if (v->fullRow[i].flag != 0) {
            draw_lobby_text(x + 244, y + 32, 0, *D_005DE2E8[0]);
        } else {
            draw_lobby_text(x + 244, y + 32, 0, *D_005DE2EC[0]);
        }
        if (v->view == 3) {
            sprintf(buf, gPointsFormat, value);
        } else {
            /* The time is in frames, 30 a second (108,000 an hour, 1,800 a minute). */
            sprintf(buf, gTimeFormat, (s16)(value / 108000), (s16)(value / 1800 % 60), (s16)(value / 30 % 60));
        }
        draw_lobby_text(x + 394, y + 32, 0, buf);
        row = &v->fullRow[i];
        y += 64;
        ui_draw_set_size(16);
        x += 144;
        /* The other players in the record, 18 pixels a line; state 0 is an empty place, 1 draws the first word, any
           other the second, in colour 7. */
        for (j = 0; j < RANK_MATES; j++) {
            if (v->view == 3) {
                st = row->pointsMates.state[j];
                if (!st) {
                    ui_draw_set_color(0);
                    continue;
                }
                if (st == 1) {
                    ui_draw_set_color(0);
                    draw_lobby_text(x + 90, y, 0, *D_005DE2E8[0]);
                } else {
                    ui_draw_set_color(7);
                    draw_lobby_text(x + 90, y, 0, *D_005DE2EC[0]);
                }
                if (row->pointsMates.character[j] >= 8) {
                    nm = get_alternate_character_name(lookup_id_to_index(row->pointsMates.character[j] - 8));
                    if (nm != NULL) {
                        draw_lobby_text(x, y, 0, nm);
                    }
                } else {
                    draw_lobby_text(x, y, 0, get_scenario_name(row->pointsMates.character[j]));
                }
                sprintf(buf, D_005FAB40, row->pointsMates.handle[j]);
                draw_lobby_text(x + 150, y, 0, buf);
                sprintf(buf, D_005FAB48, row->pointsMates.id[j]);
                draw_lobby_text(x + 300, y, 0, buf);
            } else {
                st = row->timeMates.state[j];
                if (!st) {
                    ui_draw_set_color(0);
                    continue;
                }
                if (st == 1) {
                    ui_draw_set_color(0);
                    draw_lobby_text(x + 90, y, 0, *D_005DE2E8[0]);
                } else {
                    ui_draw_set_color(7);
                    draw_lobby_text(x + 90, y, 0, *D_005DE2EC[0]);
                }
                if (row->timeMates.character[j] >= 8) {
                    nm = get_alternate_character_name(lookup_id_to_index(row->timeMates.character[j] - 8));
                    if (nm != NULL) {
                        draw_lobby_text(x, y, 0, nm);
                    }
                } else {
                    draw_lobby_text(x, y, 0, get_scenario_name(row->timeMates.character[j]));
                }
                sprintf(buf, D_005FAB40, row->timeMates.handle[j]);
                draw_lobby_text(x + 150, y, 0, buf);
                sprintf(buf, D_005FAB48, row->timeMates.id[j]);
                draw_lobby_text(x + 300, y, 0, buf);
            }
            y += 18;
        }
        break;
    }
}
#pragma pop
