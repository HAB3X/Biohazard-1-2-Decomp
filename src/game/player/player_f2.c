/* FILE 2 ONLY | game > player > player_f2.c */
/* File 2's small player pieces: door sounds, the checks that let a character break off an action, the stick's heading,
   the aim target check, many of action 1's control checks (most of them empty, answering 0 so nothing starts), the
   motion starters File 2's characters use, and the NPC state steps.

   A control check runs once a frame beside one step of action 1 (File 2's table D_0071ED30) and starts another action
   when a button fits; an empty one lets the step run on. Controls: forward 1, back 2, left 4, right 8, run 0x10,
   confirm 0x20 (ctrl_bits.h).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "options.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "model.h"
#include "enemy.h"
#include "motion.h"
#include "actor_motion_step.h"
#include "crow_actions.h"
#include "alpha_hunter_actions.h"
#include "door_slot_tasks.h"
#include "movement_2_decls.h"
#include "game_player_f2_decls.h"
#include "game_player_f1_decls.h"
#include "player_f2_decls.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"

void Actor_ChangeMotionSlow(DrawObjFull *o, s32 motion, f32 start);
void Enemy32_ChooseNextAction(DrawObjFull *o);
s32 Char_StepReadyWeapon(DrawObjFull *o);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

void Enemy_StartMotionF2(DrawObjFull *o, s16 motion, f32 start, f32 blend);

/* Returns a door sound of a kind for a door model slot: kind combined with the bank the scenario gives for the model's
   kind (D_00472F10). Called by Door_PlayDoorSound, Zone_OnDoorTouched, Zone_StepDoor.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Door_ChooseSoundCode(u8 sel, u8 kind) {
    return kind | gScenarioSoundBanks[gOptions.scenario][D_00472F10[sel]];
}

/* Does nothing and answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00554C10(void) {
    return 0;
}

/* Tells whether the actor may break off its action: when the zone and idle checks start another one, or when a control
   in mask 0xB3F is held and its policy allows it.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Player_CheckIdleOrReadyWeapon(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->motionPassed & 0x80) {
        if (o->ctrl.cur & 0xB3F) {
            if (Char_StepReadyWeapon(o)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Tells whether the player breaks off its action: when the zone and idle checks or the reload check start another one,
   or, once its motion passed its mark, when a control in mask 0xF3F is held: it then starts action 1 (sub-step 1) with
   motion 0x2050 and tells the others.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00555E80(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckReload(o)) {
        return 1;
    }
    if (o->motionPassed & 0x80) {
        if (o->ctrl.cur & 0xF3F) {
            o->motionPassed |= 0x20;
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
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            Char_RunAction(o);
            return 1;
        }
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Player_CheckIdle(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00556370(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* Tells whether the actor may break off its action: when the zone and idle checks start another one, or when a control
   in mask 0xB3F is held and its policy allows it.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00556590(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->motionPassed & 0x80) {
        if (o->ctrl.cur & 0xB3F) {
            if (Char_StepReadyWeapon(o)) {
                return 1;
            }
        }
    }
    return 0;
}

/* The heading the held direction buttons give a character: the stick's when none is held (or with status 0x800000),
   otherwise its own plus the turn D_00717620 gives for the buttons.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s16 Player_GetStickHeading(DrawObjFull *o) {
    TurnTable turn = D_00717620;
    s32 held = 0;

    if (o->status & 0x800000) {
        return o->stickHeading;
    }
    if (o->ctrl.cur & CTRL_FORWARD) {
        held |= 1;
    }
    if (o->ctrl.cur & 4) {
        held |= 2;
    }
    if (o->ctrl.cur & CTRL_BACK) {
        held |= 4;
    }
    if (o->ctrl.cur & 8) {
        held |= 8;
    }
    if (held == 0) {
        return o->stickHeading;
    }
    return o->rot[1] + turn.v[held];
}

/* Tells whether the character's aim target (0xCE4) is gone: no longer there, or an enemy with flag 1.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Actor_IsTargetGoneOrDisabled(Thing *t) {
    Thing *p = Actor_FindByNumber(t->color[0]);

    if (p == NULL) {
        return 1;
    }
    if (p->active == 0) {
        return 1;
    }
    if (p->type != ACTOR_TYPE_ENEMY) {
        return 0;
    }
    return (p->enemyFlags & 1) != 0;
}

/* File 2's control check (table D_0071ED30): when right (8) is let go, puts the actor in action 1, step 0xCD, and
   returns 1. Runs from table D_0071ED30[0xd0].

   Games: File 2 only.
   Versions: Japanese. */
