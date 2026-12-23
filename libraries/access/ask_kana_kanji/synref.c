/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > synref.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the dictionary's synonym references.
   Build: every finished function here compiles to the game's bytes; the draft under NON_MATCHING do not yet.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "common.h"

typedef struct SYN {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
    u16 x04;
} SYN;

s32 exist_synref(SYN *list, SYN *ref);
u8 *next_wd(u8 *p, u8 *end);

#ifdef NON_MATCHING   /* 16 places differ when lined up (72 instructions for 71). 2026-12-23: the saved registers are the
   original's now: the record pointer itself walks the entries (s5), the list parameter is the entry being filled (s4)
   and a copy of its start goes to exist_synref (s1). Left: the original steps the pointer by one after each byte and
   compares *longest with the byte just read, then reads x04 back for the store; here the two reads are folded
   (`1(s5)`, one `+ 2`) and x04 is read back before the compare; and the break has its own copy of the return value.
   Tried: the reads as separate statements, in the test, as record[0]/[1]; return instead of break; a local
   pointer in four loop forms and six declaration orders; six builds, levels 2 to 4 */
/* Collects the dictionary record's entries into the reference list, without repeats and at most 32, keeping the
   longest reading length in *longest. Returns the new count. */
s32 set_synref(u8 *record, SYN *list, s32 count, s32 *longest) {
    SYN *base = list;
    u8 *end = record + ((record[0] + (record[1] << 8)) & 0xFFFF);

    list += count;
    for (record = record + record[2] + 3; record < end; record = next_wd(record, end)) {
        list->x00 = *record++;
        list->x04 = *record++;
        if (*longest < list->x04) {
            *longest = list->x04;
        }
        if (*record < 0xC) {
            list->x01 = *record++;
        } else {
            list->x01 = 0;
        }
        list->x02 = 0;
        if (exist_synref(base, list) == 0) {
            if (++count >= 0x20) {
                break;
            }
            list++;
        }
    }
    return count;
}
#endif
