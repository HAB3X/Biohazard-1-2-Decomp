/* FILE 1 ONLY | game > other characters > commands > room2_route_commands_f1.c */
/* The life states of NPC models 0xCE and 0xCB, and the steps of the room 1 and room 2 scenes.
   Games: File 1 only.
   Versions: Japanese. */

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

/* State 2 of NpcCE_Update, every frame: while the character lives it runs its room 1 or room 2 scene
   (dispatch_room_one_two_script) and its conversation turn. Hurt, it goes to state 3; dead, to state 4 with no
   health, and the other players are told.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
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

/* Phase 0 of the room 1 scene: the character stands until event flag 0x20 is set, then the scene moves on.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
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

/* Phase 2 of the room 2 scene, every frame: the character appears at the route's start facing -0x4000 (a quarter
   turn) (angles: 0x10000 is a full turn), walks to each of two points (on to the next within 50 game units), then
   turns to face 0x8000 (half a turn), plays way 0xD and, once that ends, stands.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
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

/* Saves the character's place, facing, room and phase in its saved record, so it is there again next time.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void save_actor_6d6de0_transform(Thing *t) {
    SavedRec *r = &gNpcRecords[FIELD(t, u8, 0xFB5)];

    r->pos = *(Vec3 *)&t->pos[0];
    r->yaw = t->rot[1];
    r->room = t->room;
    r->phase = FIELD(t, s32, 0x1150);
}

/* State 2 of NpcCB_Update, every frame: while the character lives it runs its Decisions, Decisions scene
   (Npc_StepRoomScriptInScenario29) and its conversation turn. Hurt, it goes to state 3; dead, to state 4 with no
   health, and the other players are told.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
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
