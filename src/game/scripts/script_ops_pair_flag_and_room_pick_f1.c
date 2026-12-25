/* FILE 1 ONLY | game > scripts > script_ops_pair_flag_and_room_pick_f1.c */
/* GAME.BIN, File 1: a room script op that sets an event flag by what last hit a player, and a draft op that moves a
   leech-man enemy set to a player's room.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "savedtarget.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"
#include "collection_f2.h"
#include "game_setup.h"
#include "room_model_turn.h"
#include "game_scripts_f1_decls.h"
#include "enemy.h"
#include "world_state.h"
#include "enums/enemy_type.h"


DrawObjFull *Char_Get(s32 kind, s32 id);

/* Room script op: sets event flag args[2] when some player's last hitter is an enemy of kind args[0] whose byte 4 is
   args[1]. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_set_flag_on_actor_pair_match(s32 *args) {
    s32 flag = args[2];
    u8 a = args[0];
    u8 b = args[1];
    u32 i;
    DrawObjFull *c;

    for (i = 0; i < gCharacterCount; i++) {
        c = Char_Get(2, Char_GetHitterIndex(&gPlayers[i]));
        if (c != NULL && c->kind == a && c->unk4[0] == b) {
            EvFlag_PutAsOurs(flag, 1);
            break;
        }
    }
    return 0;
}

/* REG-ONLY, 124 words off, confidence high: asm read in full; next: use pointer walks over the player pool and the set
   records. */
#ifdef NON_MATCHING
/* Room script op, in The Hive only (scenario 0x1C): moves the leech-man enemy set the op names into the room of a
   living player (in an area its set marks), unless two such sets already stand there; then marks the out-of-game
   player whose character matches the set (flag 0x1000). Returns 0 (the script goes on).
   Draft: does the same as the original, but does not rebuild it byte for byte (match: 199 against 185 instructions;
   the original keeps the player and record pointers in saved registers and reads the player count as a signed byte).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 ScriptOp_MoveEnemySetToPlayer(u8 *op) {
    s8 count[36];
    s16 i;
    s16 j;
    u8 room = 0;
    u8 id;

    if (gOptionsScenario[0] != 0x1C) {
        return 0;
    }
    for (i = 0; i < gCharacterCount; i++) {
        DrawObjFull *p = &gPlayers[i];

        if (p->active == 0 || Char_IsOutOfGame(p, 0) != 0) {
            continue;
        }
        if (gWorldState.type[0] == 0x1B) {
            if (gWorldState.area[2][p->room] != 0) {
                room = p->room;
                break;
            }
        } else if (gWorldState.type[1] == 0x1B) {
            if (gWorldState.area[3][p->room] != 0) {
                room = p->room;
                break;
            }
        }
    }
    if (room <= 0) {
        return 0;
    }
    /* count the switched-on leech-man sets per room, leaving out this one */
    id = op[0];
    memset(count, 0, sizeof(count));
    for (j = 0; j < (u8)D_0048C01E[0]; j++) {
        EnemySet *rec = &gEnemySets[j];

        if (rec->type == ENEMY_LEECHMAN && (gWorldState.setFlags[rec->flag >> 5] & (1 << (rec->flag & 0x1F)))
            && rec->room < 0x24 && id != rec->flag) {
            count[rec->room]++;
        }
    }
    /* two there already: leave it */
    if (count[room] >= 2) {
        return 0;
    }
    for (j = 0; j < (u8)D_0048C01E[0]; j++) {
        EnemySet *rec = &gEnemySets[j];

        if (rec->flag == id && rec->type == ENEMY_LEECHMAN) {
            rec->room = room;
            rec->hiddenStep = 5;
            break;
        }
    }
    for (i = 0; i < gCharacterCount; i++) {
        DrawObjFull *p = &gPlayers[i];

        if (p->active != 0 && Char_IsOutOfGame(p, 0) != 0 && p->character == id - 0x10) {
            p->status |= 0x1000;
            return 0;
        }
    }
    return 0;
}
#endif
