/* Text tables: the title menus, the save files' descriptions, item names from the event list. */
#include "common.h"

extern u8 *D_00306654[];
extern char D_00308E30[];

extern char *D_00217870[];          /* menu labels */
extern char *D_002177F0[];
extern char *D_00217830[];
extern char **D_00217900[];         /* description lines of each save file */
extern char *D_0023A078[2];
extern u8 *D_00306650[];            /* (Options) the event list (evelist.dat) */
extern char D_00308F30[];           /* converted text */
s32 strlen(const char *s);

extern char *D_002180F0[90];        /* the extra characters' names */

#ifdef VERSION_F2
extern u8 D_003065CD[];             /* (Options) the language */
extern char **D_0021ECC0[];         /* per language: the extra characters' names */
#endif

extern char *D_002176F0[];

/* The event list's text is stored inverted: dst = each byte of src xor 0xFF, up to its end. */
void decode_ff_xor_message_string_to_destination_candidate(u8 *src, char *dst) {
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
extern u8 D_003065CD[];             /* (Options) the language */
extern char **D_0021EBE0[];         /* per language: menu labels */

char *get_frontend_mode_and_difficulty_label_unchecked_candidate(s32 n) {
    return D_0021EBE0[D_003065CD[0]][n];
}
#else
char *get_frontend_mode_and_difficulty_label_unchecked_candidate(s32 n) {
    return D_00217870[n];
}
#endif

#ifdef VERSION_F2
extern char **D_0021EB60[];         /* per language: the two strings */

char *get_plain_yes_no_label_unchecked_candidate(s32 n) {
    return D_0021EB60[D_003065CD[0]][n];
}
#else
extern char *D_00239FF8[2];

char *get_plain_yes_no_label_unchecked_candidate(s32 n) {
    return D_00239FF8[n];
}
#endif

char *get_default_character_name_unchecked_candidate(s32 n) {
    return D_00217830[n];
}

char **get_scenario_story_three_line_pointer_group_unchecked_candidate(s32 file) {
    return D_00217900[file];
}

char *get_results_heading_pointer_group_unchecked_candidate(s32 n) {
    return D_0023A078[n];
}

/* An item's name: entry `item` of file `file` in the event list, converted for the font. */
char *decode_indexed_event_list_text_into_shared_buffer_candidate(s32 file, s32 item) {
    u8 *p = D_00306650[0];

    if (p == NULL) {
        return NULL;
    }
    p += file * 0x1000;
    p += item * 0x40;
    decode_ff_xor_message_string_to_destination_candidate(p, D_00308F30);
    return D_00308F30;
}

/* Save description n's name (D_00306654 + n * 0x108 + 4), converted into D_00308E30. */
char *decode_indexed_special_item_text_into_shared_buffer_candidate(s32 n) {
    if (D_00306654[0] == 0) {
        return NULL;
    }
    decode_ff_xor_message_string_to_destination_candidate(D_00306654[0] + n * 0x108 + 4, D_00308E30);
    return D_00308E30;
}

char *get_alternate_character_name_with_ninety_entry_check_candidate(s32 n) {
#ifdef VERSION_F2
    if (n < 0 || n >= 93) {
        return NULL;
    }
    return D_0021ECC0[D_003065CD[0]][n];
#else
    if (n < 0 || n >= 90) {
        return NULL;
    }
    return D_002180F0[n];
#endif
}

/* System message id's text. */
#ifdef VERSION_F2
extern char **D_0021EAE0[];         /* per language */
extern char **D_0021EB20[];
extern char **D_0021EBC0[];

char *get_resident_interaction_prompt_string_unchecked_candidate(s32 id) {
    return D_0021EAE0[D_003065CD[0]][id];
}

char *get_inventory_action_help_text_unchecked_candidate(s32 n) {
    return D_0021EB20[D_003065CD[0]][n];
}

char *get_second_default_character_name_table_unchecked_candidate(s32 n) {
    return D_0021EBC0[D_003065CD[0]][n];
}
#else
extern char *D_00217780[];
extern char *D_00217850[];

char *get_resident_interaction_prompt_string_unchecked_candidate(s32 id) {
    return D_002176F0[id];
}

char *get_inventory_action_help_text_unchecked_candidate(s32 n) {
    return D_00217780[n];
}

char *get_second_default_character_name_table_unchecked_candidate(s32 n) {
    return D_00217850[n];
}
#endif

char *get_inventory_action_menu_label_unchecked_candidate(s32 n) {
    return D_002177F0[n];
}
