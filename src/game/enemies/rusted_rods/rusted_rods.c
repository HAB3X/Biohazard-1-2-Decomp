/* BOTH GAMES | game > enemies > rusted rods > rusted_rods.c */
/* Cluster of rusted steel rods (type 56): rods that another thing (the one named by gRustedRodsOwner) spawns.
   RustedRods_Update runs
   them each frame; the step tables are run by RustedRods_RunFirstStepTable and the second step table. */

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

/* The two variant numbers of an actor. */
typedef struct {
    u8 pad0[VER(0xCE6, 0xCFE)];
    u8 variantA;
    u8 variantB;
} VariantView;

/* match: s32 avoids sign shifts on RustedRods_FallAndStrike */
s32 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);

/* When the thing that spawned the rods is a thing of the right kind, sets the rods' flags, runs the handler for
   their current action and passes the event on to the other players.
   Both games. */
void RustedRods_Update(Thing *t) {
    DrawObjFull *p;

    if ((gRustedRodsOwner = gQueenLeech) != NULL) {
        p = gRustedRodsOwner;
        if (p->type == ACTOR_TYPE_ENEMY && p->kind == 0x13) {
            if (t->unk4 == 0) {
                t->enemyFlags |= 4;
            }
            t->enemyFlags |= 0x100;
            t->moveFlags = 0x17;
            t->noFloor = 1; /* it is not put on the floor */
            t->tellOthers = 0;
            t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
            D_006D5B70[t->act[0]](t);
            RustedRods_SendActionOnline(t);
        }
    }
}

/* Sets up a rod spawned from another thing: it is shown with the shared motion setup, or hidden, turned to its own
   angles, given random variant numbers and the parent's flags.
   Both games. */
void RustedRods_SetUpFromParent(DrawObjFull *o) {
    if (o->unk4[0] == 0) {
        o->act[0] = 1;
        o->visible = 1; /* drawn */
        o->unk1D8 = gSharedHitShapes[0];
        start_motion_on_unmarked_tracks(o, 0, 0, 0.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
    } else {
        Mtx_SetAngles(o->unk90, o->unk92, o->unk94, (Mat44 *)o->unk50);
        o->act[0] = 3;
        o->visible = 0; /* not drawn */
        o->unk90 = -0x2000;
        o->unk1D8 = gSharedHitShapes[0];
        ((VariantView *)o)->variantA = random_number(2) & 3;
        ((VariantView *)o)->variantB = random_number(0) & 7;
        start_motion_on_unmarked_tracks(o, 1, 0, 0.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->unk554[0] = gRustedRodsOwner->unk554[0];
        o->unk31[2] = gRustedRodsOwner->unk31[2];
    }
    *((u8 *)&o->status + 1) = *((u8 *)&gRustedRodsOwner->status + 1);
}

/* NOT USED BY FILE 2: its own is in game/enemies/rusted_rods/rusted_rods_f2.c. */
/* Runs the step of the first step table while the thing that spawned the rods is shown; otherwise hides the rods
   and starts action 5.
   File 1 only. */
void RustedRods_RunFirstStepTable(DrawObjFull *o) {
    if (gRustedRodsOwner->visible == 0) {
        o->act[0] = 5;
        o->visible = 0; /* not drawn */
    } else {
        D_0023A808[o->act[1]](o);
    }
}

/* Enters action 4 when Queen Leech does, or switches to and advances the rod motion matching Queen Leech's frame.
   Both games. */
void RustedRods_SyncMotion(DrawObjFull *o) {
    Thing *t = (Thing *)o;

    if (gRustedRodsOwner->act[0] == 4) {
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
    }
    switch ((u8)RustedRods_GetOwnerMotionCode(o)) {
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
/* Hides the rods.
   File 1 only. */
void RustedRods_Hide(DrawObjFull *o) {
    o->visible = 0; /* not drawn */
}

/* NOT USED BY FILE 2: its own is in game/enemies/rusted_rods/rusted_rods_f2.c. */
/* Runs the step of the second step table while the thing that spawned the rods is shown; otherwise hides the rods
   and starts action 5.
   File 1 only. */
void RustedRods_RunSecondStepTable(DrawObjFull *o) {
    if (gRustedRodsOwner->visible == 0) {
        o->act[0] = 5;
        o->visible = 0; /* not drawn */
    } else {
        D_0023A80C[o->act[1]](o);
    }
}

/* Counts down, drops a visible rod cluster with hit collision 0x48 and landing sound while Queen Leech stays in phase
   1, then hides it again in action 3.
   Both games. */
void RustedRods_FallAndStrike(DrawObjFull *o) {
    RodsCluster *v = (RodsCluster *)o;
    RodsCluster *owner = (RodsCluster *)gRustedRodsOwner;

    if (owner->step3Phase != 1 || gRustedRodsOwner->act[0] == 4) {
        o->act[0] = 3;
        o->visible = 0; /* not drawn */
        o->contactFlags |= 1;
        return;
    }
    switch (o->act[2]) {
    case 0xFF:
        o->act[2] = 0;
        /* fall through */
    case 0:
        o->act[2] = 1;
        o->timer0 = 60 / gFrameStep;
        v->step = 0;
        break;
    case 1:
        if (--o->timer0 <= 0) {
            o->act[2]++; /* on to the next piece */
            o->visible = 1; /* drawn */
            start_motion_on_unmarked_tracks(o, 1, 0, 0.0f);
            v->step = 1;
            v->timer = 10 / gFrameStep;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (set_flag_or_sound_on_frame_crossing(2, o, 0, 0x48, 1.0f) != 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        Enemy_PlayVariedSoundAtFrame(4, o, 0, 1, 1.0f);
        if (Actor_AdvanceMotionTracks(o, 1.0f) != 0) {
            o->act[0] = 3;
            o->visible = 0; /* not drawn */
            o->contactFlags |= 1;
        }
        break;
    }
    RustedRods_SpawnLandingEffect((LandingFx *)o);
}
