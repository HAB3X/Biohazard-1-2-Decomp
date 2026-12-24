/* FILE 2 ONLY | game > player > char_step_door_align_f2.c */
/* Walks to the door spot, then eases the character onto it, facing it, before going on to the next state. */

#include "common.h"
#include "script.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "game.h"
#include "options.h"
#include "model.h"
#include "relation.h"
#include "char_action_steps.h"
#include "char_step_door_align_f2_decls.h"

/* Walks to the door spot, then eases the character onto it, facing it, before going on to the next state.
   File 2 starts the motions with a blend of -16 or -8, has no 0x64 case, and turns round for 0x5D only at the end,
   starting motion 0x205F.
   File 2 only. */
void Char_StepDoorAlignF2(DrawObjFull *o) {
    AlignFramesView *v = (AlignFramesView *)o;
    f32 n;
    s32 frames;

    o->moveFlags |= 0xF;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x1A;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        switch (o->act[1]) {
        case 0x33:
            o->act[2] = 1;
            break;
        default:
            Char_StepToDoorSpot(o, 0);
        }
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
        switch (o->act[1]) {
        case 0x33:
            Char_StartMotion(o, 0x205B, 0.0f, VER(6.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f));
            *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
            *(s16 *)o->unkC4E = o->unk92;
            v->alignFrames = gOptions.halfRate ? 0xA : 0x14;
            break;
        case 0x5D: /* File 2 does not turn round here and has no 0x64 */
            Char_StartMotion(o, 0x205C, 0.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f);
            break;
        }
        break;
    case 2:
        switch (o->act[1]) {
        case 0x33:
            if (v->alignFrames != 0) {
                frames = gOptions.halfRate ? 0xA : 0x14;
                n = frames;
                v->alignFrames--;
                interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, n - v->alignFrames, n);
                Angle_Ease(&o->unk92, (s16 *)o->unkC4E, &o->moveHeading, n - v->alignFrames, n);
                o->unk4E4[0] = 0;
                o->unk4E4[1] = 0;
                o->unk4E4[2] = 0;
                if (v->alignFrames == 0) {
                    *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                    o->unk92 = o->moveHeading;
                }
            }
            if (Actor_AdvanceMotionTracks(o, 1.0f)) {
                o->act[2]++;
            }
            break;
        default:
            if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
                o->act[2]++;
            }
        }
        break;
    case 3:
        /* File 2 turns round only here, for 0x5D, and starts motion 0x205F. */
        switch (o->act[1]) {
        case 0x5D:
            o->unk92 += -0x8000;
            or_primary_motion_track_flags_82(o);
            Char_StartMotion(o, 0x205F, 0.0f, 0.0f);
            break;
        }
        o->act[0] = 1;
        o->act[1] = 0x34;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}
