/* BOTH GAMES | game > other characters > commands > npc_models_0x65_0x67.c */
/* Two people no one plays, picked out by their NPC model number (player_npc_pool.c gives each model its update
   function): model 0x67 (103; Npc67_) and model 0x65 (101; Npc65_). Who they are is not known yet. Each is run by an
   update function that switches on the NPC's state and then runs the updates every such character gets: 0 set up
   (here), 1 start (shows it), 2 its scene while it lives (Npc67_RunRoomScript, Npc65_RunScenarioScript), 3 hurt, 4 dead
   (nothing), 5 back to its saved pose, 6 end its route, 7 a turn in a conversation. The rest of the two NPCs' code is
   in npc_models_0x65_0x67_f1.c and npc_models_0x65_0x67_f2.c, because File 1 and File 2 lay the NPC out differently.
   Npc67_AdvancePhase is in npc_model_0x67_phase.c: it was built with another compiler. Npc67's scene, when it is in
   room 0x16 (room 22): wait for event flag 0x79, walk to a set place, set event flag 0x7A, then stand. Words used here
   (state, way, request, held) are explained in ../command_steps/command_steps.c.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "room.h"
#include "talkcond.h"
#include "game.h"
#include "thing.h"
#include "job.h"
#include "camera.h"
#include "zone.h"
#include "vu0.h"
#include "gamedecl.h"
#include "crow_actions.h"
#include "other_characters_commands_file_types.h"
#include "game_other_characters_commands_decls.h"

/* match: (kept this way to rebuild the original exactly) declared with no list of what it takes, so callers may hand
   it nothing, as the original's caller does (Npc67_FinishRoomScript). */
void Npc67_SaveToRecord();


extern NpcNpcRecord gNpcRecords[];


/* State 0 of Npc67_Update, once, when the character is placed: sets marks 1 and 8 on its saved record (record byte
   0x22; what they stand for is not known yet), clears its scene steps, actions and way (back to 0, standing), moves it
   on to state 1 and, unless it is held (a scripted action running), shows it.
   Name: worked out from what it does.

   How the games differ: the "held" status bit is 0x80000 in File 1 and 0x08000000 in File 2.

   Games: Both games.
   Versions: Japanese. */
void Npc67_Init(Npc *n) {
    NpcNpcRecord *r = &gNpcRecords[n->slot];

    r->flags |= 9;
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
    if (!(n->status & VER(0x80000, 0x8000000))) {
        if (n->way != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 0;
        n->visible = 1; /* drawn */
    }
}

/* State 0 of Npc65_Update, once, when the character is placed: sets marks 1 and 8 on its saved record (record byte
   0x22; what they stand for is not known yet), clears its scene steps, actions and way (back to 0, standing) and moves
   it on to state 1. Unlike Npc67_Init it does not show the character here.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Npc65_Init(Npc *n) {
    NpcNpcRecord *r = &gNpcRecords[n->slot];

    r->flags |= 9;
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
}

#ifndef VERSION_F2 /* File 2 has its own in npc_models_0x65_0x67_f2.c */
/* Phase 2 of NPC model 0x67's room 0x16 scene: once its turn has ended (the way has set scriptKind back to 0), sets
   event flag 0x7A, moves the scene on and saves where it stands to its record. It calls Npc67_SaveToRecord without
   handing over the character (see the note at its declaration); the character is still in the processor's first
   argument place from the call before.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc67_FinishRoomScript(Npc *n) {
    if (n->scriptKind == 0) {
        EvFlag_PutAsOurs(0x7A, 1);
        Npc67_AdvancePhase(n);
        Npc67_SaveToRecord();
    }
}
#endif

/* Saves the character's place, facing, room and phase in its saved record. Npc67_FinishRoomScript calls it at the end
   of the scene.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Npc67_SaveToRecord(Npc *n) {
    NpcNpcRecord *r = &gNpcRecords[n->slot];

    r->pos = *(Vec3 *)n->pos;
    r->yaw = n->rot[1];
    r->room = n->room;
    r->phase = n->phase;
}
