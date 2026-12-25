// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > targeting > player_choice_f1.c */
/* Enemies choosing a target, File 1: picking which player to go for.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "enemy_targeting_f1.h"


/* Picks the player an enemy goes for.

   When the game runs it: when an enemy looks for a target (Enemy_PickTarget).
   In: t, the enemy; range, how much interest a player must hold to be picked. Out: nothing; the answer is left in
   gBestTargetKind (0: a player) and gBestTargetIndex (which player). If nobody is picked, both stay as they were.

   How it picks, going through the four players in the enemy's own order (t->unkBB6: its target order, four player
   numbers, set at placement):
        first (only when t->unkC32 is 0; what unkC32 marks is not known yet): a player who can be targeted, is
        within 100 game units of the enemy's reach (D_006FB590, by enemy type) and does not have status mark
        0x20000000 (which state that is, not known yet). The enemy's interest in that player is
        set to the top (0x1FFF) and in everyone else to 0.
        then: the first player who can be targeted, holds more interest than "range", and is within 170 game units of
        the enemy's height (enemies with flag 0x40 skip the height test). The height gap is worked out in the shared
        number D_0023BEE8.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_PickBestPlayer(Thing *t, s16 range) {
    s8 ok[4];
    s16 i;
    s16 j;
    DrawObjFull *player;
    f32 dist;

    for (i = 0; i < 4; i++) {
        ok[i] = 0; /* 0: not asked yet; 1: can be targeted; -1: cannot */
    }
    /* First pass: someone right beside the enemy. */
    if (t->unkC32 == 0) {
        for (i = 0; i < 4; i++) {
            ok[i] = Enemy_CanTargetPlayer((DrawObjFull *)t, t->unkBB6[i]);
            player = &((DrawObjFull *)gPlayers)[t->unkBB6[i]];
            if (ok[i] == 1) {
                dist = Enemy_MeasurePlayerDistance(t, t->unkBB6[i]);
                dist -= (f32)(u32)D_006FB590[t->kind];
                if (!(100.0f < dist)) {
                    if (!(player->status & 0x20000000)) {
                        gBestTargetKind = 0;
                        gBestTargetIndex = t->unkBB6[i];
                        for (j = 0; j < 4; j++) {
                            t->interest[0][j] = 0;
                        }
                        t->interest[0][gBestTargetIndex] = 0x1FFF;
                        return;
                    }
                }
            }
        }
    }
    /* Second pass: by interest. */
    for (i = 0; i < 4; i++) {
        if (ok[i] != -1) {
            switch (ok[i]) {
            case 0:
                ok[i] = Enemy_CanTargetPlayer((DrawObjFull *)t, t->unkBB6[i]);
                if (ok[i] == -1) {
                    break;
                }
                /* No "break": straight on into the test below. */
            case 1:
            default:
                player = &((DrawObjFull *)gPlayers)[t->unkBB6[i]];
                if (range < t->interest[0][t->unkBB6[i]]) {
                    D_0023BEE8 = player->unk38[1] - t->pos[1];
                    if (D_0023BEE8 < 0.0f) {
                        D_0023BEE8 = D_0023BEE8 * -1.0f;
                    }
                    if ((t->enemyFlags & 0x40) || D_0023BEE8 < 170.0f) {
                        gBestTargetKind = 0;
                        gBestTargetIndex = t->unkBB6[i];
                        return;
                    }
                }
                break;
            }
        }
    }
}

