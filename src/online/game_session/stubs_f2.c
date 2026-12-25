/* FILE 2 ONLY | online > game session > stubs_f2.c */
/* File 2's own small online functions with no File 1 twin: the writer of a results record's three lines of text, and a
   getter that always answers 0. A results record is one event of an online game, kept with the time it happened; the
   room's detail page lists them (RoomDetail_DrawText).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "online_game_session_f2_decls.h"
#include "online_game_session_decls.h"

/* Hands its four inputs on to Result_FormatRecordLinesFromTexts, File 2's writer of a record's three lines. Runs when
   the room's detail page lists a game's results (get_result_text_line). It keeps File 1's name and inputs, so the
   shared code (aq_msg.c) calls the same name in both games, while File 2 does the work in its own function.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Result_FormatRecordLines(AQRESULT *r, char *a, char *b, char *c) {
    Result_FormatRecordLinesFromTexts(r, a, b, c);
}

/* Writes the three lines of text for results record r into line1, line2 and line3; the room's detail page shows them
   (get_result_text_line asks for them). Line 1 is the time the event happened, as hours (at most 99) and minutes, then
   what happened. The words come from the current language's text table (func_1C1F40, not named yet: "text n" below);
   an item's name comes from the lobby's item labels (func_5947C0, File 2's lookup_item_label). The line patterns (the
   D_007D75xx names: the time, a text, a name) only place those words. Most kinds end with the place, a map label in
   brackets; line 3 is left empty when the place is on line 2. A "coded" player (MatchPlayer_HasCode) is named by text
   3 instead of a character's name. The events are File 1's (see Result_FormatRecordLines in aq_leaf.c for the list
   in English).

   The kinds (r->id) fall into six layouts:
     1-4, 19, 20      the item r->who names, then a text; the place; an empty line.
     5, 6, 12, 31     a player's character name (or text 3 for a coded player), then a text; the place; an empty line.
     7, 9             a text (coded player), or a text, the character's name and text 9; text 10 indented; the place.
     8, 14, 37        a text; a player's name and a text, indented; the place.
     10, 11, 32       the item r->who names and text 9; indented, player r->other and a text (32: one text); the place.
     the rest         one text, sometimes a second one indented; the place.
   Ids 0 and over 39 write nothing.
   Name: worked out from what it does.

   How the games differ: File 1's Result_FormatRecordLines (aq_leaf.c) writes fixed words for each kind; File 2 takes
   them from the language's text table.

   Games: File 2 only.
   Versions: Japanese. */
