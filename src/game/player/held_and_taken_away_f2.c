// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > held_and_taken_away_f2.c */
/* A character caught by an enemy that takes it away (action 5, step 22 of File 2).

   Games: File 2 only.
   Versions: Japanese. */

#include "grabbed.h"
#include "game.h"
#include "effect_starters_f2_decls.h"
#include "held_and_taken_away_f2.h"
#include "enums/actor_type.h"

/* n sixtieths of a second as frames: n / 2 at the game's 30 a second (n only in File 2's COLLECTION, at 60). */
#define FRAMES_60(n) (gOptions.halfRate ? (n) / 2 : (n))

/* Keeps a number between two others. */
#define KEEP_BETWEEN(n, low, high) (n) = (n) > (high) ? (high) : (n) < (low) ? (low) : (n)

/* Where an enemy stands, read from its matrix (the numbers that hold its place and turn). Code note: read as one
   three-number group, which keeps the original's order of reads. */
#define SPOT(t) ((Vec3 *)&(t)->mtx[12])

/* One of the two hurt animations (entry 1 or 2 of the motion set), at random. */
#define EITHER_HURT_MOTION(o) (((u16)random_number(1) & 1) + 1 + (u8)(o)->motionGroup * 4)

/* The character is held in front of the enemy, hurt over and over, and then either let go or taken: pulled to the
   enemy, hidden, and put into action 1, step 186 (0xBA), the struggle where mashing must beat the virus gauge
   (check_virus_gauge_full).
   Runs every frame while the character is in action 5, step 22 (entry 22 of File 2's paired-motion table
   D_0071EA20, the table File 2 runs for a character held by an enemy); you see it hurt in the enemy's hold and then
   vanish into it. Which enemy starts this step is not traced yet. In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Pieces (act[2]):
     0        pairs with the enemy and stands at (-50, 0, 440) game units from it, in its own directions
     1        waits up to one second for the enemy to be ready; the first hit (hit kind 0x30, this grab's first hurt)
     2, 3     hurt over and over (hit kind 0x31 and a cry each time the animation ends)
     10 to 13 let go: about a quarter of a second more (16 sixtieths), then the getting-free animation
     20, 21   taken: health set to 1, a sixth of a second (10 sixtieths)
     22, 23   pulled to gTakenAwaySpot over half a second (30 sixtieths), speeding up, with cries
     24, 25   hidden for about three quarters of a second (46 sixtieths)
     30       starts action 1, step 186
     0xFF     one second of not being hit, then stands

   Animations (gHeldAndTakenMotions, four per motion set, motionGroup), by where this code uses them: 0 held, 1 and 2
   hurt, 3 getting free. Frames: 30 a second; a count halved under gOptions.halfRate is given in sixtieths of a
   second; 0x8000 is half a turn.

   How the games differ: File 1's table (D_006DD850) has 22 entries; there is no step 22.

   Games: File 2 only.
   Versions: Japanese. */
