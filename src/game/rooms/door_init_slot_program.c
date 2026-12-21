/* BOTH GAMES | game > rooms > door_init_slot_program.c */
/* Rooms. */

#include "common.h"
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

/* An enemy set's work on its way between rooms. */
s8 Enemy_PickRoutePoint(f32 *pos, s8 to, s8 from);

/* The room's animated textures and such (D_00470090). */
extern u8 D_00470090[0x6D40];
extern u8 *D_006ED840[];        /* the switch animations */
extern u8 D_006ED780[][2];
void *Zone_FindDoor(u8 id);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, Mat44 *m);

/* Samples an enemy set's arrival point, sends packet 0x3A to other players, and refreshes its active enemy.
   Both games. */

/* Chooses a room door slot's program sequence from its door zone, binds its pose, and primes step 1.
   Both games. */
void start_door_slot_program_from_zone(u8 slot) {
    DoorSlotEntry *s = &((DoorSlotWork *)D_00470090)->entries[slot];
    DoorRec *z = (DoorRec *)Zone_FindDoor(slot);
    u8 model;
    u8 var;
    u8 *seq;
    u16 f;

    if (z != NULL) {
        /* @bug: leaves model and var uninitialized unless z->kind is 0 or 2, and s->prog unchanged for var 2. */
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
        switch (var) {
        case 0:
            s->prog = 0x10;
            break;
        case 1:
        case 3:
            s->prog = 0x1C;
            break;
        }
        bind_model_slot_to_external_pose_and_copy_current_pose(model, &s->pose);
        s->doorModel = model;
        s->active = 1;
        s->visible = 1;
        seq = D_006ED840[s->prog];
        s->step = 0;
        s->motion = seq[s->step];
        s->step++;
        s->model = D_006ED780[seq[s->step]][0];
        f = gRoomState[gOptionsScenario[1]][3];
        if (f & (1 << slot)) {
            s->flags9 = (seq[s->step] << 2) + 2;
        } else {
            s->flags9 = seq[s->step] << 2;
        }
    }
}
