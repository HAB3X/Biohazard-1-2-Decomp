/* BOTH GAMES | game > enemies > placement > placement_enemy_list.c */
/* Reading the scenario's list of enemies from the disc into the room's record (gEnemySets).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "gamedecl.h"
#include "collection_f2.h"
#include "engine_starting_up_decls.h"
#include "game_enemies_placement_decls.h"
#include "actor_steps_f2.h"

/* The list's file name: one file for offline play, one for online play; %03d is the scenario's number. */
char D_0070BFB0[] = "data/rom/scene/em_set/sgl_e%03d.emd";
char D_0070BFE0[] = "data/rom/scene/em_set/e%03d.emd";

/* One enemy as the list file holds it (0x60 bytes). The names with numbers are values whose use is not known yet. */
typedef struct {
    u8 unk0[2];
    u8 type;            /* 0x02: 0xFF ends the file */
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    s32 unk8;
    s32 unkC;
    s32 pos[3];         /* 0x10 */
    u8 room;            /* 0x1C */
    u8 unk1D;
    u8 variant;         /* 0x1E */
    u8 unk1F;
    u8 unk20;
    s8 unk21;
    u8 unk22;
    u8 unk23;
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27[10];       /* 0x27 */
    u8 unk31;
    u8 unk32;
    u8 hpIndex;         /* 0x33 */
    u8 unk34[6];        /* 0x34 */
    u8 unk3A;
    u8 unk3B[6];        /* 0x3B */
    u8 unk41;
    u8 unk42;
    u8 unk43;
    u8 unk44;
    u8 unk45[3];        /* 0x45 */
    u8 unk48;
    u8 difficulties;    /* 0x49: a bit per difficulty */
    u8 unk4A;
    u8 unk4B;
    u8 unk4C[0x60 - 0x4C];
} EnemyEnemyRec;             /* 0x60 */

/* One row of the room's record as this file fills it in. It is the same record as EnemySet in enemy.h, written out
   again here with older names. */
typedef struct {
    s8 index;           /* 0x00 */
    u8 unk1;
    u8 type;            /* 0x02 */
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    s32 unk8;
    s32 unkC;
    f32 pos[3];         /* 0x10 */
    s16 hp;             /* 0x1C */
    s16 hpMax;          /* 0x1E */
    u8 unk20;
    u8 unk21;
    u8 room;            /* 0x22 */
    u8 unk23[3];
    u8 unk26;           /* 0x26 */
    s8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F[10];       /* 0x2F */
    s8 unk39;
    s8 unk3A;
    u8 unk3B;
    s16 unk3C;          /* 0x3C */
    u8 unk3E[2];
    s8 unk40;           /* 0x40 */
    u8 unk41;
    s8 unk42;           /* 0x42 */
    u8 unk43;
    u8 unk44;
    s8 unk45;
    u8 unk46;
    u8 unk47;
    u8 unk48[6];        /* 0x48 */
    u8 unk4E[6];        /* 0x4E */
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57[3];        /* 0x57 */
    u8 unk5A;
    u8 unk5B;
    u8 unk5C;
    u8 unk5D;
    u8 unk5E[2];
} EnemySlot;            /* 0x60 */

extern u8 gEnemySetTimer[0x100]; /* one timer per row: 0xFF is "off" */
extern s8 D_007200B0[0x80];         /* each room's first slot */
extern s8 D_00720030[0x80];         /* each room's number of slots */

void Enemy_FindRouteIndex(EnemySlot *s);
s8 *EnemySet_FindRouteList(EnemySlot *s);
s8 Route_FindRoom(s8 room, s8 *list);

#ifdef NON_MATCHING /* 363 instructions against 369, 204 differ: the record pointer is in s0 (s5 in the original), the
                       other locals are in shifted registers and the stores are in another order */
/* Loads the scenario's list of enemies and fills the room's record from it.

   When the game runs it: when a scenario starts (Scenario_LoadAllResources, Scenario_LoadData).
   Name: worked out from what it does (first given by a fan's label list).
   Code note: this C does what the original does, but does not yet rebuild the same machine code (the line above
   counts the differences), so the build uses the original's code here.
   Out: nothing; gEnemySets holds one row for each enemy that takes part, and two tables say where each room's rows
   start (D_007200B0) and how many each room has (D_00720030).

   Which enemies take part: the file holds several variants of the placement; one is picked at random (offline: by the
   difficulty). Of that variant, only the enemies marked for the current difficulty are taken. Each row gets the enemy's
   type, place, room and behaviour numbers from the file, its health from a table by type and difficulty (one table
   offline, one online), and one of eight target orders in turn.

   Not matched yet (see the note above).

   Games: Both games.
   Versions: Japanese. */
