/* BOTH GAMES | game > player > motion_bind_and_door_walk.c */
/* Characters: lining up for a quarter-turn move (File 2), placing an object from animation curves (File 2), walking out
   through a door, and (online, File 1) telling the other players what our character is doing.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "camera.h"
#include "ctrl.h"
#include "message.h"
#include "map_state.h"
#include "enemy.h"
#include "job.h"
#include "savedtarget.h"
#include "motion_bind_and_door_walk_decls.h"
#include "enums/actor_type.h"
#include "enums/condition.h"

#ifdef VERSION_F2
/* Normal action, steps 0xCE and 0xCF: a character walks to a spot, plays one animation, turns a quarter turn into a
   second one, and goes on to step 0xCD.

   What the player sees: the character walks to a spot, plays an animation there, then turns a quarter turn into a
   second animation; 0xCE turns left, 0xCF right. Which scenes use these steps is not known yet.
   When the game runs it: once a frame while the character is in step 0xCE or 0xCF.
   In: o, the character. standPos and standHeading are the spot. Out: nothing.

   The pieces, by the number in act[2]: 0 and "others" walk to the spot; 1 and 2 play the first animation; 3 turns the
   character a quarter turn and starts the second; 4 and 5 play it out; 0xFF goes to step 0xCD.

   The animations are rows 1 to 4 of the characters' shared list of animations (1 and 3 for step 0xCE, 2 and 4 for
   0xCF). The first blends in from the pose before it over 16 sixtieths of a second (about a quarter of a second)
   when the character is in danger, else over 8 (about a seventh of a second); the minus sign the code gives these
   numbers picks the other of the game's two blend styles (what differs on screen is not known yet). Status mark
   0x2000 is set meanwhile.
   Name: worked out from what it does (it was Char_AlignToSavedGoalF2).

   Games: File 2 only.
   Versions: Japanese. */
void Char_PlayQuarterTurnAtSpotF2(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, its animation moves it unscaled,
       and movement flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000); /* status mark 0x2000 (what it does is not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* the hit timer never counts down */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: note the spot and heading, and take the first step towards it. */
        o->motionKind = 0x27; /* what other players' machines are told it is doing: 0x27, this lining-up move */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        /* On the way: keep walking; the call answers 1 once the character is on the spot. */
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        /* Piece 1: start the first animation. */
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x27; /* what others see it doing: 0x27, as above */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        /* blend in over 16 sixtieths of a second in danger, else 8 (the minus sign: the other blend style) */
        Char_StartMotionRef(o, 0.0f, o->condition == CONDITION_DANGER ? -16.0f : -8.0f, (MotRef *)(D_006D57D0
            + (o->act[1] == 0xCE ? 1 : 2) * 8));
        break;
    case 2:
        /* Piece 2: play it to its end. */
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        /* Piece 3: turn a quarter turn (0x4000 left, 0xC000 right) and start the second animation with no blend. */
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        o->rot[1] += (s16)(o->act[1] == 0xCE ? 0x4000 : 0xC000);
        Char_StartMotionRef(o, 0.0f, 0.0f, (MotRef *)(D_006D57D0 + (o->act[1] == 0xCE ? 3 : 4) * 8));
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 4:
        /* Pieces 4 and 5: play the second animation; each piece waits for it to reach its end once. */
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            o->act[2] = 0xFF;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
        }
        break;
    case 0xFF:
        /* Finished: on to step 0xCD of the normal action. */
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}
#endif

#ifdef VERSION_F2
/* Places an object on a set path: six recorded lines of numbers over time (curves) give where it is (left-right,
   up-down, front-back) and how it is turned, frame by frame.

   When the game runs it: File 2's item-handling steps (aiming_and_firing.c) call it for the item in a character's
   hand when the character holds it in hold style 0xC; you see the item move along its recorded path in the hand.
   In: owner, the object; curves, the six curves; time, the frame to read them at. Out: 1 once any curve has passed
   its last point, or when there is no object; 0 otherwise.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
u8 Curve_SetOwnerMatrixF2(CurveMatrixOwner *owner, CurveRef *curves, f32 time) {
    f32 v[6];
    s32 i;
    CurveRef *c;
    s32 frame;
    s32 end;

    end = 0;
    if (owner == NULL) { /* no object: nothing to place */
        return 1;
    }
    flmatInit(owner->matrix); /* start from no move and no turn */
    frame = time;
    /* Read each curve at this frame (0 for a missing or empty one); "end" becomes 1 past a curve's last point. */
    for (i = 0; i < 6; i++) {
        v[i] = 0.0f;
        c = &curves[i];
        if (c->keys != NULL && c->count != 0) {
            v[i] = interpolate_key_pairs_and_mark_end((KeyPair *)c->keys, frame, c->count, &end);
        }
    }
    /* curves 3 to 5 turn it, curves 0 to 2 place it */
    flmatSetXYZ33(owner->matrix, v[3], v[4], v[5]);
    flmatSetTrans(owner->matrix, v[0], v[1], v[2]);
    return end;
}
#endif

