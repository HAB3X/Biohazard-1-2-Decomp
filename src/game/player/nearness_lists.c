// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > nearness_lists.c */
/* How far players, non-player characters (NPCs) and monsters are from each other, worked out anew every frame of
   play. Monsters use these lists to pick the nearest player, and the game uses them to know who can see whom.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "npc.h"
#include "model.h"
#include "relation.h"
#include "nearness_lists.h"

/* Where bone i of a model is (the place part of the bone's matrix, the 4 by 4 grid of numbers that places it). */
#define BONE_POS(m, i) (*(Vec3 *)(((SkeletonModel *)(m))->bones[i] + 0x30))

/* The point of a monster that sight lines are drawn to: one bone of its skeleton, whose number the monster keeps (in
   its field unk551), or where it stands when its model has no bones (File 2 also when it has no model). Rel_UpdateAll
   uses it; the player sees nothing of it, but monsters and partners use the answers to see each other.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the place is copied as a whole point (Vec3), not
   read through the monster's own position.

   How the games differ: File 2 first checks that the monster has a model.

   Games: Both games.
   Versions: Japanese. */
static inline void get_enemy_target(Thing *t, Vec3 *out) {
#ifdef VERSION_F2
    if (t->model == NULL) {
        *out = ((PlacedThing *)t)->pos;
        return;
    }
#endif
    if (((SkeletonModel *)t->model)->bones[0] != NULL) {
        *out = BONE_POS(t->model, t->unk551);
    } else {
        *out = ((PlacedThing *)t)->pos;
    }
}

