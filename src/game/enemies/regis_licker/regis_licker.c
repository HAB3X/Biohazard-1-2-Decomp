/* BOTH GAMES | game > enemies > regis licker > regis_licker.c */
/* The Regis Licker (enemy type 20): a boss licker that hangs in one place, lashes with its tongue, and can catch a
   character and pull them in.

   One function runs each action (act[0]) and runs the step in act[1]; act[2] is the piece inside a step:
      Action 1, idle (RegisLicker_RunIdleAction): 0 IdleStep, 1 TurnToFaceTargetStep, 2 WaitInvulnerableStep.
      Action 2, attacking (RegisLicker_RunAttackAction): 0 PitchedAttackStep (the aimed slash), 1 the tongue snare,
        2 holding a victim, 3 TripleSlash.
      Action 3, hurt (RegisLicker_RunHurtAction): 0 Flinch, 1 and 2 the two recoils.
      Action 4, down (RegisLicker_RunDownAction): dying and lying dead.
   Setting it up and running it each frame: regis_licker_init_f1.c, regis_licker_init_f2.c, regis_licker_update.c.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "item.h"
#include "job.h"
#include "options.h"
#include "vu0.h"
#include "regis_licker.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_licker_decls.h"
#include "game_enemies_regis_licker_decls.h"




/* Action 1: idle. Runs the current step (0 idle, 1 turn to face the target, 2 wait safe from hits) from its table of
   idle steps (jtbl_006D64A8). Its update (RegisLicker_Update) runs it every frame it is in action 1.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RegisLicker_RunIdleAction(Thing *t) {
    jtbl_006D64A8[t->act[1]](t);
}

/* Idle, step 0: the Regis Licker rests.

   What the player sees: it plays its resting animation. When its wait is over, someone holds at least 250 interest (a
   score that builds while it senses them; 4000 is strong) and that character is within 400 game units all round, it
   starts to turn toward them.
   When the game runs it: once a frame while it is in action 1, step 0.
   In: t, the licker. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RegisLicker_IdleStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (t->timer1 > 0) {
            t->timer1--;
        } else if (Enemy_PickTarget(t, 0xFA)) {
            /* Noticed within a view 0x10000 wide (a full turn: all round) and 400 game units; 0xE (14) is passed on
               (what it is not known yet). */
            if (Npc_MayInteractWith(t, t->target, 0x10000, 0xE, 400.0f)) {
                RegisLicker_SetAction(t, 1, 1);
            }
        }
        break;
    }
}

/* Idle, step 2: the Regis Licker waits out its start delay. Nothing can hit it; you see it rest in its idle animation.
   When the wait (timer1) is over it goes to step 0. It runs every frame of the wait.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RegisLicker_WaitInvulnerableStep(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (--t->timer1 < 0) {
            RegisLicker_SetAction(t, 1, 0);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 2: attacking. Runs the current step from its table of attack steps (jtbl_006D64C0). Its update
   (RegisLicker_Update) runs it every frame it is in action 2.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RegisLicker_RunAttackAction(Thing *t) {
    jtbl_006D64C0[t->act[1]](t);
}

/* Attack, step 0: the tongue slash, aimed up or down at the target.

   What the player sees: the licker lashes out once with its tongue, which stretches toward the character.
   When the game runs it: once a frame while it is in action 2, step 0.
   In: t, the licker. Out: nothing; when the animation ends it goes back to idling.

   The pieces, by the number in act[2]: 0 aims (RegisLicker_AimTongueSlash), makes the tongue able to hurt and plays
   its cry (sound 0x3E of its bank); 1 plays a single animation; 2 plays the mix of two animations. In 1 and 2 the
   tongue's bone (the second of its model's bone list at 0x890) is stretched along its length by the amount worked
   out when aiming.
   Name: worked out from what it does.

   How the games differ: the stretch is kept at 0xC40 in File 1 and 0xC5C in File 2.

   Games: Both games.
   Versions: Japanese. */
void RegisLicker_PitchedAttackStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        RegisLicker_AimTongueSlash(t);
        t->parts[33] &= 0xFE; /* the byte at 0x115 (contactFlags): mark 1 off, so its attack may touch someone */
        Sound_StartFromBank(t, 0x3E, 1); /* its cry: sound 0x3E of its bank */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
            RegisLicker_SetAction(t, 1, 0);
        }
        if (FIELD(t, f32, VER(0xC40, 0xC5C)) != 1.0f) {
            flmatScaleFactor33((Mat44 *)(*(u8 **)((u8 *)t->model + 0x890) + 0x40), 1.0f, 1.0f,
                               FIELD(t, f32, VER(0xC40, 0xC5C)));
        }
        break;
    case 2:
        if (RegisLicker_TickBlendedMotion((DrawObjFull *)t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
            RegisLicker_SetAction(t, 1, 0);
        }
        if (FIELD(t, f32, VER(0xC40, 0xC5C)) != 1.0f) {
            flmatScaleFactor33((Mat44 *)(*(u8 **)((u8 *)t->model + 0x890) + 0x40), 1.0f, 1.0f,
                               FIELD(t, f32, VER(0xC40, 0xC5C)));
        }
        break;
    }
}

/* Action 3: hurt. Its update runs it every frame after a hit; you see it flinch. It notes in the room's record of this
   enemy that it was hurt (mark 0x10 of the record's dead byte), then runs the current step from its table of hurt
   steps (jtbl_006D64D0).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RegisLicker_RunHurtAction(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    jtbl_006D64D0[t->act[1]](t);
}

/* Hurt, step 0: the Regis Licker flinches, with one of three animations (11 to 13, 0xB to 0xD, picked when the step
   started); when the animation ends it goes on by its health. It runs every frame of the flinch.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RegisLicker_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(t, t->act[3] + 0xB, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            RegisLicker_AfterHitStep(t);
        }
        break;
    }
}

/* Action 4: down. Its update runs it every frame it is down. Nothing can hit it, players' aim and partners skip it;
   then the current step runs (dying, or lying dead) from each game's own table of down steps (jtbl_249788 in File 2,
   jtbl_23A850 in File 1).
   Name: worked out from what it does.

   How the games differ: File 2 also gives it a shadow here, and each game has its own table of steps.

   Games: Both games.
   Versions: Japanese. */
void RegisLicker_RunDownAction(Thing *t) {
#ifdef VERSION_F2
    t->castsShadow = 1;
#endif
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x301; /* players' aim skips it (1), partners too (0x200), and 0x100 (not known yet) */
#ifdef VERSION_F2
    jtbl_249788[t->act[1]](t);
#else
    (&jtbl_23A850)[t->act[1]](t);
#endif
}
