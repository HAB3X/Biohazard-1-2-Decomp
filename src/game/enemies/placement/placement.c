// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > placement > placement.c */
/* Putting enemies into a room, and running them every frame.

   Each enemy the scenario can show has a row in a table (gEnemySets, called "the room's record" in these comments): its
   type, where it stands, its health, and the numbers that shape how it behaves. When the players come into a room, an
   enemy is taken from a pool of 50 for each row that belongs there, set up from the row, and its model, textures and
   sounds are loaded. Every frame each enemy in use has its own update function run. The pool is in placement_pool.c,
   the scenario's list of rows is read in placement_enemy_list.c, and what leaving a room writes back is in
   placement_save_room.c.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "collection_f2.h"
#include "enemy_placement.h"
#include "hit_shapes.h"
#include "engine_starting_up_decls.h"
#include "session_keeping_players_in_step_decls.h"
#include "game_enemies_placement_decls.h"
#include "game_enemies_placement_file_types.h"
#include "keeping_players_in_step_decls.h"
#include "enums/enemy_type.h"
#include "enums/actor_type.h"

/* Tests bit n of a row of bits kept 32 to a word. */
#define BIT(a, n) ((a)[(u32)(n) >> 5] & (1 << ((n) & 0x1F)))

extern Thing *D_00386AD0[0x32]; /* the free ones */
extern Thing *gEnemyList; /* the list */
extern u8 D_00720030[]; /* per scenario: its enemy sets */
extern u8 D_007200B0[]; /* per scenario: the first */

extern u8 gPlayers[][CHARACTER_SIZE]; /* the players */
extern s8 gFrameStep;
extern u8 D_0023BF84[4];
extern u8 gEnemySetTimer[0x100]; /* per enemy set: a timer (0xFF: off) */

/* as in hit_shapes.h, which clashes with gamedecl.h here */
void assign_enemy_motion_banks(u8 slot, u8 type, u8 def);
void Enemy_SetUpFromSet(Thing *t, EnemySet *e);
void Enemy_LoadTargetPriorities(Thing *t);
void load_enemy_type_sounds(u8 *types);

/* NOT USED BY FILE 2: its own is in game/enemies/placement/placement_alloc_f2.c. */
/* Takes a free enemy from the pool, cleared, and adds it to the list of enemies in use. The game calls it as it creates
   a room's enemies (Placement_CreateRoomEnemies) and for scripted-scene enemies (Enemy_AllocModelNode).

   In: back, 0 to put it first in the list, anything else to put it last. Out: the enemy; NULL when all 50 are in use.
   The list: each enemy in use points to the one before and the one after it, so the game can run them in turn; the
   pool: the 50 enemy records kept ready for that.
   Name: worked out from what it does.

   How the games differ: File 2's copy is in placement_alloc_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
Thing *Enemy_Alloc(s32 back) {
    Thing *t;

    /* D_0023BDEC counts the free enemies; D_00386AD0 lists them. */
    if (D_0023BDEC == 0) {
        return NULL;
    }
    D_0023BDEC--;
    t = D_00386AD0[D_0023BDEC];
    memset(t, 0, sizeof(ActorD90));
    t->index = (u32)((u8 *)t - (u8 *)gEnemyPool) / sizeof(ActorD90);
    /* D_0023BDF0 is the last enemy of the list. */
    if (gEnemyList == NULL) {
        D_0023BDF0 = t;
        gEnemyList = t;
        t->prev = NULL;
        t->next = NULL;
    } else if (back == 0) {
        t->next = gEnemyList;
        t->prev = NULL;
        gEnemyList->prev = t;
        gEnemyList = t;
    } else {
        t->next = NULL;
        t->prev = D_0023BDF0;
        D_0023BDF0->next = t;
        D_0023BDF0 = t;
    }
    return t;
}

