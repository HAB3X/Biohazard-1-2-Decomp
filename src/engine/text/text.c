/* BOTH GAMES | engine > text > text.c */
/* The game's texts, each fetched by number through a small getter: menu labels, the characters' names, the prompts and
   help texts of the item screen, the scenarios' texts, and the item and record descriptions read from the event list
   file (stored with every byte inverted, XOR 0xFF). File 2 keeps one table per language and picks the player's language
   (gOptions.language). Letters are Shift-JIS.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "sce.h"
#include "options.h"
#include "text_decls.h"
#include "menus_collection_decls.h"

/* Used by the US and PAL code below only. */
extern char **gExtraNamesByLanguage[];  /* per language: the extra characters' names */

#ifdef VERSION_F2
#define LANGUAGE gOptions.language
#endif

/* Decodes a hidden text into dst, up to its end. The file keeps each byte inverted (every one of its 8 on/off digits
   flipped: "XOR 0xFF"), so the text cannot be read straight from the disc; flipping them again gives the letters back.
   The item, file and COLLECTION screens use it on the texts the event list and message files keep this way.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void decode_ff_xor_message_string(u8 *src, char *dst) {
    s32 n = strlen((char *)src);
    s32 i;
    s32 c;

    for (i = 0; i < n; i++) {
        if ((c = *(s8 *)src) == 0) {
            break;
        }
        *dst = c ^ 0xFF;
        src++;
        dst++;
    }
    *dst = 0;
}

#ifdef VERSION_F2

/* Answers label n of the title menu (SINGLE PLAY, NETWORK PLAY, COLLECTION, CHARALOG, OPTION, HDD INSTALL, then
   "scenario"; the list D_00217870), which the results screens also use for the game mode. The title menu and the
   results screens show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
char *get_mode_and_difficulty_label(s32 n) {
    return D_0021EBE0[LANGUAGE][n];
}
#else
/* Answers label n of the title menu (SINGLE PLAY, NETWORK PLAY, COLLECTION, CHARALOG, OPTION, HDD INSTALL, then
   "scenario"), in the player's language; the results screens also use it for the game mode. The title menu and the
   results screens show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
char *get_mode_and_difficulty_label(s32 n) {
    return D_00217870[n];
}
#endif

#ifdef VERSION_F2

/* Answers the yes (0) or no (1) label, in the player's language. Any other number reads past the list (it is not
   checked). The item screen's questions, the options screen and the quit question show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
char *get_plain_yes_no_label_unchecked(s32 n) {
    return D_0021EB60[LANGUAGE][n];
}
#else

/* Answers the yes (0) or no (1) label. Any other number reads past the list (it is not checked). The item screen's
   questions and the options screen show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
char *get_plain_yes_no_label_unchecked(s32 n) {
    return D_00239FF8[n];
}
#endif

#ifdef VERSION_F2

/* Answers playable character n's name in Japanese letters, in the player's language: 0 Kevin, 1 Mark, 2 Jim, 3 George,
   4 David, 5 Alyssa, 6 Yoko, 7 Cindy. Any other number reads past the list (it is not checked). The item notices, the
   save summary and the menus show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
char *get_default_character_name_unchecked(s32 n) {
    return D_0021EBA0[LANGUAGE][n];
}
#else
/* Answers playable character n's name in Japanese letters: 0 Kevin, 1 Mark, 2 Jim, 3 George, 4 David, 5 Alyssa, 6 Yoko,
   7 Cindy. Any other number reads past the list (it is not checked). The item notices and the menus show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
char *get_default_character_name_unchecked(s32 n) {
    return D_00217830[n];
}
#endif

/* Answers the list of description lines of scenario number file (the story text, such as how the outbreak began in the
   bar). The title screen's scenario wheel shows them.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
char **get_scenario_description_lines(s32 file) {
    return D_00217900[file];
}

#ifdef VERSION_F2

/* Answers group n of the results screen's headings (a list of texts: CHARACTER, DIFFICULTY, the scenario's completion
   rate, PLAY TIME, survivors, SP ITEM, NO DAMAGE CLEAR!! and more), in the player's language. The results screen shows
   them after a scenario ends.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
char **get_results_heading_group(s32 n) {
    return D_0021ED00[LANGUAGE][n];
}
#else
/* Answers group n of the results screen's headings (a list of texts: CHARACTER, DIFFICULTY, the scenario's completion
   rate, PLAY TIME, survivors, SP ITEM, NO DAMAGE CLEAR!! and more). The results screen shows them after a scenario
   ends.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
char **get_results_heading_group(s32 n) {
    return D_0023A078[n];
}
#endif

/* Answers the decoded name of entry number item in part number file of the event list (64 bytes an entry, 4 KB a part).
   It answers nothing (NULL, no text) when the list is not loaded. The title, the COLLECTION and the item screens show
   it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
char *decode_event_list_text(s32 file, s32 item) {
    u8 *p = D_00306650[0];

    if (p == NULL) {
        return NULL;
    }
    p += file * 0x1000;
    p += item * 0x40;
    decode_ff_xor_message_string(p, D_00308F30);
    return D_00308F30;
}
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
#define DESCRIPTION_SIZE 0x100
#else
#define DESCRIPTION_SIZE 0x108
#endif

/* Answers the decoded name of description number n from the description list file (264 bytes, 0x108, a description; the
   name starts 4 bytes in). It answers nothing (NULL, no text) when that file is not loaded. The COLLECTION's record
   page lists the descriptions that were found.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
char *decode_description_name(s32 n) {
    if (gMessageTable[0] == 0) {
        return NULL;
    }
    decode_ff_xor_message_string(gMessageTable[0] + n * DESCRIPTION_SIZE + 4, gMessageText);
    return gMessageText;
}

/* Answers the name of computer character n in capital letters (MAC, RODRIGEZ, CONRAD, HUNK and the others the player
   meets or unlocks), or nothing (NULL, no text) when n is out of range (90 names, 93 in File 2). The item notices, the
   results and the lobby's room screens show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
char *get_alternate_character_name(s32 n) {
#ifdef VERSION_F2
    if (n < 0 || n >= 93) {
        return NULL;
    }
    return D_0021ECC0[LANGUAGE][n];
#elif defined(VERSION_F1_PAL)
    if (n < 0 || n >= 90) {
        return NULL;
    }
    return gExtraNamesByLanguage[gOptions.language][n];
#else
    if (n < 0 || n >= 90) {
        return NULL;
    }
    return D_002180F0[n];
#endif
}

#ifdef VERSION_F2

/* Answers on-screen prompt number id, in the player's language: the prompts shown when the player acts on something in
   the room ("hide in the locker?", "hide under the bed?", yes and no, "unlocked it" and more; the list D_0021EAE0). The
   item use question, the item effects and the story questions show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
char *get_interaction_prompt_string(s32 id) {
    return D_0021EAE0[LANGUAGE][id];
}

/* Answers the help text of item screen action n (0 equip, 1 use, 2 reload, 3 combine, 4 check, 5 give, then the
   others), in the player's language. Any other number reads past the list (it is not checked). The item screen and the
   item notices show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
char *get_inventory_action_help_text_unchecked(s32 n) {
    return D_0021EB20[LANGUAGE][n];
}

/* Answers playable character n's name in capital letters (KEVIN, MARK, JIM, GEORGE, DAVID, ALYSSA, YOKO, CINDY), in the
   player's language. Despite the name it holds the characters' names, not the scenarios'. The lobby's room screens, the
   player details and the rankings show it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char *get_scenario_name(s32 n) {
    return D_0021EBC0[LANGUAGE][n];
}
#else

/* Answers on-screen prompt number id: the prompts shown when the player acts on something in the room ("hide in the
   locker?", "hide under the bed?", yes and no, "unlocked it" and more; the list D_002176F0). The item use question, the
   item effects and the story questions show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
char *get_interaction_prompt_string(s32 id) {
    return D_002176F0[id];
}

/* Answers the help text of item screen action n (0 equip, 1 use, 2 reload, 3 combine, 4 check, 5 give, then the
   others). Any other number reads past the list (it is not checked). The item screen and the item notices show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
char *get_inventory_action_help_text_unchecked(s32 n) {
    return D_00217780[n];
}

/* Answers playable character n's name in capital letters (KEVIN, MARK, JIM, GEORGE, DAVID, ALYSSA, YOKO, CINDY; the
   list D_00217850). Despite the name it holds the characters' names, not the scenarios'; the results screens pass a
   character, and the lobby's room screens too. They show it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
char *get_scenario_name(s32 n) {
    return D_00217850[n];
}
#endif

#ifdef VERSION_F2

/* Answers the label of item menu button n, in the player's language: 0 equip, 1 use, 2 reload, 3 combine, 4 check, 5
   give, 6 put down, 7 swap. The item screen shows it on its buttons.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
char *get_inventory_menu_label(s32 n) {
    return D_0021EB40[LANGUAGE][n];
}
#else
/* Answers the label of item menu button n: 0 equip, 1 use, 2 reload, 3 combine, 4 check, 5 give, 6 put down, 7 swap.
   The item screen shows it on its buttons.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
char *get_inventory_menu_label(s32 n) {
    return D_002177F0[n];
}
#endif

#ifdef VERSION_F2

/* Answers item-use refusal text n in the player's language (0 "no need to use it now", 1 "no more can be put in this
   room"; the list D_0021EB00). File 2's item actions show it in the message box when an item cannot be used.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char *get_language_text(s32 n) {
    return D_0021EB00[LANGUAGE][n];
}

/* Answers the word "ON" (0) or "OFF" (1) in the player's language (the list D_0021EB80). File 2's lists (func_00557DC0)
   show it on a setting.
   Games: File 2 only.
   Versions: Japanese. */
