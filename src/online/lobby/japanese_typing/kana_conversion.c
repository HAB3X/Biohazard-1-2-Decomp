/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > japanese typing > kana_conversion.c */
/* NETWK.BIN: turning typed kana into kanji on the lobby's Japanese keyboard (Japanese is written in kana, sound
   letters, and kanji, picture letters; one reading can have many kanji, so the player picks one). The player types kana
   (or romaji, Latin letters, which the keyboard turns into kana) into the keyboard's kana text. The convert key
   (hk_key_henkan) runs cmd_henkan: it asks the ASK engine (include/ask_engine.h, the conversion dictionary) for the
   candidates of the first clause, counts them (get_kouho_suu) and loads the first page of them
   (load_first_page_of_choices, kanji_candidates.c). The no-conversion key (hk_key_muhenkan) runs cmd_muhenkan, which
   goes back to plain hiragana. On a symbol board the same code lists symbols instead. sk_conv_init clears all of this
   when the keyboard opens and after each chat line. Names: Capcom's, from Monster Hunter's symbol list, where its
   keyboard has the same functions in the same order. Capcom's words: henkan = convert, muhenkan = no conversion, kouho
   = candidate, kigou = symbol, yn_ = the keyboard's name and symbol checks (docs/GLOSSARY.md), kakutei = settle, kata =
   katakana, hira = hiragana, bun (bunsetu) = clause.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "common.h"
#include "libc/string_3.h"
#include "src/online/lobby/japanese_typing/ask_engine.h"
#include "keyboard_functions.h"

extern char gSymbolStartText[];     /* the text a symbol board copies into the typed kana when conversion starts */

/* Clears everything the keyboard keeps about a conversion in progress (the candidate chosen, the candidates, the
   clause and the text before and after it: 0x514 bytes) and the candidate window's lines, then starts the
   conversion dictionary afresh (comkan_init). The player sees no half-finished conversion. Runs when the keyboard
   opens (SoftKeyboard_set) and after each chat line is sent (SoftKeyboard_move); the parameter is not used.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void sk_conv_init(char *unused) {
    memset(&lpSKey->candIdx, 0, SK_CONVERSION_SIZE);
    memset(kouhogun, 0, CAND_LINES_SIZE);
#ifndef VERSION_F1_US   /* US File 1 has no kana conversion to reset */
    comkan_init();
#endif
}

/* cmd_henkan: cmd_ stands for Japanese typing command, henkan for kanji conversion.
   Starts converting the typed kana, when the player presses the convert key. On a symbol board it copies the board's
   text into the kana and counts the symbols. Otherwise (and only when something is typed or a conversion runs) it fixes
   each lone "n" into the kana n, makes the kana full width and asks the engine (the ASK conversion dictionary,
   include/ask_engine.h) for the first clause's candidates. Last
   it puts the engine's cursor back on the clause's candidate (kata_kouho_set) and marks the keyboard as converting and
   off the letter grid. handle_convert_key calls it.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void cmd_henkan(void) {
    char *p = lpSKey->kana;
    s8 c;

    /* A symbol board: its starting text and the symbol count. */
    if (lpSKey->symbolMode != 0) {
        strcpy(p, gSymbolStartText);
        lpSKey->clause[0] = 0;
        lpSKey->clauseAfter[0] = 0;
        lpSKey->candCount = get_kouho_suu();
    } else {
        if (lpSKey->converting == 0 && (u8)lpSKey->kana[0] == 0) {
            return;
        }
        /* Two bytes a letter: an n not followed by y becomes the kana n, in the letter's kana form (nn_tbl). */
        while ((s8)p[0] != 0) {
            c = p[2];
            if ((s8)p[0] == 'N' || (s8)p[0] == 'n') {
                if (c != 'Y' && c != 'y') {
                    strncpy(p, nn_tbl[(s8)p[1] - 1], 2);
                }
            }
            p += 2;
        }
        /* Full width, then the engine's first clause and its candidate count. */
        Han2zen(lpSKey->kana, lpSKey->kanaWide);
        lpSKey->candCount = apiask_19_Henkan(lpSKey->kanaWide, lpSKey->clause, lpSKey->clauseAfter);
    }
    /* The cursor back on the clause's candidate; converting, off the grid. */
    kata_kouho_set();
    lpSKey->clauseBefore[0] = 0;
    lpSKey->converting = 1;
    lpSKey->offGrid = 1;
}