s32 func_005582B0(DrawObjFull *o) {
    if (o->ctrl.released & 8) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* File 2's control check (table D_0071ED30): when left (4) is let go, puts the actor in action 1, step 0xCD, and
   returns 1. Runs from table D_0071ED30[0xd1].

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00558300(DrawObjFull *o) {
    if (o->ctrl.released & 4) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* Sets an enemy up: turns its matrix to its angles, then starts it in action 1 with 1 health and its four timers at 0,
   or leaves it hidden in action 4 when it has no health. Runs from table D_00717900[0x0].

   Games: File 2 only.
   Versions: Japanese. */
void func_0055B2F0(Thing *t) {
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    if (t->hp <= 0) {
        t->act[0] = 4;
        t->visible = 0; /* not drawn */
    } else {
        t->hp = 1;
        t->act[0] = 1;
        t->visible = 1; /* drawn */
        for (gDemoMusicState = 0; gDemoMusicState < 4; gDemoMusicState++) {
            *(s16 *)((u8 *)t + 0xC + gDemoMusicState * 2) = 0;
        }
        t->hitShape = *(void **)0x249708;
    }
}

/* File 2's control check of action 1 step 0xBF (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BA30(void) {
    return 0;
}

/* File 2's control check of action 1 step 0xC0 (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BA40(void) {
    return 0;
}

/* File 2's control check of action 1 step 0xC1 (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BA50(void) {
    return 0;
}

/* File 2's control check of action 1 step 0xC2 (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BA60(void) {
    return 0;
}

/* File 2's control check of action 1 step 0xC4 (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BB50(void) {
    return 0;
}

/* File 2's control check of action 1 step 0xC6 (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BCA0(void) {
    return 0;
}

/* File 2's control check of action 1 step 0xC7 (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BCB0(void) {
    return 0;
}

/* File 2's control check of action 1 step 0xC9 (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BED0(void) {
    return 0;
}

/* File 2's control check of action 1 step 0xCA (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BEE0(void) {
    return 0;
}

/* File 2's control check of action 1 step 0x84 (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BEF0(void) {
    return 0;
}

/* Sets an animation track of the actor from its resource and records the chosen motion on that layer.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_StartTrackMotionSet1(DrawObjFull *o, s32 motion, u16 layer, f32 start, f32 blend) {
    Actor_StartMotionTrack(o, o->motions[1], motion, layer, start, blend);
    /* note the motion on that layer (match: the layer's offset is added first; layers[layer].frame adds it last) */
    FIELD((u8 *)(layer << 5) + (s32)o, s16, 0x1F2) = motion;
}

/* Sets an animation track of the actor from its second resource and records the chosen motion on that layer. Called by
   func_00709C60.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_StartTrackMotionSet2(DrawObjFull *o, s32 motion, u16 layer, f32 start, f32 blend) {
    Actor_StartMotionTrack(o, o->motions[2], motion, layer, start, blend);
    /* note the motion on that layer (match: the layer's offset is added first; layers[layer].frame adds it last) */
    FIELD((u8 *)(layer << 5) + (s32)o, s16, 0x1F2) = motion;
}

