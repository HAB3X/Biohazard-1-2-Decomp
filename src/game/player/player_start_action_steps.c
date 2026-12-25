/* BOTH GAMES | game > player > player_start_action_steps.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "doormot.h"
#include "shot.h"
#include "model.h"
#include "batch_gameplay_step.h"
#include "motion.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "actor_step.h"
#include "game_effects_pool_decls.h"
#include "player_movement.h"
#include "game_player_decls.h"
#include "player_start_action_steps_decls.h"
#include "enums/scenario.h"

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void lookup_first_nonzero_motion_entry(DrawObjFull *o, void *table, s32 id);

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void func_00590380(DrawObjFull *o);
/* The character index, as a row number. */
#define CHAR_KIND(o) ((u8)(o)->motionGroup)

void scroll_room_work_effect(Obj250L *e);

/* The scroll speed of a room work effect. */
typedef struct {
    u8 pad0[0xC8];
    f32 scroll;
} ScrollView;

/* In step 2 of its action, picks phase 3 or 4: by the chance table for its health level when the table is active,
   otherwise by the motion frame (below 120: 4, 120 to 130: 3) while the pressed bit 0x20 is set,
           and then sends its state.
   Returns 1 when it sent the state. */
s32 choose_step_3_or_4_by_chance_or_frames(DrawObjFull *o);

/* A motion layer: the frame it is at and its last one. */
typedef struct {
    f32 frame;
    f32 end;
    u8 pad8[4];
    s8 unkC;
} MotionFrames;

s8 Actor_AdvanceTrackFrame(void *l, f32 speed);
void Anim_PoseLayer(void *anim, f32 frame, u16 layer);

#ifdef VERSION_F2
typedef struct Updatable {
    u8 pad0[0x14];
    void (*update)(struct Updatable *o);
    u8 pad18[4];
    struct Updatable *next;
} Updatable;
#else
typedef struct Updatable {
    s8 active;          /* 0x00 */
    u8 unk1[0x14 - 1];
    void (*update)(struct Updatable *o); /* 0x14 */
    u8 unk18[4];
    struct Updatable *next; /* 0x1C */
} Updatable;
#endif

/* The players' and NPCs' per-frame collision pass (gGridHasFloors set while it runs). */

/* The room's item things, once a frame. */
extern Updatable *gLastItemObj;

/* Updates the objects in use among the 16 at D_00360104, when GameState.unk28 is set.
   Both games. */
void Actor_UpdateActiveBank(void) {
    u8 *t;
    s32 i;

    if (gGame.msgPlaying == 0) {
        return;
    }
    t = D_00360104[0];
    if (t == NULL) {
        return;
    }
    for (i = 0; i < 16; i++, t += 0x11A0) {
        if (*(s8 *)t != 0) {
            init_matrix_and_start_requested_motion(t);
        }
    }
}

/* Starts action 1, step 0xCF and tells the others (message 3).
   File 1 only. */
void Player_StartAction1StepCFAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xCF);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Starts action 1, step 0xCE and tells the others (message 3).
   File 1 only. */
void Player_StartAction1StepCEAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xCE);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Letting go of left starts action 1, step 0xCD; returns 1 when it did.
   File 1 only. */
