/* BOTH GAMES | game > other characters > commands > npc_models_0x65_0x67.c */
/* Two people no one plays, picked out by their NPC model number (player_npc_pool.c gives each model its update
   function):
   model 0x67 (Npc67_) and model 0x65 (Npc65_). Who they are is not known. Each is run by an update function that
   switches on the NPC's state (n->state) and then runs the common updates:
     0 Init (here)                  4 Dead: the NPC died (does nothing)
     1 Start: shows the NPC         5 RestoreSavedPose
     2 UpdateNormal: runs its room script while it lives (Npc67_RunRoomScript, Npc65_RunScenarioScript)
     3 Hurt: looks for a change of command   6 EndRoute      7 ConversationTurn
   Both games share the functions here; the rest of the two NPCs' code is in npc_models_0x65_0x67_f1.c and
   npc_models_0x65_0x67_f2.c, because File 1 and File 2 lay out the NPC differently. Npc67_AdvancePhase (the step
   counter of the room script) is in npc_model_0x67_phase.c: it was built with another compiler. Npc67's room script,
   when the NPC is in room 0x16: wait for event flag 0x79, walk to a fixed spot, set event flag 0x7A, then stand.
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

/* Written this way so it rebuilds the original exactly; the game plays the same. match: declared without arguments, as
   the original's caller saw it. */
void Npc67_SaveToRecord();


extern NpcNpcRecord gNpcRecords[];


/* State 0 of Npc67_Update: marks the character's saved record (bits 1 and 8), clears its script steps, action and
   way, goes to state 1 and, unless it is held, shows it.
   Name: worked out from what it does.
   How the games differ: The "held" status bit is 0x80000 in File 1 and 0x8000000 in File 2.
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

/* State 0 of Npc65_Update: marks the character's saved record (bits 1 and 8), clears its script steps, action and
   way and goes to state 1.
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

/* Phase 2 of NPC model 0x67's room 0x16 scene: once its scripted request has ended, sets event flag 0x7A, moves the
   scene on and saves where it stands.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Npc67_FinishRoomScript(Npc *n) {
    if (n->scriptKind == 0) {
        EvFlag_PutAsOurs(0x7A, 1);
        Npc67_AdvancePhase(n);
        Npc67_SaveToRecord();
    }
}

/* Saves the character's place, facing, room and phase in its saved record.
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