/* Keeps motion id playing on o: advances it when it is already the second motion of a character in state 1, otherwise
   starts it (with a slower blend for 0x15F). Called by func_00569B70.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_PlayMotionOnAllTracks(DrawObjFull *o, s32 id) {
    f32 blend = 20.0f;

    if (o->act[0] != 1 || o->motionTracks[0].motion != id) {
        if (id == 0x15F) {
            blend = -26.0f;
        }
        start_motion_on_all_tracks_set_two(o, id, 0.0f, blend);
    } else {
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
    }
}

/* Starts motion id on o unless it is already the current one, which it then just advances. The blend is 0, but 20 in
   action 1 unless motion 5 or 6 was playing, and 10 for motion 0xB in action 2. Called by Enemy_StepSubmerge,
   func_0058BA50, func_0058BB30, func_0058BCD0, func_0058C310 and others.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_StartMotionIfNew(DrawObjFull *o, s32 id, f32 start) {
    f32 blend = 0.0f;

    if (o->motion != id) {
        if (o->act[0] == 1) {
            if (o->motion != 5 && o->motion != 6) {
                blend = 20.0f;
            }
        } else if (o->act[0] == 2) {
            if (id == 0xB) {
                blend = 10.0f;
            }
        }
        Enemy_StartMotionF2(o, id, start, blend);
    } else {
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
    }
}

/* Starts motion 2, then runs the actor's next step when the animation ends. Runs from table D_0071C400[0x5].

   Games: File 2 only.
   Versions: Japanese. */
void func_005D5510(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Actor_ChangeMotionSlow(o, 0x2, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Enemy32_ChooseNextAction(o);
        }
        break;
    }
}

/* File 2's control check of action 1 step 0x6B (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00601D60(void) {
    return 0;
}

/* File 2's control check of action 1 step 0x6C (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00601D70(void) {
    return 0;
}

/* File 2's control check of action 1 step 0x6E (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00601E60(void) {
    return 0;
}

/* File 2's control check of action 1 step 0x6F (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00601E70(void) {
    return 0;
}

/* File 2's control check of action 1 step 0x70 (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00601E80(void) {
    return 0;
}

/* File 2's control check of action 1 step 0xE0 (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00601E90(void) {
    return 0;
}

/* File 2's control check of action 1 steps 0x71, 0x72, 0x73 (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00601EA0(void) {
    return 0;
}

/* File 2's control check of action 1 step 0x7D (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602590(void) {
    return 0;
}

/* File 2's control check of action 1 step 0x7E (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_006025A0(void) {
    return 0;
}

/* File 2's control check of action 1 step 0xDE (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_006025B0(void) {
    return 0;
}

/* File 2's control check of action 1 step 0x80 (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602600(void) {
    return 0;
}

/* File 2's control check (table D_0071ED30): when right (8) is let go, puts the actor in action 1, step 0x81, and
   returns 1. Runs from table D_0071ED30[0x82].

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602810(DrawObjFull *o) {
    if (o->ctrl.released & 8) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* File 2's control check (table D_0071ED30): when left (4) is let go, puts the actor in action 1, step 0x81, and
   returns 1. Runs from table D_0071ED30[0x83].

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602860(DrawObjFull *o) {
    if (o->ctrl.released & 4) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* File 2's control check of action 1 step 0x88 (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_006028B0(void) {
    return 0;
}

/* File 2's control check (table D_0071ED30): with forward (1) not held, puts the actor in action 1, step 0x8A, and
   returns 1. Runs from table D_0071ED30[0x89].

   Games: File 2 only.
   Versions: Japanese. */
s32 func_006028C0(DrawObjFull *o) {
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        ENTER_ACTION_ONE(o, 0x8A);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* File 2's control check of action 1 step 0x8A (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602910(void) {
    return 0;
}

