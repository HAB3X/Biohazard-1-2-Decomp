/* FILE 1 ONLY | game > not sorted yet > job_claim_spot_and_queue_reaction_f1.c */
/* A job of File 1: our player claims a spot in the room, so that nobody else uses it, and bends down to what is
   there. */

#include "common.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "game.h"
#include "job.h"
#include "room.h"
#include "job_claim_spot_and_queue_reaction_f1_decls.h"
#include "enums/character.h"

/* Our player claims spot args[0] of the room and, once it is theirs, walks to where it is (args[1]) and bends down to
   it. Mark does not do it: he plays a sound (D_0070E2A0) instead and the job ends.
   Step map:
     0 asks for the claim (300 frames) and holds the player still (reaction 5);
     1 waits for the answer: 0 it is ours, go on; 1 somebody else has it, stop; 2 not known yet;
     2 Mark stops here, anyone else goes on;
     3 works out the place to stand from the matrix of the room's part and starts reaction 3 (walk there, bend down);
     4 waits: another part of the game moves the job on;
     6 goes back to the step saved in unk3 while the player has flag 0x40 (and D_0048BF50 is 0), else as 5;
     5 gives the claim up and ends the job.
   A player who gets busy before step 4, or gets status 0x20000, ends it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_ClaimSpotAndBendToIt(Job *j) {
    DrawObjFull *p;
    PoseSpot *s;
    f32 off[4];
    f32 at[4];
    f32 m[16];

    if (j->step < 4) {
        if (Player_IsBusy()) {
            j->step = 5;
        } else {
            gGame.unkB9 = 3;
        }
    }
    p = OUR_ACTOR;
    s = (PoseSpot *)j->args[1];
    switch (j->step) {
    case 0:
        Claim_RequestOrRelease(j->args[0], 1, 300);
        j->step++;
        j->unk3 = 6;
        Actor_QueueReaction(p, 5);
        break;
    case 1:
        if (p->status & 0x20000) {
            j->step = 5;
            Actor_QueueReaction(p, 0);
            break;
        }
        switch (classify_timed_claim_slot_against_local(j->args[0])) {
        case 0:
            j->step = 2;
            break;
        case 1:
            Actor_QueueReaction(p, 0);
            j->step = 5;
            break;
        case 2:
            break;
        }
        break;
    case 2:
        if (p->status & 0x20000) {
            j->step = 5;
            Actor_QueueReaction(p, 0);
            break;
        }
        j->step = 3;
        /* match: both tests of the step are in the original, though the first is always true here; without them the
           function is four to seven instructions shorter. */
        if (p->character == CHARACTER_MARK && j->step == 3) {
            str_play_vol(D_0070E2A0, 60, 1);
            j->step = 5;
        }
        if (j->step == 5) {
            Actor_QueueReaction(p, 0);
        }
        break;
    case 3:
        if (p->status & 0x20000) {
            j->step = 5;
            Actor_QueueReaction(p, 0);
            break;
        }
        Mtx_SetAngles(0, s->yaw, 0, m);
        flmatGetTrans(at, D_00470090.partMtx[s->part].m[0]);
        p->standHeading = s->yaw;
        p->doorModel = s->part;
        flvecApplyMat33(off, D_006D7828, m);
        Vec3_Add(p->standPos, at, off);
        Actor_QueueReaction(p, 3);
        j->step = 4;
        break;
    case 4:
        break;
    case 6:
        if ((u8)D_0048BF50[0] == 0 && (p->flags & 0x40)) {
            j->step = j->unk3;
            j->unk3 = 6;
            break;
        }
#ifdef VERSION_F1_PAL
        Actor_QueueReaction(p, 0);
#endif
    case 5:
        Claim_RequestOrRelease(j->args[0], 0, 0);
        j->interaction.hasClaim = 0;
        Job_Clear(j);
        break;
    }
}
