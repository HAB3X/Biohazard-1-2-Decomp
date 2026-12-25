/* BOTH GAMES | game > enemies > rusted rods > rusted_rods.c */
/* The rusted steel rods (enemy type 56) that belong to the Queen Leech fight. There are two sorts. Sort 0 is drawn all
   the time and copies the Queen Leech's movements. The other sorts wait out of sight, then fall in ahead of the Queen
   Leech and can hit a player.

   RustedRods_Update runs the rods once a frame. Each "action" (act[0]) is one row of the table in the step_tables
   files; act[1] is the step inside an action and act[2] the piece inside a step.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "zone.h"
#include "effect.h"
#include "options.h"
#include "camera.h"
#include "talkcond.h"
#include "rusted_rods.h"
#include "enums/actor_type.h"

/* Moves an actor's animation on; returns 1 when the animation has ended. Code note: declared here as giving a
   full-size number so RustedRods_FallAndStrike tests the answer as the original does (match: s32 avoids sign shifts on
   RustedRods_FallAndStrike). */
s32 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);

/* Runs one cluster of rods for one frame.

   What the player sees: the rods do what their current action says (stand, copy the Queen Leech, fall, hide).
   When the game runs it: once a frame for each cluster of rods in the room.
   In: t, the rods. Out: nothing. Nothing happens when there is no Queen Leech (type 19) in the room.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RustedRods_Update(Thing *t) {
    DrawObjFull *p;

    /* Remember the Queen Leech as the rods' owner; without one, do nothing. */
    if ((gRustedRodsOwner = gQueenLeech) != NULL) {
        p = gRustedRodsOwner;
        if (p->type == ACTOR_TYPE_ENEMY && p->kind == 0x13) { /* 0x13: type 19, the Queen Leech */
            /* unk4 is the rods' sort: 0 for the cluster that stands, others for those that fall. Sort 0 also gets
               enemy flag 4 (what it does is not known yet). */
            if (t->unk4 == 0) {
                t->enemyFlags |= 4;
            }
            /* Every frame: enemy flag 0x100 (not known yet); movement flags 0x17: walls do not stop them (1), they keep
               their floor (2), nothing can hit them (4), and 0x10 (not known yet); nothing is sent to the other
               players unless an action asks for it. */
            t->enemyFlags |= 0x100;
            t->moveFlags = 0x17;
            t->noFloor = 1; /* it is not put on the floor */
            t->tellOthers = 0;
            t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
            gRustedRodsActions[t->act[0]](t); /* run the current action (step_tables_f1.c) */
            RustedRods_SendActionOnline(t); /* (online) tell the other players' machines */
        }
    }
}

/* Action 0: sets a new cluster of rods up, by its sort.

   What the player sees: sort 0 appears at once, standing. The other sorts stay out of sight until they fall.
   When the game runs it: on the rods' first frame.
   In: o, the rods. Out: nothing; the rods get their next action (1 for sort 0, 3 for the others). The Queen Leech is
   the rods' owner: they copy some of its values here.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RustedRods_SetUp(DrawObjFull *o) {
    if (o->unk4[0] == 0) {
        /* Sort 0: drawn, with the standing animation, and on to action 1 (copy the Queen Leech). */
        o->act[0] = 1;
        o->visible = 1; /* drawn */
        o->unk1D8 = gSharedHitShapes[0]; /* unk1D8: the shape hits are tested against */
        start_motion_on_unmarked_tracks(o, 0, 0, 0.0f); /* animation 0, standing */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
    } else {
        /* The other sorts: hidden, tilted an eighth of a turn back, and on to action 3 (wait to fall). The two random
           numbers pick where in the table of distances this cluster starts (see RustedRods_StartDropAhead). */
        /* turn its model (unk50, its place and turn as sixteen numbers) by its angles: unk90 tilt, rot[1] heading,
           unk94 roll */
        Mtx_SetAngles(o->unk90, o->rot[1], o->unk94, (Mat44 *)o->unk50);
        o->act[0] = 3;
        o->visible = 0; /* not drawn */
        o->unk90 = -0x2000; /* tilted an eighth of a turn back */
        o->unk1D8 = gSharedHitShapes[0];
        ((RodsCluster *)o)->variantA = random_number(2) & 3;
        ((RodsCluster *)o)->variantB = random_number(0) & 7;
        start_motion_on_unmarked_tracks(o, 1, 0, 0.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        /* Take two values from the Queen Leech; what they hold is not known yet. */
        o->unk554[0] = gRustedRodsOwner->unk554[0];
        o->unk31[2] = gRustedRodsOwner->unk31[2];
    }
    /* Every sort: copy status flags 0x100 to 0x8000 of the Queen Leech (what they do for the rods is not known yet). */
    *((u8 *)&o->status + 1) = *((u8 *)&gRustedRodsOwner->status + 1);
}

