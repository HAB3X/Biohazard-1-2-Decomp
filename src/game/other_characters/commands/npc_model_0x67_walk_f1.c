/* FILE 1 ONLY | game > other characters > commands > npc_model_0x67_walk_f1.c */
/* A draft of Npc67_WalkToSpot (File 1), the walk phase of NPC model 0x67's room script (npc_models_0x65_0x67.c). It
   is under NON_MATCHING with the line on what differs; the original assembly still builds.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "savedtarget.h"
#include "object.h"
#include "gamedecl.h"
#include "npc_script_f1.h"
#include "game_other_characters_commands_types.h"
#include "game_types.h"

/* A non-player character walking a fixed route, as its route task sees it. */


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

extern RouteSpot D_006FD8E0;    /* the fixed scenario position it walks to */
void Npc67_AdvancePhase(Npc *n);
/* File 1: phase 1 of NPC model 0x67's room 0x16 scene (room 22; which person model 0x67 is is not known yet), every
   frame: the character walks (way 1) to a set place (8482, 310, 7535 in game units: across, height, along; D_006FD8E0).
   Within 20 game units it turns to face 0x5780 (about 123 degrees; 0x10000 is a full turn; way 0xD, turn to a given
   facing, then stand), marks that a scripted move is under way (byte 0xFCC set to 1; the way sets it back to 0 when the
   turn is done) and the scene moves on to phase 2.
   Not finished: a first draft that does not rebuild the original yet (one instruction too many: the original keeps the
   character in one of the processor's registers across the way change), so the game uses the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING
void Npc67_WalkToSpot(RouteNpc *n) {
    RouteSpot goal = D_006FD8E0;

    n->target[0] = goal.v[0];
    n->target[1] = goal.v[1];
    n->target[2] = goal.v[2];
    Npc_WalkTo((Npc *)n, goal.v);
    ROUTE_SET_MOTION(n, 1);
    if (!(20.0f <= Char_GetDistance((Character *)n, n->target))) {
        n->unkFF4 = 0x5780;
        n->unkFCC = 1;
        ROUTE_SET_MOTION(n, 0xD);
        Npc67_AdvancePhase((Npc *)n);
    }
}
#endif
