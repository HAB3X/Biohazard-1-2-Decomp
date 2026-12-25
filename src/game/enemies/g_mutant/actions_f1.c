/* FILE 1 ONLY | game > enemies > g mutant > actions_f1.c */
/* The G mutant (enemy type 29), File 1: its death.

   Games: File 1 only.
   Versions: Japanese. */

#include "g_mutant.h"
#include "g_mutant_actions.h"
#include "enums/act_g_mutant.h"

/* Action 4: the G mutant dies. It plays its two death animations, the pair chosen by the side the last hit came from.
   The player who killed it gets the kill counted, and in the scenario "Below freezing point" (scenario 0x23, 35) event
   mark 28 is set (a numbered mark the scenario's scripts can test).

   When the game runs it: once a frame while it is dying. In: t, the G mutant. Out: nothing.

   The pieces, by the number in act[2]:
     0xFF  a fresh start: tell the other players' machines (message 70, 0x46), then as 0
     0     the hit's effect, the kill counted, health gone (here and in its enemy set), the first death animation
     1     when it ends, the second
     2     play it on
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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
        set_flag28_only_for_scenario23(1); /* event flag 28, only in scenario 0x23 */
        t->act[2] = 1;
        t->hasGoal = 0; /* it no longer walks to a goal */
        t->hp = -1;
        gEnemySets[t->set].hp = -1;
        /* Every animation layer back to the first animation set. */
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