/* cmd_muhenkan: cmd_ stands for Japanese typing command, muhenkan for no conversion.
   Steps the conversion back to plain hiragana, when the player presses the no-conversion key: when the clause has more
   than one candidate it asks the engine for the clause in hiragana, puts the cursor back, recounts the candidates and
   loads their first page; else, when the clause's candidate value from the engine (candValue) is 1, it moves on to
   the next candidate and does the same recount and reload. Does nothing on a symbol board.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void cmd_muhenkan(void) {
    if (lpSKey->symbolMode == 0) {
        if (lpSKey->candCount > 1) {
            apiask_38_FirstHenkanToHira(lpSKey->clause, lpSKey->clauseAfter);
            kata_kouho_set();
            lpSKey->candCount = get_kouho_suu();
            load_first_page_of_choices();
            return;
        }
        if (lpSKey->candValue == 1) {
            lpSKey->candValue = apiask_21_NextKouho(lpSKey->clause, lpSKey->clauseAfter);
            lpSKey->candCount = get_kouho_suu();
            load_first_page_of_choices();
        }
    }
}

/* What the convert key does. In a name input mode (sk_yn_check answers 1) with symbol mode off it acts as Enter: it
   enters the letters as typed (sk_speaking) and plays sound 1. Otherwise it starts the conversion (cmd_henkan), counts
   the candidates again, loads their first page and plays sound 0. The space key (hk_key_space, softkbd_key_space), the
   soft keyboard's convert command, and the F6, F7 and Henkan keys and sk_yn_kigou_func in symbol mode call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_convert_key(void) {
    if (sk_yn_check() == 1 && lpSKey->symbolMode == 0) {
        sk_speaking();
        request_bank12_sound_by_event(1);
    } else {
        cmd_henkan();
        lpSKey->candCount = get_kouho_suu();
        load_first_page_of_choices();
        request_bank12_sound_by_event(0);
    }
}

/* Settles the chosen symbol (the clause) into the typed text: inserts it at the cursor, moves the cursor on and clears
   the kana and the converting mark. Does nothing without a clause or a conversion. sk_yn_kigou_func calls it on a
   symbol board.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void kbd_yn_kigou_kakutei(void) {
    int r;

    if (lpSKey->clause[0] != 0 && lpSKey->converting != 0) {
        r = kbd_insert(lpSKey->text, lpSKey->clause, lpSKey->textPos, lpSKey->maxLen);
        lpSKey->textPos = lpSKey->textPos + r;
        memset(lpSKey->kana, 0, sizeof(lpSKey->kana));
        lpSKey->converting = 0;
        lpSKey->offGrid = 0;
        lpSKey->kanaPos = 0;
    }
}

/* kata_kouho_set: kata stands for katakana, kouho for candidate.
   Puts the engine's cursor back on the candidate the clause had. It runs after every change to the clause (conversion
   start, back to hiragana, clause move): it asks the engine for the clause in katakana (apiask_37_FirstHenkanToKata),
   then steps through the candidates until the clause's old text comes up again, the list ends, or it comes round to the
   start (at most CAND_STEP_LIMIT, 256, steps). It overwrites the clause and candValue. Does nothing on a symbol board.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void kata_kouho_set(void) {
    char typed[sizeof(lpSKey->clause)];
    char converted[sizeof(lpSKey->clause)];
    s32 i;

    if (lpSKey->symbolMode != 0) {
        return;
    }
    /* Note the clause's text, go to katakana and take the first candidate. */
    strcpy(typed, lpSKey->clause);
    apiask_37_FirstHenkanToKata(lpSKey->clause, lpSKey->clauseAfter);
    lpSKey->candValue = apiask_21_NextKouho(lpSKey->clause, lpSKey->clauseAfter);
    strcpy(converted, lpSKey->clause);
    if (strcmp(lpSKey->clause, typed) != 0 && lpSKey->candValue != 0) {
        /* Step on until the old text, the list's end, or back to the first. */
        for (i = 0; i < CAND_STEP_LIMIT; i++) {
            lpSKey->candValue = apiask_21_NextKouho(lpSKey->clause, lpSKey->clauseAfter);
            if (strcmp(lpSKey->clause, typed) == 0) {
                break;
            }
            if (lpSKey->candValue == 0) {
                break;
            }
            if (strcmp(lpSKey->clause, converted) == 0) {
                lpSKey->candValue = 0;
                break;
            }
        }
    }
}

/* Answers how many candidates the clause has, at least 1. On a symbol board it is the number of symbols
   (SYMBOLS_NAME_FIRST_INPUT or SYMBOLS_OTHER_INPUT, by the input mode). Otherwise it steps the engine through the
   candidates until the typed text comes up again (counted), the list ends, or the second candidate comes up again (the
   list came round: the count is then 1 and the engine's value 0). It leaves the engine's cursor moved and overwrites
   candValue (kata_kouho_set and the callers put the cursor back). It runs when the player converts kana to kanji,
   goes back to hiragana or moves between clauses (cmd_henkan, cmd_muhenkan, handle_convert_key, the clause moves).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 get_kouho_suu(void) {
    char typed[sizeof(lpSKey->clause)];
    char second[sizeof(lpSKey->clause)];
    char converted[sizeof(lpSKey->clause)];
    char reading[sizeof(lpSKey->clause)];
    s32 i;
    s32 count;

    /* A symbol board: the number of symbols. */
    if (lpSKey->symbolMode != 0) {
        if (lpSKey->inputMode == SK_INPUT_NAME_FIRST) {
            count = SYMBOLS_NAME_FIRST_INPUT;
        } else {
            count = SYMBOLS_OTHER_INPUT;
        }
    } else {
        /* Else count candidates: note the clause and take the next one. */
        strcpy(typed, lpSKey->clause);
        count = 0;
        lpSKey->candValue = apiask_21_NextKouho(converted, reading);
        strcpy(second, converted);
        count++;
        if (strcmp(converted, typed) != 0 && lpSKey->candValue != 0) {
            /* Step on, counting, until the typed text, the list's end, or back to the second. */
            for (i = 0; i < CAND_STEP_LIMIT; i++) {
                lpSKey->candValue = apiask_21_NextKouho(converted, reading);
                count++;
                if (strcmp(converted, typed) == 0) {
                    break;
                }
                if (lpSKey->candValue == 0) {
                    break;
                }
                if (strcmp(converted, second) == 0) {
                    count = 1;
                    lpSKey->candValue = 0;
                    break;
                }
            }
        }
    }
    if (count == 0) {
        count = 1;
    }
    return count;
}
