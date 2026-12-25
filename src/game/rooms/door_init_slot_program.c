/* BOTH GAMES | game > rooms > door_init_slot_program.c */
/* Doors that move by themselves: starting a door's animation.

   Words used here: a room has a few "door slots", one for each door that can be animated (breaking open, for example).
   A slot's "program" is a short list of numbers that says which animation the door plays and which model part it uses,
   step by step.

   The two games' code is the same.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "model.h"
#include "route_packet.h"
#include "room_model_task.h"
#include "game_flow_flags_and_messages_decls.h"

/* Tables of the door programs. */
extern u8 *D_006ED840[]; /* the programs: for each, its list of numbers */
extern u8 D_006ED780[][2]; /* for each number in a program, two bytes; the first is the model part to use */

/* Starts a door slot's program.

   What the player sees: the door begins its own animation.
   When the game runs it: when the room's doors and switches are brought up to date (Room_UpdateDoorsAndSwitches), for
   each door slot that should start moving.
   In: slot, which of the room's door slots.
   Out: nothing; the slot is set up at the first step of its program (D_006ED840, the programs, and D_006ED780, the
   model part for each number, above). If the room has no door zone with this id, nothing happens.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void start_door_slot_program_from_zone(u8 slot) {
    /* the slot's own record in the room's work area (D_00470090, the current room's data) */
    DoorSlotEntry *s = &((DoorSlotWork *)D_00470090)->entries[slot];
    /* the trigger zone that belongs to this door (zone kind 0 or 2), or nothing */
    DoorRec *z = (DoorRec *)Zone_FindDoor(slot);
    u8 model; /* which model the door uses */
    u8 var; /* which variant of door it is */
    u8 *seq; /* the program's list of numbers */
    u16 f; /* the room's fourth number in the world state: one bit for each door slot */

    if (z != NULL) {
        /* The zone says which model and variant. The two kinds of door zone keep them in different places. @bug (in the
           original game): for any other kind of zone, "model" and "var" are never given a value and hold whatever was
           in memory; and for variant 2 the program number is left as it was. Whether any room runs into this is not
           known. */
        switch (z->kind) {
        case 0:
            model = z->model0;
            var = z->var0;
            break;
        case 2:
            model = z->model2;
            var = z->var2;
            break;
        }
        /* The variant picks the program: 0x10 for variant 0, 0x1C for variants 1 and 3. */
        switch (var) {
        case 0:
            s->prog = 0x10;
            break;
        case 1:
        case 3:
            s->prog = 0x1C;
            break;
        }
        bind_model_slot_to_pose(model, &s->pose); /* the model's pose is now kept in the slot */
        s->doorModel = model;
        s->active = 1; /* the slot is in use */
        s->visible = 1; /* and is drawn */
        seq = D_006ED840[s->prog]; /* the program's list of numbers */
        /* Take the first two numbers of the program: the animation to play, then the model part to use. */
        s->step = 0;
        s->motion = seq[s->step];
        s->step++;
        s->model = D_006ED780[seq[s->step]][0];
        /* The slot's flags: the second program number times 4, plus 2 when this slot's bit is set in the room's fourth
           number (what that bit records is not known yet). */
        f = gWorldState.rooms[gOptionsScenario[1]][3];
        if (f & (1 << slot)) {
            s->flags9 = (seq[s->step] << 2) + 2;
        } else {
            s->flags9 = seq[s->step] << 2;
        }
    }
}
