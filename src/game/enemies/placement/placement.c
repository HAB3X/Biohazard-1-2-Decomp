// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > placement > placement.c */
/* Placing the room's enemies, and running them every frame. An enemy is a thing (thing.h) from the pool gEnemyPool; its
   enemy set (gEnemySets) says where it starts and how it behaves.
   the code that spawns a room's enemies creates them when the players enter a room (assets: Enemy_LoadAssets;
   set-up: Enemy_SetUpFromSet);
   the code that updates all enemies runs them each frame. The pool is in placement_pool.c, the scenario's list of
   enemies is read in
   placement_enemy_list.c, and what leaving a room saves is in placement_save_room.c. */
/* Placing the room's enemies, and running them every frame. An enemy is a thing (thing.h) from the pool gEnemyPool; its
   enemy set (gEnemySets) says where it starts and how it behaves. */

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

#define BIT(a, n) ((a)[(u32)(n) >> 5] & (1 << ((n) & 0x1F)))

extern Thing *D_00386AD0[0x32]; /* the free ones */
extern Thing *gEnemyList; /* the list */
extern u8 D_00720030[]; /* per scenario: its enemy sets */
extern u8 D_007200B0[]; /* per scenario: the first */

extern u8 gPlayers[][VER(0x10E0, 0x1100)]; /* the players */
extern s8 gFrameStep;
extern u8 D_0023BF84[4];
extern u8 gEnemySetTimer[0x100]; /* per enemy set: a timer (0xFF: off) */

/* as in hit_shapes.h, which clashes with gamedecl.h here */
void assign_enemy_motion_banks(u8 slot, u8 type, u8 def);
void Enemy_SetUpFromSet(Thing *t, EnemySet *e);
void Enemy_LoadTargetPriorities(Thing *t);
void load_enemy_type_sounds(u8 *types);

/* NOT USED BY FILE 2: its own is in game/enemies/placement/placement_alloc_f2.c. */
/* Takes a free enemy from the pool, clears it and links it first in the list (last with back). Returns NULL when
   the pool is empty.
   File 1 only. */
Thing *Enemy_Alloc(s32 back) {
    Thing *t;

    if (D_0023BDEC == 0) {
        return NULL;
    }
    D_0023BDEC--;
    t = D_00386AD0[D_0023BDEC];
    memset(t, 0, sizeof(ActorD90));
    t->index = (u32)((u8 *)t - (u8 *)gEnemyPool) / sizeof(ActorD90);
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

/* Loads the textures, model and motions of an enemy's type for its model slot.
   Both games. */
void Enemy_LoadAssets(u8 n, u8 slot, u8 type, u8 def,
                                                                                s32 shared) {
    ThingDef *defs = gThingKinds[type].defs;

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

/* Tells whether this is an offline game (a one-line wrapper of is_session_offline).
   Both games. */
u8 Session_IsOfflineGame(void) {
    return is_session_offline() == 1;
}

/* NOT USED BY FILE 2: its own is in game/enemies/placement/placement_create_f2.c. */
/* Creates the enemies of the room the players have entered from its enemy sets, loading their assets and sounds,
   and the enemies other players' consoles have admitted.
   File 1 only. */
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
        if (test_scene_record_in_active_group(e) == 0) {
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
    /* Which types' code to load: type 1 by the others with it (2 with 0x59, 3 with other types,
       4 with only 2 or 3). */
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
/* Copies the four numbers that say which players an enemy prefers to target from the table, by its enemy set's row
   and its choice.
   File 1 only. */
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

/* Sets an enemy up from its enemy set: health, place and direction, size, target and the numbers that say how it
   behaves.
   Both games; File 2 also starts a few more fields.
   Both games. */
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
    t->sceneFlag = e->flag;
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
    *(s16 *)((u8 *)t + 0xC52) = 0;   /* File 2 also clears the half-word at 0xC52 */
    t->f2_unkBF0 = 1.0f;
#endif
    t->weight = Actor_GetPushWeight(t);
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
    t->target = gPlayers[gGame.playerNo];
}

/* Runs every enemy of the room for one frame: its step function, its move and its hit, in list order.
   Both games. */
#ifdef NON_MATCHING /* 116 instructions; File 1 has 117 (one more saved register), File 2 122 (not the first 2 calls) */
void Enemy_UpdateAll(void) {
    Thing *pool;
    Thing *t;
    s8 tick = 0;
    s16 i;

    Enemy_UnusedFrameHookOne();
    Enemy_UnusedFrameHookTwo();
    if (gOptions.halfRate != 0) {
        gFrameStep = 2;
    } else {
        gFrameStep = 1;
    }
    for (i = 0; i < 4; i++) {
        D_0023BF84[i] = 0;
    }
    pool = gEnemyPool;
    if (gGame.timeS != D_0023BD80) {
        D_0023A434--;
        D_0023BD80 = gGame.timeS;
        if (D_0023A434 <= 0) {
            tick = 1;
            D_0023A434 = 5;
        }
    }
    if (pool != NULL) {
        for (i = 0; i < 256; i++) {
            u8 *c = &gEnemySetTimer[i];

            if (*c != 0xFF && tick) {
                (*c)--;
                if (*c == 0) {
                    *c = 0xFF;
                    EnemySet_SendEvent49(&gEnemySets[i]);
                }
            }
        }
    }
    for (t = gEnemyList; t != NULL; t = t->next) {
        if (t->active != 0) {
            gEnemySets[t->set].dead &= ~0x10;
            ((void (*)(Thing *, u8))t->update)(t, t->set);
            if (!(t->enemyFlags & 4)) {
                Char_UpdateMatrix((Character *)t);
            }
            if (t->unkC8B == 0) {
                t->unkC8B = 1;
                Character_TurnSphereCentre((Character *)t);
            }
        }
        t->unkC98 = 0;
    }
}
#endif
