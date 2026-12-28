/* FILE 2 ONLY | engine > starting up > result_page_layout_f2.c */
/* Where the result screen's pages put their words, and in which colour. File 2 keeps these in the main program because
   they are small; the pages themselves are in src/game/game_flow/room_change.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "result_page_layout_f2_decls.h"

/* The event list page: the place (x, y) of each of its two lines. */
s16 D_00249AA0[4] = { 184, 64, 442, 64 };

/* The players page: where the room's name goes (gPlayersListRoomX and gPlayersListRoomY). */
s16 D_00249AA8[2] = { 409, 268 };

/* The event list page: where its name goes, and the name's colour. */
s16 D_00249AAC[2] = { 96, 22 };
u32 D_00249AB0 = 0x80806080;

/* The letters of the ranks, from the lowest to S (gPlayersModePageRanks). */
char D_00249AB8[] = "FEDCBAS";

/* Two pointers to the game's state, one for each half of the result screen. */
void *D_00249AC0[1] = { gGame };
void *D_00249AC4[1] = { gGame };
