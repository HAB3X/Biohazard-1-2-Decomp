// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_action_steps_f2.c */
/* File 2's steps of a character's actions: at a door, hit from behind, stunned, and in a scripted motion. */

#include "common.h"
#include "char_action_steps_f2.h"

/* Lets the character stand again, its motion blended in over so many frames. grabbed.h has the same, but declares
   Actor_AdvanceMotionTracks with an s8 result, and the steps here test the whole word.
   File 2 only. */
static inline void stand_again(DrawObjFull *o, f32 blend) {
    ActorF2 *a = (ActorF2 *)o;

    a->motionKind = 0;
    o->actionFlags &= ~1;
    a->act[0] = 1;
    a->act[1] = 0;
    a->act[2] = 1;
    a->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, blend);
    Actor_SetTrackRestartMarks(o);
}

/* Motion kind 0x90: hit, the character turns its back to who hit it and staggers.
   File 2 only. */
void Char_StepHitTurned(DrawObjFull *o) {
    ActorF2 *a = (ActorF2 *)o;
    ActorF2 *by;

    a->moveFlags |= 8;
    a->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->motionKind = 0x90;
        a->unkD14 = 1;
        Char_SaveStart(o);
        by = Char_Get(a->hitterType, a->hitterIndex);
        if (by == NULL) {
            stand_again(o, 10.0f);
        } else {
            a->rot[1] = Geom_HeadingTo(a->pos, by->pos) + 0x8000;
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00718F70[a->unkBB1].m);
            request_random_actor_sound_variant(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((ActorF2 *)o, 1.0f) != 0) {
            a->act[2]++;
        }
        break;
    case 2:
        Char_FallByHitSide(o, 0);
        a->rootMove[0] = 0.0f;
        a->rootMove[1] = 0.0f;
        a->rootMove[2] = 0.0f;
        break;
    }
}

/* Motion kind 0x31: the character steps to its spot at a door, opens it and goes on with action 0x81.
   File 2 only. */
void Char_StepToDoorAndOpen(DrawObjFull *c) {
    ActorF2 *o = (ActorF2 *)c;

    o->moveFlags |= 0x1F;
    o->unkBB8 |= 0x2000;
    o->noHitTimer = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31;
        o->unkD14 = 1;
        Char_SaveStart(o);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        c->moveStart[0] = o->standPos[0];
        c->moveStart[2] = o->standPos[2];
        c->moveStart[1] = o->pos[1];
        c->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->motionKind = 0x31;
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(c, 0.0f, o->unkBB2 == 2 ? -16.0f : -8.0f, D_0071DD10);
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks((ActorF2 *)o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0x81;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Motion kind 0x32: the character holds a door until it is let go.
   File 2 only. */
void Char_StepWaitAtDoor(DrawObjFull *o) {
    ActorF2 *a = (ActorF2 *)o;
    u8 row = a->doorAction == 0x18 ? 0 : 5;

    a->moveFlags |= 0x1F;
    switch ((u8)Char_TakeMotionChange(o)) {
    case 1:
        a->act[2] = 0;
        break;
    case 2:
        stand_again(o, 0.0f);
        return;
    }
    Door_EndInteractionAdapter(o);
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x32;
        a->unkD14 = 1;
        Char_SaveStart(o);
        a->act[2]++;
        a->rootMove[0] = 0.0f;
        a->rootMove[1] = 0.0f;
        a->rootMove[2] = 0.0f;
    case 1:
        a->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, &D_006DC220[row + 1]);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        Actor_AdvanceMotionTracks((ActorF2 *)o, 1.0f);
        break;
    }
}

/* Motion kind 0x45: stunned for a time, longer by the low bits of its fourth action byte, then it falls the way the top
   bit says.
   File 2 only. */
void Char_StepStunned(DrawObjFull *c) {
    ActorF2 *o = (ActorF2 *)c;

    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x45;
        o->unkD14 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        o->timer0 = gOptionsHalfRate[0] ? ((o->act[3] & 0xF) * 10 + 60) / 2 : (o->act[3] & 0xF) * 10 + 60;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(c, (o->act[3] & 0x80) ? 0x103F : 0x1041, 0.0f, 0.0f);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 2:
        if (o->timer0 == 0) {
            o->act[2]++;
        } else {
            o->timer0--;
        }
        break;
    case 3:
        o->act[0] = 3;
        o->act[1] = (o->act[3] & 0x80) ? 0x11 : 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Motion kind 0x46: the character puts its item away and plays the motion of its group until something else starts.
   File 2 only. */
void Char_StepScriptedStand(DrawObjFull *o) {
    ActorF2 *a = (ActorF2 *)o;

    a->moveFlags |= 0x1F;
    a->noHitTimer = 0xFF;
    a->unkBB8 |= 0x800;
    a->unkBB8 |= 0x8000;
    a->castsShadow = 0;
    if (Char_TakeMotionChange(o) != 0) {
        a->motionKind = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->motionKind = 0x46;
        a->unkD14 = 1;
        Char_SaveStart(o);
        a->rootMove[0] = 0.0f;
        a->rootMove[1] = 0.0f;
        a->rootMove[2] = 0.0f;
        if (o->handItem != 0) {
            ItemSlot_PutAway(o->handItem);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        a->unkCE5 = 40;
        a->visible = 1;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_00719060[a->kind + a->unkBB1 * 4]);
        Actor_SetTrackRestartMarks(o);
        break;
    case 10:
        a->act[2] = 1;
        func_0060F7C0(o);
    case 1:
        Actor_AdvanceMotionTracks((ActorF2 *)o, 1.0f);
        break;
    }
}
