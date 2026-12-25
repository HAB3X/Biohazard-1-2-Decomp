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

/* Room script instruction 0xEB (235): sets an event flag (the script's third number) when some player was last hit
   by a character of the kind the script names (its first number) whose record holds the script's second number in
   its fifth byte (what that byte holds is not known yet). The "last hitter" is the character that hit that player
   last. Returns 0 (the script goes on). Runs from a room's script; the flag then lets the story react to who hurt you.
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

/* Draft state: the steps are right, only the compiler's choice of working places differs; 124 four-byte words of the
   built code differ from the original. Next step to rebuild it: walk the player list and the set list with moving
   pointers. */
#ifdef NON_MATCHING
/* Room script instruction 0x169 (361), in The Hive only (scenario 28): moves the leech-man enemy set the script names
   into the room of a living player, when the world state lists that room in the area its current map mode marks
   (world state type 0x1B; what that mode is is not known yet). It does nothing when two other switched-on leech-man
   sets already stand there. Then it marks the out-of-game player whose character number is the set's number minus
   16 (status mark 0x1000; what that mark does is not known yet). Returns 0 (the script goes on).
   Runs from The Hive's room scripts: you may meet a leech man in the room you are in.
   Draft: does the same as the original, but does not rebuild it byte for byte: it builds 199 instructions where the
   original has 185, because the original keeps the player and set places in its own working slots and reads the
   player count as a number that can be below 0.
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
