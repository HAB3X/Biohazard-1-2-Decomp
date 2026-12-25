/* BOTH GAMES | game > player > player_held_until_mashed.c */
/* Players, File 1's catch that needs button mashing (action 1, steps 0xC3 to 0xC8: break free, or a helper comes),
   the control check of step 0xCD, three questions about a character (can it be disturbed, does its poison work now,
   taking a partner through a door), three of File 1's enemy saved-pose checks, and the following effects' update.
   Frames are 30 a second.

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
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "vu0.h"
#include "ver.h"
#include "actor_step.h"
#include "actor_motion_step.h"
#include "batch_gameplay_step.h"
#include "crow_actions.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "movement_2_decls.h"
#include "game_effects_pool_decls.h"
#include "game_setup.h"
#include "player_held_until_mashed_decls.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"


void Effect_RampAndStepSheet(Obj250L *p, f32 *v);
void update_ramp_follow_effect(Obj250L *p, f32 *v);
#ifdef VERSION_F2
#define func_00829830 Partner_TakeWayToRoom
#endif
void func_00829830(DrawObjFull *o, s32 a);

/* The control check of action 1, step 0xC5 (File 1's table D_006DDB30): a character is caught and struggles (step 0xC5
   plays its struggling animation, hold_action30_descriptor7092c8). The player gets it out by mashing buttons 20 times,
   or another character comes to help.
   When it runs: once a frame while the character is in step 0xC5.
   Steps: first, if any player is in step 0xC3 (going to help) at its piece 2, this character moves to step 0xC4 (freed
   with help). Piece 0 sets the count of presses needed to 20 (struggle). In pieces 1 and 2 each press takes some off
   (Player_ReduceMashCount); at 0 the character moves to step 0xC6 (it breaks free); a press that counted sends the step
   back to piece 1, so the struggling animation starts again.
   In: o, the caught character. Out: 1 when a helper freed it, else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Player_HeldUntilMashedOrHelped20(DrawObjFull *o) {
    u8 i;
    u8 old;

    /* A helper has arrived (a player in step 0xC3, piece 2): freed with help, step 0xC4. */
    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &gPlayers[i];

        if (p->act[0] == 1 && p->act[1] == 0xC3 && p->act[2] == 2) {
            o->act[0] = 1;
            o->act[1] = 0xC4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->struggle = 0x14; /* 20 presses to break free */
        break;
    case 1:
    case 2:
        /* Take this frame's presses off; none left: it breaks free (step 0xC6). */
        old = o->struggle;
        Player_ReduceMashCount(o);
        if ((s8)o->struggle <= 0) {
            o->act[0] = 1;
            o->act[1] = 0xC6;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        } else if ((s8)o->struggle != old) {
            o->act[2] = 1; /* a press counted: the struggling animation starts again */
        }
        break;
    }
    return 0;
}

/* The control check of action 1, step 0xC8 (D_006DDB30): the harder form of step 0xC5's catch. A hit during step 0xC5
   moves the character here (by step 0xC7). It needs 60 presses, and the player has 20 seconds: if the count of presses
   is not used up by then, the character goes to step 0xCA and sinks out of sight and dies (Char_StepSinkToDeath).
   When it runs: once a frame while the character is in step 0xC8.
   Steps: a player in step 0xC3 at pieces 0 to 2 frees it (step 0xC4), as in step 0xC5. Piece 0 sets the count to 60 and
   the time to 600 frames at 30 a second (20 seconds; 1200 sixtieths under the 60-a-second rate). Pieces 1 and 2 take
   presses off as in step 0xC5 (at 0: step 0xC6, it breaks free) and count the time down.
   In: o, the caught character. Out: 1 when a helper freed it or the time ran out, else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Player_HeldUntilMashedOrHelped60(DrawObjFull *o) {
    u8 i;
    u8 old;

    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &gPlayers[i];

        /* A helper on its way or there (step 0xC3, pieces 0 to 2): freed with help, step 0xC4. */
        if (p->act[0] == 1 && p->act[1] == 0xC3 && p->act[2] < 3) {
            o->act[0] = 1;
            o->act[1] = 0xC4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->struggle = 0x3C; /* 60 presses to break free */
        o->timer3 = gOptions.halfRate ? 0x258 : 0x4B0; /* 20 seconds */
        break;
    case 1:
    case 2:
        /* Take this frame's presses off; none left: it breaks free (step 0xC6). */
        old = o->struggle;
        Player_ReduceMashCount(o);
        if ((s8)o->struggle <= 0) {
            o->act[0] = 1;
            o->act[1] = 0xC6;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            break;
        }
        if ((s8)o->struggle != old) {
            o->act[2] = 1; /* a press counted: the struggling animation starts again */
        }
        /* Time is up: it sinks and dies (step 0xCA). */
        if (o->timer3-- == 0) {
            o->act[0] = 1;
            o->act[1] = 0xCA;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
        break;
    }
    return 0;
}