s32 Player_StartStepCDOnLeftReleased(DrawObjFull *o) {
    if (o->ctrl.released & 8) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* Letting go of right starts action 1, step 0xCD; returns 1 when it did.
   File 1 only. */
s32 Player_StartStepCDOnRightReleased(DrawObjFull *o) {
    if (o->ctrl.released & 4) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* Plays the looping motion of action 0x27 and ticks its animation.
   Both games. */
void initialize_numeric_action27_contact(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x27; /* what others see it doing: number 0x27 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        func_00558440(o);
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Rolls to one side (substate 0xD0 or 0xD1); by what the probe finds there it rolls on, stops after one of two
   distances and enters that follow-up substate, or stays in place.
   Both games; File 2's side probe can also answer 4, handled like 0.
   Both games. */
void Char_StepSideRoll(DrawObjFull *o) {
    u8 side;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x27; /* what others see it doing: number 0x27 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xD0 ? 3 : 4) * 8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        side = VER(classify_rotated_side_offset_forward_probe_surface_bits_candidate, func_00559050)(
            o, o->act[1] == 0xD0 ? 0xC000 : 0x4000);
        switch (side) {
        case 0:
#ifdef VERSION_F2
        case 4:   /* File 2 has a fifth answer, handled like 0 */
#endif
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            break;
        case 1:
            o->act[2] = 3;
            o->moveSum[0] = D_0023BE50;
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            Actor_CountDownMoveDistance((Thing *)o, 4);
            break;
        case 2:
            o->act[2] = 5;
            o->moveSum[0] = D_0023BE54;
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            Actor_CountDownMoveDistance((Thing *)o, 6);
            break;
        case 3:
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            /* The animation must not move it this frame. */
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
            break;
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        Actor_CountDownMoveDistance((Thing *)o, 4);
        break;
    case 4:
        o->act[0] = 1;
        o->act[1] = o->act[1] == 0xD0 ? 0xD2 : 0xD3;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;
    case 5:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        Actor_CountDownMoveDistance((Thing *)o, 6);
        break;
    case 6:
        o->act[0] = 1;
        o->act[1] = o->act[1] == 0xD0 ? 0xD4 : 0xD5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;
    }
}

/* Plays the motion of step 0xD2 or 0xD3, turns a quarter turn to that step's side and goes back to step 0xCD.
   Both games. */
void play_d2_d3_recovery_motion(DrawObjFull *o) {
    s32 angle;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);   /* File 2 moved this bit */
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x27; /* what others see it doing: number 0x27 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xD2 ? 5 : 6) * 8);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006D57D0);
        angle = o->act[1] == 0xD2 ? 0x4000 : 0xC000;
        o->rot[1] += (s16)angle;
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Makes the eight scrolling effects of scenario 1's room 0x17, when eight are free.
   Both games. */
void Effect_SpawnRoom17Scrollers(u8 variant) {
    s32 i;
    Obj250L *e;

    if (gOptions.scenario == SCENARIO_OUTBREAK && gOptions.room == 0x17 && D_0023BDC0 >= 8) {
        for (i = 0; i < 8; i++) {
            e = Effect_Alloc(NULL, 1, 0);
            if (e == NULL) {
                break;
            }
            e->active = 1;
            e->unk4 = i;
            e->unk30 = i;
            e->unk1FC[2] = variant;
            e->update = scroll_room_work_effect;
            e->draw = VER(D_00341EB0, Actor_DrawByKind);
            e->unk1F4 = D_0036397C;
        }
    }
}

/* An effect that starts at a position of the table by its number and moves along z; every 150 frames, if it has
   reached 0 or less, it jumps back to a fixed far z.
   Both games. */
void scroll_room_work_effect(Obj250L *e) {
    switch (e->act[0]) {
    case 0:
        e->flags = 0x2C003;
        e->pos = *(Vec3 *)D_006D5890[e->unk4];
        ((ScrollView *)e)->scroll = D_00239DB4;
        e->velocity[2] = 1.0f;
        e->velocity[1] = 1.0f;
        e->velocity[0] = 1.0f;
        e->timer0 = 0x96;
        e->visible = 1; /* drawn */
        e->act[0]++;
    case 1:
        e->pos.z += ((ScrollView *)e)->scroll;
        if (--e->timer0 <= 0) {
            e->timer0 = 0x96;
            if (e->pos.z <= 0.0f) {
                e->pos.z = D_00239DB8;
            }
        }
        break;
    case 2:
        e->act[0]++;
        e->visible = 0; /* not drawn */
        break;
    default:
    case 3:
        Effect_Free(e);
        break;
    }
}

/* Starts action 1, step 0xB9 with the button-mash count at 60.
   File 1 only. */
void Player_StartAction1StepB9Mash60(DrawObjFull *o) {
    o->struggle = 0x3C;
    ENTER_ACTION_ONE(o, 0xB9);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Starts action 1, step 0xBE and tells the others (message 3).
   File 1 only. */
void Player_StartAction1StepBEAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xBE);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Starts action 1, step 0xC2 and tells the others (message 3).
   File 1 only. */
void Player_StartAction1StepC2AndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xC2);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Starts action 1, step 0xC3 and tells the others (message 3).
   File 1 only. */
void Player_StartAction1StepC3AndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xC3);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Returns 0.
   File 1 only. */