void Char_HeldAndTakenAway(DrawObjFull *o) {
    Vec3 from;
    Vec3 to;
    Enemy *by = NULL;
    Enemy *who;
    u8 step = o->act[2];

    /* For this frame: walls do not stop it, it keeps its floor, its animation moves it its own distance, movement
       mark 0x10 (not known yet). */
    o->moveFlags |= 0x1B;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* Something outside the step asked for a new animation: stand up at once, blending over 10 frames. */
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    /* After the first piece: the enemy let go (it left its holding action or was hurt), or a player is no longer its
       target: while being hurt, it is let go (piece 10); while waiting, an offline game stands. */
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        if (by == NULL) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
            switch (o->act[2]) {
            case 1:
                if (is_session_offline() == 1) {
                    o->act[2] = 0xFF;
                }
                break;
            case 2:
            case 3:
                o->act[2] = 10;
                break;
            }
        }
        if (o->type == ACTOR_TYPE_PLAYER && by->targetIndex != o->kind) {
            switch (o->act[2]) {
            case 2:
            case 3:
                o->act[2] = 10;
                break;
            }
        }
    }
    if (o->act[2] != step) {
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    /* Piece 0: pair with the enemy, face it, give it one second (timer0) to be ready, start the held animation and
       stand at (-50, 0, 440) in the enemy's own directions. */
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB0; /* what others see it doing: 0xB0, "held by an enemy" */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->grabTimer = 0;
        o->grabSignal = 0;
        o->unkB9D[2] = 0;
        by = (Enemy *)Char_Get(o->hitterType, o->hitterIndex);
        who = by;
        if (by == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        o->unkB24 = (DrawObjFull *)who;
        o->grabPartner = who->set;
        who->grabHeld = 1;
        who->grabAnswer = GRAB_CAUGHT;
        who->foundIndex = o->kind;
        who->found = o;
        o->rot[1] = who->rot[1] + 0x8000;
        o->timer0 = FRAMES_60(60);
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &gHeldAndTakenMotions[(u8)o->motionGroup * 4]);
        from.x = ((Vec3 *)o->pos)->x - ((Vec3 *)who->pos)->x;
        from.y = ((Vec3 *)o->pos)->y - ((Vec3 *)who->pos)->y;
        from.z = ((Vec3 *)o->pos)->z - ((Vec3 *)who->pos)->z;
        from.y = 0.0f;
        flvecRotY((f32 *)&from, -(kGpTwoPi * (f32)(s32)(u16)who->rot[1] / 65536.0f));
        from.x = -50.0f;
        from.y = 0.0f;
        /* The depth (z) kept between 440 and 440: always 440. Code note: written through the list form, as the
           original's code needs. */
        KEEP_BETWEEN(((f32 *)&from)[2], 440.0f, 440.0f);
        flvecRotY((f32 *)&from, kGpTwoPi * (f32)(s32)(u16)who->rot[1] / 65536.0f);
        ((Vec3 *)o->pos)->x = from.x + SPOT(who)->x;
        ((Vec3 *)o->pos)->y = from.y + SPOT(who)->y;
        ((Vec3 *)o->pos)->z = from.z + SPOT(who)->z;
        o->moveFlags &= ~1; /* walls stop it again */
        return;
    /* Piece 1: the second runs out: stand. GRAB_READY from the enemy: a hurt animation and the first hit. */
    case 1:
        if (o->timer0 == 0) {
            o->act[2] = 0xFF;
            return;
        }
        o->timer0--;
        if (o->grabSignal == GRAB_READY) {
            o->act[2] = 3;
            o->grabSignal = 0;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldAndTakenMotions[EITHER_HURT_MOTION(o)]);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            Char_TakeHitByKind(o, 0x30);
        } else {
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            /* The animation must not move it this frame. */
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        break;
    /* Pieces 2 and 3: a hurt animation; each time it ends, another hit, a cry, and back to piece 2. GRAB_KILL (99)
       from the enemy: this machine's own player is taken (piece 20); other machines wait for its update. */
    case 2:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldAndTakenMotions[EITHER_HURT_MOTION(o)]);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        /* runs on into piece 3 */
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Char_TakeHitByKind(o, 0x31);
            request_random_actor_sound_variant(o); /* one of two sounds, at random */
            o->act[2] = 2;
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            if (o->kind == gGame.playerNo) {
                o->act[2] = 20;
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            }
        }
        return;
    /* Pieces 10 to 13: tell the enemy "I got away", play on for 16 frames, then the getting-free animation to its
       end, and stand. */
    case 10:
        o->act[2]++; /* on to the next piece */
        by->grabAnswer = GRAB_ESCAPED;
        o->timer3 = FRAMES_60(16);
        /* runs on into piece 11 */
    case 11:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (--o->timer3 <= 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 12:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldAndTakenMotions[(u8)o->motionGroup * 4 + 3]);
        return;
    case 13:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    /* Pieces 20 and 21: tell the enemy GRAB_READY, set health to 1, and play on for 10 frames. */
    case 20:
        o->act[2]++; /* on to the next piece */
        o->timer3 = FRAMES_60(10);
        by->grabAnswer = GRAB_READY;
        o->hp = 1;
        /* runs on into piece 21 */
    case 21:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (--o->timer3 <= 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    /* Pieces 22 and 23: sound 5, then a slide to gTakenAwaySpot (in the enemy's own space) over 30 frames, getting
       faster, with cry 12 or 13 at random every frame. */
    case 22:
        o->act[2]++; /* on to the next piece */
        request_class0_actor_sound(o, 5);
        to = gTakenAwaySpot;
        flvecApplyMat33_2(&to, by->mtx);
        to.x += by->mtx[12];
        to.y += by->mtx[13];
        to.z += by->mtx[14];
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        *(Vec3 *)o->moveStart = to;
        o->timer3 = FRAMES_60(30);
        /* runs on into piece 23 */
    case 23:
        request_class0_actor_sound(o, (u16)random_number(1) & 1 ? 12 : 13);
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        Vec3_BlendSpeedingUp((Vec3 *)o->pos, (Vec3 *)o->moveSum, (Vec3 *)o->moveStart,
                             FRAMES_60(30) - o->timer3, FRAMES_60(30));
        if (--o->timer3 <= 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    /* Pieces 24 and 25: not drawn for 46 frames. */
    case 24:
        o->act[2]++; /* on to the next piece */
        o->timer3 = FRAMES_60(46);
        /* runs on into piece 25 */
    case 25:
        o->visible = 0; /* not drawn */
        if (--o->timer3 <= 0) {
            o->act[2] = 30;
        }
        break;
    /* Piece 30: still hidden, start action 1, step 186. */
    case 30:
        o->visible = 0; /* not drawn */
        start_step(o, 1, 186);
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        return;
    case 0xFF:
        o->noHitTimer = FRAMES_60(60); /* one second in which it cannot be hit */
        stand_again(o, 15.0f);
        break;
    }
}
