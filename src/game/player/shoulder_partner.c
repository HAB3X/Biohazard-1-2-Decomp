// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > shoulder_partner.c */
/* A character taking a partner on its shoulder (action 1, step 0xA1): the two step together and turn, before they
   walk on as a pair.

   Games: Both games.
   Versions: Japanese. */

#include "grabbed.h"
#include "shoulder_partner.h"
#include "enums/actor_type.h"
#include "enums/condition.h"

#define TWO_PI 6.2831855f
#define TOGETHER_FRAMES (gOptions.halfRate ? 10 : 20) /* the step together: 10 frames at 30 a second */

/* Takes a partner on the shoulder: waits for the partner, steps beside it while both turn, plays the animations that
   put the partner's arm over the character's shoulder, and goes on to step 0x98 (the two walking as a pair).
   Runs every frame while the character is in action 1, step 0xA1 (entry 0xA1 of both games' action 1 step tables;
   Char_HandleJointRequest starts it for request 3); you see the character take the partner's arm over its shoulder.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Pieces (act[2]):
     0, 1  waits up to 5 seconds for the partner (piece 2 is set from outside this function)
     2     starts the step together: the spot beside the partner (gShoulderOffset), both turn, the first animations
     3     slides beside the partner over a third of a second (TOGETHER_FRAMES: 10 frames at 30 a second) while both
           turn
     4, 5  plays the pair's animations to their end, the two bodies kept lined up
     6     both start their walking-together animations (entry 0 of each list)
     0xFF  goes on to step 0x98

   Units: frames at 30 a second (a count halved under gOptions.halfRate is given in sixtieths); 0x4000 is a quarter
   turn; gShoulderOffset is in game units.

   How the games differ: the partner's step (PARTNER_STEP) is the partner's act[3] in File 1 and the character's
   timer2 in File 2; File 1's carrier animation also goes by the partner's motion set; File 2's log entry adds the
   NPC model.

   Games: Both games.
   Versions: Japanese. */