s32 func_00558920(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558A40(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558A50(void) {
    return 0;
}
/* 1 word more than the original (93 vs 94): the original keeps the return-0 value out of the branch delay slot (a nop
   there) and ends the table and frame-window branches in one shared return 0 */
#ifdef NON_MATCHING

/* Both games. */
/* Draft, 2 words off: the original leaves the delay slot of the 130 test empty.
   For an actor in step 2 of its action: with the chance table active (byte 0xBB4),
           rolls against the chance for its health level (or levels 4 and 5 by flags)
   and goes to phase 3 or 4; otherwise, inside the frame window 120 to 130 with flag 0x20 set,
           goes to phase 3 (or 4 below 120) and sends its state.
   Returns 1 when it sent the state.
   Both games. */
s32 choose_step_3_or_4_by_chance_or_frames(DrawObjFull *o) {
    s32 level;

    if (o->act[2] != 2) {
        return 0;
    }
    if (o->isNpc != 0) {
        if (o->status & 1) {
            level = 4;
        } else if (o->status & 2) {
            level = 5;
        } else {
            level = Player_GetHealthLevel(o->kind);
        }
        if ((f32)(random_number(1) % 100) < D_006D58F0[(u8)o->motionGroup][level]) {
            o->act[2] = 3;
        } else {
            o->act[2] = 4;
        }
    } else if (o->unk1E4 < 130.0f) {
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (o->unk1E4 >= 120.0f && o->unk1E4 < 130.0f) {
                o->act[2] = 3;
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                return 1;
            }
            o->act[2] = 4;
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            return 1;
        }
    }
    return 0;
}
#endif

/* Returns 0.
   File 1 only. */
s32 func_00558BE0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558BF0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558C00(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558C10(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558D00(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558E50(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558E60(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00559000(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00559010(void) {
    return 0;
}

/* Plays motion D_006D5960 without a shadow, then goes on to step 0xC8.
   Both games. */
void play_hidden_flag_action30(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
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
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30; /* what others see it doing: number 0x30 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5960);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0xC8;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Waits D_0023A7F8 frames, plays motion D_006D5980 without a shadow, completes the event job's request and stands.
   Both games. */
void delay_action3d_motion(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0xC5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x3D; /* what others see it doing: number 0x3D (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->status |= VER(0x80000, 0x8000000);
        o->timer0 = D_0023A7F8;
    case 1:
        if (o->timer0-- == 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5980);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->status &= ~VER(0x80000, 0x8000000);
#ifdef VERSION_F2
        func_00590380(o);
#else
        InteractionJob_FinishForPlayer(o);
#endif
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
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
        break;
    }
}

/* Plays motion D_006D5988 without a shadow, completes the event job's request and stands.
   Both games. */
void play_ba0_flagged_action30(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);   /* File 2 moved this bit */
    o->flags |= 0x40;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30; /* what others see it doing: number 0x30 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006D5988);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        VER(InteractionJob_FinishForPlayer, func_00590380)(o);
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
        break;
    }
}

/* Starts a motion of the actor's own motion set on all layers.
   File 1 only. */
void Enemy_StartMotionOnAllTracks(DrawObjFull *o, s32 motion, f32 start,
                                                                           f32 blend) {
    Actor_StartMotionOnAllTracks(o, o->motions[2], motion, start, blend);
}

/* Sets the local matrix of one of the model's bones from three angles.
   Both games. */
void Model_SetBoneAngles(Actor *o, u8 node, s16 *ang) {
    FlBone **bones = (FlBone **)((u8 *)o->model + 0x820);

    Mtx_SetAngles(ang[0], ang[1], ang[2], (Mat44 *)bones[node]->local[0]);
}

/* Advances one animation track by the frame speed (doubled when the flag is set) and applies the frame it reaches to
   the model.
   Both games. */
s32 tick_track_frame(void *model, MotionFrames *track, f32 speed) {
    s32 result;

    if (gOptionsHalfRate[0]) {
        speed *= 2.0f;
    }
    if (track->unkC == 0 && !(track->frame < track->end)) {
        return 1;
    }
    result = Actor_AdvanceTrackFrame(track, speed);
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: both arms are the same
       call; the original keeps two copies of it. */
    switch (result) {
    case 2:
        Anim_PoseLayer(model, track->frame, 0);
        break;
    default:
        Anim_PoseLayer(model, track->frame, 0);
        break;
    }
    return result;
}

/* Starts a motion of the character's own set (motions[2]) on a layer, from frame start.
   Both games. */
void Char_StartMotionOnTrack(f32 start, DrawObjFull *o, s32 motion, s32 layer, s32 d) {
    initialize_actor_animation_channel_in_selected_node_bank_candidate(start, o, o->motions[2], motion, layer, d);
}

/* Looks up a motion's variant in the actor's own motion set.
   Both games. */
void Char_LookUpMotionVariant(DrawObjFull *o, s32 id) {
#ifdef VERSION_F2
    func_0055F9D0(o, o->motions[2], id);
#else
    lookup_first_nonzero_motion_entry(o, o->motions[2], id);
#endif
}

/* Calls the update of every item object in the list unless a game flag is set, then rebuilds the grid collision if
   one of them asked for it.
   Both games. */
void Items_UpdateAll(void) {
    Updatable *o;

#ifdef VERSION_F2
    if (*(s8 *)0x491370 != 0) {
#else
    if (gGame.unkCA != 0) {
#endif
        return;
    }
    o = gLastItemObj;
    D_0023BF44 = 0;
    for (; o != NULL; o = o->next) {
        o->update(o);
    }
#ifdef VERSION_F2
    func_00566DA0();
    func_00566E60();
#endif
    if (D_0023BF44 != 0) {
        Grid_AddAllCollision();
    }
}

/* Once the motion is past its cancel frame (0xCE2 & 0x80), any held button of 0xF3F ends it: action 1, step 0 starts
   and runs at once. Returns 1 when it did.
   File 1 only. */
s32 actor_action_one_ce2_f80_transition(DrawObjFull *o) {
    u8 flags = o->motionPassed;

    if (flags & 0x80) {
        if (o->ctrl.cur & 0xF3F) {
            o->motionPassed = flags | 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_RunAction(o);
            return 1;
        }
    }
    return 0;
}

/* Sets status 0x400 (File 2: 0x10) and, for our own player, drops what it holds.
   Both games. */
void Char_DropHeldAndSetFlag400(DrawObjFull *o) {
    o->status |= VER(0x400, 0x10);
    Char_DropHeldItems(o, 0); /* drop what it holds */
}

/* Sets a state flag on the actor for mode 1, or for mode 2 starts a random-length countdown and an effect, once.
   File 1 only. */
/* NOT USED BY FILE 2: its own is in game/player/player_interaction_checks_f2.c. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: each range bound is written
   out as its own ternary (the original evaluates the low bound twice), the remainder is a u16.
   Games: File 1 only.
   Versions: Japanese. */
void set_status_bit_or_start_poison(DrawObjFull *o, s32 mode) {
    switch (mode) {
    case 1:
        o->status |= 1;
        break;
    case 2:
        if (!(o->status & 2)) {
            o->status |= 2;
            o->poisonTick = gOptions.halfRate ? 0x1E : 0x3C;
            o->poisonTime = (gOptions.halfRate ? 0x4B0 : 0x960) +
                        (u16)(random_number(1) %
                              (u16)((gOptions.halfRate ? 0x1194 : 0x2328) - (gOptions.halfRate ? 0x4B0 : 0x960)));
            Effect_NewPoisonEffect(o);
            Char_SendUpdate(o, 0xE); /* (online) tell the other players' machines (update kind 0xE) */
        }
        break;
    }
}

/* Sets the character and its form (0x54D), with its first costume and a shadow.
   Both games. */
void Char_SetFormAndCostume(DrawObjFull *o, u8 model, u8 variant) {
    o->character = model;
    o->form = variant;
    o->costume = 0;
    o->castsShadow = 1;
}

/* The frames left of the push (0xD90).
   Both games. */
u32 get_actor_d90_unsigned_halfword(DrawObjFull *o) {
    return o->pushTime;
}

/* Who hit the character: the owner's index (hitterOwnerIndex) when the hitter has an owner, else the hitter's own
   index (hitterIndex).
   Both games. */
s32 Char_GetHitterIndex(DrawObjFull *o) {
    if (o->hitterOwnerType != 0xFF) {
        return o->hitterOwnerIndex;
    }
    return o->hitterIndex;
}

/* Clears status 0x80000.
   File 1 only. */
void clear_actor_ba0_bit_80000(DrawObjFull *o) {
    o->status &= ~0x80000;
}

/* The NPC in use with model number id (their model + 1), or NULL.
   Both games. */
DrawObjFull *Npc_FindInUseByModel(s32 id) {
    DrawObjFull *p;

    for (p = gNpcList; p != NULL; p = p->next) {
        if (p->npcModel == id) {
            break;
        }
    }
    return p;
}

/* Clears a player's word at 0xD28.
   File 1 only. */
void clear_nonnull_class_zero_actor_d28_word(DrawObjFull *o) {
    if (o != NULL && o->type == 0) {
        o->unkD28 = 0;
    }
}

/* While byte 0x54F is 0x80, the mode at 0xBCD (0 to 2) as 1 to 3; else 0.
   Both games. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the switch cases are written
   in the reverse of the original's compare order (2, 0, 1)
   Games: Both games.
   Versions: Japanese. */
s32 Char_ClassifyByteBCD(DrawObjFull *o) {
    if (o->motionKind != 0x80) {
        return 0;
    }
    switch (o->unkBCA[3]) {
    case 1:
        return 2;
    case 0:
        return 1;
    case 2:
        return 3;
    }
    return 0;
}

/* The virus points at which o's gauge reaches level 0 to 3 (0, 50, 80 and 90 percent).
   Both games. */
s32 Virus_PointsForLevel(DrawObjFull *o, u8 level) {
    f32 pct; /* @bug: never set for a level above 3 */

    switch (level) {
    case 0:
        pct = 0.0f;
        break;
    case 1:
        pct = 50.0f;
        break;
    case 2:
        pct = 80.0f;
        break;
    case 3:
        pct = 90.0f;
        break;
    }
    return actor_gauge_threshold(o, pct);
}

/* Clears status 0x200000.
   File 1 only. */
void Char_ClearTransientCommand(DrawObjFull *o) {
    o->status &= ~0x200000;
}

/* Empty function.
   File 1 only. */
void actor_dispatch_noop(void) {
}

/* Empty function.
   File 1 only. */
void actor_action_one_step0c_secondary_noop(void) {
}

/* Empty function.
   File 1 only. */
void actor_action_one_step19_secondary_noop(void) {
}

/* Empty function.
   File 1 only. */
void actor_action_one_step1f_secondary_noop(void) {
}

/* Walks to the door spot, then plays the door's motion from the table and starts the door at the motion's event
   frame.
   Both games; File 2 starts no door model program for actions 0x26 and 0x27.
   Both games. */
void Char_StepDoorMotion(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* What others see it doing: 0x38, "being moved to a spot (a door's, or one a script gives)". */
        o->motionKind = 0x38;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1);
        break;
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 2;
            switch (o->act[1]) {
            case 0x69:
            case 0x6A:
                o->motionKind = 0x39; /* what others see it doing: number 0x39 (not named yet) */
                break;
            case 0x28:
            case 0x29:
                o->motionKind = 0x3A; /* what others see it doing: number 0x3A (not named yet) */
                break;
            default:
                o->motionKind = 0xA; /* what others see it doing: 0xA, "busy at a door" */
                break;
            }
        }
        break;
    case 2:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        switch (o->motion) {
        case 0x201B:
        case 0x201C:
            Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, -10.0f);
            break;
        default:
            Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, 2.0f);
            break;
        }
        break;
    case 3:
        switch (o->act[1]) {
        case 0x26:
        case 0x27:
            if (Motion_PassesFrame(o, 0, D_006E78F0[o->doorAction].frame[CHAR_KIND(o)],
                                                                 o->motionSpeed)) {
#ifndef VERSION_F2
                Door_EmptySlotStartHook(o, o->doorModel);   /* File 2 does not start this door model */
#endif
                o->act[2] = 4;
            }
            break;
        case 0x28:
        case 0x29:
            if (Motion_PassesFrame(o, 0, D_006E78F0[o->doorAction].frame[CHAR_KIND(o)],
                                                                 o->motionSpeed)) {
                Actor_StartDoorModelProgram(o, o->doorModel);
                o->act[2] = 4;
            }
            break;
        }
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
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
        }
        break;
    case 4:
        o->noHitTimer = 0;
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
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
        }
        break;
    }
}

/* Action 1, step 0x30: the character stays where it is, hidden.
   Both games. */
void Char_HideAtAction1Step30(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x18; /* what others see it doing: number 0x18 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
    case 1:
        o->visible = 0; /* not drawn */
        break;
    }
}

/* Empty function.
   File 1 only. */
void actor_action_one_step32_noop(void) {
}

/* Levels the gun, plays motion D_0023AC60 and stands.
   Both games. */
void actor_action_two_step11(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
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
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0023AC60);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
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
        break;
    }
}

