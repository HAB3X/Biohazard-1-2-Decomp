// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > targeting > player_choice_f2.c */
/* How File 2's enemies choose a player to go for. */

#include "common.h"
#include "player_choice_f2.h"

/* Picks a player as the target, by the order the enemy wants them in; at once when one is near who does not have status
   flag 0x800.
   File 2 only. */
void Enemy_PickBestPlayer(ActorF2 *t, s16 range) {
    s8 ok[4];
    s16 i;
    s16 j;
    DrawObjFull *player;
    f32 dist;

    for (i = 0; i < 4; i++) {
        ok[i] = 0;
    }
    if (*(s16 *)&t->padC4E[2] == 0) {
        for (i = 0; i < 4; i++) {
            ok[i] = Enemy_CanTargetPlayerF2(t, t->unkBCE[i]);
            player = &gPlayers[t->unkBCE[i]];
            if (ok[i] == 1) {
                dist = Enemy_MeasurePlayerDistance((Thing *)t, t->unkBCE[i]);
                dist -= (f32)(u32)D_0073C2D0[t->kind];
                if (!(100.0f < dist)) {
                    if (!(player->status & 0x800)) {
                        gBestTargetKind = 0;
                        gBestTargetIndex = t->unkBCE[i];
                        for (j = 0; j < 4; j++) {
                            t->unkC00[j] = 0;
                        }
                        t->unkC00[gBestTargetIndex] = 0x1FFF;
                        return;
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (ok[i] != -1) {
            switch (ok[i]) {
            case 0:
                ok[i] = Enemy_CanTargetPlayerF2(t, t->unkBCE[i]);
                if (ok[i] == -1) {
                    break;
                }
            case 1:
            default:
                player = &gPlayers[t->unkBCE[i]];
                if (range < t->unkC00[t->unkBCE[i]]) {
                    D_0024B13C = player->pos[1] - t->pos[1];
                    if (D_0024B13C < 0.0f) {
                        D_0024B13C = D_0024B13C * -1.0f;
                    }
                    if ((t->enemyFlags & 0x40) || D_0024B13C < 170.0f) {
                        gBestTargetKind = 0;
                        gBestTargetIndex = t->unkBCE[i];
                        return;
                    }
                }
                break;
            }
        }
    }
}

/* Loads the order in which the enemy wants the players, from the row of its set; from row 0 when we play alone.
   File 2 only. */
void Enemy_LoadTargetPriorities(ActorF2 *t) {
    u8 row = D_00760672[t->set].v;
    s16 i;
    s16 j;

    if (get_session_mode_byte() == 0) {
        row = 0;
    }
    switch (t->padBBC[0]) {
    case 0:
    case 4:
        for (i = 0; i < 4; i++) {
            t->unkBCE[i] = D_0073C220[0][row][i];
        }
        break;
    case 1:
        if (D_0073C248[row][0] == 4) {
            t->padBBC[0] = 2;
            for (i = 1, j = 0; i < 5; i++, j++) {
                t->unkBCE[j] = D_0073C220[1][row][i];
            }
        } else {
            for (i = 0; i < 4; i++) {
                t->unkBCE[i] = D_0073C220[1][row][i];
            }
        }
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            t->unkBCE[i] = D_0073C220[2][row][i];
        }
        break;
    }
}