void Result_FormatRecordLinesFromTexts(AQRESULT *r, char *line1, char *line2, char *line3) {
    char label[64];
    u16 h;
    u16 min;
    u32 t = r->time;

    /* The time, in frames at 30 a second: 108,000 frames is an hour, 1,800 a minute. */
    h = t / 108000;
    t -= h * 108000;
    if (h > 99) {
        h = 99;
    }
    min = t / 1800;
    /* Each kind writes its own lines (the layouts are in the comment above). */
    switch (r->id) {
    case 1:
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(0));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 2:
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(0));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 3:
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(1));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 4:
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(2));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 5:
        /* A coded player (MatchPlayer_HasCode) is named by text 3; anyone else by their character's name. */
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, D_007D7558, h, min, func_1C1F40(3), func_1C1F40(4));
        } else {
            sprintf(line1, D_007D7558, h, min, MatchPlayer_GetCharacterName(r->who), func_1C1F40(4));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 6:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, D_007D7558, h, min, func_1C1F40(3), func_1C1F40(6));
        } else {
            sprintf(line1, D_007D7558, h, min, MatchPlayer_GetCharacterName(r->who), func_1C1F40(6));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 7:
        /* Two lines of words before the place. */
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, D_00824BC8, h, min, func_1C1F40(7));
        } else {
            sprintf(line1, D_007D7580, h, min, func_1C1F40(8), MatchPlayer_GetCharacterName(r->who), func_1C1F40(9));
        }
        sprintf(line2, D_007D7590, func_1C1F40(10));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 8:
        /* The player's name goes on line 2. */
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(11));
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line2, D_007D75A0, func_1C1F40(3), func_1C1F40(12));
        } else {
            sprintf(line2, D_007D75A0, MatchPlayer_GetCharacterName(r->who), func_1C1F40(12));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 9:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, D_00824BC8, h, min, func_1C1F40(13));
        } else {
            sprintf(line1, D_007D7580, h, min, func_1C1F40(14), MatchPlayer_GetCharacterName(r->who), func_1C1F40(9));
        }
        sprintf(line2, D_007D7590, func_1C1F40(10));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 10:
        /* Line 2 names the second player, r->other. */
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(9));
        if (MatchPlayer_HasCode(r->other) != 0) {
            sprintf(line2, D_007D75A0, func_1C1F40(3), func_1C1F40(16));
        } else {
            sprintf(line2, D_007D75A0, MatchPlayer_GetCharacterName(r->other), func_1C1F40(16));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 11:
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(9));
        if (MatchPlayer_HasCode(r->other) != 0) {
            sprintf(line2, D_007D75A0, func_1C1F40(3), func_1C1F40(17));
        } else {
            sprintf(line2, D_007D75A0, MatchPlayer_GetCharacterName(r->other), func_1C1F40(17));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 12:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, D_007D7558, h, min, func_1C1F40(3), func_1C1F40(18));
        } else {
            sprintf(line1, D_007D7558, h, min, MatchPlayer_GetCharacterName(r->who), func_1C1F40(18));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 13:
        /* From here most kinds are one or two texts and the place. */
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(15));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 14:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(19));
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line2, D_007D75A0, func_1C1F40(3), func_1C1F40(12));
        } else {
            sprintf(line2, D_007D75A0, MatchPlayer_GetCharacterName(r->who), func_1C1F40(12));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 15:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(20));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 16:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(21));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 17:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(22));
        sprintf(line2, D_007D7590, func_1C1F40(23));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 18:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(24));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 19:
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(25));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 20:
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(26));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 21:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(27));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 22:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(28));
        sprintf(line2, D_007D7590, func_1C1F40(29));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 23:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(30));
        sprintf(line2, D_007D7590, func_1C1F40(31));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 24:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(32));
        sprintf(line2, D_007D7590, func_1C1F40(33));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 25:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(34));
        sprintf(line2, D_007D7590, func_1C1F40(35));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 26:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(36));
        sprintf(line2, D_007D7590, func_1C1F40(37));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 27:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(38));
        sprintf(line2, D_007D7590, func_1C1F40(39));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 28:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(40));
        sprintf(line2, D_007D7590, func_1C1F40(41));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 29:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(42));
        sprintf(line2, D_007D7590, func_1C1F40(43));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 30:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(42));
        sprintf(line2, D_007D7590, func_1C1F40(44));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 31:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, D_007D7558, h, min, func_1C1F40(3), func_1C1F40(45));
        } else {
            sprintf(line1, D_007D7558, h, min, MatchPlayer_GetCharacterName(r->who), func_1C1F40(45));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 32:
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(9));
        sprintf(line2, D_007D7590, func_1C1F40(46));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 33:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(47));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 34:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(48));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 35:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(49));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 36:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(50));
        sprintf(line2, D_007D7590, func_1C1F40(51));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 37:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(51));
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line2, D_007D75A0, func_1C1F40(3), func_1C1F40(52));
        } else {
            sprintf(line2, D_007D75A0, MatchPlayer_GetCharacterName(r->who), func_1C1F40(52));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 38:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(53));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 39:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(54));
        sprintf(line2, D_007D7590, func_1C1F40(55));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    }
}

/* Always answers 0 (File 1's get_network_auxiliary_flag_byte answers the byte its setter stored). Runs when File 2
   keeps an online game's result (BattleResult_RecordF2): with 0, a result entry of kind 3 that has a time sets the
   entry's byte at 0x439 to 1 (what that marks is not known yet).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 NetAuxFlag_GetF2(void) {
    return 0;
}
