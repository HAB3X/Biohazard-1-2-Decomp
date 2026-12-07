#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"

/* Rebuilds the actor's target score rows from four packed rank words. */
void restore_sparse_target_score_rows_from_four_compact_rank_words_candidate(DrawObjFull *o, u16 *words) {
    s16 i;
    s16 k;
    s32 v;
    u16 w;
    u16 row;
    

    for (i = 0; i < 4; i++) {
        *(s16 *)((u8 *)o + 0xC00 + i * 2) = 0;
    }
    for (i = 0; i < 10; i++) {
        *(s16 *)((u8 *)o + 0xC14 + i * 2) = 0;
    }
    for (k = 0; k < 4; k++, words++) {
        v = *words;
        if (v != 0) {
            w = v;
            row = (u32)(u16)(w & 0xE000) >> 13;
            *(s16 *)((u8 *)o + row * 20 + (w & 0xF) * 2 + 0xC00) = w & 0x1FF0;
        }
    }
}
