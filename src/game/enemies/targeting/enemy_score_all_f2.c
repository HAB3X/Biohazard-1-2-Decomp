// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > targeting > enemy_score_all_f2.c */
/* How File 2's enemies weigh whom to go for. */

#include "common.h"
#include "enemy_score_all_f2.h"

/* Weighs players, NPCs and other enemies as targets, as its kind asks for, from where part `part` of it is; while its
   mind is made up it wants one player only.
   Runs when Enemy_UpdatePlayerInterest calls it. */
void Enemy_ScoreAll(Thing *t, f32 sightRange, s32 viewWidth, f32 senseRange, s32 part) {
    EnemyWants *w = (EnemyWants *)t;
    Mat44 m;
    Vec3 at;
    s8 i;
    s8 k;

    if (((ActorF2 *)t)->unkBB4 == 1 || viewWidth == 0) {
        return;
    }
    if (w->flags & 0x20) {
        if (--w->hold >= 0) {
            for (i = 0; i < 4; i++) {
                w->players[i] = 0;
            }
            for (i = 0; i < 10; i++) {
                w->npcs[i] = 0;
            }
            for (i = 0; i < 10; i++) {
                w->rivals[i] = 0;
            }
            w->players[w->who & 3] = 0x1FFF;
            if (--w->nearSwitchWait < 0) {
                w->nearSwitchWait = 0;
            }
            return;
        }
        w->flags &= ~0x20;
        w->hold = 0;
    }
    w->nearSwitchWait = 0;
    m = *((Mat44 **)&((PartsModel *)((ActorF2 *)t)->model)->part)[(u8)part];
    at.x = m.m[3][0];
    at.y = m.m[3][1];
    at.z = m.m[3][2];
    D_0024B160 = -1;
    D_0024B15C = 0x7FFF;
    for (i = 0; i < 3; i++) {
        for (k = 0; k < 10; k++) {
            D_0070F540[i][k] = 0;
        }
    }
    switch (w->how) {
    case 4:
        Enemy_ScoreNpcTargets((ActorF2 *)t, sightRange, viewWidth, senseRange, (f32 *)&at);
        Enemy_ScorePlayers((ActorF2 *)t, viewWidth, sightRange, (f32 *)&at, senseRange);
        Enemy_LookForRival((ActorF2 *)t, sightRange, viewWidth, senseRange, (f32 *)&at);
        break;
    case 1:
    case 2:
        Enemy_ScoreNpcTargets((ActorF2 *)t, sightRange, viewWidth, senseRange, (f32 *)&at);
    case 0:
        Enemy_ScorePlayers((ActorF2 *)t, viewWidth, sightRange, (f32 *)&at, senseRange);
        break;
    case 5:
        Enemy_ScoreNpcTargets((ActorF2 *)t, sightRange, viewWidth, senseRange, (f32 *)&at);
    case 3:
        Enemy_LookForRival((ActorF2 *)t, sightRange, viewWidth, senseRange, (f32 *)&at);
        break;
    }
}

/* Lets an enemy's interest in one player, partner or enemy fade.

   In: t, the enemy's interest numbers; dist, how far away it is, which is not used: its place holds the 2500 that is
   divided; kind picks one of eight speeds (the table D_0073C200); row and col say which number. Out: nothing; the
   interest drops by 2500 (0x9C4) divided by the speed number, plus 1, and is put back to 0 when it goes below 0 or
   reaches 8192 (0x2000).

   When the game runs it: as an enemy updates its interest, for each one it does not sense. */
void Enemy_DecayInterest(Thing *t, u32 dist, u8 kind, u8 row, u8 col) {
    ScoreTable *s = (ScoreTable *)t;

    dist = 0x9C4;
    dist /= D_0073C200[kind & 7];
    s->value[row][col] -= (s16)(dist + 1);
    if (s->value[row][col] < 0 || s->value[row][col] > 0x1FFF) {
        s->value[row][col] = 0;
    }
}
