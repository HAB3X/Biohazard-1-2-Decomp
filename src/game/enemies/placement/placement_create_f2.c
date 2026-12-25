// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > placement > placement_create_f2.c */
/* Putting enemies into a room, File 2: creating the enemies of the room the players have just come into.

   Games: File 2 only.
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
#include "placement_create_f2.h"
#include "enums/enemy_type.h"
#include "enums/actor_type.h"
#include "world_state.h"

/* Returns not 0 when set flag n is set (gWorldState.setFlags: one yes/no mark per enemy set, kept by the story): the
   row with that flag takes part. Placement_CreateRoomEnemies asks it for each row.
   Name: worked out from what it does (an early name, still in lower case).

   Games: File 2 only.
   Versions: Japanese. */
static inline u32 is_set_wanted(u32 n) {
    /* Code note: the number holding the flag is read first, as the original does, so the rebuilt code is the same
       (match: the word is read into a local first). */
    u32 w = gWorldState.setFlags[n >> 5];

    return w & (1 << (n & 0x1F));
}

/* Creates the enemies of the room the players have just come into.

   When the game runs it: when a room has loaded (Placement_SetUpRoomEnemies; not while a scripted scene is playing).
   Out: nothing; the enemies are in the list, set up and loaded.
   Name: worked out from what it does (first given by a fan's label list for File 1's copy).

   The steps are those of File 1's copy in placement.c:
        1  the rows of the room's record that belong to this room: each row whose flag is set gets an enemy
        2  the rows of the types that follow the players from room to room: each gets an enemy, hidden when its row
           is for another room
        3  the sounds for the enemy types that were created are loaded (load_enemy_type_sounds)
   The tables a new enemy is given: its update function from D_006D7110 (the row D_006D7040 gives its type), a model
   slot of D_0042A2C0. unk_CA0 and unk_CA1 start at "none" (-1, 0xFF; what they hold is not known yet). Zombies and the
   two crowd types get a group number (unk554: 2 and up, or 0x21 and up when their variant's mark says so); others 0.

   How the games differ: File 2 keeps up to 8 different dog variants apart when it picks the sound sets (each gets its
   own), makes types 0xB, 0xC and 0xE (11, 12 and 14; not named yet) share one variant, and can leave the alpha hunter
   out (when disabled_feature_query_zero(0x23) answers not 0).

   Games: File 2 only.
   Versions: Japanese. */