char *func_001C17A0(s32 n) {
    return D_0021EB80[LANGUAGE][n];
}

/* Answers scenario n's description lines (the story text; the list ends with an empty place, NULL) in the player's
   language, from the list D_0021EC00. The scenario choice screen and the lobby's room summary show them.
   Games: File 2 only.
   Versions: Japanese. */
char **func_001C1A40(s32 n) {
    return D_0021EC00[LANGUAGE][n];
}

/* Answers condition word n in the player's language: FINE, CAUTION, DANGER, POISON, BLEED, then the clear words (such
   as NO WEAPON CLEAR) (the list D_0021ED20). No caller has been found in the code or its tables.
   Games: File 2 only.
   Versions: Japanese. */
char *func_001C1AA0(s32 n) {
    return D_0021ED20[LANGUAGE][n];
}

/* Answers scenario n's short name in the player's language (a two-character Japanese word for each scenario; the list
   D_0021F020). The lists and the plaza menu show it as a lobby row's scenario name.
   Games: File 2 only.
   Versions: Japanese. */
char *func_001C1EC0(s32 n) {
    return D_0021F020[LANGUAGE][n];
}

/* Answers scenario n's name in the player's language ("training ground", "wild things", "underbelly", "flashback",
   "desperate times", "end of the road" and the rest; the list D_0021F040). The lists, the results and the front end
   show it.
   Games: File 2 only.
   Versions: Japanese. */