/* Loads what one enemy needs to be drawn: its textures, its model and its animations, each only if the enemy type has
   one.

   When the game runs it: as each enemy of a room is created (Placement_CreateRoomEnemies, both games).
   In: n, the form (which of the type's looks it wears: the row of the type's variant list, gThingKinds[type].defs);
   slot, which model slot to load into; type and def, the enemy type and variant; shared, not 0 when the model is
   shared between enemies of this type.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy_LoadAssets(u8 n, u8 slot, u8 type, u8 def,
                                                                                s32 shared) {
    ThingDef *defs = gThingKinds[type].defs;

    /* 0xFF in the variant's row: it has no textures, model or animations (unk2) of its own. */
    if (defs[n].tex != 0xFF) {
        Enemy_TexLoadHook(n, slot, type, def);
    }
    if (defs[n].model != 0xFF) {
        load_thing_slot_model(n, slot, type, def, shared);
    }
    if (defs[n].unk2 != 0xFF) {
        assign_enemy_motion_banks(slot, type, def);
    }
}

/* Returns 1 when the game is being played offline, 0 when online. The enemy list reader (Placement_LoadEnemyList) and
   the interest update (Enemy_UpdatePlayerInterest) ask it.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u8 Session_IsOfflineGame(void) {
    return is_session_offline() == 1;
}

/* NOT USED BY FILE 2: its own is in game/enemies/placement/placement_create_f2.c. */
/* Creates the enemies of the room the players have just come into.

   When the game runs it: when a room has loaded (Room_FinishLoading; not while a scripted scene is playing).
   Out: nothing; the enemies are in the list, set up and loaded.
   Name: worked out from what it does (first given by a fan's label list).

   The steps:
        1  the rows of the room's record that belong to this room: each row whose flag is set gets an enemy.
           Left out: a typewriter while mark 1 of gGame.unkC6 is set (what sets it is not known yet), and the
           caterpillar, type 0x29, the G mutant and the queen leech when their first number (params[0]) is 0xFF,
           while disabled_feature_query_zero(0x46) answers 0
        2  the rows marked "always" (enemies that follow the players from room to room): each one of the two types
           now active, whose flag is set and that is in the players' area, gets an enemy; one that is in another
           room is hidden for now
        3  the sounds for the enemy types that were created are loaded. The zombie's sound set depends on what else
           is in the room
   The tables a new enemy is given: its update function from D_006D7110 (the row D_006D7040 gives its type), the
   enemies' draw function D_00341EB0, a model slot of D_0042A2C0, and its animations from D_0048FDB0 and D_0048E620
   (the row D_0048C030 gives its type).

   How the games differ: File 2's copy is in placement_create_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Placement_CreateRoomEnemies(void) {
    Thing *t;
    u8 seen[256];
    u8 types[8];
    s32 j;
    EnemySet *e;
    s8 slot = 0;
    u8 group;
    s8 i;
    s32 n;
    s32 has;
    s8 k;
    s8 count;

    if (gGame.msgPlaying != 0) {
        return;
    }
    D_0023BF80 = 0;
    e = &gEnemySets[D_007200B0[gOptions.room]];
    n = D_00720030[gOptions.room];
    memset(seen, 0, sizeof(seen));
    group = 0;
    /* Step 1: the rows of this room. */
    for (i = 0; i < n; i++, e++) {
        e->obj = 0xFF;
        if (!BIT(gWorldState.setFlags, e->flag)) {
            continue;
        }
        if (e->type == ENEMY_TYPEWRITER && (gGame.unkC6 & 1)) {
            continue;
        }
        if (disabled_feature_query_zero(0x46) == 0) {
            if (e->type == ENEMY_CATERPILLAR && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == 0x29 && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == ENEMY_G_MUTANT && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == ENEMY_QUEEN_LEECH && e->params[0] == 0xFF) {
                continue;
            }
        }
        if (e->always != 0) {
            continue;
        }
        if ((t = Enemy_Alloc(1)) == NULL) {
            return;
        }
        /* A new enemy: its type, its update and draw functions, a model slot of its own, full colour. */
        t->active = 1;
        t->type = ACTOR_TYPE_ENEMY;
        t->kind = e->type;
        e->obj = t->index;
        t->update = D_006D7110[D_006D7040[e->type]];
        t->draw = (void (*)(Thing *))D_00341EB0;
        t->slot = slot;
        t->model = &D_0042A2C0[slot];
        slot++;
        t->color[0] = 0xFF;
        t->color[1] = 0xFF;
        t->color[2] = 0xFF;
        t->color[3] = 0xFF;
        t->unkCA0 = -1; /* two bytes set to "none" (-1, 0xFF); what they hold is not known yet */
        t->unkCA1 = 0xFF;
        Enemy_SetUpFromSet(t, e);
        Enemy_LoadTargetPriorities(t);
        t->room = gOptions.room;
        /* Zombies and the two crowd types (0x11, 0x25) each get a group number of their own (unk554: 2 and up, or 0x21
           and up when their variant's mark says so); every other type gets 0 and shares one variant per type, taken
           from the first of that type created. seen[] keeps each type's variant. */
        if (t->kind == 1 || t->kind == 0x11 || t->kind == 0x25) {
            if (test_thing_def_flag_nonzero(t) == 0) {
                t->unk554 = group + 2;
                group++;
            } else {
                t->unk554 = group + 0x21;
            }
            t->variant = read_thing_variant_signed(t);
            if (t->kind == 1) {
                seen[t->kind] = t->variant;
            }
        } else {
            t->unk554 = 0;
            if (seen[t->kind] == 0) {
                t->variant = read_thing_variant_signed(t);
                seen[t->kind] = t->variant;
            } else {
                t->variant = seen[t->kind];
            }
        }
        /* Load its model, textures, animations and data; show all its parts. */
        Enemy_LoadAssets(t->form, t->slot, t->kind, t->def,
                                                                                   BIT(D_006D6150, t->kind) != 0);
        t->model->unk1464 = NULL;
        t->model->unk1460 = NULL;
        if (Character_LoadDataBlock((Character *)t, 2, t->kind) != 0) {
            Char_DataLoadHook(t, t->slot + 4);
        }
        for (k = 0; k < t->model->nparts; k++) {
            t->parts[k] = 1;
        }
        t->unk54E = t->kind;
        t->anims = &D_0048FDB0[D_0048C030[t->kind]];
        t->motions[0] = D_0048E620[D_0048C030[t->kind]];
        t->layerCount = t->anims->per;
    }
    /* Step 2: the rows marked "always". */
    for (j = 0, e = gEnemySets; j < gGame.enemySetCount; j++, e++) {
        if (disabled_feature_query_zero(0x46) == 0) {
            if (e->type == ENEMY_CATERPILLAR && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == 0x29 && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == ENEMY_G_MUTANT && e->params[0] == 0xFF) {
                continue;
            }
            if (e->type == ENEMY_QUEEN_LEECH && e->params[0] == 0xFF) {
                continue;
            }
        }
        if (e->always == 0) {
            continue;
        }
        if (e->type != gWorldState.type[0] && e->type != gWorldState.type[1]) {
            continue;
        }
        e->obj = 0xFF;
        if (!BIT(gWorldState.setFlags, e->flag)) {
            continue;
        }
        if (EnemySet_IsInPlayersArea(e) == 0) {
            continue;
        }
        if ((t = Enemy_Alloc(1)) == NULL) {
            return;
        }
        t->active = 1;
        t->type = ACTOR_TYPE_ENEMY;
        t->kind = e->type;
        e->obj = t->index;
        t->update = D_006D7110[D_006D7040[e->type]];
        t->draw = (void (*)(Thing *))D_00341EB0;
        t->slot = slot;
        t->model = &D_0042A2C0[slot];
        slot++;
        t->color[0] = 0xFF;
        t->color[1] = 0xFF;
        t->color[2] = 0xFF;
        t->color[3] = 0xFF;
        t->unkCA0 = -1;
        t->unkCA1 = 0xFF;
        Enemy_SetUpFromSet(t, e);
        Enemy_LoadTargetPriorities(t);
        t->room = gOptions.room;
        if (t->kind == 1 || t->kind == 0x11 || t->kind == 0x25) {
            if (test_thing_def_flag_nonzero(t) == 0) {
                t->unk554 = group + 2;
                group++;
            } else {
                t->unk554 = group + 0x21;
            }
            t->variant = read_thing_variant_signed(t);
            if (t->kind == 1) {
                seen[t->kind] = t->variant;
            }
        } else {
            t->unk554 = 0;
            if (seen[t->kind] == 0) {
                t->variant = read_thing_variant_signed(t);
                seen[t->kind] = t->variant;
            } else {
                t->variant = seen[t->kind];
            }
        }
        if (gOptions.room == e->room) {
            e->unk6 = 1;
        } else {
            Enemy_HideAndSetResetCode(t);
        }
        Enemy_LoadAssets(t->form, t->slot, t->kind, t->def,
                                                                                   BIT(D_006D6150, t->kind) != 0);
        t->model->unk1464 = NULL;
        t->model->unk1460 = NULL;
        if (Character_LoadDataBlock((Character *)t, 2, t->kind) != 0) {
            Char_DataLoadHook(t, t->slot + 4);
        }
        for (k = 0; k < t->model->nparts; k++) {
            t->parts[k] = 1;
        }
        t->unk54E = t->kind;
        t->anims = &D_0048FDB0[D_0048C030[t->kind]];
        t->motions[0] = D_0048E620[D_0048C030[t->kind]];
        t->layerCount = t->anims->per;
    }
    /* Step 3: which sound sets to load. seen[] holds each type's variant. The zombie (type 1) takes sound set 2 when
       any type here has variant 0x59; else set 3 when any type has a variant other than 2 or 3; else set 4. Every other
       type's sound set is its variant. */
    has = 0;
    memset(types, 0, sizeof(types));
    for (j = 0; j < 256; j++) {
        switch (seen[j]) {
        case 0:
            break;
        case 2:
        case 3:
            has |= 4;
            break;
        case 0x59:
            has |= 2;
            break;
        default:
            has |= 1;
            break;
        }
    }
    for (j = 0, count = 0; j < 256; j++) {
        if (seen[j] != 0) {
            if (j == 1) {
                if (has & 2) {
                    types[count] = 2;
                } else if (has & 1) {
                    types[count] = 3;
                } else {
                    types[count] = 4;
                }
            } else {
                types[count] = seen[j];
            }
            count++;
        }
    }
    load_enemy_type_sounds(types);
}

