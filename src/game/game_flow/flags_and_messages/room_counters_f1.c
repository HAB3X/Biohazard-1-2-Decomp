/* FILE 1 ONLY | game > game flow > flags and messages > room_counters_f1.c */
/* The per-room countdowns (gRoomCounters, frames left, 24 for each of 128 rooms). Counters 0 to 15 are tied to the
   room's switches and doors: when one runs out it restarts at 500 frames, plays the switch's animation 0x1D in the
   current room and clears the switch's bit in columns 0 and 3 of the room's flag words (door_flags.c). Counters
   16 and up just count down to 0. Only RoomCounter_Decrease is here. player_4.c calls it each frame for the
   switches that are held down and for the doors they open; player_action_one_steps.c calls it when another player sends
   counter amounts online. Why a counter restarts at 500 is not known yet.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "savedtarget.h"
#include "object.h"
#include "gamedecl.h"
#include "game_flow_flags_and_messages_decls.h"
#include "game_rooms_decls.h"
#include "flags_and_messages_f1_decls.h"

extern u8 D_004747CB[];         /* per switch (0x60 apart): set while its counter runs in the current room */
extern s16 gRoomCounters[0x80][0x18];  /* per room and counter: frames left */

/* Answers not 0 when a room's flag list (set) has one of the marks in mask on. RoomCounter_Decrease asks it.
   Code note: match: a helper rather than the test written out, so the two values are read in the original's order.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 IsFlagged(u16 set, s32 mask) {
    return set & mask;
}

/* Counts counter slot of room room down by amount. Called each frame while a switch is held down and for the doors it
   opens (player_4.c, which takes its own amount off each frame), and when another player sends counter amounts
   online. The room flag lists are described in door_flags.c. For slots 0 to 15 (one per door or switch): nothing
   happens while the room's column 5 mark is set (not known yet); while its column 2 mark is set (locked from this
   side) the counter is reset to 0; otherwise at 0 it starts again at 500, the current room plays the switch's "on"
   animation (0x1D), and the door's marks are cleared in columns 0 (locked) and 3 (in use): the door opens. The
   current room also sets the switch record's byte D_004747CB while the counter runs. Slots 16 and up count down to
   0 and stop.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void RoomCounter_Decrease(u8 room, u8 slot, s32 amount) {
    s16 *counter;
    /* Code note: match: the range test and the mask use a copy of the slot number, as in the original. */
    s32 bit = slot;
    s32 mask;

    if (bit < 0x10) {
        if (room == gOptionsScenario[1]) {
            D_004747CB[slot * 0x60] = 1;
        }
        mask = 1 << bit;
        if (IsFlagged(gWorldState.rooms[room][5], mask)) {
            return;
        }
        if (IsFlagged(gWorldState.rooms[room][2], mask)) {
            /* Code note: match: the original works the mark out again here. */
            gRoomCounters[room][slot & 0xFF] = 0;
            D_004747CB[slot * 0x60] = 0;
            return;
        }
        counter = &gRoomCounters[room][slot & 0xFF];
        *counter = *counter - amount;
        if (*counter > 0) {
            return;
        }
        *counter = 500;
        if (room == gOptionsScenario[1]) {
            D_004747CB[slot * 0x60] = 0;
            start_switch_motion_1d(slot);
        }
        FlagWord_Clear(room, slot, 0);
        FlagWord_Clear(room, slot, 3);
    } else {
        counter = &gRoomCounters[room][slot];
        *counter = *counter - amount;
        if (*counter < 0) {
            *counter = 0;
        }
    }
}
