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

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* Tilts the character to the ground over the length of a motion, holds the pose, then tilts it back up.
   Both games; File 2 moved one status bit and sets unk31[1] only in steps 0 to 2.
   Both games. */
void Char_StepTilt(DrawObjFull *o) {
    o->flags &= ~0x100;
#ifndef VERSION_F2
    o->noHitTimer = 0xFF;   /* File 2 sets it in steps 0 to 2 instead */
#endif
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
#ifdef VERSION_F2
        o->noHitTimer = 0xFF;
#endif
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++;
#ifdef VERSION_F2
        o->noHitTimer = 0xFF;
#endif
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC480);
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / (gOptions.halfRate ? 16.0f : 32.0f);
        break;
    case 2:
#ifdef VERSION_F2
        if (o->motionTracks[0].frame < 30.0f) {
            o->noHitTimer = 0xFF;
        }
#endif
        if (Motion_PassesFrame(o, 0, 32.0f, 1.0f)) {
            Effect_Spawn41AtActor(o);
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++;
        }
        if (!(o->actionFlags & 1)) {
            o->actionFlags |= 1;
            o->tilt = 0.0f;
            o->tiltStep = 1.0f / (gOptions.halfRate ? 16.0f : 32.0f);
        }
        break;
    case 3:
        o->act[2]++;
        o->status |= VER(0x20000000, 0x800);
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC488);
        Actor_SetTrackRestartMarks(o);
        break;
    case 4:
        o->status |= VER(0x20000000, 0x800);
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    case 0xFF:
        o->act[2] = 5;
        o->status |= VER(0x20000000, 0x800);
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
            o->act[2]++;
        }
        break;
    case 6:
        o->status |= VER(0x20000000, 0x800);
        o->noHitTimer = 0;
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    }
}

typedef struct {
    u8 pad00[0x1E8];
    f32 motionLength; /* 0x1E8: frames of the current motion */
} MotionLengthView;

/* Tilts like Char_StepTilt, but turns the character half way round first and times the tilt against half the motion.
   File 1 only. */
void Char_StepTiltTurn(DrawObjFull *o) {
    MotionLengthView *v = (MotionLengthView *)o;

    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4E0);
        Actor_SetTrackRestartMarks(o);
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / (gOptions.halfRate ? v->motionLength / 2.0f : v->motionLength);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++;
        }
        if (!(o->motionTracks[0].frame < v->motionLength / 2.0f)) {
            o->noHitTimer = 0xFF;
        }
        break;
    case 3:
        o->act[2]++;
        o->rot[1] += -0x8000;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC4E8);
        Actor_SetTrackRestartMarks(o);
        o->noHitTimer = 0xFF;
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        o->noHitTimer = 0xFF;
        break;
    case 0xFF:
        o->act[2] = 5;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4F0);
        Actor_SetTrackRestartMarks(o);
        o->noHitTimer = gOptions.halfRate ? 0xF : 0x1E;
        o->actionFlags |= 1;
        o->tilt = 1.0f;
        o->tiltStep = -1.0f * (1.0f / (gOptions.halfRate ? v->motionLength / 2.0f : v->motionLength));
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    }
}
#ifndef VERSION_F2   /* File 2's copy is in SLPM_656.92/game/m_more4.c */
/* Steers the character left or right while it plays the turn-in-place motion.
   File 1 only. */
void Char_SteerWhileTurningInPlace(DrawObjFull *o) {
    o->moveFlags |= 0x14;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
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
        o->motionKind = 0x2D;
        o->unk_D10 = 1;
        Char_ClearStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        /* match: the float zero is shared with the motion calls below. */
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
            Actor_SetTrackRestartMarks(o);
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f);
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

    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x33;
        o->unk_D10 = 1;
        Char_SaveStart(o);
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
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        base = o->act[1] == 0x8E ? 0 : 5;
        extra = o->condition == CONDITION_DANGER ? 3 : 0;
        base += extra;
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC270 + base * 8);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = o->act[1] == 0x8E ? 0x90 : 0x91;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}
#endif
