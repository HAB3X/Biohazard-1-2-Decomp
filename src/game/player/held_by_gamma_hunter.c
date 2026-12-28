// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > held_by_gamma_hunter.c */
/* A character in the jaws of a Gamma Hunter (action 5, steps 0x13 and 0x14): the player sees the character lifted
   in the hunter's mouth and bitten until it gets away and drops, or swallowed. The hunter's side is
   GammaHunter_GrabSwallowFront and GammaHunter_GrabSwallowJump. Animations: six per motion set (motionGroup), by
   where this code uses them: 0 caught, 1 held and bitten, 2 swallowed, 3 getting away, 4 landing, 5 sinking in deep
   water. Frames: 30 a second; a count halved under gOptions.halfRate is given in sixtieths of a second.

   Games: Both games.
   Versions: Japanese. */

#include "grabbed.h"
#include "held_by_gamma_hunter.h"
#include "enums/actor_type.h"

/* Puts the character in the hunter's jaws. It takes the offset `at`, turns it the way the hunter's bone 19 (a joint
   of its skeleton: its mouth, by this use) faces, adds where that bone is, and takes off where the character's own
   bone 2 sits in its body, so that bone ends up in the mouth. Both functions below use it every frame of the hold.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void hang_from_jaws(DrawObjFull *o, Enemy *by, Vec3 *at) {
    flvecApplyMat33_2(at, ACTOR_BONES(by)[19]->world);
    o->pos[0] = at->x + ACTOR_BONES(by)[19]->world[3][0];
    o->pos[1] = at->y + ACTOR_BONES(by)[19]->world[3][1];
    o->pos[2] = at->z + ACTOR_BONES(by)[19]->world[3][2];
    o->pos[0] -= ACTOR_BONES(o)[2]->local[3][0];
    o->pos[1] -= ACTOR_BONES(o)[2]->local[3][1];
    o->pos[2] -= ACTOR_BONES(o)[2]->local[3][2];
}


#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
extern f32 kOneTenth;
#define JAWS_FLOOR_STEP kOneTenth
#else
#define JAWS_FLOOR_STEP 0.1f
#endif

/* Action 5, step 0x13: caught by a Gamma Hunter from the front. Runs once a frame while the character is held; the
   player sees it turn to the hunter, hang in its jaws while it bites, and be swallowed when the hunter says so
   (GRAB_KILL), or get away and drop to the floor or into the water. Nothing can hit it from anything else meanwhile.
   Pieces (act[2]): 0 caught (the hunter's grab kind 0x18); 1 and 2 the caught animation, turning to face the
   hunter; 3 into the jaws (bite hit kind 0x2A, the first bite's entry in the game's table of hits); 4 held (bite
   hit kind 0x2B at each bite of the animation) until swallowed; 5 getting away; 6 dropping; 7 and 8 landing, then
   the hurt action's step 0x10 (action 3, getting up); 10 and 11 swallowed: no health, dead (action 4, step 8, with
   the dead marks and the dying-here mark), unseen from animation frame 124; 20 and 21 sinking in deep water, then
   the water walk (normal action step 0x4A); 0xFF let go. The holder is kept in unkB24.
   When the hunter is gone it lets go (0xFF); when the hunter turns to another player, it lets go, or gets away
   (piece 5) once held; when the hunter is hurt or leaves its attack (action 2), it gets away.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_HeldInJaws(DrawObjFull *o) {
    Enemy *by = NULL;
    DrawObjFull *who;
    f32 floor;
    u8 step;
    u8 ground;
    s16 turn;

    ground = 0;
    step = o->act[2];
    o->moveFlags |= VER(0x1F, 0x1B);
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        if (by == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == ACTOR_TYPE_PLAYER) {
            if (by->targetIndex != o->kind) {
                switch (o->act[2]) {
                case 0:
                case 1:
                case 2:
                case 3:
                    o->act[2] = 0xFF;
                    break;
                case 4:
                    o->act[2] = 5;
                    break;
                }
            }
        }
        if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
            switch (o->act[2]) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                o->act[2] = 5;
                break;
            }
        }
    }
    if (o->act[2] >= 5) {
        o->moveFlags &= ~1;
    }
    if (o->act[2] != step) {
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    /* 0: caught: note who holds it and tell the hunter, start turning to face it */
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB0; /* what others see it doing: 0xB0, "held by an enemy" */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->grabTimer = 0;
        o->grabSignal = 0;
        o->unkB9D[2] = 0;
        who = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
        if (who == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        o->unkB24 = who;
        o->grabPartner = who->character;
        who->grabHeld = 1;
        who->grabSignal = GRAB_CAUGHT;
        who->grabPartner = o->kind;
        who->unkB24 = o;
        who->grabKind = 0x18;
        turn = who->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &turn, 1.0f, 2.0f);
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    /* 1 and 2: the caught animation while it turns to face the hunter */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldInJawsMotions[(u8)o->motionGroup * 6]);
        turn = by->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &turn, 1.0f, 2.0f);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        turn = by->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &turn, 1.0f, 2.0f);
        break;
    /* 3: into the jaws, with the first bite */
    case 3: {
        Vec3 at;

        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -8.0f, &gHeldInJawsMotions[(u8)o->motionGroup * 6 + 1]);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->rot[1] = by->rot[1] + 0x8000;
        at = gJawsCatchOffset;
        hang_from_jaws(o, by, &at);
        Char_TakeHitByKind(o, 0x2A);
        break;
    }
    /* 4: held in the jaws; a bite hurts at each bite of the animation (it reports 2) */
    case 4: {
        Vec3 at;

        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x2B);
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2] = 10;
            return;
        }
        at = gJawsHoldOffset;
        hang_from_jaws(o, by, &at);
        break;
    }
    /* 5: getting away: the hunter is told (GRAB_ESCAPED) */
    case 5:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &gHeldInJawsMotions[(u8)o->motionGroup * 6 + 3]);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        if (by != NULL) {
            by->grabAnswer = GRAB_ESCAPED;
            o->rot[1] = by->rot[1] + 0x8000;
        }
        break;
    /* 6: dropping until it reaches the floor, or, in deep water, 220 game units below the water line */
    case 6:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        ground = 0;
        if (o->inWater) {
            floor = Coll_GetFloorHeight(o->pos, &ground, 0xFF) - JAWS_FLOOR_STEP;
            if (ground == 2 || ground == 0) {
                if (o->pos[1] + o->rootMove[1] < floor) {
                    o->act[2]++; /* on to the next piece */
                    o->rootMove[1] = 0.0f;
                    o->pos[1] = floor;
                }
            } else {
                if (o->pos[1] + o->rootMove[1] < o->waterY - 220.0f) {
                    o->act[2] = 20;
                    o->rootMove[1] = 0.0f;
                    o->pos[1] = o->waterY - 220.0f;
                }
                if (o->pos[1] > o->waterY && o->pos[1] + o->rootMove[1] <= o->waterY) {
                    PLAY_SPLASH(o);
                }
            }
        } else {
            floor = Coll_GetFloorHeight(o->pos, &ground, 0xFF) - JAWS_FLOOR_STEP;
            if (o->pos[1] + o->rootMove[1] < floor) {
                o->act[2]++; /* on to the next piece */
                o->rootMove[1] = 0.0f;
                o->pos[1] = floor;
            }
        }
        break;
    /* 7 and 8: landing (effect 0x41 on dry floor), then hurt step 0x10 */
    case 7:
        o->act[2]++; /* on to the next piece */
        if (!o->inWater) {
            Effect_Spawn41AtActor(o);
        }
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &gHeldInJawsMotions[(u8)o->motionGroup * 6 + 4]);
        break;
    case 8:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            start_step(o, 3, 0x10);
        }
        return;
    /* 10 and 11: swallowed: no health left, then dead; hidden from animation frame 124 */
    case 10:
        o->act[2]++; /* on to the next piece */
        o->hp = 0; /* no health left */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &gHeldInJawsMotions[(u8)o->motionGroup * 6 + 2]);
        o->rot[1] = by->rot[1] + 0x8000;
        break;
    case 11:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->status |= VER(0x120, 0x140);
            Char_DropHeldItems(o, 0); /* drop what it holds */
            o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
            start_step(o, 4, 8);
            o->status |= VER(0x1000, 0x400000);
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            /* The animation must not move it this frame. */
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        if (o->motionTracks[0].frame >= 124.0f) {
            o->visible = 0; /* not drawn */
        }
        break;
    /* 20 and 21: sinking in deep water, pushed up 3.75 game units a frame (60 / 16) while the animation
       marks it, then the water walk */
    case 20:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -32.0f, &gHeldInJawsMotions[(u8)o->motionGroup * 6 + 5]);
        break;
    case 21:
        if (o->motionTracks[0].event & 0x10) {
            /* The animation must not move it this frame. */
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
            o->pushLocal[1] = 60.0f / (gOptions.halfRate ? 16.0f : 32.0f);
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            start_step(o, 1, 0x4A);
        }
        break;
    /* 0xFF: let go: one second in which it cannot be hit, then the water walk on kind-3 floors, else it stands */
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        Coll_GetFloorHeight(o->pos, &ground, 3);
        if (ground == 3) {
            start_step(o, 1, 0x4A);
            return;
        }
        stand_again(o, 10.0f);
        break;
    }
}