/* The control check of action 1, step 0xC3 (D_006DDB30), the helper's side of step 0xC5's catch: a character goes to
   help a caught one. Only in piece 2 (the helper has arrived and waits) it looks at every player: when one is in step
   0xC4 (freed with help) the helper goes on to piece 3 and tells the other machines online; while one is still caught
   (step 0xC5 or 0xC8) or falling in (0xC9) it keeps waiting; when nobody is, it ends (piece 0xFF).
   When it runs: once a frame while the character is in step 0xC3.
   In: o, the helper. Out: 1 in piece 2, else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Player_WaitForHelpers(DrawObjFull *o) {
    u8 i;

    if (o->act[2] != 2) {
        return 0;
    }
    /* Look at what every player is doing. */
    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &gPlayers[i];

        if (p->act[0] == 1) {
            switch (p->act[1]) {
            case 0xC4: /* one is being freed: go on */
                o->act[2]++; /* on to the next piece */
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                return 1;
            case 0xC5: /* one is still caught or falling in: keep waiting */
            case 0xC8:
            case 0xC9:
                return 1;
            }
        }
    }
    o->act[2] = 0xFF; /* nobody is caught: end the step */
    return 1;
}

/* The control check of action 1, step 0xCD, in both games' tables (D_006DDB30, D_0071ED30). Step 0xCD is the sideways
   stance: the character holds a looping animation (others see motion kind 0x27) and can move sideways from it; steps
   0xCE and 0xCF lead into it and steps 0xD2 and 0xD3 lead back to it. What the stance looks like in the game is not
   proven.
   When it runs: once a frame while the character is in step 0xCD.
   Steps, first that applies: an empty check that never starts anything (Char_CheckNothingAfterStickFlick; it sits
   here as in the standing checks); the action button (doors, zones, pick-ups); a player's zone checks; right on the
   stick or pad starts step 0xD0, left starts step 0xD1 (moving sideways, Char_StepSideRoll); an aim button starts
   action 3, step 0x14 at its piece 1 (an animation, then action 1, step 0x81).
   In: o, the character. Out: 1 when it started something, else 0 (an aim press also answers 0).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Player_ReadControlsWhileWaiting(DrawObjFull *o) {
    u32 f;

    /* The action button and the zone checks come first. */
    if (Char_CheckNothingAfterStickFlick(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    /* Right (8, CTRL_RIGHT): side roll, step 0xD0. */
    f = o->ctrl.cur;
    if (f & 8) {
        o->act[0] = 1;
        o->act[1] = 0xD0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    /* Left (4, CTRL_LEFT): side roll, step 0xD1. */
    if (f & 4) {
        o->act[0] = 1;
        o->act[1] = 0xD1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    /* An aim button: action 3, step 0x14, from its piece 1. */
    if (o->ctrl.pressed & CTRL_AIM_ANY) {
        o->act[0] = 3;
        o->act[1] = 0x14;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* Answers whether an enemy must leave this character alone now. The tentacle tip and enemy type 30 use it to let go of
   the character they hold.
   Out: 1 when the character is not shown, is dying, dead or down (status bits 0x178: 8 and 0x10 dying, 0x20 dead,
   0x100 with 0x20 down, 0x40 not known yet), or is in action 1 with one of 13 motion kinds: 0xA busy at a door, 0x1A
   going through a door or a lift, 0x21 to 0x24 the deep-water moves, 0x27 the sideways stance, 0x30 an interaction at
   a room spot, and 8, 0xB, 0xD, 0x2B and 0x31 (not named yet; docs/VALUES.md "Motion kinds" lists who sets them);
   else 0.
   Name: worked out from what it does.
   How the games differ: File 2's own copy is in player_36_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CannotBeDisturbed(DrawObjFull *o) {
    /* Not shown, or dying, dead or down. */
    if (o->visible == 0) {
        return 1;
    }
    if (o->status & 0x178) {
        return 1;
    }
    /* In action 1, by what it is doing (its motion kind). */
    if (o->act[0] != 1) {
        return 0;
    }
    switch (o->motionKind) {
    case 8:
    case 0xA:
    case 0xB:
    case 0xD:
    case 0x1A:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x27:
    case 0x2B:
    case 0x30:
    case 0x31:
        return 1;
    }
    return 0;
}

/* Offline only: when a partner (a player character played by the game, not player 0) stands at a door, it goes through
   into the next room and then stands. If that room is not the one shown, the partner is hidden and its colour fade is
   stopped.
   When it runs: from the door steps, while a player waits for the screen to fade (player.c, player_3.c,
   motion_bind_and_door_walk.c).
   In: o, the partner. Out: nothing.
   Name: worked out from what it does.
   How the games differ: File 2 calls Partner_TakeWayToRoom (how 1: go through); File 1 calls func_00829830 at that
   place (not named yet). The status bit it clears is the "walking through a door" bit: 0x10000 in File 1, 0x2000000
   in File 2.

   Games: Both games.
   Versions: Japanese. */
void Npc_TakePartnerThroughDoor(DrawObjFull *o) {
    if (is_session_offline() != 0 && o->atDoor != 0 && o->type == ACTOR_TYPE_PLAYER && o->kind != 0) {
        /* Through the door into the next room; any scripted reaction it had (unkBD0) is dropped. */
        o->unkBD0 = 0;
        func_00829830(o, 1);
        /* Not the room on screen: hide it and stop its colour fade (flags 0xC000 and the fade's step, time and
           colour). */
        if (o->room != gOptions.room) {
            o->visible = 0; /* not drawn */
            o->flags &= ~0xC000;
            o->fadeStep = 0;
            o->fadeTime = 0;
            o->fadeColor = -1;
        }
        /* Then it stands (action 1, step 0), no longer "walking through" a door (the status the door steps set). */
        o->status &= ~VER(0x10000, 0x2000000);
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
    }
}

/* Answers whether a poisoned character's poison works this frame: only then does the poison take 5 health
   (Char_UpdateBleedPoison in player.c) and drip its effect on the floor (Effect_SpawnUnderOwnerPeriodically).
   Out: 1 when the character is poisoned (status bit 2), flag 0x10000 is off (the lift and door steps set it every
   frame, so not while it rides a lift or goes through a door) and it is moving about: its motion kind is 1 or 3
   (walking or running, as their setters Char_StepWalk and Char_StepRun show), 2 or 7, the deep-water moves 0x22 to
   0x24, 0x2E or 0x2F, or 0x1A (going through a door or a lift) outside step 0x34; else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_PoisonGivesOffEffect(DrawObjFull *o) {
    if (!(o->status & 2)) {
        return 0;
    }
    if (o->flags & 0x10000) {
        return 0;
    }
    /* Only in these motion kinds. */
    switch (o->motionKind) {
    case 0x1A:
        if (o->act[1] == 0x34) {
            break;
        }
        /* fall through: kind 0x1A outside step 0x34 counts */
    case 1:
    case 2:
    case 3:
    case 7:
    case 0x2E:
    case 0x2F:
    case 0x22:
    case 0x23:
    case 0x24:
        return 1;
    }
    return 0;
}

/* Runs one following effect (an effect that stays with a character or thing) once a frame, by its number (unk4, set by
   Effect_NewFollowing). Number 0, the one Effect_WalkOnFloorWithFollower makes, plays a picture sheet
   (Eff_StepParentDelayedUvGrid). Numbers 1 to 7 are the seven effects of the scenario Outbreak, room 0x14 (20): 1 to
   4 share one update (Effect_RampAndStepSheet), and 5, 6 and 7 each have their own (update_ramp_follow_effect,
   Eff_StepFollowCurveSix, Eff_StepFollowCurveSeven). What they show in the room is not known yet.
   Any other number frees the effect.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Effect_StepFollowing(Obj250L *p) {
    switch (p->unk4) { /* the effect's number */
    case 0:
        Eff_StepParentDelayedUvGrid(p);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        Effect_RampAndStepSheet(p, &p->unkF0);
        break;
    case 5:
        update_ramp_follow_effect(p, &p->unkF0);
        break;
    case 6:
        Eff_StepFollowCurveSix(p, &p->unkF0);
        break;
    case 7:
        Eff_StepFollowCurveSeven(p, &p->unkF0);
        break;
    default:
        Effect_Free(p);
        break;
    }
}

/* The leechman's saved-pose check (enemy type 27, File 1's gEnemyPoseChecks): whether it can slide to the pose another
   machine sent (src/game/enemies/common/saved_pose_checks.c says more).
   Out: 1 when it has a saved pose less than 500 game units away and the saved step is 0 to 9 or 11 to 13 of action 1;
   else 0. It also keeps the line to the place, how far it must turn, and whether the place is over 200 away (farBand).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Target_UpdateSavedOffset(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    /* A pose was sent, in one of the allowed steps. */
    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
        case 12:
        case 13:
            /* The line to the place, its length and the turn needed; 500 game units or more is too far. */
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                t->farBand = 0;
            } else {
                t->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* The dog's saved-pose check in File 1 (enemy type 2, gEnemyPoseChecks): as Target_UpdateSavedOffset, with saved steps
   0, 1 and 3 to 14 of action 1.
   Name: worked out from what it does.
   How the games differ: File 2's dog uses Dog_CheckSavedPose.

   Games: File 1 only.
   Versions: Japanese. */
s32 Target_UpdateSavedOffsetB(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    /* A pose was sent, in one of the allowed steps. */
    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            /* The line to the place, its length and the turn needed; 500 game units or more is too far. */
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                t->farBand = 0;
            } else {
                t->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* The saved-pose check of enemy type 30 in File 1 (gEnemyPoseChecks): as Target_UpdateSavedOffset, with saved steps 1
   to 7 of action 1.
   Name: worked out from what it does.
   How the games differ: File 2's type 30 uses Enemy30_CheckSavedPose.

   Games: File 1 only.
   Versions: Japanese. */
s32 Target_UpdateSavedOffsetC(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    /* A pose was sent, in one of the allowed steps. */
    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            /* The line to the place, its length and the turn needed; 500 game units or more is too far. */
            Vec3_Sub(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                t->farBand = 0;
            } else {
                t->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Following effect number 0 (Effect_StepFollowing): a see-through picture that appears where the thing it follows is,
   then plays the 8 pictures of a 2-by-4 sheet (UV: where on the texture the picture is taken from).
   When it runs: once a frame for that effect.
   Pieces (step): 0 sets it up at its parent's place, three quarters opaque, and runs straight on; 1 waits 22 frames
   (about three quarters of a second at 30 a second), then moves to the next picture every 2 frames, left to right, then
   down a row, back to the first after the eighth; 2 hides it; 3 frees it (also at once when it has no parent). What
   sets piece 2 is not in this function.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Eff_StepParentDelayedUvGrid(Obj250L *p) {
    UvGridEffect *e = (UvGridEffect *)p;
    Obj250L *parent = e->parent;

    if (parent == NULL) {
        e->step = 3; /* nothing to follow: free it */
    }
    switch (e->step) {
    case 0:
        /* Set up: at the parent's place, full size, white, three quarters opaque, shown; first picture of the
           sheet, 22 frames before it starts. */
        e->flags = 0x2C2C3;
        e->pos = parent->pos;
        e->scaleZ = 1.0f;
        e->scaleY = 1.0f;
        e->scaleX = 1.0f;
        e->colB = 1.0f;
        e->colG = 1.0f;
        e->colR = 1.0f;
        e->colA = 0.75f;
        e->visible = 1; /* drawn */
        e->step++;
        e->stepU = 0.5f;
        e->stepV = 0.25f;
        e->row = 0;
        e->col = 0;
        e->wait = 2;
        e->delay = 22;
        e->uvZero1 = 0.0f;
        e->uvZero0 = 0.0f;
        e->uvScaleU = 1.0f;
        e->uvScaleV = 1.0f;
        /* fall through */
    case 1:
        /* Wait out the delay, then the next picture every 2 frames: across, then down a row, then from the start. */
        if (e->delay != 0) {
            e->delay--;
            return;
        }
        if (e->wait <= 0) {
            e->wait = 2;
            if (++e->col >= 2) {
                e->u = 0.0f;
                e->col = 0;
                if (++e->row >= 4) {
                    e->v = 0.0f;
                    e->row = 0;
                } else {
                    e->v += e->stepV;
                }
            } else {
                e->u += e->stepU;
            }
        }
        e->wait--;
        break;
    case 2:
        e->step++;
        e->visible = 0; /* not drawn */
        break;
    case 3:
    default:
        Effect_Free(p); /* gone */
        break;
    }
}