/* Works out who is how far from whom, in which direction, and who cannot see whom. Runs once a frame during play
   (game_phase_playing.c) and once when a room finishes loading (Room_FinishLoading). Nothing is drawn; monsters
   read the results to choose whom to go after.
   Step map: 1 players from each other (offline only); 2 players from monsters; 3 NPCs from monsters; 4 players from
   NPCs. After steps 2 to 4 each one's list of the others in its room is sorted nearest first (0xFF ends a list).
   Distances are in game units; directions are game angles across the floor (Geom_HeadingTo).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Rel_UpdateAll(void) {
    s32 count[68];
    f32 rows[68][68];
    f32 cols[68][68];
    Vec3 to;
    Vec3 from;
    s32 grid;
    f32 d;
    s32 nrows;
    s32 i;
    s32 j;

    /* 1: offline, every player's distance and heading to every other player */
    if (is_session_offline() == 1) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 8; j++) {
                gCharRelations[i][j].dist = flvecCalcDistance(gPlayers[i].pos, gPlayers[j].pos);
                gCharRelations[i][j].angle = Geom_HeadingTo(gPlayers[i].pos, gPlayers[j].pos);
            }
        }
    }

    /* 2: players and the 50 monster slots; empty both lists first */
    nrows = 0;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 50; j++) {
            gEnemiesNearPlayer[i][j]  = gPlayersNearEnemy[j][i] = 0xFF;
        }
    }
    for (i = 0; i < 8; i++, nrows++) {
        count[i] = 0;
        if (gPlayers[i].active != 0) {
            from = BONE_POS(gPlayers[i].model, 11); /* lines of sight start at the player's bone 11 */
            for (j = 0; j < 50; j++) {
                /* only monsters in the same room, in play, and without flag 0x100 */
                if (gPlayers[i].room == gEnemyPool[j].room && gEnemyPool[j].active != 0 &&
                    !(gEnemyPool[j].enemyFlags & 0x100)) {
                    gEnemiesNearPlayer[nrows][count[i]] = j;
                    gPlayersNearEnemy[count[i]][nrows] = i;
                    d = gPlayerRelations[i][j].dist = flvecCalcDistance(gPlayers[i].pos, gEnemyPool[j].pos);
                    cols[count[i]][nrows] = d;
                    rows[nrows][count[i]] = d;
                    get_enemy_target(&gEnemyPool[j], &to);
                    gPlayerRelations[i][j].angle = Geom_HeadingTo((f32 *)&from, (f32 *)&to);
                    /* out of sight beyond 3000 game units, else when a wall stands between them */
                    if (!(gPlayerRelations[i][j].dist < 3000)) {
                        gPlayerRelations[i][j].hidden = 1;
                    } else {
                        gPlayerRelations[i][j].hidden =
                            Coll_IsBlockedOnGrid0((f32 *)&from, (f32 *)&to, 0x4FFFF, 0, &grid);
                    }
                    /* move the end 1 unit towards the start's height, then test the line again against walls of
                       collision kind 0x81; the answer goes in the relation's field unk7, and a computer partner will
                       not aim at an enemy when that answer is not 0 (Char_FindAimTarget) */
                    if (from.y > to.y) {
                        to.y += 1.0f;
                    } else {
                        to.y -= 1.0f;
                    }
                    gPlayerRelations[i][j].unk7 = Coll_IsLineBlocked((f32 *)&from, (f32 *)&to, 0xFF, 0x81);
                    count[i]++;
                }
            }
        }
    }
    for (i = 0; i < nrows; i++) {
        for (j = 0; j < count[i]; j++) {
            /* nearest first, both ways round */
            Rel_SortByDistance(rows[i], count[i], gEnemiesNearPlayer[i]);
            Rel_SortByDistance(cols[j], nrows, gPlayersNearEnemy[j]);
        }
    }

    /* 3: the 10 NPCs and the monsters, the same way but with no sight tests */
    nrows = 0;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 50; j++) {
            gEnemiesNearNpc[i][j]  = gNpcsNearEnemy[j][i] = 0xFF;
        }
    }
    for (i = 0; i < 10; i++, nrows++) {
        count[i] = 0;
        if (gNpcPool[i].active != 0) {
            from = BONE_POS(gNpcPool[i].model, 11);
            for (j = 0; j < 50; j++) {
                if (gNpcPool[i].room == gEnemyPool[j].room && gEnemyPool[j].active != 0 &&
                    !(gEnemyPool[j].enemyFlags & 0x100)) {
                    gEnemiesNearNpc[nrows][count[i]] = j;
                    gNpcsNearEnemy[count[i]][nrows] = i;
                    d = gNpcRelations[i][j].dist = flvecCalcDistance(gNpcPool[i].pos, gEnemyPool[j].pos);
                    cols[count[i]][nrows] = d;
                    rows[nrows][count[i]] = d;
                    get_enemy_target(&gEnemyPool[j], &to);
                    gNpcRelations[i][j].angle = Geom_HeadingTo((f32 *)&from, (f32 *)&to);
                    gNpcRelations[i][j].hidden = 0;
                    gNpcRelations[i][j].unk7 = 0;
                    count[i]++;
                }
            }
        }
    }
    for (i = 0; i < nrows; i++) {
        for (j = 0; j < count[i]; j++) {
            Rel_SortByDistance(rows[i], count[i], gEnemiesNearNpc[i]);
            Rel_SortByDistance(cols[j], nrows, gNpcsNearEnemy[j]);
        }
    }

    /* 4: players and NPCs; the direction kept is the difference of their headings (the field unk92, the turn about the
       up-down line). Unlike steps 2 and 3, a row is counted only for a player in play. */
    nrows = 0;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            gNpcsNearPlayer[i][j] = gPlayersNearNpc[j][i] = 0xFF;
        }
    }
    for (i = 0; i < 8; i++) {
        count[i] = 0;
        if (gPlayers[i].active != 0) {
            for (j = 0; j < 10; j++) {
                if (gPlayers[i].room == gNpcPool[j].room && gNpcPool[j].active != 0) {
                    gNpcsNearPlayer[nrows][count[i]] = j;
                    gPlayersNearNpc[count[i]][nrows] = i;
                    d = gPlayerNpcRelations[i][j].dist = flvecCalcDistance(gPlayers[i].pos, gNpcPool[j].pos);
                    cols[count[i]][nrows] = d;
                    rows[nrows][count[i]] = d;
                    gPlayerNpcRelations[i][j].angle = gPlayers[i].unk92 - gNpcPool[j].unk92;
                    gPlayerNpcRelations[i][j].hidden = 0;
                    count[i]++;
                }
            }
            nrows++;
        }
    }
    for (i = 0; i < nrows; i++) {
        for (j = 0; j < count[i]; j++) {
            Rel_SortByDistance(rows[i], count[i], gNpcsNearPlayer[i]);
            Rel_SortByDistance(cols[j], nrows, gPlayersNearNpc[j]);
        }
    }
}