/* NOT USED BY FILE 2: its own is in game/enemies/targeting/player_choice_f2.c. */
/* Gives an enemy the order in which it tries the four players as targets, from the target-order table D_006FB4E0.
   The game runs it as it creates each enemy of a room (Placement_CreateRoomEnemies).

   In: t, the enemy. The row is picked by the room's record of it (unk42, its row number) and by its targetChoice
   (whom it goes for: 0 players only, 1 players first, 2 partners first). A row for choice 1 that starts with 4
   (D_006FB508: the same table seen from its choice-1 part) switches the enemy to choice 2 and uses the four numbers
   after the 4. The order goes in unkBB6, its list of four.
   Name: worked out from what it does.

   How the games differ: File 2's own is not finished yet.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_LoadTargetPriorities(Thing *t) {
    u8 row = gEnemySets[t->set].unk42;
    s16 i;
    s16 j;

    switch (t->targetChoice) {
    case 0:
        for (i = 0; i < 4; i++) {
            t->unkBB6[i] = D_006FB4E0[0][row][i];
        }
        break;
    case 1:
        if (D_006FB508[row][0] == 4) {
            t->targetChoice = 2;
            for (i = 1, j = 0; i < 5; i++, j++) {
                t->unkBB6[j] = D_006FB4E0[1][row][i];
            }
        } else {
            for (i = 0; i < 4; i++) {
                t->unkBB6[i] = D_006FB4E0[1][row][i];
            }
        }
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            t->unkBB6[i] = D_006FB4E0[2][row][i];
        }
        break;
    }
}

/* Sets an enemy up from its row in the room's record.

   In: t, the enemy; e, the row. Out: nothing; the enemy has the row's health, place, heading, variant, size, target,
   and the numbers that shape its behaviour: how wide and far it sees, how fast it turns (one of eight speeds at
   random), its animation speed row and its wait row.

   When the game runs it: as each enemy of a room is created (Placement_CreateRoomEnemies).
   Name: worked out from what it does.
   At the end it is aimed at the player this console plays, in place of the target the row gave.
   Many numbers are copied from the row as they are (the unk names below); what they do is not known yet.

   How the games differ: File 2 also clears the two-byte number at 0xC52 and sets two more values.

   Games: Both games.
   Versions: Japanese. */
