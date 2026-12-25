// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > not sorted yet > room_counters_and_script_flags.c */
/* The room script (r%03d.evb) and its counters: every room's counters from the difficulty's table, a script variable
   set through the script's map, and a room model let go. The script's header is 0x20 offsets, made into addresses
   when it is loaded; entries 0x10 to 0x17 are lists of offsets ending with 0.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "script.h"
#include "game.h"
#include "gamedecl.h"
#include "room_counters_and_script_flags_decls.h"

/* One row of the difficulty's table: unk8 is the starting value of every room counter. */
typedef struct {
    u8 unk0[8];
    u16 unk8;
    u8 unkA[0x20 - 0xA];
} DiffEntry;

typedef struct {
    u8 unk0[0x2F00];
    u16 unk2F00[0x80][0x18];
} RoomTbl;
extern DiffEntry D_006E36D0[];
extern RoomTbl D_00470090;
extern s32 D_00472D00[];        /* bit flags */
extern s32 D_00472D10[];        /* a value per flag */

void initialize_128_room_shared_counter_rows(void);

/* Fills the 24 counters of each of the 128 rooms with the starting value the difficulty's row of D_006E36D0 gives.
   Script_LoadRoomScript calls it when a scenario's room scripts are set up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void initialize_128_room_shared_counter_rows(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 128; i++) {
        for (j = 23; j >= 0; j--) {
            D_00470090.unk2F00[i][j] = D_006E36D0[gGameDifficulty[0]].unk8;
        }
    }
}

/* Sets the room script variable that entry i of the script's variable map names (the map's offset is the script
   header's word at 0x8004) to v. The light puzzles (Job_RunLightPuzzle, Job_RunLightPuzzleB) use it to light and dim
   the room's lights.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void set_remapped_model_slot_style_word(u8 i, s32 v) {
    D_004709B0[(*(u8 **)(gOptions.script + 0x8004))[i]] = v;
}

/* Lets room model n follow the room again: it clears the model's bound bit and the place it was bound to, which
   bind_model_slot_to_pose set. The tasks that move room models call it when they end (ModelSlot_RaiseAlongCurve,
   ModelSlot_TurnXByCurve and others).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Model_ClearSlotFlag(u8 n) {
    D_00472D00[n >> 5] &= ~(1 << (n & 0x1F));
    D_00472D10[n] = 0;
}
