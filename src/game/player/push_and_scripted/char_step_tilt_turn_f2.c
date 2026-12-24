/* FILE 2 ONLY | game > player > push and scripted > char_step_tilt_turn_f2.c */
/* Tilts like Char_StepTilt, but turns the character half way round first and times the tilt against half the motion. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "vu0.h"
#include "thing.h"
#include "char_step_tilt_turn_f2_decls.h"

/* Tilts like Char_StepTilt, but turns the character half way round first and times the tilt against half the motion.
   File 2 can start the turn later in (frame 12 when act[3] is set) and blends the end only for our own player.
   File 2 only. */
void Char_StepTiltTurnF2(DrawObjFull *o) {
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
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, o->act[3] ? 12.0f : 0.0f, 10.0f, (MotRef *)D_0071E070); /* File 2 can start later in */
        Actor_SetTrackRestartMarks(o);
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / (gOptions.halfRate ? v->motionLength / 2.0f : v->motionLength);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++;
        }
        if (!(o->unk1E4 < v->motionLength / 2.0f)) {
            o->unk31[1] = 0xFF;
        }
        break;
    case 3:
        o->act[2]++;
        o->unk92 += -0x8000;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, (MotRef *)D_0071E078);
        Actor_SetTrackRestartMarks(o);
        o->unk31[1] = 0xFF;
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        o->unk31[1] = 0xFF;
        break;
    case 0xFF:
        o->act[2] = 5;
        or_primary_motion_track_flags_82(o);
        /* File 2 blends only for our own player */
        Char_StartMotionRef(o, 0.0f, o->kind == gGamePlayerNo[0] ? 10.0f : 0.0f, (MotRef *)D_0071E080);
        Actor_SetTrackRestartMarks(o);
        o->unk31[1] = gOptions.halfRate ? 0xF : 0x1E;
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