/* Normal action, steps 0x42 and 0x65: a character walks out through a door.

   What the player sees: the character steps to the door (step 0x42 plays one animation there first), walks through, and
   fades out as the room changes. Used away from a door, it just walks the distance and goes on to step 0x7E.
   When the game runs it: once a frame while the character is in step 0x42 or 0x65.
   In: o, the character. Out: nothing.

   The pieces, by the number in act[2]:
        0, 1  note the door spot and walk to it; at a door a player tells the others it is leaving the room
        2     step 0x42 starts its first animation (0x2020); step 0x65 skips to the walk (piece 5)
        3, 4  play it, then start the walking-through animation (0x2021)
        5     a player at a door: after the door's own number of frames, the "stopped" status is set. No
              "break": piece 6 runs in the same frame
        6     walk until the door's walk-on distance is covered; at a door, start a half-second fade-out
        7     a partner (NPC) stands; a player, once the fade is done, changes rooms and takes its partners along

   How the games differ: File 2 blends the door animation in by condition (a blend of -16 in danger, else -8; File 1
   blends over 3 sixtieths of a second), and keeps the "walking through" status mark in another place.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_WalkOutThroughDoor(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does, and movement
       flag 0x10 (what that one does is not known yet). */
    o->moveFlags |= 0x1D;
    o->flags |= 0x10000; /* mark 0x10000 of flags (what it does is not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* the hit timer never counts down */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: get ready, note the door spot and take the first step (step 0x65 walks in mode 2). */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (o->atDoor && o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind); /* tell the other players' machines it has left its room */
        }
        o->status |= VER(0x10000, 0x2000000); /* the "walking through" status mark */
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        /* What others see it doing: busy at a door (0xA) or 7, the walk-through code; both are replaced by 7
           below in the same frame, so others only ever see 7. */
        switch (o->act[1]) {
        case 0x42:
            o->motionKind = 0xA;
            break;
        case 0x65:
            o->motionKind = 7;
            break;
        }
        switch (o->act[1]) {
        case 0x42:
            Char_StepToDoorSpot(o, 0);
            break;
        case 0x65:
            Char_StepToDoorSpot(o, 2);
            break;
        }
        o->motionKind = 7; /* what others see it doing: 7, walking through */
        break;
    default:
    case 1:
        /* Piece 1 (and the walk's own numbers): keep walking to the spot; there, piece 2. */
        switch (o->act[1]) {
        case 0x42:
            if (Char_StepToDoorSpot(o, 0)) {
                o->act[2] = 2;
            }
            break;
        case 0x65:
            if (Char_StepToDoorSpot(o, 2)) {
                o->act[2] = 2;
            }
            break;
        }
        break;
    case 2:
        /* Piece 2: start counting the distance walked (moveSum). Step 0x42 plays the door animation 0x2020;
           step 0x65 goes straight to the walk (piece 5) with walkOn units to cover. */
        o->motionKind = 7; /* what others see it doing: 7, walking through */
        o->moveSum[0] = 0.0f;
        o->moveSum[1] = 0.0f;
        o->moveSum[2] = 0.0f;
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        switch (o->act[1]) {
        case 0x42:
            o->act[2]++; /* on to the next piece */
            Char_StartMotion(o, 0x2020, 0.0f, VER(3.0f, o->condition == CONDITION_DANGER ? -16.0f : -8.0f));
            break;
        case 0x65:
            o->act[2] = 5;
            o->timer0 = 0;
            o->moveSum[2] = o->walkOn;
            break;
        }
        break;
    case 3:
        /* Piece 3: play the door animation to its end. */
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 4:
        /* Piece 4: start the walking-through animation 0x2021 with walkOn units to cover. */
        o->act[2]++; /* on to the next piece */
        o->timer0 = 0;
        o->moveSum[2] = o->walkOn;
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        Char_StartMotion(o, 0x2021, 0.0f, 3.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 5:
        /* Piece 5: a player at a door counts frames (30 a second); at the door kind's own number of frames (the first
           of the four numbers each kind of door action has in a table of door timings) it is marked "stopped" and
           goes to piece 6. */
        if (o->type == ACTOR_TYPE_PLAYER && o->atDoor && !((f32)o->timer0++ < D_006E78FC[o->doorAction * 4])) {
            o->act[2]++; /* on to the next piece */
            Char_SetStopStatus(o);
        }
        /* No "break": piece 6 runs in the same frame. */
    case 6:
        /* Piece 6: walk on. Once walkOn units are covered: away from a door, go on to step 0x7E; at a door, fade out
           over half a second and go to piece 7. */
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        o->moveSum[2] -= o->rootMove[2];
        if (o->moveSum[2] <= 0.0f) {
            if (!o->atDoor) {
                o->status &= ~VER(0x10000, 0x2000000); /* the "walking through" mark off */
                o->act[0] = 1;
                o->act[1] = 0x7E;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
            } else {
                o->act[2] = 7;
                Char_StartColorFade(o, 0xFF, gOptions.halfRate ? 15 : 30);
            }
        }
        break;
    case 7:
        /* Piece 7: a computer-run person stands; a player, once the fade is done, changes rooms and takes its
           partners along. */
        if (o->type == ACTOR_TYPE_NPC) {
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
        } else if (o->fadeTime == 0) {
            Npc_TakePartnerThroughDoor(o);
        }
        break;
    }
}

