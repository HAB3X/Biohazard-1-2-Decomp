// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > other characters > npc_follow_player_f2.c */
/* How a computer-run character of File 2 follows its player. */

#include "common.h"
#include "npc_follow_player_f2.h"

/* Gives the character a way to go, from its first step, unless it is being moved by a script.
   File 2 only. */
static inline void set_way(Npc *n, s32 way) {
    if (!(((DrawObjFull *)n)->status & 0x08000000)) {
        if (n->way != way) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = way;
        n->visible = 1;
    }
}

/* Follows its player: walks when more than 100 units away, stands when nearer, and gives up beyond 300.
   File 2 only. */
/* match: Npc_GetFollowedPlayer has no prototype here: the original takes its result as a full int. */
void Npc_StepFollowPlayer(Npc *n) {
    DrawObjFull *p;
    f32 d;
    s32 i;
    NpcRecord *record = &gNpcRecords[n->slot];

    record->flags |= 1;
    n->moveFlags &= ~1;
    if (n->followWait != 0) {
        n->followWait--;
    }
    n->followDistance = 300.0f;
    if (Npc_GetFollowedPlayer(n) == 0) {
        return;
    }
    i = n->unk1022 - 1;
    p = &gPlayers[i];
    if (Npc_LetGoOfPlayerF2(n, i) == 0) {
        return;
    }
    if (func_006F9940(n, p) == 0) {
        return;
    }
    d = Char_GetDistance(n, p->pos);
    if (d > 300.0f) {
        Npc_StopFollowing(n);
        set_way(n, 0);
        n->scriptStep[3] = 0;
        n->followWait = 0;
        return;
    }
    if ((p->status & 0x02000000) && Npc_FollowThroughDoor(n) != 0) {
        return;
    }
    if (d > 100.0f) {
        set_way(n, 1);
        if (n->followWait == 0) {
            Npc_FindWayToPlayer(n, p);
        }
    } else {
        set_way(n, 0);
        n->scriptStep[3] = 0;
        n->followWait = 0;
    }
}
