// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > enemies > common update > enemy_pack_interest_rows_f1.c */
/* How an enemy of File 1 keeps its four highest interest scores. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "enemy_kind_handlers.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "vu0.h"
#include "gamedecl.h"
#include "char_action_steps.h"
#include "paired_grab_f1.h"
#include "enemy_pack_interest_rows_f1_decls.h"


/* Keeps the four highest player and NPC interest scores on an enemy and packs their slot and kind bits.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_PackInterestRows(Thing *t, u16 *out) {
    EnemyRankInterestView *e = (EnemyRankInterestView *)t;
    u16 score[4];
    u16 group[4];
    u16 slot[4];
    s16 i;
    s16 j;
    s16 k;

    for (i = 0; i < 4; i++) {
        score[i] = 0;
        group[i] = 0;
        slot[i] = 0;
    }
    if (e->playerSight != 0) {
        for (i = 0; i < 4; i++) {
            if (e->interest[0][i] != 0) {
                for (j = 0; j < 4; j++) {
                    if (score[j] <= e->interest[0][i]) {
                        for (k = 3; k > j; k--) {
                            score[k] = score[k - 1];
                            group[k] = group[k - 1];
                            slot[k] = slot[k - 1];
                        }
                        score[j] = e->interest[0][i];
                        group[j] = 0;
                        slot[j] = i;
                        break;
                    }
                }
            }
        }
    }
    if (e->npcSight != 0) {
        for (i = 0; i < 10; i++) {
            if (e->interest[1][i] != 0) {
                for (j = 0; j < 4; j++) {
                    if (score[j] <= e->interest[1][i]) {
                        for (k = 3; k > j; k--) {
                            score[k] = score[k - 1];
                            group[k] = group[k - 1];
                            slot[k] = slot[k - 1];
                        }
                        score[j] = e->interest[1][i];
                        group[j] = 1;
                        slot[j] = i;
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < 10; i++) {
        e->interest[0][i] = 0;
        e->interest[1][i] = 0;
    }
    for (i = 0; i < 4; i++) {
        if (score[i] != 0) {
            e->interest[group[i]][slot[i]] = (u16)(score[i] & 0xFFFF) & 0x1FF0;
            score[i] &= 0x1FF0;
            score[i] |= slot[i];
            group[i] <<= 13;
            score[i] |= group[i];
            *out = score[i];
        }
        out++;
    }
}
