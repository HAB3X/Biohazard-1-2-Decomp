/* FILE 1 ONLY | game > scripts > scripts_queue_requests_f1.c */
/* GAME.BIN (File 1 only): two room script ops that ask your own player to act out a request.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"

/* A player record (0x10E0 bytes, gPlayers) as the request ops see it: a queued request, its argument and
   parameter. */
typedef struct {
    u8 unk0[0xAD4];
    u8 request;
    u8 requestArg;
    u16 requestParam;
    u8 unkAD8[CHARACTER_SIZE - 0xAD8];
} PlayerRequest;

extern PlayerRequest gPlayers[];

/* Room script op: makes your own player play reaction args[0] (a short scripted move, such as a gesture; the list is
   D_006DDA80, and which move each number is has not been checked). It sets the player's pending reaction, with no
   extra value (0xFFFF). Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_queue_selected_actor_request(u32 *args) {
    u8 v = args[0];
    s32 n = gGamePlayerNo[0];

    gPlayers[n].request = 1;
    gPlayers[n].requestArg = v;
    gPlayers[n].requestParam = 0xFFFF;
    return 0;
}

/* Room script op: as script_op_queue_selected_actor_request above, with an extra value args[1] that the reaction
   reads (what it changes depends on the reaction). Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_queue_selected_actor_parameter(u32 *args) {
    u8 v = args[0];
    s32 n = gGamePlayerNo[0];

    gPlayers[n].request = 1;
    gPlayers[n].requestArg = v;
    gPlayers[n].requestParam = args[1];
    return 0;
}