/* Action 5, step 0x14: caught by a Gamma Hunter that leapt at it. Runs once a frame while held; the same pieces as
   Char_HeldInJaws (with the leaping animations, gHeldInLeapingJawsMotions), with these differences: the hunter's
   grab kind is 0x19 (not 0x18) and the bites are hit kinds 0x2C and 0x2D (not 0x2A and 0x2B); an outside change of
   animation, or no hunter found at the start, sends it to the water walk (step 0x4A) instead of standing; a hunter
   that is hurt or leaves its attack before the bite lets it go at once (piece 0xFF), not by the getting-away
   animation; and a hunter that turns to another player sets it getting away (piece 5) at any piece before 5.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_HeldInLeapingJaws(DrawObjFull *o) {
    Enemy *by = NULL;
    DrawObjFull *who;
    f32 floor;
    u8 step;
    u8 ground;
    s16 turn;

    ground = 0;
    step = o->act[2];
    o->moveFlags |= VER(0x1F, 0x1B);
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) {
        start_step(o, 1, 0x4A);
        return;
    }
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        if (by == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == ACTOR_TYPE_PLAYER) {
            if (by->targetIndex != o->kind) {
                switch (o->act[2]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                    o->act[2] = 5;
                    break;
                }
            }
        }
        if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
            switch (o->act[2]) {
            case 0:
            case 1:
            case 2:
            case 3:
                o->act[2] = 0xFF;
                break;
            case 4:
                o->act[2] = 5;
                break;
            }
        }
    }
    if (o->act[2] >= 5) {
        o->moveFlags &= ~1;
    }
    if (o->act[2] != step) {
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    /* 0: caught: note who holds it and tell the hunter, start turning to face it */
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB0; /* what others see it doing: 0xB0, "held by an enemy" */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->grabTimer = 0;
        o->grabSignal = 0;
        o->unkB9D[2] = 0;
        who = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
        if (who == NULL) {
            start_step(o, 1, 0x4A);
            return;
        }
        o->unkB24 = who;
        o->grabPartner = who->character;
        who->grabHeld = 1;
        who->grabSignal = GRAB_CAUGHT;
        who->grabPartner = o->kind;
        who->unkB24 = o;
        who->grabKind = 0x19;
        turn = who->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &turn, 1.0f, 2.0f);
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    /* 1 and 2: the caught animation while it turns to face the hunter */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &gHeldInLeapingJawsMotions[(u8)o->motionGroup * 6]);
        turn = by->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &turn, 1.0f, 2.0f);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        turn = by->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &turn, 1.0f, 2.0f);
        break;
    /* 3: into the jaws, with the first bite */
    case 3: {
        Vec3 at;

        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -8.0f, &gHeldInLeapingJawsMotions[(u8)o->motionGroup * 6 + 1]);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->rot[1] = by->rot[1] + 0x8000;
        at = gLeapingJawsCatchOffset;
        hang_from_jaws(o, by, &at);
        Char_TakeHitByKind(o, 0x2C);
        break;
    }
    /* 4: held in the jaws; a bite hurts at each bite of the animation (it reports 2) */
    case 4: {
        Vec3 at;

        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x2D);
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2] = 10;
            return;
        }
        at = gLeapingJawsHoldOffset;
        hang_from_jaws(o, by, &at);
        break;
    }
    /* 5: getting away: the hunter is told (GRAB_ESCAPED) */
    case 5:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &gHeldInLeapingJawsMotions[(u8)o->motionGroup * 6 + 3]);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        if (by != NULL) {
            by->grabAnswer = GRAB_ESCAPED;
            o->rot[1] = by->rot[1] + 0x8000;
        }
        break;
    /* 6: dropping until it reaches the floor, or, in deep water, 220 game units below the water line */
    case 6:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        ground = 0;
        if (o->inWater) {
            floor = Coll_GetFloorHeight(o->pos, &ground, 0xFF) - JAWS_FLOOR_STEP;
            if (ground == 2 || ground == 0) {
                if (o->pos[1] + o->rootMove[1] < floor) {
                    o->act[2]++; /* on to the next piece */
                    o->rootMove[1] = 0.0f;
                    o->pos[1] = floor;
                }
            } else {
                if (o->pos[1] + o->rootMove[1] < o->waterY - 220.0f) {
                    o->act[2] = 20;
                    o->rootMove[1] = 0.0f;
                    o->pos[1] = o->waterY - 220.0f;
                }
                if (o->pos[1] > o->waterY && o->pos[1] + o->rootMove[1] <= o->waterY) {
                    PLAY_SPLASH(o);
                }
            }
        } else {
            floor = Coll_GetFloorHeight(o->pos, &ground, 0xFF) - JAWS_FLOOR_STEP;
            if (o->pos[1] + o->rootMove[1] < floor) {
                o->act[2]++; /* on to the next piece */
                o->rootMove[1] = 0.0f;
                o->pos[1] = floor;
            }
        }
        break;
    /* 7 and 8: landing (effect 0x41 on dry floor), then hurt step 0x10 */
    case 7:
        o->act[2]++; /* on to the next piece */
        if (!o->inWater) {
            Effect_Spawn41AtActor(o);
        }
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &gHeldInLeapingJawsMotions[(u8)o->motionGroup * 6 + 4]);
        break;
    case 8:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            start_step(o, 3, 0x10);
        }
        return;
    /* 10 and 11: swallowed: no health left, then dead; hidden from animation frame 124 */
    case 10:
        o->act[2]++; /* on to the next piece */
        o->hp = 0; /* no health left */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &gHeldInLeapingJawsMotions[(u8)o->motionGroup * 6 + 2]);
        o->rot[1] = by->rot[1] + 0x8000;
        break;
    case 11:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->status |= VER(0x120, 0x140);
            Char_DropHeldItems(o, 0); /* drop what it holds */
            o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
            start_step(o, 4, 8);
            o->status |= VER(0x1000, 0x400000);
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            /* The animation must not move it this frame. */
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        if (o->motionTracks[0].frame >= 124.0f) {
            o->visible = 0; /* not drawn */
        }
        break;
    /* 20 and 21: sinking in deep water, pushed up 3.75 game units a frame (60 / 16) while the animation
       marks it, then the water walk */
    case 20:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -32.0f, &gHeldInLeapingJawsMotions[(u8)o->motionGroup * 6 + 5]);
        break;
    case 21:
        if (o->motionTracks[0].event & 0x10) {
            /* The animation must not move it this frame. */
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
            o->pushLocal[1] = 60.0f / (gOptions.halfRate ? 16.0f : 32.0f);
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            start_step(o, 1, 0x4A);
        }
        break;
    /* 0xFF: let go: one second in which it cannot be hit, then the water walk on kind-3 floors, else it stands */
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        Coll_GetFloorHeight(o->pos, &ground, 3);
        if (ground == 3) {
            start_step(o, 1, 0x4A);
            return;
        }
        stand_again(o, 10.0f);
        break;
    }
}
