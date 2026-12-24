/* FILE 1 ONLY | game > enemies > g mutant > actions_f1.c */
/* G-Mutant (type 29): initialization, route chase, damage handling, death, and cue processing in File 1. */

#include "g_mutant.h"
#include "g_mutant_actions.h"
#include "enums/act_g_mutant.h"

/* Records the kill, sets scenario 0x23 flag 28, zeroes hit points, and plays the two-part
   death motion sequence from D_006E0680 or D_006E0688.
   File 1 only. */
void GMutant_DeathSequence(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;
    u16 mot;
    u16 blend;

    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x46;
    case 0:
        GMutant_RunHitEffect(t);
        Player_CountHit((DrawObjFull *)gGMutantAttacker);
        set_flag28_only_for_scenario23(1);
        t->act[2] = 1;
        t->hasGoal = 0;
        t->hp = -1;
        gEnemySets[t->set].hp = -1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        g->hitSide = t->unkB1F;
        if (t->unkB1F == 1) {
            g->motionSeq = D_006E0680;
        } else {
            g->motionSeq = D_006E0688;
        }
        mot = *g->motionSeq++;
        blend = *g->motionSeq++;
        GMutant_SetMotion(t, mot, 0, 0.0f, (f32)(u32)blend);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            mot = *g->motionSeq++;
            t->act[2]++; /* on to the next piece */
            blend = *g->motionSeq++;
            GMutant_SetMotion(t, mot, 0, 0.0f, (f32)(u32)blend);
        }
        break;
    default:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