/* Runs the scripted motion while the actor is in step 0x23.
   Both games. */
void Char_StepScriptedMotionAtStep23(DrawObjFull *o) {
    if (o->act[1] == 0x23) {
        Char_StepScriptedMotion(o);
    }
}

/* The animation speed: 1, or a half while byte 0xB40 is set.
   Both games. */
f32 Char_MotionSpeedFactor(DrawObjFull *o) {
    return o->unkB40 == 0 ? 1.0f : 0.5f;
}

/* The factor for blend times: 1, or 2 while byte 0xB40 is set.
   Both games. */
f32 Char_BlendTimeFactor(DrawObjFull *o) {
    return o->unkB40 == 0 ? 1.0f : 2.0f;
}

/* Sets both counts of the room's actor payload and owner-change queues to zero.
   Both games. */
void clear_room_queue_counts(void) {
    ((s32 *)D_0070F8B0)[0] = 0;
    ((s32 *)D_0070F8B0)[1] = 0;
}

#ifndef VERSION_F2
/* Enters downed state (or action 4 death when idle) after clearing poison/bleed and setting the down timer.
   File 1 only. */
void Char_EnterDownOrDead(DrawObjFull *actor, u8 kind) {
    DownActorView *o = (DownActorView *)actor;

    o->status &= ~0x38;
    o->status |= 0x80;
    o->downTimer = gOptions.halfRate ? 3600 : 7200;
    Char_Recover(actor, 5);
    Char_Recover(actor, 8);
    if (is_locally_controlled_actor(actor) == 1) {
        ItemMenu_CloseStatus();
    }
    if (is_session_offline() == 1) {
        o->status &= ~0x80;
        o->status |= 0x40000000;
        Char_DropHeldItems(actor, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor); /* remember where it stands as this begins */
        Char_SendUpdate(actor, 1); /* (online) send its new step to the other players' machines */
        Char_DropHeldItems(actor, 0); /* drop what it holds */
        return;
    }
    Player_SetHealthClass(actor); /* work out fine / caution / danger from its health */
    o->lifeState = 2;
    switch (kind) {
    case 0:
        o->act[0] = 3;
        o->act[1] = 0x11;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor); /* remember where it stands as this begins */
        break;
    case 1:
        o->act[0] = 3;
        o->act[1] = 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor); /* remember where it stands as this begins */
        break;
    case 2:
    default:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(actor); /* remember where it stands as this begins */
        Char_StartMotion(actor, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(actor); /* mark every animation layer to start over */
        break;
    }
    Char_SendUpdate(actor, 1); /* (online) send its new step to the other players' machines */
    Char_DropHeldAndSetFlag400(actor);
}
#endif
