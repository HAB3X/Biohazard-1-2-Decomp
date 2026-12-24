/* BOTH GAMES | game > player > push and scripted > push_and_scripted_tilt_and_turn.c */
/* GAME.BIN: character action-state handlers (standing, tilting and door-alignment states). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "vu0.h"
#include "thing.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "player_movement.h"
#include "game_player_push_and_scripted_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "and_scripted_tilt_and_turn_decls.h"
#include "enums/condition.h"
#include "game_player_push_and_scripted_types.h"

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* Tilts the character to the ground over the length of a motion, holds the pose, then tilts it back up.
   Both games; File 2 moved one status bit and sets unk31[1] only in steps 0 to 2.
   Both games. */
void Char_StepTilt(DrawObjFull *o) {
    o->flags &= ~0x100;
#ifndef VERSION_F2
    o->noHitTimer = 0xFF;   /* File 2 sets it in steps 0 to 2 instead */
#endif
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41; /* what others see it doing: number 0x41 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
#ifdef VERSION_F2
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
#endif
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
#ifdef VERSION_F2
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
#endif
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC480);
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / (gOptions.halfRate ? 16.0f : 32.0f);
        break;
    case 2:
#ifdef VERSION_F2
        if (o->motionTracks[0].frame < 30.0f) {
            o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        }
#endif
        if (Motion_PassesFrame(o, 0, 32.0f, 1.0f)) {
            Effect_Spawn41AtActor(o);
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        if (!(o->actionFlags & 1)) {
            o->actionFlags |= 1;
            o->tilt = 0.0f;
            o->tiltStep = 1.0f / (gOptions.halfRate ? 16.0f : 32.0f);
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        o->status |= VER(0x20000000, 0x800);
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC488);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 4:
        o->status |= VER(0x20000000, 0x800);
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    case 0xFF:
        o->act[2] = 5;
        o->status |= VER(0x20000000, 0x800);
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC490);
        o->actionFlags |= 1;
        o->tilt = 1.0f;
        o->tiltStep = -1.0f * (1.0f / (gOptions.halfRate ? 20.0f : 40.0f));
        break;
    case 5:
        o->status |= VER(0x20000000, 0x800);
        o->noHitTimer = 0;
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 6:
        o->status |= VER(0x20000000, 0x800);
        o->noHitTimer = 0;
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}


/* Tilts like Char_StepTilt, but turns the character half way round first and times the tilt against half the motion.
   File 1 only. */
void Char_StepTiltTurn(DrawObjFull *o) {
    MotionLengthView *v = (MotionLengthView *)o;

    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41; /* what others see it doing: number 0x41 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4E0);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / (gOptions.halfRate ? v->motionLength / 2.0f : v->motionLength);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        if (!(o->motionTracks[0].frame < v->motionLength / 2.0f)) {
            o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        o->rot[1] += -0x8000;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC4E8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        break;
    case 0xFF:
        o->act[2] = 5;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4F0);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->noHitTimer = gOptions.halfRate ? 0xF : 0x1E;
        o->actionFlags |= 1;
        o->tilt = 1.0f;
        o->tiltStep = -1.0f * (1.0f / (gOptions.halfRate ? v->motionLength / 2.0f : v->motionLength));
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 6:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}
#ifndef VERSION_F2   /* File 2's copy is in SLPM_656.92/game/m_more4.c */
/* Steers the character left or right while it plays the turn-in-place motion.
   File 1 only. */
void Char_SteerWhileTurningInPlace(DrawObjFull *o) {
    o->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    switch (o->act[1]) {
    case 0x75:
        o->rot[1] -= Char_GetTurnSpeed(o);
        break;
    case 0x76:
        o->rot[1] += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2D; /* what others see it doing: number 0x2D (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o);
        o->act[2]++; /* on to the next piece */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the float zero is
           shared with the motion calls below. */
        *(f32 *)&o->rootMove[2] = 0.0f;
        if (o->motion != 0x2DE) {
            switch (o->act[1]) {
            case 0x75:
                Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC188);
                break;
            case 0x76:
                Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC188);
                break;
            }
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}
#endif
#ifdef NON_MATCHING   /* 7 words: the order of the motion call's argument loads */
/* Walks to the door spot, then plays the motion for the alignment and starts the next state.
   File 1 only. */
void align_states8e_8f(DrawObjFull *o) {
    u16 base;
    u16 extra;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x33; /* what others see it doing: number 0x33 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1);
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        base = o->act[1] == 0x8E ? 0 : 5;
        extra = o->condition == CONDITION_DANGER ? 3 : 0;
        base += extra;
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC270 + base * 8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = o->act[1] == 0x8E ? 0x90 : 0x91;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}
#endif