/* NOT USED BY FILE 2: its own is in game/enemies/rusted_rods/rusted_rods_f2.c. */
/* Action 1: the standing rods (sort 0) move in time with the Queen Leech.

   What the player sees: the standing rods move with the Queen Leech; when it is no longer drawn, the rods vanish too.
   When the game runs it: once a frame while the rods are in action 1.
   In: o, the rods. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 has its own copy in rusted_rods_f2.c, with its own table.

   Games: File 1 only.
   Versions: Japanese. */
void RustedRods_FollowQueenLeech(DrawObjFull *o) {
    if (gRustedRodsOwner->visible == 0) {
        o->act[0] = 5; /* the Queen Leech is hidden: action 5 (hide) */
        o->visible = 0; /* not drawn */
    } else {
        gRustedRodsFollowSteps[o->act[1]](o); /* its only step: RustedRods_SyncMotion */
    }
}

/* The rods play the animation that goes with the Queen Leech's.

   What the player sees: the rods bend and shake in time with the Queen Leech.
   When the game runs it: once a frame, as the step of action 1.
   In: o, the rods. Out: nothing.

   How it works: RustedRods_GetOwnerMotionCode sorts the Queen Leech's animation into a code (0, 2, 3, 4 or 5; which
   of its animations give which code is not known yet). Each code has one rod animation, started by the same number
   (0 to 5). Each test below asks whether that animation already plays, by the number it carries once it plays (0x64
   for animation 0, 0x71 for 2, 0x6F for 3, 0x70 for 4, 0x72 for 5). If the rods are not playing it yet, start it;
   otherwise move it on by one frame.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RustedRods_SyncMotion(DrawObjFull *o) {
    Thing *t = (Thing *)o;

    /* The Queen Leech is in its action 4: the rods go to their action 4 too (hold one animation). */
    if (gRustedRodsOwner->act[0] == 4) {
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
    }
    switch ((u8)RustedRods_GetOwnerMotionCode(o)) {
    /* Codes 0, 2 and 3 blend into the new animation over 10 frames; codes 4 and 5 start it at once. */
    case 0:
        if (o->motionTracks[0].motion != 0x64) {
            start_motion_on_unmarked_tracks(o, 0, 10, 0.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            return;
        }
        break;
    case 2:
        if (o->motionTracks[0].motion != 0x71) {
            start_motion_on_unmarked_tracks(o, 2, 10, 0.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            return;
        }
        break;
    case 3:
        if (o->motionTracks[0].motion != 0x6F) {
            start_motion_on_unmarked_tracks(o, 3, 10, 0.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            return;
        }
        break;
    case 4:
        if (o->motionTracks[0].motion != 0x70) {
            start_motion_on_unmarked_tracks(o, 4, 0, 0.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            return;
        }
        break;
    case 5:
        if (o->motionTracks[0].motion != 0x72) {
            start_motion_on_unmarked_tracks(o, 5, 0, 0.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            return;
        }
        break;
    }
    Actor_AdvanceMotionTracks(o, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
}

/* NOT USED BY FILE 2: its own is in game/enemies/rusted_rods/rusted_rods_f2.c. */
/* Action 5: the rods are not drawn: you no longer see them.

   When the game runs it: once a frame while the rods are in action 5. In: o, the rods. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 has its own copy in rusted_rods_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void RustedRods_Hide(DrawObjFull *o) {
    o->visible = 0; /* not drawn */
}

/* NOT USED BY FILE 2: its own is in game/enemies/rusted_rods/rusted_rods_f2.c. */
/* Action 2: a cluster falls and strikes.

   What the player sees: a cluster of rods drops in and hits (its only step, RustedRods_FallAndStrike, below). When the
   Queen Leech is no longer drawn, the rods vanish.
   When the game runs it: once a frame while the rods are in action 2.
   In: o, the rods. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 has its own copy in rusted_rods_f2.c, with its own table.

   Games: File 1 only.
   Versions: Japanese. */
void RustedRods_RunFallAction(DrawObjFull *o) {
    if (gRustedRodsOwner->visible == 0) {
        o->act[0] = 5; /* the Queen Leech is hidden: action 5 (hide) */
        o->visible = 0; /* not drawn */
    } else {
        gRustedRodsFallSteps[o->act[1]](o); /* its only step: RustedRods_FallAndStrike */
    }
}

/* A cluster of rods waits, falls, hits and is put away again.

   What the player sees: about a second after the splash that warns of it, a cluster of rods drops in. It can hurt a
   player it lands on. It makes its landing sound, then vanishes.
   When the game runs it: once a frame, as the step of action 2.
   In: o, the rods. Out: nothing.

   The pieces, by their number (act[2]):
        0xFF, 0  start the wait: 60 frames of game time (one second)
        1        wait; then show the rods, start the falling animation and set a 10-frame wait for the landing effect
        2        fall; at frame 2 of the animation the rods start to hurt, with sound 72 (0x48, a row of sound table 1)
        3        at frame 4 play the landing sound; when the animation ends, hide the rods and go back to action 3
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RustedRods_FallAndStrike(DrawObjFull *o) {
    RodsCluster *v = (RodsCluster *)o;
    RodsCluster *owner = (RodsCluster *)gRustedRodsOwner;

    /* The Queen Leech's call phase is not 1 (1 lets rods already falling carry on; 2 places new rods; 0 is no call),
       or it is dying (its action 4): hide the rods and go back to waiting (action 3). Contact flag 1 on: the rods stop
       hurting. */
    if (owner->step3Phase != 1 || gRustedRodsOwner->act[0] == 4) {
        o->act[0] = 3;
        o->visible = 0; /* not drawn */
        o->contactFlags |= 1;
        return;
    }
    switch (o->act[2]) {
    case 0xFF: /* a fresh start from RustedRods_StartDropAhead */
        o->act[2] = 0;
        /* runs straight on into piece 0 */
    case 0:
        /* Piece 0: start the wait before the fall. gFrameStep is how many frames of game time one drawn frame covers.
           */
        o->act[2] = 1;
        o->timer0 = 60 / gFrameStep;
        v->step = 0;
        break;
    case 1:
        /* Piece 1: wait, then show the rods and start the fall. */
        if (--o->timer0 <= 0) {
            o->act[2]++; /* on to the next piece */
            o->visible = 1; /* drawn */
            start_motion_on_unmarked_tracks(o, 1, 0, 0.0f);
            v->step = 1; /* the landing effect's own steps start (below) */
            v->timer = 10 / gFrameStep;
        }
        break;
    case 2:
        /* Piece 2: fall until the rods start to hurt. */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (Enemy_SetAttackAtFrame(2, o, 0, 0x48, 1.0f) != 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        /* Piece 3: the landing sound, one of two by turns; when the animation ends, hide the rods again. */
        Enemy_PlayVariedSoundAtFrame(4, o, 0, 1, 1.0f);
        if (Actor_AdvanceMotionTracks(o, 1.0f) != 0) {
            o->act[0] = 3;
            o->visible = 0; /* not drawn */
            o->contactFlags |= 1;
        }
        break;
    }
    RustedRods_SpawnLandingEffect((LandingFx *)o); /* every frame: the landing effect's own count */
}