void Char_ShoulderPartner(DrawObjFull *o) {
    DrawObjFull *partner = Char_GetLinked(o);
    Vec3 beside;
    f32 frames;
    u16 own;
    u16 theirs;

    /* For this frame: nothing can hit it, its animation moves it its own distance, bit 0x10 (not known yet). */
    o->moveFlags |= 0x1C;
    /* Something outside the step asked for a new animation: stand up at once, blending over 10 frames. */
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    /* The partner is gone after the wait: stand at once. */
    if (o->act[2] >= 2 && partner == NULL) {
        stand_again(o, 0.0f);
        return;
    }
    /* A computer-run partner: when the character is gGamePlayerNo[0] and the partner's state is not 1 or 2, or when
       the partner has no health left, the two stop being a pair and the character stands. */
    if (partner != NULL && partner->type == ACTOR_TYPE_NPC) {
        if (o->kind == gGamePlayerNo[0] && (u32)(((Npc *)partner)->state - 1) > 1) {
            o->status &= ~STATUS_PAIRED;
            partner->status &= ~STATUS_PAIRED;
            start_step(o, 1, 0);
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            stand_again(o, 10.0f);
            return;
        }
        if (partner->hp == 0) {
            o->status &= ~STATUS_PAIRED;
            partner->status &= ~STATUS_PAIRED;
            stand_again(o, 10.0f);
            return;
        }
    }
    o->moveFlags |= 0x4000; /* movement mark 0x4000 (what it changes is not known yet) */
    /* Mark the character as one of a pair; the partner too, once they move together. */
    o->status |= STATUS_PAIRED;
    if (o->act[2] >= 3) {
        partner->status |= STATUS_PAIRED;
    }
    switch (o->act[2]) {
    /* Pieces 0 and 1: start waiting, up to 5 seconds (timer0: 150 frames at 30 a second); when the time is up,
       stop being paired and stand. */
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x16; /* what others see it doing: number 0x16 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        o->timer0 = gOptions.halfRate ? 150 : 300;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        /* runs on into piece 1 */
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (o->timer0 != 0) {
            o->timer0--;
        } else {
            o->status &= ~STATUS_PAIRED;
            stand_again(o, 10.0f);
        }
        break;
    /* Piece 2: two seconds in which it cannot be hit (60 frames at 30 a second). When this machine runs the character
       and the partner is a player, record event 5 with the partner in the game's event log. Work out the spot beside
       the partner and the headings both turn to (the partner a quarter turn from the character), choose the partner's
       step (2 when it is in danger, else 3), and start the first animations: the "partner is down" ones when its status
       bit 8 is set. */
    case 2:
        partner->status |= STATUS_PAIRED;
        o->noHitTimer = gOptions.halfRate ? 60 : 120;
        if (is_locally_controlled_actor(o) == 1 && partner->type == ACTOR_TYPE_PLAYER) {
            Log_EventRecordWithValues(5, LOG_WHO(partner), 0);
        }
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x16; /* what others see it doing: number 0x16 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        o->moveHeading = Geom_HeadingTo(o->pos, partner->pos);
        beside = gShoulderOffset;
        flvecRotY(&beside.x, TWO_PI * (s32)(u16)(o->moveHeading - 0x4000) / 65536.0f);
        o->moveStart[0] = partner->pos[0] + beside.x;
        o->moveStart[1] = partner->pos[1] + beside.y;
        o->moveStart[2] = partner->pos[2] + beside.z;
        o->moveStart[1] = partner->pos[1];
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->easeHeading = o->rot[1];
        partner->easeHeading = partner->rot[1];
        partner->moveHeading = o->moveHeading - 0x4000;
        if (partner->condition == CONDITION_DANGER) {
            PARTNER_STEP(o, partner) = 2;
            o->timer3 = TOGETHER_FRAMES;
        } else {
            PARTNER_STEP(o, partner) = 3;
            o->timer3 = TOGETHER_FRAMES;
        }
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(partner);
        /* the first animations of the two lists (OWN_FIRST_MOTION and PARTNER_FIRST_MOTION, shoulder_partner.h): one
           pair when the partner is dying (mark 8 in its status), another when it is not */
        own = OWN_FIRST_MOTION(partner, (partner->status & 8) ? 1 : 0);
        theirs = PARTNER_FIRST_MOTION((partner->status & 8) ? 1 : 0);
        Char_StartMotionRef(o, 0.0f, 10.0f, &gShoulderCarrierMotions[own]);
        Char_StartMotionRef(partner, 0.0f, 10.0f, &gShoulderPartnerMotions[theirs]);
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        /* The animation must not move it this frame. */
        partner->rootMove[0] = 0.0f;
        partner->rootMove[1] = 0.0f;
        partner->rootMove[2] = 0.0f;
        break;
    /* Piece 3: slide smoothly to the spot and ease both headings over TOGETHER_FRAMES (both choices of the partner's
       step take the same time); then stand exactly there and set timer0 to one second. Nothing in this step reads
       timer0 again (piece 4 runs on the next frame); what reads it is not found yet. */
    case 3:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        Actor_AdvanceMotionTracks(partner, 1.0f); /* move the animation on by one frame */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        /* The animation must not move it this frame. */
        partner->rootMove[0] = 0.0f;
        partner->rootMove[1] = 0.0f;
        partner->rootMove[2] = 0.0f;
        if (o->timer3 != 0) {
            if (PARTNER_STEP(o, partner) == 2) {
                frames = TOGETHER_FRAMES;
            } else {
                frames = TOGETHER_FRAMES;
            }
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, frames - o->timer3, frames);
            Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, frames - o->timer3, frames);
            Angle_Ease(&partner->rot[1], &partner->easeHeading, &partner->moveHeading, frames - o->timer3, frames);
        } else {
            o->act[2]++; /* on to the next piece */
            o->timer0 = gOptions.halfRate ? 30 : 60;
            *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
            o->rot[1] = o->moveHeading;
            partner->rot[1] = partner->moveHeading;
        }
        break;
    /* Piece 4: take the partner's height and tilt, and line the two bodies up (bone 0xD). */
    case 4:
        o->act[2]++; /* on to the next piece */
        o->pos[1] = partner->pos[1];
        o->rot[0] = partner->rot[0];
        o->rot[2] = partner->rot[2];
        /* line the two bodies up at bone 0xD: a helper still only in the original's machine code (its raw label
           guesses it corrects the pair's pose from a timer) */
        compose_related_actor_pair_node0d_pose_correction_from_timer_candidate(o);
        break;
    /* Piece 5: both animations play until the partner's ends. */
    case 5:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (Actor_AdvanceMotionTracks(partner, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        /* The animation must not move it this frame. */
        partner->rootMove[0] = 0.0f;
        partner->rootMove[1] = 0.0f;
        partner->rootMove[2] = 0.0f;
        compose_related_actor_pair_node0d_pose_correction_from_timer_candidate(o);
        break;
    /* Piece 6: both start the walking-together animation; the character turns back a quarter turn. */
    case 6:
        Char_StartMotionRef(o, 0.0f, 0.0f, &gShoulderCarrierMotions[0]);
        Char_StartMotionRef(partner, 0.0f, 0.0f, &gShoulderPartnerMotions[0]);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        Actor_SetTrackRestartMarks(partner); /* mark every animation layer to start over */
        o->rot[1] -= 0x4000;
        o->act[2] = 0xFF;
        compose_related_actor_pair_node0d_pose_correction_from_timer_candidate(o);
        break;
    /* Piece 0xFF: step 0x98. For any character but gGamePlayerNo[0], the walking-together animation starts again. */
    case 0xFF:
        start_step(o, 1, 0x98);
        if (o->kind != gGamePlayerNo[0]) {
            Char_StartMotionRef(o, 0.0f, 0.0f, &gShoulderCarrierMotions[0]);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            compose_related_actor_pair_node0d_pose_correction_from_timer_candidate(o);
        }
        break;
    }
}
