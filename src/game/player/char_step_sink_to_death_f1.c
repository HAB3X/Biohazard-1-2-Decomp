/* FILE 1 ONLY | game > player > char_step_sink_to_death_f1.c */
/* Characters, File 1: sinking out of sight and dying.

   Games: File 1 only.
   Versions: Japanese. */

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


/* A character sinks and dies.

   What the player sees: the character plays one animation, then sinks down through the floor, faster and faster, and is
   dead.
   When the game runs it: once a frame while the character is in this step.
   In: o, the character. Out: nothing; at the end it is in action 4 (dead), step 5, and (online) the other players are
   told.

   The pieces, by the number in act[2]: 0 and 1 start the animation (the one the motion reference D_006D59B8 names);
   2 plays it to its end; 3 sinks the body for 2 seconds, then marks the character dead (action 4, step 5, and
   status bit 0x1000). File 1's extra step table (game_extra_tables_f1.c) holds it; which place or enemy makes a
   character sink is not traced yet.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepSinkToDeath(DrawObjFull *o) {
    SinkRoot *root;

    /* Every frame: nothing stops or hits it, it casts no shadow, and status flag 0x800000 and flag 0x40 are set (not
       known yet). */
    o->moveFlags |= 0x1F;
    o->status |= 0x800000;
    o->flags |= 0x40;
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: others see it as "in state 0x30". No "break" at its end: piece 1 follows at once. */
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, (MotRef *)D_006D59B8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
            /* The sinking: 2 seconds (60 frames at 30 a second), starting at 8 game units a frame and 2 faster each
               frame (both halved under the 60-a-second rate). It moves the root of the body's skeleton, not the
               character's place. */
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
        /* Time is up: end any job the character had with an object, mark it dead ("down" status flags 0x120, no
           health), drop its items, and go to action 4, step 5. */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        InteractionJob_FinishForPlayer(o);
        o->status |= 0x120;
        o->hp = 0; /* no health left */
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->act[0] = 4;
        o->act[1] = 5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->status |= 0x1000; /* status bit 0x1000, put on as it dies here (not named yet) */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        break;
    }
}