void Placement_LoadEnemyList(void) {
    char name[256];
    EnemyEnemyRec *r;
    EnemySlot *s;
    s16 i;
    s16 n;
    s8 count;
    u16 room;
    u16 slot8;
    u16 variant;
    u8 diff;
    s16 hp;

    /* Start clean: every row empty, every row's timer off. */
    memset(gEnemySets, 0, 0x100 * sizeof(EnemySet));
    for (i = 0; i < 256; i++) {
        gEnemySetTimer[i] = 0xFF;
    }
    r = (EnemyEnemyRec *)gOptions.workMemory;
    for (i = 0; i < 256; i++) {
        name[i] = 0;
    }
    /* Read the file into the work memory. */
    if (is_session_offline() == 1) {
        sprintf(name, D_0070BFB0, gOptions.scenario);
    } else {
        sprintf(name, D_0070BFE0, gOptions.scenario);
    }
    /* gfx_decode_image_dispatch loads a file from the disc into memory (0x10001: how to load it; the name is old and
       says images, but it loads any file); 0 is a failure. */
    if (gfx_decode_image_dispatch(name, r, 0x10001, 0) == 0) {
        return;
    }
    diff = 1 << gGameDifficulty[0];
    r = (EnemyEnemyRec *)((s32 *)r + *(s32 *)r / 4);
    for (i = 0; i < 128; i++) {
        D_007200B0[i] = 0;
        D_00720030[i] = 0;
    }
    n = 0;
    count = 0;
    room = 0xFF;
    /* Pick the variant of the placement, and the first of the eight target orders. */
    slot8 = random_number(0) & 7;
    variant = random_number(2) & 3;
    if (is_session_offline() == 1) {
        variant = gGameDifficulty[0] & 3;
    }
    while (r->type != 0xFF) {
        if (r->variant != variant) {
            r++;
            continue;
        }
        if (!(r->difficulties & diff)) {
            r++;
            continue;
        }
        s = (EnemySlot *)&gEnemySets[n];
        s->index = count;
        s->unk27 = count;
        s->type = r->type;
        ((s32 *)s->pos)[0] = (s32)(f32)r->pos[0];
        ((s32 *)s->pos)[1] = (s32)(f32)r->pos[1];
        ((s32 *)s->pos)[2] = (s32)(f32)r->pos[2];
        /* The file's numbers go to the row as they are; most are unk names, values whose use is not known yet (enemy.h
           names the ones that are known). */
        s->unk8 = r->unk8;
        s->unkC = r->unkC;
        s->unk3 = r->unk3;
        s->unk4 = r->unk22;
        s->unk5 = r->unk4;
        s->room = r->room;
        s->unk29 = r->unk1F;
        s->unk2A = r->unk20;
        s->unk2B = r->unk5;
        s->unk3A = r->unk21;
        s->unk2D = r->unk23;
        s->unk41 = r->unk24;
        s->unk43 = r->unk25;
        s->unk44 = r->unk26;
        s->unk45 = 0;
        for (i = 0; i < 10; i++) {
            s->unk2F[i] = r->unk27[i];
        }
        /* Its health: from the table for its type and the difficulty; a health index of 8 or more is "cannot be killed"
           (0x7FFF). */
        hp = 0x7FFF;
        if (r->hpIndex < 8) {
            if (Session_IsOfflineGame()) {
                hp = D_006F5EC0[s->type][gGameDifficulty[0] & 3][r->hpIndex];
            } else {
                hp = D_006F4F40[s->type][gGameDifficulty[0] & 3][r->hpIndex];
            }
            s->hp = hp;
        } else {
            s->hp = 0x7FFF;
        }
        s->hpMax = hp;
        s->unk3C = r->unk44;
        s->unk20 = r->unk3A;
        s->unk26 = r->unk1D;
        s->unk46 = r->unk31;
        s->unk47 = r->unk32;
        s->unk48[0] = r->unk34[0];
        s->unk48[1] = r->unk34[1];
        s->unk48[2] = r->unk34[2];
        s->unk48[3] = r->unk34[3];
        s->unk48[4] = r->unk34[4];
        s->unk48[5] = r->unk34[5];
        s->unk4E[0] = r->unk3B[0];
        s->unk4E[1] = r->unk3B[1];
        s->unk4E[2] = r->unk3B[2];
        s->unk4E[3] = r->unk3B[3];
        s->unk4E[4] = r->unk3B[4];
        s->unk4E[5] = r->unk3B[5];
        s->unk55 = r->unk42;
        s->unk56 = r->unk43;
        s->unk57[0] = r->unk45[0];
        s->unk57[1] = r->unk45[1];
        s->unk57[2] = r->unk45[2];
        /* Its size, in percent, for each direction (0: the type's own size): the file holds it less 49 (0x31). */
        if (s->unk57[0] != 0) {
            s->unk57[0] += 0x31;
        }
        if (s->unk57[1] != 0) {
            s->unk57[1] += 0x31;
        }
        if (s->unk57[2] != 0) {
            s->unk57[2] += 0x31;
        }
        s->unk5A = r->unk48;
        s->unk5B = r->difficulties;
        s->unk5C = D_0023AFD0[r->unk4A]; /* the file's number turned into a row number by the table D_0023AFD0 */
        s->unk5D = r->unk4B;
        /* The first enemy of a new room: note where that room's rows start. */
        if (r->room != room) {
            room = r->room;
            D_007200B0[room] = n;
        }
        s->index = n;
        if (s->unk26 != 0) { /* unk26 set: it follows the players between rooms */
            Room_RegisterActor(2, n);
        }
        n++;
        count++;
        D_00720030[room]++;
        s->unk42 = slot8;
        slot8 = (slot8 + 1) & 7;
        /* An enemy that follows the players between rooms: find where its room is on its route. */
        if (s->unk26 != 0) {
            Enemy_FindRouteIndex(s);
        }
        r++;
    }
    D_0048C01E[0] = n; /* the number of rows: gGame.enemySetCount, by its address */
    clear_scene_resource_trackers();
}
#endif

/* Finds where an enemy's own room comes in the list of rooms of its route (the rooms an enemy that follows the
   players walks through), and keeps the answer in its row (unk40, its routeNode); -1 when it has no route or the
   room is not on it. Placement_LoadEnemyList calls it for each enemy that follows the players.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy_FindRouteIndex(EnemySlot *s) {
    s8 *list;
    s8 r = -1;

    if ((list = EnemySet_FindRouteList(s)) != NULL) {
        r = Route_FindRoom(s->room, list);
        if (r < 0) {
            r = -1;
        }
    }
    s->unk40 = r;
}
