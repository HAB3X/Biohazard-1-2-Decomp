// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > combat > hit shapes > push_players_behind_wall_f2.c */
/* A wall of File 2 that pushes the players back. */

#include "common.h"
#include "push_players_behind_wall_f2.h"

/* Keeps the players behind the moving wall: who stands too far ahead in its room is put back. Online only our own.
   File 2 only. */
void push_players_behind_wall(PushingWall *wall) {
    PushedPlayer *o;
    u32 i;
    s32 room;
    u32 n;
    f32 z;
    f32 *q;
    PushedPlayer *p;

    o = wall->obj;
    if (1 == is_session_offline()) {
        room = D_003137BC[0];
        n = D_0024AFCC;
        for (i = 0; i < n; i++) {
            p = &gPlayers[i];
            q = &p->pos[2];
            z = o->pos[2] - 200.0f;
            if (z < *q && p->pos[1] < -870 && room == p->room) {
                *q = z;
                p->pushed = 1;
            }
        }
    } else {
        if ((z = o->pos[2] - 200.0f) < gPlayers[D_004912BD[0]].pos[2] && gPlayers[D_004912BD[0]].pos[1] < -870) {
            gPlayers[D_004912BD[0]].pos[2] = z;
            gPlayers[D_004912BD[0]].pushed = 1;
        }
    }
}
