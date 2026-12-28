// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > player > hurt > hurt_blown_away.c */
/* A character is hit (File 1's step), and a character is blown off its feet (both games): it flies, lands, slides to a
   stop and lies there.

   How the games differ: File 2's "is hit" step is Char_StepStruckF2 in struck_f2.c.

   Words used below: animations 0x1021 and 0x1022 are the stagger on the spot (from behind, from the front) and 0x1045
   one of the deep-water ones; struckMotion keeps the hit animation chosen (select_hit_response_motion); unk14C is the
   hit's own angle, in 256ths of a turn, added to the attacker's heading; "hit flag 1" is a mark some hits carry that
   lets the next hit land at once and gives the cries 8 and 9 (which attacks carry it is not traced yet).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "game_player_decls.h"
#include "game_player_hurt_decls.h"
#include "hurt_blown_away.h"
#include "enums/condition.h"

/* A full turn, in radians. */
#define TWO_PI 6.2831855f

#ifdef VERSION_F1
/* A character is hit.

   What the player sees: the character flinches toward or away from the blow. A light hit is a stagger; a hard hit
   (strength 2) throws it down and it slides along the floor. With a wall right behind it, it staggers on the spot. In
   deep water it has its own two animations.
   When the game runs it: once a frame while the character is in this step of the hurt action.
   In: o, the character. Out: nothing.

   The pieces, by the number in act[2]:
        0       work out which way it is knocked (act[3]: 1 forwards, 0 backwards) and start the animation
        1, 2    play the stagger to its mark; then back to standing
        3, 4    the throw of a hard hit: fly back, slowing, until it meets the floor
        5, 6    hit the floor and slide to a stop; then 0xFF
        0xFF    lie knocked down (Char_KnockDown)
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepStruck(DrawObjFull *o) {
    Vec3 dir = gStruckDirection;
    u8 kind;
    u8 ground;
    DrawObjFull *by;
    FlightDef *d;
    f32 frames;
    f32 floor;
    s32 blocked;
    s32 back;
    u8 condition;
    s16 motion;

    o->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    /* A hit with any strength makes it safe from more hits for now; hit flag 1 takes that away again. */
    if (o->hitStrength) {
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    if (o->hitFlags & 1) {
        o->noHitTimer = 0;
    }
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x90; /* what others see it doing: 0x90, "being shoved or knocked over" */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* A hit of strength 0: safe from hits for only a sixth of a second (5 frames at 30 a second). */
        if (o->hitStrength == 0) {
            o->noHitTimer = gOptions.halfRate ? 5 : 10;
        }
        /* Its cry: sound 8 or 9 for hit flag 1; otherwise one of its two usual cries and the hit effect. */
        if (o->hitFlags & 1) {
            request_class0_actor_sound(o, random_number(1) % 2 + 8);
        } else {
            request_random_actor_sound_variant(o); /* one of two sounds, at random */
            /* the hit effect on a random part of the body */
            Effect_HitOnRandomBodyPart(o);
        }
        /* Who hit it: for a shot (hitter type 9), the one it has noted as its partner in this; otherwise from the hit
           record. */
        switch (o->hitterType) {
        case 9:
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
            switch (o->hitterOwnerType) {    /* SLES_515.89 looks up who owns the thing that hit, as File 2 does */
            case 0:
            case 1:
                by = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
                break;
            default:
                by = o->partner;
                break;
            }
#else
            by = o->partner;
#endif
            break;
        default:
            by = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
            break;
        }
        /* The direction it is knocked in. Nobody to blame: the hit's own direction (the way it faces, if that points up
           or down). Somebody: the line from them to the character; or, when the hit names an angle (unk14C), the
           attacker's heading turned by it. */
        if (by == NULL) {
            dir = *(Vec3 *)o->hitDir;
            if (!(flAbs(dir.y) < 1.0f)) {
                dir = *(Vec3 *)o->forward;
            }
        } else if (o->unk14C == 0) {
            dir.x = o->pos[0] - by->pos[0];
            dir.y = o->pos[1] - by->pos[1];
            dir.z = o->pos[2] - by->pos[2];
            flvecNormalize(&dir.x);
        } else {
            flvecRotY(&dir.x, TWO_PI * (s32)(u16)(by->rot[1] + ((s16)o->unk14C << 8)) / 65536.0f);
        }
        /* act[3] is 1 when that direction is forwards for the character. Is there a wall 60 units that way? Then turn
           the character to line up with the direction. */
        o->act[3] = (flvecInnerProduct(o->forward, &dir.x) < 0.0f) ^ 1;
        blocked = Char_ProbeAhead(o, 0x1FFFF, 0, o->act[3] ? 60.0f : -60.0f) != 0;
        if (blocked) {
            blocked = Char_LookUpMotionVariantEntry(o, 0x1FF) != 0;
        }
        if (dir.x == 0.0f) {
            dir.x = 0.0001f;
        }
        o->rot[1] = flConvertRtoS(flArcTan2(dir.x, dir.z));
        if (o->act[3] == 0) {
            o->rot[1] += 0x8000;
        }
        /* Standing in deep water (floor kind 3): one of two water animations, by the hit's strength, and nothing else.
           */
        if (o->inWater) {
            ground = 0;
            Coll_GetFloorHeight(o->pos, &ground, 0xFF);
            if (ground == 3) {
                if (o->act[3]) {
                    o->rot[1] += 0x8000;
                }
                o->act[3] = 0;
                switch (o->hitStrength) {
                case 0:
                    Char_StartMotion(o, 0x1045, 0.0f, 10.0f);
                    break;
                case 1:
                case 2:
                default:
                    Char_StartMotion(o, 0x1046, 0.0f, 10.0f);
                    break;
                }
                break;
            }
        }
        /* A wall: stagger on the spot (0x1021 or 0x1022). No wall: the animation for this hit and side; a hard hit goes
           on to the throw (piece 3). */
        if (blocked) {
            Char_StartMotion(o, o->act[3] ? (s16)0x1022 : (s16)0x1021, 0.0f, 10.0f);
        } else {
            if (o->act[1] == 0x4A) {
                o->act[3] = random_number(1) & 1;
            }
            o->struckMotion = select_hit_response_motion(o, o->act[3] != 0);
            motion = o->struckMotion;
            if (o->act[1] != 0x40 && o->hitStrength == 0) {
                condition = o->condition;
                o->condition = CONDITION_FINE;
                Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
                o->condition = condition;
            }
            Char_StartMotion(o, motion, 0.0f, 10.0f);
            if (o->hitStrength == 2) {
                o->act[2] = 3;
                Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            }
        }
        break;
    case 1:
        /* Piece 1: play the stagger to its mark. */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (o->motionTracks[1].event & 0x40) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f); /* the standing animation, blended in over 20 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 3:
        /* Piece 3: the throw. Its distance, braking and fall come from the table gFlightDefs (row 1 forwards, row 0
           backwards). No "break" at its end: piece 4 follows at once. */
        o->act[2]++; /* on to the next piece */
        d = &gFlightDefs[o->act[3]];
        frames = o->motionTracks[0].unk8;
        if (frames == 0.0f) {
            frames = o->motionTracks[0].endFrame;
        }
        frames = FRAMES(frames);
        o->vel[0] = 0.0f;
        o->vel[2] = d->distance / frames;
        o->vel[1] = 0.0f;
        o->accel[2] = d->brake / FRAME_STEPS;
    case 4:
        d = &gFlightDefs[o->act[3]];
        o->moveFlags |= 0xA; /* for this frame: it keeps its floor, it moves as far as its animation does */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        /* Piece 4: from frame 4 on, move at the throw's speed, braking, and start to fall. */
        if (!(o->motionTracks[0].frame < 4.0f)) {
            *(Vec3 *)o->pushLocal = *(Vec3 *)o->vel;
            o->pushLocal[2] *= o->act[3] ? 1.0f : -1.0f;
            o->vel[1] -= d->gravity / FRAME_STEPS;
            o->vel[2] -= o->accel[2];
            if (o->vel[2] < 0.0f) {
                o->vel[2] = 0.0f;
                o->accel[2] = 0.0f;
            }
        }
        /* Has it reached the floor? Then, once the animation is far enough, on to piece 5. */
        floor = Coll_GetFloorHeight(o->pos, &kind, 0xFF) - 0.1f;
        if (o->pos[1] + o->vel[1] < floor) {
            o->moveFlags &= ~2;
            if (!(o->motionTracks[0].frame < o->motionTracks[0].unk8)) {
                o->act[2]++; /* on to the next piece */
                break;
            }
        }
        /* Early in the throw (up to frame 14 or 16): a wall in the way stops it, and it staggers on the spot. */
        back = (o->act[3] != 0) ^ 1;
        if (o->motionTracks[0].frame <= (back ? 16.0f : 14.0f)) {
            blocked = Char_ProbeAhead(o, 0x1FFFF, 0, back ? -60.0f : 60.0f) != 0;
            if (blocked) {
                blocked = Char_LookUpMotionVariantEntry(o, 0x1FF) != 0;
            }
            if (blocked) {
                o->act[2] = 1;
                Char_StartMotion(o, o->act[3] ? (s16)0x1022 : (s16)0x1021, 0.0f, 10.0f);
            }
        }
        break;
    case 5:
        /* Piece 5: landing. Start the lying animation for that side, and spread the speed left over the slide's frames.
           It tilts to lie flat on the floor; effect 0x41 starts where it lands. */
        o->act[2]++; /* on to the next piece */
        d = &gFlightDefs[o->act[3]];
        Char_StartMotion(o, o->act[3] ? 0x1040 : 0x1042, 0.0f, 10.0f);
        o->timer0 = FRAMES(d->slideFrames);
        o->accel[2] = o->vel[2] / o->timer0;
        o->vel[2] -= o->accel[2];
        o->pushLocal[2] = o->vel[2] * (o->act[3] ? 1.0f : -1.0f);
        o->timer0--;
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / FRAMES(o->motionTracks[0].endFrame);
        Effect_Spawn41AtActor(o);
        break;
    case 6:
        /* Piece 6: slide to a stop; when the animation ends, piece 0xFF. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        if (o->timer0 != 0) {
            o->vel[2] -= --o->timer0 != 0 ? o->accel[2] : o->vel[2];
            o->pushLocal[2] = o->vel[2] * (o->act[3] ? 1.0f : -1.0f);
        }
        break;
    case 0xFF:
        Char_KnockDown(o);
        break;
    }
    /* The push from all this is never more than 10 units a frame, either way. */
    if (o->pushLocal[2] > 10.0f) {
        o->pushLocal[2] = 10.0f;
    }
    if (o->pushLocal[2] < -10.0f) {
        o->pushLocal[2] = -10.0f;
        /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: match: the early
           return keeps the original's machine steps after the tests above. */
        return;
    }
}
#endif

