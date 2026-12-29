// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > char_step_use_hand_item.c */
/* A character holding an item out for someone else to take. */

#include "common.h"
#include "grabbed.h"
#include "enums/condition.h"
#include "char_step_use_hand_item_decls.h"

/* Step 0x24: holds an item out until somebody takes it or the character takes it back (Char_CheckTakeItemStep in
   File 2).
   Runs as entry 36 of the table that Char_RunKindStep reads. */
void Char_StepHoldOutItem(DrawObjFull *o) {
    u8 condition = o->condition;
    void *task;

    o->moveFlags |= 0xD;
    o->flags |= 0x100;
    if ((o->flags & 0x400) && o->kind == gGamePlayerNo[0]) {
        clear_answer_and_send_item_message(o, 1, o->useItem);
        Item_RemoveFromRoomForActor(o, 0, o->useItem);
        o->jointRequest = 0;
        start_step(o, 1, 0x25);
        Char_SendUpdate(o, 1);
        return;
    }
    switch ((u8)Char_TakeMotionChange(o)) {
    case 1:
        o->act[2] = 0;
        break;
    case 2:
        stand_again(o, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->motionKind = 0x15;
        o->startingMotion = 1;
        Char_SaveStart(o);
    case 2:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        o->condition = CONDITION_FINE;
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        o->condition = condition;
        Char_StartMotion(o, 0x2056, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 3:
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        if (!(o->motionTracks[1].frame < 70.0f)) {
            o->act[2] = 10;
            task = create_callback_task(o, Task_ShowItemAndSpeakLine);
            if (task != NULL) {
                ((u8 *)task)[0x80] = 0;
            }
            create_callback_task(o, Eff_StepBonePeriodicD0);
        }
        break;
    case 10:
    case 20:
        if (o->kind == gGamePlayerNo[0] && o->pickUpAsked == 2) {
            o->pickUpAsked = 0;
            start_step(o, 1, 0x25);
            Char_SendUpdate(o, 1);
        }
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        break;
    }
}
