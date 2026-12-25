/* FILE 1 ONLY | game > player > commands > commands_f1.c */
/* File 1's walk of an NPC (one of the room's other people) along its route and on into the next room.

   Games: File 1 only.
   Versions: Japanese. */

#include "actor.h"

#include "object.h"
#include "actor_step.h"
#include "npc_script_f1.h"
#include "caterpillar_init_f1.h"
#include "game_player_commands_decls.h"
#include "tentacle_tip.h"
#include "commands_f1_decls.h"


/* Sets the way an NPC moves (unless a status bit forbids it) and shows it. */
#define SET_WAY(n, w)                                                                                                  \
    if (!((n)->status & 0x80000)) {                                                                                    \
        if ((n)->way != (w)) {                                                                                      \
            (n)->act[0] = 0;                                                                                           \
            (n)->act[1] = 0;                                                                                           \
            (n)->act[2] = 0;                                                                                           \
            (n)->act[3] = 0;                                                                                           \
            (n)->wayStep[0] = 0; \
        }                                                                                                              \
        (n)->way = (w);                                                                                             \
        (n)->visible = 1;                                                                                              \
    }

void Npc_WalkRouteToNextRoom(Npc *n);
/* Walks an NPC to the end of its route and on through the link to the next room; you see a survivor walk off and
   leave.
   When the game runs it: once a frame while the NPC follows this command (the NPC kinds' own step tables).
   In: n, the NPC. Out: nothing. Pieces, by scriptStep[0]:
     0  find where the route ends (Char_FindPosePlace, for the NPC's link number, unk1154); from link 16 (0x10) on,
        head for the player it follows instead
     1  held in a pair: stop (back to state 2, its alive state). Else walk there (way 1, walking), telling the
        others when the way changes; far from the player it first calls func_00347240 with 160 game units and the
        place and heading it walks to (assembly, not yet in C)
     2  near the end (30 game units) or out of the player's room: take the link (read_zone_link_endpoint). Another link
        follows: go on to its room and tell the others (room message and action kind 2); none: stop (state 2)
     3  in another room: shown only when that room is ours
   Walls do not stop it and nothing can hit it on the way; status bit 0x1000000 is put on every frame (not named
   yet). Name: worked out from what it does.
   Code note: a draft: it does the same work, but 8 extra machine words come out (steps the compiler copies to a
   jump's slot stay on the other path too), so it does not rebuild the original yet.

   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* 8 extra words: instructions copied into branch delay slots are also left on the fall-through */
void Npc_WalkRouteToNextRoom(Npc *n) {
    u8 sp3F;
    u8 sp3E;
    u8 sp3D;
    s32 placeHeading;
    DrawObjFull *p;
    f32 d;

    n->status |= 0x1000000;
    n->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    n->unk31[1] = 0xFF;
    switch (n->scriptStep[0]) {
    case 0:
        *(Vec3 *)n->walkGoal = *(Vec3 *)n->pos;
        Char_FindPosePlace(n->unk1154, (Character *)n, n->walkGoal, &placeHeading);
        n->walkHeading = placeHeading;
        n->scriptStep[0]++;
        if (n->unk1154 >= 0x10) {
            p = &gPlayers[n->unk1020 - 1];
            *(Vec3 *)n->walkGoal = *(Vec3 *)p->pos;
        }
    case 1:
        if (n->status & 0x80000) {
            n->unk1020 = 0;
            Npc_QueueTransitionMessage(n, 1);
            Npc_SetAction(n, 2);
            return;
        }
        n->status &= ~0x80000;
        if (n->unk1154 < 0x10) {
            d = Char_GetDistance((Character *)n, n->walkGoal);
            p = &gPlayers[n->unk1020 - 1];
            if (!(20.0f <= d && n->room == p->room)) {
                if (n->way != 1) {
                    SET_WAY(n, 1)
                    Npc_QueueTransitionMessage(n, 1);
                }
                func_00347240(160.0f, n->walkGoal, n->walkHeading);
                n->scriptStep[0]++;
                return;
            }
            SET_WAY(n, 1)
        } else {
            p = &gPlayers[n->unk1020 - 1];
            d = Char_GetDistance((Character *)n, n->walkGoal);
            if (!(20.0f <= d && n->room == p->room)) {
                n->scriptStep[0]++;
                if (n->way != 0) {
                    SET_WAY(n, 0)
                    Npc_QueueTransitionMessage(n, 1);
                }
                return;
            }
            SET_WAY(n, 1)
        }
        break;
    case 2:
        d = Char_GetDistance((Character *)n, n->walkGoal);
        p = &gPlayers[n->unk1020 - 1];
        if (!(30.0f <= d && n->room == p->room)) {
            sp3F = 0;
            if (read_zone_link_endpoint(n->unk1154, &sp3F, &sp3E, &sp3D) == 1) {
                if (sp3F != 0) {
                    n->scriptStep[0] = 2;
                    n->unk1154 = sp3D;
                    n->room = sp3E;
                    queue_pair_actor_message(n->slot, sp3E, 4);
                    Npc_QueueTransitionMessage(n, 2);
                } else {
                    Npc_QueueTransitionMessage(n, 1);
                    Npc_SetAction(n, 2);
                }
                n->status &= ~0x1000000;
                n->status &= ~0x80000;
            }
        }
        break;
    case 3:
        if (!(n->room == gOptionsRoom[0])) {
            n->visible = 0; /* not drawn */
        } else {
            n->visible = 1; /* drawn */
        }
        break;
    }
}
#endif
