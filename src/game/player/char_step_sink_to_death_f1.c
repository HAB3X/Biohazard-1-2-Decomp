/* FILE 1 ONLY | game > player > char_step_sink_to_death_f1.c */
/* Plays the motion D_006D59B8 of action 0x30, then sinks the model's root (falling faster each frame) for 60 frames
   (120 at the full frame rate) and dies: health 0, the held items dropped, action 4 step 5, and the state sent. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "item.h"
#include "gamedecl.h"
#include "talkcond.h"
#include "char_step_sink_to_death_f1_decls.h"


/* Plays the motion D_006D59B8 of action 0x30, then sinks the model's root (falling faster each frame) for 60 frames
   (120 at the full frame rate) and dies: health 0, the held items dropped, action 4 step 5, and the state sent.
   File 1 only. */
void Char_StepSinkToDeath(DrawObjFull *o) {
    SinkRoot *root;

    o->moveFlags |= 0x1F;
    o->status |= 0x800000;
    o->flags |= 0x40;
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, (MotRef *)D_006D59B8);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++;
            o->timer0 = gOptions.halfRate ? 0x3C : 0x78;
            o->accel[0] = 0.0f;
            o->accel[1] = -8.0f / (f32)(gOptions.halfRate ? 1 : 2);
            o->accel[2] = 0.0f;
            root = (SinkRoot *)o->model->unk828;
            root->offset[0] += o->accel[0];
            root->offset[1] += o->accel[1];
            root->offset[2] += o->accel[2];
            o->accel[1] += -2.0f / (f32)(gOptions.halfRate ? 1 : 2);
        }
        break;
    case 3:
        if (--o->timer0 != 0) {
            root = (SinkRoot *)o->model->unk828;
            root->offset[0] += o->accel[0];
            root->offset[1] += o->accel[1];
            root->offset[2] += o->accel[2];
            o->accel[1] += -2.0f / (f32)(gOptions.halfRate ? 1 : 2);
            break;
        }
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        InteractionJob_FinishForPlayer(o);
        o->status |= 0x120;
        o->hp = 0;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        o->act[0] = 4;
        o->act[1] = 5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        o->status |= 0x1000;
        Char_SendUpdate(o, 1);
        break;
    }
}