/* A character is blown off its feet.

   What the player sees: the character is thrown through the air away from what hit it, lands, slides and lies on the
   floor. With a wall within 60 game units in the way it is thrown, the throw starts with the stagger animation in
   place of the flying one; piece 1 still sets up the flight on the next frame, so only the first animation changes.
   When the game runs it: once a frame while the character is in this step of the hurt action.
   In: o, the character. Out: nothing.
   How it differs from Char_StepStruck: always a hard hit; the throw is higher and longer (rows 2 and 3 of gFlightDefs)
   and starts with an upward speed.

   The pieces, by the number in act[2]:
        0     work out which way it is thrown and start the animation
        1, 2  the flight: forward speed, braking, and a rise and fall, until it meets the floor
        3, 4  hit the floor and slide to a stop
        5     lie knocked down
   Name: worked out from what it does.

   How the games differ: For a shot, File 2 looks up the shot's owner; File 1 uses the partner noted in the hit.

   Games: Both games.
   Versions: Japanese. */
void Char_StepBlownAway(DrawObjFull *o) {
    Vec3 dir = gBlownDirection;
    u8 kind;
    DrawObjFull *by;
    FlightDef *d;
    f32 facing;
    f32 frames;
    f32 floor;
    s32 blocked;
    s32 back;

    o->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x90; /* what others see it doing: 0x90, "being shoved or knocked over" */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->hitStrength = 2;
        request_random_actor_sound_variant(o); /* one of two sounds, at random */
        /* the hit effect on a random part of the body */
        Effect_HitOnRandomBodyPart(o);
        /* Who did it. */
        switch (o->hitterType) {
        case 9:
#ifdef VERSION_F2
            switch (o->hitterOwnerType) {
            case 0:
            case 1:
                by = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
                break;
            default:
                by = o->partner;
                break;
            }
#else
            by = o->partner;
#endif
            break;
        default:
            by = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
            break;
        }
        /* The direction of the throw: nobody to blame, the hit's own direction (the way it faces, if that points up or
           down); somebody, their heading turned by the hit's angle. */
        if (by == NULL) {
            dir = *(Vec3 *)o->hitDir;
            if (!(flAbs(dir.y) < 1.0f)) {
                dir = *(Vec3 *)o->forward;
            }
        } else {
            flvecRotY(&dir.x, TWO_PI * (s32)(u16)(by->rot[1] + ((s16)o->unk14C << 8)) / 65536.0f);
        }
        /* "facing" is below 0 when that direction is backwards for the character. A wall 60 units that way: start
           the stagger animation and end this frame early. Piece 1 still sets up the flight on the next frame, so the
           wall changes only the animation it starts with. */
        facing = flvecInnerProduct(o->forward, &dir.x);
        blocked = Char_ProbeAhead(o, 0x1FFFF, 0, facing < 0.0f ? -60.0f : 60.0f) != 0;
        if (blocked) {
            blocked = Char_LookUpMotionVariantEntry(o, 0x1FF) != 0;
        }
        if (dir.x == 0.0f) {
            dir.x = 0.0001f;
        }
        o->rot[1] = flConvertRtoS(flArcTan2(dir.x, dir.z));
        if (facing < 0.0f) {
            o->rot[1] += 0x8000;
        }
        if (blocked) {
            Char_StartMotion(o, facing < 0.0f ? (s16)0x1021 : (s16)0x1022, 0.0f, 10.0f);
            return;
        }
        o->struckMotion = select_hit_response_motion(o, (facing < 0.0f) ^ 1);
        Char_StartMotion(o, o->struckMotion, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->act[3] = (facing < 0.0f) ^ 1; /* 1 thrown forwards, 0 backwards */
        break;
    case 1:
        /* Piece 1: set up the flight from gFlightDefs: the forward speed to cover its distance in the animation's
           frames, and an upward speed that brings it back down in that time. No "break" at its end: piece 2 follows at
           once. */
        o->act[2]++; /* on to the next piece */
        d = &gFlightDefs[o->act[3] + 2];
        frames = o->motionTracks[0].unk8;
        if (frames == 0.0f) {
            frames = o->motionTracks[0].endFrame;
        }
        frames -= d->lead;
        frames = FRAMES(frames);
        o->vel[0] = 0.0f;
        o->vel[2] = d->distance / frames;
        o->vel[1] = frames / 2.0f * d->gravity;
        o->accel[2] = d->brake / FRAME_STEPS;
    case 2:
        d = &gFlightDefs[o->act[3] + 2];
        o->moveFlags |= 0xA; /* for this frame: it keeps its floor, it moves as far as its animation does */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        /* Piece 2: from frame 4 on, move at the flight's speed, braking, and let gravity pull it down. */
        if (!(o->motionTracks[0].frame < 4.0f)) {
            *(Vec3 *)o->pushLocal = *(Vec3 *)o->vel;
            o->pushLocal[2] *= o->act[3] ? 1.0f : -1.0f;
            o->vel[1] -= d->gravity / FRAME_STEPS;
            o->vel[2] -= o->accel[2];
            if (o->vel[2] < 0.0f) {
                o->vel[2] = 0.0f;
                o->accel[2] = 0.0f;
            }
        }
        /* Has it reached the floor? Then, once the animation is far enough, on to piece 3. */
        floor = Coll_GetFloorHeight(o->pos, &kind, 0xFF) - 0.1f;
        if (o->pos[1] + o->vel[1] < floor) {
            o->moveFlags &= ~2;
            if (!(o->motionTracks[0].frame < o->motionTracks[0].unk8)) {
                o->act[2]++; /* on to the next piece */
                return;
            }
        }
        /* Early in the flight (up to frame 14 or 16): a wall in the way sends it back to piece 1 with the stagger
           animation; piece 1 sets up the flight again on the next frame. */
        back = (o->act[3] != 0) ^ 1;
        if (o->motionTracks[0].frame <= (back ? 16.0f : 14.0f)) {
            blocked = Char_ProbeAhead(o, 0x1FFFF, 0, back ? -60.0f : 60.0f) != 0;
            if (blocked) {
                blocked = Char_LookUpMotionVariantEntry(o, 0x1FF) != 0;
            }
            if (blocked) {
                o->act[2] = 1;
                Char_StartMotion(o, o->act[3] ? (s16)0x1022 : (s16)0x1021, 0.0f, 10.0f);
            }
        }
        return;
    case 3:
        /* Piece 3: landing. Start the lying animation for that side, and spread the speed left over the slide's frames.
           It tilts to lie flat on the floor; effect 0x41 starts where it lands. */
        o->act[2]++; /* on to the next piece */
        d = &gFlightDefs[o->act[3] + 2];
        Char_StartMotion(o, o->act[3] ? 0x1040 : 0x1042, 0.0f, 10.0f);
        o->timer0 = FRAMES(d->slideFrames);
        o->accel[2] = o->vel[2] / o->timer0;
        o->vel[2] -= o->accel[2];
        o->pushLocal[2] = o->vel[2] * (o->act[3] ? 1.0f : -1.0f);
        o->timer0--;
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / FRAMES(o->motionTracks[0].endFrame);
        Effect_Spawn41AtActor(o);
        break;
    case 4:
        /* Piece 4: slide to a stop; when the animation ends, piece 5. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        if (o->timer0 != 0) {
            o->vel[2] -= --o->timer0 != 0 ? o->accel[2] : o->vel[2];
            o->pushLocal[2] = o->vel[2] * (o->act[3] ? 1.0f : -1.0f);
        }
        break;
    case 5:
#ifdef VERSION_F2
        Char_KnockDownF2(o, 0);
#else
        Char_KnockDown(o);
#endif
        break;
    }
}
