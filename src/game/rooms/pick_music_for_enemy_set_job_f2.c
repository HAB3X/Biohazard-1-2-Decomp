// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > pick_music_for_enemy_set_job_f2.c */
/* A job of File 2 that picks the music for a set of enemies. */

#include "common.h"
#include "pick_music_for_enemy_set_job_f2.h"

/* Changes the music while a set of enemies is about, and back when they are gone.
   File 2 only. */
void Job_PickMusicForEnemySet(Job *j) {
    MusicJob *w = (MusicJob *)j;
    s32 song = 0;
    switch (w->step) {
    case 0:
        w->step = 1;
        w->wait = 3;
        for (; song < 256; song++) {
            if (gEnemySets[song].type == 0x29 &&
                ((gEnemySets[song].flag == 4 && (gEnemyGroupsOn[0] & 0x10)) ||
                 (gEnemySets[song].flag == 5 && (gEnemyGroupsOn[0] & 0x20)) ||
                 (gEnemySets[song].flag == 14 && (gEnemyGroupsOn[0] & 0x4000)) ||
                 (gEnemySets[song].flag == 15 && (gEnemyGroupsOn[0] & 0x8000)) ||
                 (gEnemySets[song].flag == 12 && (gEnemyGroupsOn[0] & 0x1000)) ||
                 (gEnemySets[song].flag == 19 && (gEnemyGroupsOn[0] & 0x80000)))) {
                w->set = song;
                break;
            }
        }
        if (song == 0x100) {
            w->step = -1;
            if ((gWorldState.flagBanks[0][(u32)(j->args[3]) >> 5] & (1 << ((j->args[3]) & 0x1F)))) {
                song = j->args[1];
            } else {
                song = j->args[0];
            }
            request_stream_or_prior_transition(0, song, 0);
        }
    case 1:
        if (w->wait > 0) {
            w->wait--;
            break;
        }
        w->wait = 0;
        if (gOptionsRoom[0] == gEnemySets[w->set].room && gEnemySets[w->set].released != 0) {
            u32 row = (u32)j->args[4] >> 5;
            u32 now;
            s32 bit = j->args[4] & 0x1F;
            bit = 1 << bit;
            now = D_0048ACD0[row];
            if (!(now & bit)) {
                if (gWorldState.flagBanks[0][row] & bit) {
                    D_0048ACD0[row] |= bit;
                    configure_stream_channel_level_ramp(0, 0, 60);
                    w->wait = 70;
                } else {
                    song = j->args[2];
                    w->wait = 10;
                }
            }
        }
        if (w->wait == 0) {
            if ((gWorldState.flagBanks[0][(u32)(j->args[3]) >> 5] & (1 << ((j->args[3]) & 0x1F)))) {
                song = j->args[1];
                w->wait = 10;
            } else {
                song = j->args[0];
                w->wait = 10;
            }
        }
        if (song != 0 && song != w->last) {
            w->last = song;
            request_stream_or_prior_transition(0, song, 0);
        }
        break;
    default:
        Job_Clear(j);
        break;
    }
}