/* File 2's control check (table D_0071ED30): with forward (1) not held, puts the actor in action 1, step 0x8A, and
   returns 1. Runs from table D_0071ED30[0x8b].

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602920(DrawObjFull *o) {
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        ENTER_ACTION_ONE(o, 0x8A);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* File 2's control check of action 1 step 0x8C (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602970(void) {
    return 0;
}

/* File 2's control check of action 1 step 0x8D (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602980(void) {
    return 0;
}

/* File 2's control check of action 1 steps 0x8E, 0x8F (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602990(void) {
    return 0;
}

/* File 2's control check of action 1 steps 0x92, 0x93, 0x94, 0x95 (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602AC0(void) {
    return 0;
}

/* File 2's control check of action 1 steps 0xC, 0xD, 0xE, 0x17, 0x18, 0x19, 0x1B, 0x1C, 0x1E, 0x1F, 0x20, 0x23, 0x26,
   0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2D, 0x2E, 0x30, 0x32, 0x33, 0x35, 0x37, 0x3B, 0x3D, 0x41, 0x42, 0x43, 0x44, 0x45,
   0x46, 0x48, 0x49, 0x56, 0x57, 0x58, 0x59, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69,
   0x6A, 0x85, 0x86, 0x87, 0x96, 0x97, 0xA2, 0xB3, 0xB9, 0xBB, 0xBC, 0xBD, 0xCB, 0xCC, 0xCE, 0xCF, 0xD2, 0xD3, 0xD4,
   0xD5, 0xD6, 0xDB, 0xDC (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00620110(void) {
    return 0;
}

/* Looks for a target for the enemy, unless byte unk39 of its enemy set is on; returns 0 when there is none. Called by
   Scissortail_WalkRoute, func_0062A330, func_0062A430, func_0062A6D0, func_0062D980.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_LookForTarget(Thing *t) {
    if (gEnemySets[t->set].scriptStep != 0) {
        return 0;
    }
    return Enemy_PickTarget(t, 0xFA);
}

/* Sets the actor a push to pos that lasts frames frames (at least 1), with no step or turn of its own yet. Called by
   Char_ReceiveUpdate.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_StartPushTo(DrawObjFull *o, f32 *pos, s32 frames) {
    s32 n = 1;

    if (frames != 0) {
        n = (u16)frames;
    }
    o->pushTime = n;
    *(Vec3 *)o->pushEnd = *(Vec3 *)pos;
    o->pushStep[0] = 0.0f;
    o->pushStep[1] = 0.0f;
    o->pushStep[2] = 0.0f;
    o->pushTurn = 0;
}

/* Does nothing: the handler File 2's action table D_006DEC90 gives actions 0, 4 and 6 to 0xC, and the empty entries of
   other step tables (jtbl_006DECD0 and the like).

   Games: File 2 only.
   Versions: Japanese. */
void func_00640860(void) {
}

/* Does nothing. It is an entry of jtbl_006DED10[0x1c].

   Games: File 2 only.
   Versions: Japanese. */
void func_006448A0(void) {
}

/* Does nothing. It is an entry of jtbl_006DECD0[0x7].

   Games: File 2 only.
   Versions: Japanese. */
void func_00652CA0(void) {
}

/* Calls Char_StepFaceMotions.

   Games: File 2 only.
   Versions: Japanese. */
void func_00652D20(void) {
    Char_StepFaceMotions();
}

/* File 2's control check of action 1 step 0x12 (table D_0071ED30): empty, it always answers 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_006A3F90(void) {
    return 0;
}

/* Whether this player owns the actor's room, where the session asks for an owner.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00701F00(Thing *t) {
    return Enemy_IsRunByThisMachine(t);
}

/* State 5 of an NPC: steps its return to the saved place. Called by func_00703560.

   Games: File 2 only.
   Versions: Japanese. */
void func_007036F0(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of an NPC: steps its walk to the end of its route and into the next room. Called by func_00703560.

   Games: File 2 only.
   Versions: Japanese. */
void func_00703700(Npc *n) {
    func_00600A70(n);
}

/* State 3 of an NPC (dying): looks for a change of its command. Called by func_00703560.

   Games: File 2 only.
   Versions: Japanese. */
void func_00703710(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* Whether this player owns the actor's room, where the session asks for an owner. Called by Npc_TickLoopTimer,
   Npc_UpdateBrainB, func_00708890.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Player_OwnsActorRoom(Thing *t) {
    return Enemy_IsRunByThisMachine(t);
}