char *func_001C1EF0(s32 n) {
    return D_0021F040[LANGUAGE][n];
}

/* Answers phrase n of the play record in the player's language (such as "used ...", "cured poison with ...", "stopped
   bleeding with ...", "lent a shoulder to ..."; the list f2_D_0021F080). No caller has been found in the code or its
   tables.
   Games: File 2 only.
   Versions: Japanese. */
char *func_001C1F40(s32 n) {
    return f2_D_0021F080[LANGUAGE][n];
}

/* Answers computer character n's name in Japanese letters (McDowell, Rodriguez, Conrad, Hunk and the others, 93 in all;
   the list D_0021ECE0) in the player's language, or nothing (NULL, no text) for a number outside them. func_001C18D0
   uses it.
   Games: File 2 only.
   Versions: Japanese. */
char *func_001C1850(s32 n) {
    if (n < 0 || n >= 93) {
        return NULL;
    }
    return D_0021ECE0[LANGUAGE][n];
}

/* Answers the name to show for a character: when number is 0, playable character kind's own name; else number - 1 is
   looked up in the unlock list (D_0035A080: the files that unlock things, ended by id 999), and the place it is found
   at picks a computer character's name (func_001C1850). When it is not in the list, it answers an empty text
   (D_00249550). No caller has been found in the code or its tables.
   Games: File 2 only.
   Versions: Japanese. */
char *func_001C18D0(s32 kind, u16 number) {
    u16 i;
    u16 found = 999;
    s32 want;
    s32 id;

    if (number == 0) {
        return get_default_character_name_unchecked((s8)kind);
    }
    want = number - 1;
    for (i = 0; (id = D_0035A080[i].id) != 999; i++) {
        if (want == id) {
            found = i;
            break;
        }
    }
    if (found != 999) {
        return func_001C1850(found);
    }
    return D_00249550;
}
#endif
