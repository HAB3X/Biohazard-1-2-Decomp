/* FILE 1 ONLY | game > other characters > commands > room2_route_commands_f1.c */
/* Command states of computer-run characters. */

#include "common.h"
#include "object.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "savedtarget.h"
#include "gamedecl.h"
#include "npc_script_f1.h"
#include "game_other_characters_commands_decls.h"
#include "game_other_characters_commands_types.h"
#include "game_types.h"
#include "world_state.h"

s32 Npc_GetLifeStatus(Npc *n);
void Npc_StepRoomScriptInScenario29(Npc *n);
s32 Npc_StepConversationTurn(Npc *n, u8 *c);
void queue_actor_message_with_zero_payload(u8 id);
void Npc_SendActionToOthers(Npc *o, u8 kind);
typedef struct {
    u8 pad[0xFB7];
    u8 held;
    s8 heldB;
    u8 pad2[0xFD2 - 0xFB9];
    u8 phase;
} CommandsScenView;
void Npc_AdvanceScriptPhase(void *t);

/* A non-player character walking a fixed route, as its route task sees it. */


typedef struct {
    RouteSpot spot[2];
} RouteWaypoints;

extern RouteWaypoints D_006FBB30;   /* the route's two waypoints */
extern RouteSpot D_006FBB48;        /* where the route starts */

/* Switches the character to motion `m` (unless its flags forbid it), restarting the motion's steps when it changes. */
#define ROUTE_SET_MOTION(n, m) \
    do { \
        if (!((n)->flags & 0x80000)) { \
            if ((n)->motion != (m)) { \
                (n)->act[0] = 0; \
                (n)->act[1] = 0; \
                (n)->act[2] = 0; \
                (n)->act[3] = 0; \
                (n)->unkFB8 = 0; \
            } \
            (n)->motion = (m); \
            (n)->visible = 1; \
        } \
    } while (0)

/* Runs the room's script while the NPC lives; when it is hurt or dead, sets its state, zeroes its health and sends
   the change.
   File 1 only. */
void classify_command_admission_or_tick_room(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        dispatch_room_one_two_script(n);
        Npc_StepConversationTurn(n, (u8 *)n + 0x10A4);
        return;
    }
    if (life == 1) {
        n->state = 3;
    } else {
        n->state = 4;
        n->hp = 0; /* no health left */
        queue_actor_message_with_zero_payload(n->slot);
    }
    Npc_SendActionToOthers(n, 0);
}

/* Phase 0 clears the actor's held action bytes (when held) and makes it visible, then both phases wait for bit 0 of
   D_0048AD94 and advance the room route script phase.
   File 1 only. */
void idle_until_global_bit_then_advance(Actor *t) {
    CommandsScenView *v = (CommandsScenView *)t;

    switch (v->phase) {
    case 0:
        if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
            if (v->held != 0) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->heldB = 0;
            }
            v->held = 0;
            t->visible = 1; /* drawn */
        }
        v->phase++;
    case 1:
        if (gWorldState.flagBanks[6][1] & 1) {
            Npc_AdvanceScriptPhase(t);
        }
        return;
    }
}

/* Runs a six-stage route: it appears at the start, walks to each of two waypoints (the next stage begins within 50
   units
   of the point), then turns, ends the walk motion and finally stands.
   File 1 only. */
void Npc_StepRoom2Route(RouteNpc *n) {
    RouteWaypoints waypoints = D_006FBB30;
    RouteSpot start = D_006FBB48;

    switch (n->stage) {
    case 0:
        ROUTE_SET_MOTION(n, 1);
        n->stage++;
        *(RouteSpot *)n->pos = start;
        n->yaw = -0x4000;
        break;
    case 1:
    case 2:
        n->target[0] = waypoints.spot[n->stage - 1].v[0];
        n->target[1] = waypoints.spot[n->stage - 1].v[1];
        n->target[2] = waypoints.spot[n->stage - 1].v[2];
        Npc_WalkTo((Npc *)n, waypoints.spot[n->stage - 1].v);
        ROUTE_SET_MOTION(n, 1);
        if (50.0f > Char_GetDistance((DrawObjFull *)n, n->target)) {
            n->stage++;
        }
        break;
    case 3:
        n->unkFF4 = 0x8000;
        n->unkFCC = 1;
        n->stage++;
        ROUTE_SET_MOTION(n, 0xD);
        break;
    case 4:
        if (n->unkFCC == 0) {
            ROUTE_SET_MOTION(n, 0);
            n->stage++;
        }
        break;
    case 5:
        break;
    }
}

/* Saves the actor's position, facing, room and phase into its slot of the saved record table.
   File 1 only. */
void save_actor_6d6de0_transform(Thing *t) {
    SavedRec *r = &gNpcRecords[FIELD(t, u8, 0xFB5)];

    r->pos = *(Vec3 *)&t->pos[0];
    r->yaw = t->rot[1];
    r->room = t->room;
    r->phase = FIELD(t, s32, 0x1150);
}

/* Runs the room script while the NPC lives; when it is hurt or dead, sets its state, zeroes its health and sends
   the change.
   File 1 only. */
void classify_command_admission_or_tick(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        Npc_StepRoomScriptInScenario29(n);
        Npc_StepConversationTurn(n, (u8 *)n + 0x10A4);
        return;
    }
    if (life == 1) {
        n->state = 3;
    } else {
        n->state = 4;
        n->hp = 0; /* no health left */
        queue_actor_message_with_zero_payload(n->slot);
    }
    Npc_SendActionToOthers(n, 0);
}