void Enemy_SetUpFromSet(Thing *t, EnemySet *e) {
    s16 i;

    t->set = e->index;
    t->hp = e->hp;
    t->maxHp = e->maxHp;
    t->posture = e->posture;
    t->unkB9E = e->unk21;
    t->pos[0] = e->pos[0];
    t->pos[1] = e->pos[1];
    t->pos[2] = e->pos[2];
    t->rot[0] = e->rot[0];
    t->rot[1] = e->rot[1];
    t->rot[2] = 0;
    t->shadow = 1;
    t->gravity = 0;
    t->def = e->variant;
    t->group = e->flag;
    t->unk1DC = t->unkAEC;
    t->form = 0;
    t->unkBA7 = e->unk29;
    t->unkC2B = e->hiddenStep;
    t->scripted = e->scripted;
    t->unkB9D = e->unk3A;
    t->always = e->always;
    t->unkBAA = e->groupNumber;
    for (i = 0; i < 10; i++) {
        t->params[i] = e->params[i];
    }
    /* Its target as the row remembers it: a player, or (bit 0x80) a partner. */
    t->targetIndex = e->target & 0xF;
    if (e->target & 0x80) {
        t->targetIsNpc = 1;
        t->target = gNpcPool[t->targetIndex % 10];
    } else {
        t->targetIsNpc = 0;
        t->target = gPlayers[t->targetIndex & 3];
    }
    t->unkBA6 = 0;
    t->knockDown = 0;
#ifdef VERSION_F2
    *(s16 *)((u8 *)t + 0xC52) = 0;   /* File 2 also clears the two-byte number at 0xC52 */
    t->f2_unkBF0 = 1.0f;
#endif
    t->weight = Actor_GetPushWeight(t);
    /* Its size: the type's own, unless the row gives a percentage for a direction. */
    t->scale[0] = t->scale[1] = t->scale[2] = gThingKinds[t->kind].defs[t->def].scale;
    if (e->scale[0] != 0) {
        t->scale[0] = e->scale[0] / 100.0f;
    }
    if (e->scale[1] != 0) {
        t->scale[1] = e->scale[1] / 100.0f;
    }
    if (e->scale[2] != 0) {
        t->scale[2] = e->scale[2] / 100.0f;
    }
    t->unk4 = e->unk46;
    t->unk5 = e->unk47;
    t->unkB9F = 0;
    t->speedRow = e->speedRow;
    t->waitRow = e->waitRow;
    t->unkC87 = e->unk51;
    t->unkC88 = e->unk52;
    /* What it can see, and how fast it turns. */
    t->sightAngle = gEnemySightAngles[e->sightAngleRow];
    t->unkC90 = gEnemySecondaryAngles[e->unk4D];
    t->sightRange = gEnemySightRanges[e->sightRangeRow];
    t->unkBD0 = gEnemySightRanges[e->unk4B];
    t->unkC89 = e->unk48;
    t->unkC8A = e->unk49;
    t->turnSpeed = gEnemyTurnSpeeds[e->turnRow][random_number(0) & 7];
    t->turnSpeed2 = gEnemyRouteTurnSpeeds[e->turnRow][random_number(0) & 7];
#ifdef VERSION_F2
    t->f2_unkC28[0x14] = 1;   /* File 2 sets the byte at 0xC3C here instead of clearing unkC21 */
    t->unkC20 = 1;
#else
    t->unkC20 = 1;
    t->unkC21 = 0;
#endif
    t->unkC22 = 0;
    t->unkC23 = 0;
    t->unkC24 = D_006F7AE0[t->kind];
    t->unkC27 = e->unk55;
    t->unkC28 = e->unk56;
    t->unkC2A = e->unk4E;
    t->unkC85 = e->unk4F;
    t->unkC84 = 3;
    t->targetChoice = e->targetChoice;
    t->target = gPlayers[gGame.playerNo]; /* it starts out aimed at the player this machine plays */
}

