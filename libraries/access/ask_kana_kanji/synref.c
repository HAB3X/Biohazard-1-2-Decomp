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

#ifdef NON_MATCHING   /* 8 aligned differences in both games (16 before; nm-3, 24 Dec): only the first block's registers
   (the original reads the record's length bytes into t0 and a3, here a2 and v1). What moved it: x04 stored inside
   the test against *longest (the original compares the byte just read and reads x04 back for the store), the
   list pointer stepped before the count test (the original's break then shares the loop's return block), the end
   pointer worked out after `list += count`. No change: the length as ELEN's other spellings (six), a walking pointer
   of its own for the list (21) or for the record (40). Older notes: the saved registers are the original's; tried
   the reads as separate statements, as record[0]/[1]; return instead of break; a local pointer in four loop forms
   and six declaration orders; six builds, levels 2 to 4. */
/* Collects the dictionary record's entries into the reference list, without repeats and at most 32, keeping the
   longest reading length in *longest. Returns the new count. */
s32 set_synref(u8 *record, SYN *list, s32 count, s32 *longest) {
    SYN *base = list;
    u8 *end;

    list += count;
    end = record + ((record[0] + (record[1] << 8)) & 0xFFFF);
    for (record = record + record[2] + 3; record < end; record = next_wd(record, end)) {
        list->x00 = *record++;
        if ((list->x04 = *record++) > *longest) {
            *longest = list->x04;
        }
        if (*record < 0xC) {
            list->x01 = *record++;
        } else {
            list->x01 = 0;
        }
        list->x02 = 0;
        if (exist_synref(base, list) == 0) {
            list++;
            if (++count >= 0x20) {
                break;
            }
        }
    }
    return count;
}
#endif
