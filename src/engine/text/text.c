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

#ifdef VERSION_F2
#define LANGUAGE gOptions.language
#endif

/* Decodes an inverted text into dst (each byte XOR 0xFF), up to its end. The item, file and collection screens use it
   on the texts the event list and message files keep inverted.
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

/* Answers the label of game mode or difficulty n, in the player's language. The results screens show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
char *get_mode_and_difficulty_label(s32 n) {
    return D_0021EBE0[LANGUAGE][n];
}
#else
/* Answers the label of game mode or difficulty n (D_00217870: the title's choices and the difficulty levels). The
   results screens show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
char *get_mode_and_difficulty_label(s32 n) {
    return D_00217870[n];
}
#endif

#ifdef VERSION_F2

/* Answers yes/no label n, in the player's language; n is not checked. The item screen's questions show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
char *get_plain_yes_no_label_unchecked(s32 n) {
    return D_0021EB60[LANGUAGE][n];
}
#else

/* Answers yes/no label n; n is not checked. The item screen's questions show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
char *get_plain_yes_no_label_unchecked(s32 n) {
    return D_00239FF8[n];
}
#endif

#ifdef VERSION_F2

/* Answers playable character n's name, in the player's language; n is not checked. The item notices and menus show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
char *get_default_character_name_unchecked(s32 n) {
    return D_0021EBA0[LANGUAGE][n];
}
#else
/* Answers playable character n's name (8 names); n is not checked. The item notices and menus show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
char *get_default_character_name_unchecked(s32 n) {
    return D_00217830[n];
}
#endif

/* Answers the list of description lines of scenario file number file. The title screen shows them.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
char **get_scenario_description_lines(s32 file) {
    return D_00217900[file];
}

#ifdef VERSION_F2

/* Answers heading group n of the results screen (a list of texts), in the player's language.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
char **get_results_heading_group(s32 n) {
    return D_0021ED00[LANGUAGE][n];
}
#else
/* Answers heading group n of the results screen (a list of texts).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
char **get_results_heading_group(s32 n) {
    return D_0023A078[n];
}
#endif

/* Answers the decoded name of entry item of file file in the event list (64 bytes an entry, 4 KiB a file); NULL when
   the list is not loaded. The title, the collection and the item screens show it.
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

/* Answers the decoded name of description number n from the description list file; NULL when that file is not loaded.
   The collection's record page lists the descriptions that were found.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
char *decode_description_name(s32 n) {
    if (gMessageTable[0] == 0) {
        return NULL;
    }
    decode_ff_xor_message_string(gMessageTable[0] + n * 0x108 + 4, gMessageText);
    return gMessageText;
}

/* Answers the other name of character n (a stand-in character's name), or NULL when n is out of range (90 names, 93 in
   File 2). The item notices and the room screens show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
char *get_alternate_character_name(s32 n) {
#ifdef VERSION_F2
    if (n < 0 || n >= 93) {
        return NULL;
    }
    return D_0021ECC0[LANGUAGE][n];
#else
    if (n < 0 || n >= 90) {
        return NULL;
    }
    return D_002180F0[n];
#endif
}

#ifdef VERSION_F2

/* Answers the on-screen prompt for interaction id, in the player's language. Shown when the player can act on something
   in the room (item_use_prompt.c and others).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
char *get_interaction_prompt_string(s32 id) {
    return D_0021EAE0[LANGUAGE][id];
}

/* Answers the help text of item screen action n, in the player's language; n is not checked. The item screen and the
   item notices show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
char *get_inventory_action_help_text_unchecked(s32 n) {
    return D_0021EB20[LANGUAGE][n];
}

/* Answers the name of scenario n, in the player's language. The lobby's room screens show it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char *get_scenario_name(s32 n) {
    return D_0021EBC0[LANGUAGE][n];
}
#else

/* Answers the on-screen prompt for interaction id. Shown when the player can act on something in the room.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
char *get_interaction_prompt_string(s32 id) {
    return D_002176F0[id];
}

/* Answers the help text of item screen action n; n is not checked. The item screen and the item notices show it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
char *get_inventory_action_help_text_unchecked(s32 n) {
    return D_00217780[n];
}

/* Answers entry n of D_00217850 (eight texts). The lobby's room screens pass a scenario number, but the results
   screens (results_players_f1.c) pass a character, so which texts these are is not settled yet.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
char *get_scenario_name(s32 n) {
    return D_00217850[n];
}
#endif

#ifdef VERSION_F2

/* Answers the label of item menu entry n, in the player's language. The item screen shows it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
char *get_inventory_menu_label(s32 n) {
    return D_0021EB40[LANGUAGE][n];
}
#else
/* Answers the label of item menu entry n. The item screen shows it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
char *get_inventory_menu_label(s32 n) {
    return D_002177F0[n];
}
#endif

#ifdef VERSION_F2

/* Answers text n of the player's language's table at 0x21EB00. The item actions use it (item_actions_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char *get_language_text(s32 n) {
    return D_0021EB00[LANGUAGE][n];
}

/* Answers text n of the player's language's table at 0x21EB80. The lists use it (lists_f2.c).
   Games: File 2 only.
   Versions: Japanese. */
char *func_001C17A0(s32 n) {
    return D_0021EB80[LANGUAGE][n];
}

/* Answers scenario n's description lines (a list ending in NULL) in the player's language, from the table at 0x21EC00.
   The room list and the lists show them.
   Games: File 2 only.
   Versions: Japanese. */
char **func_001C1A40(s32 n) {
    return D_0021EC00[LANGUAGE][n];
}

/* Answers text n of the player's language's table at 0x21ED20. Nothing in the C calls it yet.
   Games: File 2 only.
   Versions: Japanese. */
char *func_001C1AA0(s32 n) {
    return D_0021ED20[LANGUAGE][n];
}

/* Answers text n of the player's language's table at 0x21F020. The plaza menu shows it as a lobby row's scenario name.
   Games: File 2 only.
   Versions: Japanese. */
char *func_001C1EC0(s32 n) {
    return D_0021F020[LANGUAGE][n];
}

/* Answers text n of the player's language's table at 0x21F040. The lists, the results and the front end use it.
   Games: File 2 only.
   Versions: Japanese. */
char *func_001C1EF0(s32 n) {
    return D_0021F040[LANGUAGE][n];
}

/* Answers text n of the player's language's table at 0x21F080. Nothing in the C calls it yet.
   Games: File 2 only.
   Versions: Japanese. */
char *func_001C1F40(s32 n) {
    return f2_D_0021F080[LANGUAGE][n];
}

/* Answers numbered entry n (of 93) of the player's language's table at 0x21ECE0; NULL for a number outside them.
   func_001C18D0 uses it.
   Games: File 2 only.
   Versions: Japanese. */
char *func_001C1850(s32 n) {
    if (n < 0 || n >= 93) {
        return NULL;
    }
    return D_0021ECE0[LANGUAGE][n];
}

/* Answers the name for a character: kind's own name when number is 0, else the numbered entry listed under number - 1
   in D_0035A080 (the text at D_00249550 when it is not listed).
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