#ifdef VERSION_F1
/* (Online) tells the other players' machines what our own character is doing.

   When the game runs it: whenever our character changes action, and when it does something with an item.
   In: o, the character; kind, which message. Out: nothing. Only online, and only for the player this machine plays.
        kind 1: the character's action and step, room, place, heading, health, status, the item in its hand and in
                use, its aim, the room object it stands on, the enemy it aims at, its virus level, and four small
                numbers the code copies without showing what they are (44 bytes in all; a byte holds one small
                number, 0 to 255)
        kind 7: what it did with items this frame (12 bytes)
        kind 0, or any other character: nothing is sent
        any other kind: a message is still sent, with nothing filled in but its two spare opening bytes (both 0)
   The player sees nothing here; the other players see our character move and act on their screens.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_SendOwnUpdate(DrawObjFull *o, u8 kind) {
    struct {
        u8 kind;
        u8 len;
        u8 unk2;
        u8 unk3;
        u8 data[60];
    } m;
    s32 pri = 4;

    if (!is_session_submode_1_or_2()) {
        return;
    }
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        if (o->kind != gGame.playerNo) {
            return;
        }
        break;
    default:
        return;
    }
    /* Two spare bytes at the message's start, before its contents, always 0 here. */
    m.unk3 = 0;
    m.unk2 = 0;
    switch (kind) {
    case 0:
        return;
    case 1:
        /* The full report. Status mark 0x8000000 comes off as it is sent (what it marks is not known yet). */
        pri = 4;
        o->status &= ~0x8000000;
        m.kind = kind;
        m.len = 0x2C;
        m.data[0] = o->act[0];
        m.data[1] = o->act[1];
        m.data[2] = o->act[2];
        m.data[3] = o->act[3];
        m.data[0x20] = o->room;
        *(f32 *)&m.data[4] = o->pos[0];
        *(f32 *)&m.data[8] = o->pos[1];
        *(f32 *)&m.data[0xC] = o->pos[2];
        *(s16 *)&m.data[0x10] = o->rot[1];
        *(s16 *)&m.data[0x12] = o->hp;
        *(s32 *)&m.data[0x14] = o->status;
        m.data[0x18] = o->handItem;
        m.data[0x19] = o->useItem;
        m.data[0x1A] = o->unk_C80; /* (not known yet) */
        m.data[0x1B] = o->unkCB0; /* the room object it stands on */
        *(s16 *)&m.data[0x1C] = o->aimPitch;
        *(s16 *)&m.data[0x1E] = o->aimPitchAdd;
        m.data[0x21] = o->unkCDC; /* the enemy it aims at (0xFF: none) */
        m.data[0x23] = Player_GetVirusBandLocal();
        m.data[0x24] = o->unk_CAA; /* two more bytes (not known yet) */
        m.data[0x25] = o->unkCAB;
        /* 1 when mark 0x20000000 of flags is on */
        if (o->flags & 0x20000000) {
            m.data[0x26] = 1;
        } else {
            m.data[0x26] = 0;
        }
        break;
    case 7:
        /* The item report. */
        m.kind = kind;
        m.len = 0xC;
        pri = 4;
        *(u16 *)&m.data[0] = o->itemEvents;
        m.data[2] = o->itemA;
        m.data[3] = o->itemB;
        m.data[4] = o->itemHolder;
        m.data[5] = o->unkDA5; /* (not known yet) */
        m.data[6] = o->useItem;
        break;
    }
    Session_SendMessage(o->kind + 1, (u8 *)&m, 0, pri); /* send it (the first number is the player's number plus 1) */
}
#endif
