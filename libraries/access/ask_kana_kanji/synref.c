/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > synref.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the dictionary's synonym references.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "common.h"

#include "access/ime_types.h"
s32 exist_synref(SYN *list, SYN *ref);
u8 *next_wd(u8 *p, u8 *end);

/* Lists the grammar classes (which part of speech each word is, and which ending it takes) of the words in a
   dictionary entry, without repeats and at most 32, noting the highest "recently used" value. dic_getsyn and
   dic_snssyn run it after a look-up. In: `p`, the entry; `list`, the list; `count`, how many it holds already;
   `longest`, the highest "recently used" value so far, updated. Out: the new count.
   Code note: `p` moves along the words while a second name, `record`, keeps the entry's start, only so the code
   rebuilds the game's exact bytes.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 set_synref(u8 *p, SYN *list, s32 count, s32 *longest) {
    SYN *base;
    u8 *end;
    u8 *record;

    record = p;
    base = list;
    end = record + ((record[0] + (record[1] << 8)) & 0xFFFF);
    p = record + record[2] + 3;
    list += count;
    /* Each word: its class, its "recently used" value, a form byte when the next byte is below 0xC (forms are 0 to
       11), then its text. */
    for (; p < end; p = next_wd(p, end)) {
        list->cls = *p++;
        if ((list->recent = *p++) > *longest) {
            *longest = list->recent;
        }
        if (*p < 0xC) {
            list->form = *p++;
        } else {
            list->form = 0;
        }
        list->x02 = 0; /* its use is not known yet */
        if (exist_synref(base, list) == 0) {
            list++;
            if (++count >= 0x20) {
                break;
            }
        }
    }
    return count;
}