/* Whether row i's timer counts down: always in File 1; in File 2 not for a row whose respawn setting is 2. */
#ifdef VERSION_F2
#define SET_TIMER_MAY_RUN(i) (gEnemySets[i].respawn != 2)
#else
#define SET_TIMER_MAY_RUN(i) 1
#endif

#pragma push
#pragma opt_dead_assignments off /* match: see the code note below */

/* Runs every enemy in the room for one frame.

   When the game runs it: once a frame during play; the player sees every enemy move and act.
   Out: nothing. Before the enemies: the frame step is set (2 when the game runs at 30 frames a second, as normal
   play does, else 1); every five seconds of game time each row's timer (if running) goes down by one, and a timer
   that reaches 0 sends event 0x49 for its row. Then each enemy in use has its update function run and its place and
   turn worked out for drawing.
   Code note (match): the pool pointer steps along with the row counter though nothing reads it there; the compiler
   setting above the function (opt_dead_assignments off) keeps that step in the code, as the original has it.
   Name: worked out from what it does.
   How the games differ: File 1 first calls two empty hooks. File 2 leaves the timers of rows whose respawn setting is
   2 alone, clears each enemy's flag 0x4000 before its update, and ends with Enemy_MarkBeatenSets.
   Games: Both games.
   Versions: Japanese. */