void Placement_CreateRoomEnemies(void) {
    Thing *t;
    u8 types[8];
    u8 variants[8];
    u8 seen[256];
    s32 j;
    EnemySet *e;
    s32 n;
    s16 isNew;
    s8 i;
    s8 slot = 0;
    s16 twos;
    s32 has;
    s8 k;
    s8 count;
    u8 group;
    u8 *motions;

    if (gGame.msgPlaying != 0) {
        return;
    }
    D_0023BF80 = 0;
    e = &gEnemySets[D_007200B0[gOptions.room]];
    n = D_00720030[gOptions.room];
    memset(seen, 0, sizeof(seen));
    group = 0;
    memset(variants, 0, sizeof(variants));
    twos = 0;
    for (i = 0; i < n; i++, e++) {
        e->obj = 0xFF;
        if (!is_set_wanted(e->flag)) {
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
        if (disabled_feature_query_zero(0x23) && e->type == ENEMY_ALPHA_HUNTER) {
            continue;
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
        t->draw = (void (*)(Thing *))Actor_DrawByKind;
        t->slot = slot;
        t->model = &D_0042A2C0[slot];
        slot++;
        t->color[0] = 0xFF;
        t->color[1] = 0xFF;
        t->color[2] = 0xFF;
        t->color[3] = 0xFF;
        t->unk_CA0 = -1;
        t->unk_CA1 = 0xFF;
        Enemy_SetUpFromSet(t, e);
        Enemy_LoadTargetPriorities(t);
        t->room = gOptions.room;
        if (t->kind == ENEMY_ZOMBIE || t->kind == ENEMY_CROWD || t->kind == ENEMY_LOW_DETAIL_ZOMBIE) {
            if (test_thing_def_flag_nonzero(t) == 0) {
                t->unk554 = group + 2;
                group++;
            } else {
                t->unk554 = group + 0x21;
            }
            t->variant = read_thing_variant_signed(t);
            if (t->kind == ENEMY_ZOMBIE) {
                seen[t->kind] = t->variant;
            }
        } else {
            t->unk554 = 0;
            if (t->kind == 0xB || t->kind == 0xC || t->kind == 0xE) {
                if (seen[0xB] == 0) {
                    t->variant = read_thing_variant_signed(t);
                    seen[0xB] = t->variant;
                } else {
                    t->variant = seen[0xB];
                }
            } else if (t->kind == ENEMY_DOG) {
                isNew = 1;
                seen[ENEMY_DOG] = 1;
                t->variant = read_thing_variant_signed(t);
                for (k = 0; k < twos; k++) {
                    if (t->variant == variants[k]) {
                        t->variant = variants[k];
                        isNew = 0;
                    }
                }
                if (isNew) {
                    variants[twos] = t->variant;
                    twos++;
                }
            } else if (seen[t->kind] == 0) {
                t->variant = read_thing_variant_signed(t);
                seen[t->kind] = t->variant;
            } else {
                t->variant = seen[t->kind];
            }
        }
        Enemy_LoadAssets(t->form, t->slot, t->kind, t->def, (u8)Enemy_IsTypeAllowed(t->kind));
        t->model->unk1464 = NULL;
        t->model->unk1460 = NULL;
        if (Character_LoadDataBlock((Character *)t, 2, t->kind) != 0) {
            Char_DataLoadHook(t, t->slot + 4);
        }
        for (k = 0; k < t->model->nparts; k++) {
            t->parts[k] = 1;
        }
        t->unk54E = t->kind;
        if (D_0048C030[t->kind] != 0xFF) {
            t->anims = &D_0048FDB0[D_0048C030[t->kind]];
            t->layerCount = t->anims->per;
            motions = D_0048E620[D_0048C030[t->kind]];
            if (motions[1] != 0) {
                t->motions[0] = motions;
            } else {
                t->motions[0] = NULL;
            }
        } else {
            t->anims = NULL;
            t->motions[0] = NULL;
        }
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
        /* Only the types now following the players (D_490C10: File 2's three, where File 1 has two in gWorldState). */
        if (e->type != D_490C10[0] && e->type != D_490C10[1] && e->type != D_490C10[2]) {
            continue;
        }
        e->obj = 0xFF;
        if (!is_set_wanted(e->flag)) {
            continue;
        }
        if (Actor_InViewRoomGroup((u8 *)e) == 0) {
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
        t->draw = (void (*)(Thing *))Actor_DrawByKind;
        t->slot = slot;
        t->model = &D_0042A2C0[slot];
        slot++;
        t->color[0] = 0xFF;
        t->color[1] = 0xFF;
        t->color[2] = 0xFF;
        t->color[3] = 0xFF;
        t->unk_CA0 = -1;
        t->unk_CA1 = 0xFF;
        Enemy_SetUpFromSet(t, e);
        Enemy_LoadTargetPriorities(t);
        t->room = gOptions.room;
        if (t->kind == ENEMY_ZOMBIE || t->kind == ENEMY_CROWD || t->kind == ENEMY_LOW_DETAIL_ZOMBIE) {
            if (test_thing_def_flag_nonzero(t) == 0) {
                t->unk554 = group + 2;
                group++;
            } else {
                t->unk554 = group + 0x21;
            }
            t->variant = read_thing_variant_signed(t);
            if (t->kind == ENEMY_ZOMBIE) {
                seen[t->kind] = t->variant;
            }
        } else {
            t->unk554 = 0;
            if (t->kind == 0xB || t->kind == 0xC || t->kind == 0xE) {
                if (seen[0xB] == 0) {
                    t->variant = read_thing_variant_signed(t);
                    seen[0xB] = t->variant;
                } else {
                    t->variant = seen[0xB];
                }
            } else if (t->kind == ENEMY_DOG) {
                isNew = 1;
                seen[ENEMY_DOG] = 1;
                t->variant = read_thing_variant_signed(t);
                for (k = 0; k < twos; k++) {
                    if (t->variant == variants[k]) {
                        t->variant = variants[k];
                        isNew = 0;
                    }
                }
                if (isNew) {
                    variants[twos] = t->variant;
                    twos++;
                }
            } else if (seen[t->kind] == 0) {
                t->variant = read_thing_variant_signed(t);
                seen[t->kind] = t->variant;
            } else {
                t->variant = seen[t->kind];
            }
        }
        if (gOptions.room == e->room) {
            e->unk6 = 1;
        } else {
            Enemy_HideByType(t);
        }
        Enemy_LoadAssets(t->form, t->slot, t->kind, t->def, (u8)Enemy_IsTypeAllowed(t->kind));
        t->model->unk1464 = NULL;
        t->model->unk1460 = NULL;
        if (Character_LoadDataBlock((Character *)t, 2, t->kind) != 0) {
            Char_DataLoadHook(t, t->slot + 4);
        }
        for (k = 0; k < t->model->nparts; k++) {
            t->parts[k] = 1;
        }
        t->unk54E = t->kind;
        if (D_0048C030[t->kind] != 0xFF) {
            t->anims = &D_0048FDB0[D_0048C030[t->kind]];
            t->layerCount = t->anims->per;
            motions = D_0048E620[D_0048C030[t->kind]];
            if (motions[1] != 0) {
                t->motions[0] = motions;
            } else {
                t->motions[0] = NULL;
            }
        } else {
            t->anims = NULL;
            t->motions[0] = NULL;
        }
    }
    /* Step 3: which sound sets to load (load_enemy_type_sounds). The zombie (type 1) by the variants with it (set 2
       with 0x59, 3 with any other, 4 with only 2 or 3); the dog (type 2) one set for each variant it has; any other
       type, its variant. */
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
            if (j == ENEMY_ZOMBIE) {
                if (has & 2) {
                    types[count] = 2;
                } else if (has & 1) {
                    types[count] = 3;
                } else {
                    types[count] = 4;
                }
            } else if (j == ENEMY_DOG) {
                for (k = 0; k < 8; k++) {
                    if (variants[k] != 0) {
                        types[count] = variants[k];
                        count++;
                    }
                }
                continue;
            } else {
                types[count] = seen[j];
            }
            count++;
        }
    }
    load_enemy_type_sounds(types);
}
