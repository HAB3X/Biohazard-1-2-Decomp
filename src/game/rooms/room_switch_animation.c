// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > rooms > room_switch_animation.c */
/* Running a room switch (a door or lift that moves on a curve) and putting one at rest. On its own because it is
   built with another compiler build (3.0b38) than rooms_route_cursor.c, which holds the rest of the switch code.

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
#include "alpha_hunter_actions.h"
#include "crow_actions.h"
#include "game_enemies_zombie_decls.h"
#include "game_rooms_decls.h"
#include "game_types.h"
#include "sliding_model.h"
#include "enemy_set_route_work.h"
#include "room_switch.h"

/* Moves one of the room's switches (a door, a lift) a frame along its curve.

   When the game runs it: every frame, for each switch.
   In: i, the switch. Out: nothing. Its model's place is the room model's resting place, turned or moved by the
   curve's value for this frame. The curve's value goes in a straight line between two keys. Timed sounds play as the
   curve passes them. At the last key the switch stops (runStep 0) and is marked done (state 2).

   Pieces (runStep): 0 still, nothing to do; 1 starting: go back to the first key and frame, then on as 2;
   2 running. How the value moves it (moveKind): 0 turns it about the up-down line; 1 slides it sideways (its own
   left-right); 2 lifts it; 3 slides it forwards. On half-rate play (gOptions.halfRate) it moves twice a frame.

   Written this way to show what the original does; it does not rebuild it yet (NON_MATCHING: five float additions
   take their two numbers the other way round), so the game uses the original's own code.

   Games: Both games.
   Versions: Japanese. */

/* Puts switch n at rest, done, at the start of the program that its door zone picks, and ties the zone's model to it:
   the player sees the door or lift standing where that program starts. Nothing happens when the room's bit for the
   switch is clear (word 2 of the room's state) or no zone has its number.
   Runs when a room script sets a door zone's switch value (Scr_SetZoneSwitchValue).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Switch_StartFromZone(u8 n) {
    RoomSwitch *e;
    SwitchZone *z;
    u8 model;
    u8 base;
    u8 *program;
    u8 type;
    u8 dir;

    if (!(gWorldState.rooms[gOptions.room][2] & (1 << (u32)n))) {
        return;
    }
    e = SWITCH(n);
    z = Zone_FindDoor(n);
    if (z == NULL) {
        return;
    }
    /* @bug: a zone of a kind other than 0 and 2 leaves all four unset, and they are used as they are. */
    switch (z->kind) {
    case 0:
        model = z->model0;
        type = z->type0;
        dir = z->dir;
        base = D_0023A8F0[z->base0];
        break;
    case 2:
        model = z->model2;
        type = z->type2;
        dir = z->dir;
        base = D_0023A8F0[z->base2];
        break;
    }
    switch (type) {
    case 0:
        e->anim = base + (dir * 2 + 18);
        break;
    case 1:
        e->anim = 26;
        break;
    case 2:
        e->anim = 17;
        break;
    case 3:
        e->anim = 27;
        break;
    default:
        return;
    }
    bind_model_slot_to_pose(model, &e->mtx);
    e->model = model;
    e->state = 2;
    e->runStep = 0;
    program = D_006ED840[e->anim];
    e->step = 0;
    e->moveKind = program[e->step];
    e->step++;
    e->part = D_006ED780[program[e->step]][0];
    e->curve = program[e->step] * 4;
    set_door_slot_pose_from_first_key(e, program);
}