void Enemy_UpdateAll(void) {
    Thing *pool;
    Thing *t;
    u8 tick = 0; /* 1 on the frame the five-second count runs out */
    s16 i;

#ifndef VERSION_F2
    Enemy_UnusedFrameHookOne();
    Enemy_UnusedFrameHookTwo();
#endif
    if (gOptions.halfRate != 0) {
        gFrameStep = 2;
    } else {
        gFrameStep = 1;
    }
    for (i = 0; i < 4; i++) {
        D_0023BF84[i] = 0;
    }
    pool = gEnemyPool;
    /* Count seconds of game time; every fifth one is a tick for the rows' timers. */
    if (gGame.timeS != D_0023BD80) {
        D_0023BD80 = gGame.timeS;
        if (--D_0023A434 <= 0) {
            tick = 1;
            D_0023A434 = 5;
        }
    }
    /* On a tick, each running row timer (0xFF is off) goes down; at 0 it stops and sends event 0x49. */
    if (pool != NULL) {
        for (i = 0; i < 256; i++, pool++) {
            u8 *c = &gEnemySetTimer[i];
            if (*c != 0xFF && SET_TIMER_MAY_RUN(i) && tick) {
                if (--(*c) <= 0) {
                    *c = 0xFF;
                    EnemySet_SendEvent49(&gEnemySets[i]);
                }
            }
        }
    }
    /* Every enemy in use: run its own update, then work out its matrix and the centre of its hit sphere. */
    for (t = gEnemyList; t != NULL; t = t->next) {
        if (t->active != 0) {
            gEnemySets[t->set].dead &= ~0x10;
#ifdef VERSION_F2
            t->enemyFlags &= ~0x4000;
#endif
            ((void (*)(Thing *))t->update)(t);
            if (!(t->enemyFlags & 4)) {
                Char_UpdateMatrix((Character *)t);
            }
            /* Once (unkC8B marks it done): work out the centre of its turning sphere (the ball round it the game turns
               it about). */
            if (t->unkC8B == 0) {
                t->unkC8B = 1;
                Character_TurnSphereCentre((Character *)t);
            }
        }
        t->unkC98 = 0;
    }
#ifdef VERSION_F2
    Enemy_MarkBeatenSets();
#endif
}
#pragma pop

/* A flag each type of enemy starts with (Enemy_SetUpFromSet). */
u8 D_006F7AE0[64] = {
    0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 8, 8, 0, 0, 0, 0, 0, 8, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

#ifndef VERSION_F2
/* The enemy types whose models are shared, one bit each.
   Games: File 1 only.
   Versions: Japanese. */
s32 D_006D6150[2] = { 0x08400002, 0xA00 };
#endif
