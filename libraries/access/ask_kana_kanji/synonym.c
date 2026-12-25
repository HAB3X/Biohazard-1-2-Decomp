/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > synonym.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): looking a reading up in both synonym dictionaries.
   Build: every finished function here compiles to the game's bytes; the draft under NON_MATCHING do not yet.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "common.h"

#include "access/ime_types.h"

extern s32 dic_fd;              /* the dictionary file, -1 when closed */

char *strncpy(char *, const char *, u32);
int main_snssyn(u8 *key, int len, SRCH *r);
int tmp_snssyn(u8 *key, int len, SRCH *r);
s32 set_synref(u8 *record, SYN *list, s32 count, s32 *longest);
int set_entid_tab(int page, int main_off, int tmp_off, int longest);

/* Gives the larger of two numbers. dic_snssyn uses it to keep the longest match.
   Name: worked out from what it does (a small helper the compiler builds into dic_snssyn, so no symbol list has it).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static inline int larger(int a, int b) {
    return b < a ? a : b;
}

#pragma push
#pragma optimization_level 4
/* Asks the main dictionary and the short-term word list (the words the player picked lately) together whether any
   word starts with the typed kana, and reports the longest, with the grammar classes of its words. ch_check runs it
   during a conversion. In: `key`, `len`, the kana; `result`, where to put what was found. Out: 1 when a word was
   found; 0 when none; 2 when more typing is needed to decide; -3 when no dictionary is open.
   Code note: this function is built with different compiler settings (the #pragma lines), and the entry number is
   compared in an odd way, only so the code rebuilds the game's exact bytes; the game works the same.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int dic_snssyn(u8 *key, int len, SYNR *result) {
    char buf[0x50];
    SRCH found;
    SRCH temp;
    s32 longest;
    int status;
    int other;
    s32 count;

    if (dic_fd == -1) {
        return -3;
    }
    /* Step 1. Ask the main dictionary, then the short-term list. Either one needing more typing ends here. */
    strncpy(buf, (char *)key, (s16)len);
    buf[(s16)len] = 0;
    if ((status = main_snssyn((u8 *)buf, len, &found)) == 2) {
        return 2;
    }
    strncpy(buf, (char *)key, (s16)len);
    buf[(s16)len] = 0;
    other = tmp_snssyn((u8 *)buf, len, &temp);
    if (other == 2) {
        return 2;
    }
    if (status == 0 && other == 0) {
        return 0;
    }
    /* Step 2. Keep the longer of the two words, or both when they are the same length, and collect the grammar classes
       of the words kept. */
    result->x12 = 1; /* its use is not known yet */
    longest = 0;
    result->partial = larger(found.partial, temp.partial);
    if (found.len > temp.len) {
        result->len = found.len;
        result->count = set_synref(found.ent, result->syn, 0, &longest);
        temp.off = -1;
    } else if (temp.len > found.len) {
        result->len = temp.len;
        result->count = set_synref(temp.ent, result->syn, 0, &longest);
        found.off = -1;
    } else {
        result->len = found.len;
        count = set_synref(found.ent, result->syn, 0, &longest);
        result->count = set_synref(temp.ent, result->syn, count, &longest);
    }
    /* Step 3. Remember where the entries are, under one entry number (set_entid_tab); -1 when all 128 are in use
       gives 0, "none found". */
    return (result->id = set_entid_tab(found.page, found.off, temp.off, longest)) != (u64)-1;
}
#pragma pop
