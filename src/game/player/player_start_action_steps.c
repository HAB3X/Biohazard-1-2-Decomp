/* BOTH GAMES | game > player > player_start_action_steps.c */
/* A mixed file of player character steps and their helpers: the reaction slots that start action 1 steps 0xB9 to 0xCF,
   the sideways moves of steps 0xCD to 0xD5, two scripted animations (steps 0xC0 and 0xC4, 0xC6), the timed button
   press of step 0xBE, the door animations of steps 0x26 to 0x29 and 0x69, 0x6A, hiding (step 0x30), the empty control
   checks, and small helpers (status bits, the item objects' frame, the virus gauge's levels, the scripted motion's
   speed).

   Reaction slots are entries of File 1's reaction table D_006DDA80 (Char_StartReaction runs them); control checks are
   entries of File 1's D_006DDB30 (one per action 1 step, run beside it). Frames: 30 a second (a count halved under
   gOptions.halfRate is given in sixtieths).

   Games: Both games.
   Versions: Japanese. */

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

/* The timed button press of step 0xBE (its opening is at the function). */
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

/* While a message plays (gGame.msgPlaying, a story scene), moves on each of the 16 characters of a separate store of
   characters (the bank D_00360104 points to; each record 0x11A0 bytes) that is in use: it places and turns its model
   (its matrix, the table of numbers that does that) and starts the animation it asked for
   (init_matrix_and_start_requested_motion). Runs once a frame from GamePhase_PlayMessage.
   In: nothing. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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

/* Reaction slot 0x1A (an entry of File 1's reaction table D_006DDA80, which Char_StartReaction runs when a zone or
   script asks a character to react): starts action 1, step 0xCF and tells the other machines (update kind 3, the door
   message). In step 0xCF the character walks to a spot, plays one animation, turns a quarter turn and goes into the
   sideways stance (step 0xCD); step 0xCE turns the other way.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_StartAction1StepCFAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xCF);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction slot 0x1B: starts action 1, step 0xCE (into the sideways stance, turning the other way from step 0xCF)
   and tells the other machines (update kind 3, the door message).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_StartAction1StepCEAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xCE);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* The control check of step 0xD0 (moving sideways one way from the sideways stance): letting go of right (control 8)
   goes back to the stance, step 0xCD. Answers 1 when it did, else 0. Runs every frame beside step 0xD0.
   Name: worked out from what it does. The name says left, but the code tests the right control; it is listed for a
   rename.

   Games: File 1 only.
   Versions: Japanese. */
s32 Player_StartStepCDOnLeftReleased(DrawObjFull *o) {
    if (o->ctrl.released & 8) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* The control check of step 0xD1 (moving sideways the other way): letting go of left (control 4) goes back to the
   stance, step 0xCD. Answers 1 when it did, else 0. Runs every frame beside step 0xD1.
   Name: worked out from what it does. The name says right, but the code tests the left control; it is listed for a
   rename.

   Games: File 1 only.
   Versions: Japanese. */
s32 Player_StartStepCDOnRightReleased(DrawObjFull *o) {
    if (o->ctrl.released & 4) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* Step 0xCD: the character holds the sideways stance (others see motion kind 0x27; the first animation of the
   stance's list D_006D57D0), playing it on a loop. What the stance looks like in the game is not proven. Steps 0xD0
   and 0xD1 move sideways from it, and its control check (Player_ReadControlsWhileWaiting) reads left and right.
   Runs every frame while the character is in action 1, step 0xCD (both games' step tables). In: o, the character. Out:
   nothing.
   Name: worked out from what it does.

   Pieces (act[2]): 0 sets up (with Char_KeepOffWallAhead) and runs on into 1; 1 starts the animation;
   2 plays it.
   Name: the name is an old guess made of code words; it is listed for a rename (to say "the sideways stance").

   Games: Both games.
   Versions: Japanese. */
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
        Char_KeepOffWallAhead(o);
        /* runs on into piece 1 */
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

/* Moves the character sideways from the stance of step 0xCD: step 0xD0 one way, 0xD1 the other (the stance list's
   4th and 5th animations, D_006D57D0). Each frame it looks a quarter turn to that side (0xC000 or 0x4000 of the full
   turn 0x10000) with a test of what is there (Char_FindSideWallForRoll),
   which answers: 0 go on; 1 or 2, stop after one more set distance (D_0023BE50 or D_0023BE54, in game units; their
   values are kept in the main program, not here) and go on in steps 0xD2/0xD3 or 0xD4/0xD5; 3 blocked, so it plays
   the animation without moving. What each answer finds (an edge, a wall) is not known yet.
   Runs every frame while the character is in action 1, step 0xD0 or 0xD1 (both games' step tables); letting go of the
   direction ends it (the control checks). In: o, the character. Out: nothing.
   Name: worked out from what it does ("roll" is a guess: the code shows a sideways move).

   How the games differ: File 2's probe (Char_FindSideOfRoomModel) can also answer 4, taken as 0.

   Games: Both games.
   Versions: Japanese. */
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
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xD0 ? 3 : 4) * 8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        /* Piece 2: probe a quarter turn to the side and act on its answer. */
        side = VER(Char_FindSideWallForRoll, Char_FindSideOfRoomModel)(
            o, o->act[1] == 0xD0 ? 0xC000 : 0x4000);
        switch (side) {
        case 0:
#ifdef VERSION_F2
        case 4:   /* File 2 has a fifth answer, handled like 0 */
#endif
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            break;
        /* Answer 1: move on D_0023BE50 more, then step 0xD2/0xD3 (pieces 3, 4). */
        case 1:
            o->act[2] = 3;
            o->moveSum[0] = D_0023BE50;
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            Actor_CountDownMoveDistance((Thing *)o, 4);
            break;
        /* Answer 2: move on D_0023BE54 more, then step 0xD4/0xD5 (pieces 5, 6). */
        case 2:
            o->act[2] = 5;
            o->moveSum[0] = D_0023BE54;
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            Actor_CountDownMoveDistance((Thing *)o, 6);
            break;
        /* Answer 3: blocked; the animation plays but does not move it. */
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

/* Steps 0xD2 and 0xD3, after a sideways move stopped (Char_StepSideRoll): plays the stance list's 6th or 7th animation
   (D_006D57D0), then turns a quarter turn (0x4000) to that side and goes back to the stance of step 0xCD. Nothing can
   hit it meanwhile; it carries the scripted-move status bit (0x800000 in File 1, 0x2000 in File 2).
   Runs every frame while the character is in action 1, step 0xD2 or 0xD3 (both games' step tables). In: o, the
   character. Out: nothing.
   Name: worked out from what it does.

   How the games differ: the status bit it sets is 0x800000 in File 1, 0x2000 in File 2.
   The name is made of code words; it is listed for a rename.

   Games: Both games.
   Versions: Japanese. */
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
        /* runs on into piece 1 */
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

#ifdef VERSION_F1
/* The surface bits that Grid_ShortenSegment gives back for a wall: the high half says how the wall is marked. */
#define SURFACE_HAS_MARK 0x1000
#define SURFACE_MARKS 0x700

/* Finds how the wall ahead of a character's side is marked, for a character that moves sideways along it: looks
   straight ahead for 100 units from 10 units to the given side (0x4000, or 0xC000 for the other side), 10 units above
   the feet. Gives 1, 2 or 3 for a wall with mark 0x200, 0x400 or 0x100, and 0 for no wall or one with no mark. The
   steps that move it (Char_StepSideRoll) go on, stop or change step by the answer.
   Name: a guess from what it does, not checked.
   Games: File 1 only.
   Versions: Japanese. */
u8 Char_FindSideWallForRoll(DrawObjFull *o, s16 side) {
    s32 surface;
    Vec3 hit;
    Vec3 normal;
    Vec3 from;
    Vec3 to;
    f32 x;

    if (side == 0x4000) {
        x = 10.0f;
    } else {
        x = -10.0f;
    }
    from.x = x;
    from.y = 10.0f;
    from.z = 0.0f;
    to.x = x;
    to.y = 10.0f;
    to.z = 100.0f;
    flvecRotY(&from.x, D_00239D30 * (s32)(u16)o->rot[1] / 65536.0f);
    flvecRotY(&to.x, D_00239D30 * (s32)(u16)o->rot[1] / 65536.0f);
    /* match: the two ends are read as arrays and the place as a Vec3. With plain members the addresses are kept in
       registers (12 instructions more); with both as arrays, 20 differ. */
    ((f32 *)&from)[0] += ((Vec3 *)o->pos)->x;
    ((f32 *)&from)[1] += ((Vec3 *)o->pos)->y;
    ((f32 *)&from)[2] += ((Vec3 *)o->pos)->z;
    ((f32 *)&to)[0] += ((Vec3 *)o->pos)->x;
    ((f32 *)&to)[1] += ((Vec3 *)o->pos)->y;
    ((f32 *)&to)[2] += ((Vec3 *)o->pos)->z;
    if (Grid_ShortenSegment(&from.x, &to.x, &hit.x, &normal.x, 0x700FFFF, 0, &surface)) {
        if (!(surface & SURFACE_HAS_MARK)) {
            return 0;
        }
        surface = ((u32)(surface & 0xFFFF0000) >> 16) & SURFACE_MARKS;
        switch (surface) {
        case 0x200:
            return 1;
        case 0x400:
            return 2;
        case 0x100:
            return 3;
        }
    }
    return 0;
}
#endif

#ifdef VERSION_F1
/* Moves a character back from a wall right in front of it. It looks along the way the character faces, from the
   character's place to 100 units ahead, 10 units above its feet, for anything solid; when something is in the way, the
   character is put 41 units back from the point that was hit, at the height it already had. Runs as the sideways
   stance of step 0xCD begins (initialize_numeric_action27_contact), so that the character stands clear of the wall
   instead of sinking into it.
   Name: worked out from what it does.
   How the games differ: File 2's copy (char_swept_push_and_door_steps_f2.c) looks 200 units ahead and stays 141 units
   off an object of the room.
   Games: File 1 only.
   Versions: Japanese. */
void Char_KeepOffWallAhead(DrawObjFull *o) {
    Vec3 hit;
    Vec3 normal;
    Vec3 from;
    Vec3 to;
    Vec3 off;
    s32 surface;

    from.x = 0.0f;
    from.y = 10.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = 10.0f;
    to.z = 100.0f;
    flvecRotY(&from.x, D_00239D30 * (s32)(u16)o->rot[1] / 65536.0f);
    flvecRotY(&to.x, D_00239D30 * (s32)(u16)o->rot[1] / 65536.0f);
    /* match: the points are filled as arrays and the character's place is read as a Vec3, here and below, as in
       Char_FindSideWallForRoll. */
    ((f32 *)&from)[0] += ((Vec3 *)o->pos)->x;
    ((f32 *)&from)[1] += ((Vec3 *)o->pos)->y;
    ((f32 *)&from)[2] += ((Vec3 *)o->pos)->z;
    ((f32 *)&to)[0] += ((Vec3 *)o->pos)->x;
    ((f32 *)&to)[1] += ((Vec3 *)o->pos)->y;
    ((f32 *)&to)[2] += ((Vec3 *)o->pos)->z;
    if (Grid_ShortenSegment(&from.x, &to.x, &hit.x, &normal.x, -1, 0, &surface)) {
        ((f32 *)&off)[0] = 0.0f;
        ((f32 *)&off)[1] = 0.0f;
        ((f32 *)&off)[2] = 41.0f;
        flvecRotY(&off.x, D_00239D30 * (s32)(u16)(o->rot[1] + 0x8000) / 65536.0f);
        ((f32 *)&hit)[1] = o->pos[1];
        ((Vec3 *)o->pos)->x = hit.x + off.x;
        ((Vec3 *)o->pos)->y = hit.y + off.y;
        ((Vec3 *)o->pos)->z = hit.z + off.z;
    }
}
#endif

/* In the scenario "Outbreak", room 0x17, makes eight scrolling effects (scroll_room_work_effect), one per place of
   D_006D5890, when at least eight effects are free. Their variant is `variant`.
   Runs when a room's effect set starts (Room_StartEffectSet). What the player sees is not shown here. In: variant.
   Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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

/* One of room 0x17's sliding effects (Effect_SpawnRoom17Scrollers): it starts at its place of D_006D5890 and moves
   along the room's depth (z, front to back) by a set speed each frame (D_00239DB4, in game units; its value is kept in
   the main program); every 150 frames (5 seconds), when it has gone past depth 0, it jumps back to a set start depth
   (D_00239DB8). Runs once a frame for each such effect. In: e, the effect. Out: nothing.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

   Stages (act[0]): 0 set up, runs on into 1; 1 moves; 2 hides it; 3 frees it.

   Games: Both games.
   Versions: Japanese. */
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
        /* runs on into case 1 */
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

/* Reaction slot 0x2A: starts the mash hold (action 1, step 0xB9, then 0xBA to 0xBD; player_7.c): the character is held
   and the player must press buttons to break out, with a mash count (struggle) of 60 to wear down. What holds it is
   not shown here.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_StartAction1StepB9Mash60(DrawObjFull *o) {
    o->struggle = 0x3C;
    ENTER_ACTION_ONE(o, 0xB9);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Reaction slot 0x13: starts action 1, step 0xBE, the timed button press (the character steps into a spot and plays a
   long move; pressing the action button at the right moment changes how it ends:
   choose_step_3_or_4_by_chance_or_frames) and tells the other machines (update kind 3).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_StartAction1StepBEAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xBE);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction slot 0x14: starts action 1, step 0xC2 (the line-up at a spot a room script saved, then one animation
   there: Char_AlignAction30ToGoal) and tells the other machines (update kind 3).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_StartAction1StepC2AndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xC2);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction slot 0x15: starts action 1, step 0xC3 (going to help a caught player; its control check is
   Player_WaitForHelpers) and tells the other machines (update kind 3).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_StartAction1StepC3AndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xC3);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* The empty control check of action 1, step 0xB9 (File 1's list of control checks, D_006DDB30, one per step; it
   runs every frame beside the step): it always answers 0, so no button breaks off this step: the start of the mash hold
   (Char_PlayMotion2AThenNext).

   Games: File 1 only.
   Versions: Japanese. */
s32 func_00558920(void) {
    return 0;
}

/* The empty control check of action 1, step 0xBC (File 1's list of control checks, D_006DDB30, one per step; it
   runs every frame beside the step): it always answers 0, so no button breaks off this step: breaking out of the mash
   hold (Char_PlayMotionThenIdle1).

   Games: File 1 only.
   Versions: Japanese. */
s32 func_00558A40(void) {
    return 0;
}

/* The empty control check of action 1, step 0xBD (File 1's list of control checks, D_006DDB30, one per step; it
   runs every frame beside the step): it always answers 0, so no button breaks off this step: the other way out of the
   mash hold (Char_PlayMotionThenIdle2).

   Games: File 1 only.
   Versions: Japanese. */
s32 func_00558A50(void) {
    return 0;
}
/* The control check of step 0xBE, the timed button press: in step 0xBE the character steps into a spot and plays one
   long move there (Char_SlideIntoSpotThenEndAction). In its piece 2, a player who presses confirm (the action button)
   while the animation is between its frames 120 and 130 (4 to 4.3 seconds in, at 30 a second) is in time: piece 3,
   which ends in step 0xBF (Player_InteractionMotionA). An earlier press is too soon: piece 4, which ends in step 0xC0
   (play_hidden_flag_action30) and from there the harder catch (step 0xC8, 60 presses to break free). Either way the
   change is sent to the other machines. With no press by frame 130 the move ends in step 0xC1. A computer partner
   (isNpc) does not press: it rolls against its chance of success for its character and health level (the table
   D_006D58F0; level 4 while bleeding, 5 while poisoned): piece 3 or 4. Which room spots use this is not known yet.
   Runs every frame beside action 1, step 0xBE (D_006DDB30 in File 1, D_0071ED30 in File 2); reaction slot 0x13
   starts the step. In: o, the character. Out: 1 when a player's press was sent, else 0.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

   Games: Both games.
   Versions: Japanese. */
s32 choose_step_3_or_4_by_chance_or_frames(DrawObjFull *o) {
    s32 level;

    switch (o->act[2]) {
    case 2:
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
                } else {
                    o->act[2] = 4;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                }
                return 1;
            }
        }
        break;
    }
    return 0;
}

/* The empty control check of action 1, step 0xBF (File 1's list of control checks, D_006DDB30, one per step; it
   runs every frame beside the step): it always answers 0, so no button breaks off this step: the in-time ending of the
   timed button press (Player_InteractionMotionA).

   Games: File 1 only.
   Versions: Japanese. */
s32 func_00558BE0(void) {
    return 0;
}

/* The empty control check of action 1, step 0xC0 (File 1's list of control checks, D_006DDB30, one per step; it
   runs every frame beside the step): it always answers 0, so no button breaks off this step: the too-soon ending of the
   timed button press, which leads into the harder catch (play_hidden_flag_action30).

   Games: File 1 only.
   Versions: Japanese. */
s32 func_00558BF0(void) {
    return 0;
}

/* The empty control check of action 1, step 0xC1 (File 1's list of control checks, D_006DDB30, one per step; it
   runs every frame beside the step): it always answers 0, so no button breaks off this step: the ending of the timed
   button press when the player did not press (Player_InteractionMotionB).

   Games: File 1 only.
   Versions: Japanese. */
s32 func_00558C00(void) {
    return 0;
}

/* The empty control check of action 1, step 0xC2 (File 1's list of control checks, D_006DDB30, one per step; it
   runs every frame beside the step): it always answers 0, so no button breaks off this step: lining up at a spot a room
   script saved and playing an animation there (Char_AlignAction30ToGoal).

   Games: File 1 only.
   Versions: Japanese. */
s32 func_00558C10(void) {
    return 0;
}

/* The empty control check of action 1, step 0xC4 (File 1's list of control checks, D_006DDB30, one per step; it
   runs every frame beside the step): it always answers 0, so no button breaks off this step: being freed from a catch
   with help, after a short wait (delay_action3d_motion).

   Games: File 1 only.
   Versions: Japanese. */
s32 func_00558D00(void) {
    return 0;
}

/* The empty control check of action 1, step 0xC6 (File 1's list of control checks, D_006DDB30, one per step; it
   runs every frame beside the step): it always answers 0, so no button breaks off this step: breaking free from a catch
   (play_ba0_flagged_action30).

   Games: File 1 only.
   Versions: Japanese. */
s32 func_00558E50(void) {
    return 0;
}

/* The empty control check of action 1, step 0xC7 (File 1's list of control checks, D_006DDB30, one per step; it
   runs every frame beside the step): it always answers 0, so no button breaks off this step: falling into a catch
   (play_ba0_ba4_flagged_action30).

   Games: File 1 only.
   Versions: Japanese. */
s32 func_00558E60(void) {
    return 0;
}

/* The empty control check of action 1, step 0xC9 (File 1's list of control checks, D_006DDB30, one per step; it
   runs every frame beside the step): it always answers 0, so no button breaks off this step: falling into the other
   catch (play_ba0_ba4_flagged_action30_c5).

   Games: File 1 only.
   Versions: Japanese. */
s32 func_00559000(void) {
    return 0;
}

/* The empty control check of action 1, step 0xCA (File 1's list of control checks, D_006DDB30, one per step; it
   runs every frame beside the step): it always answers 0, so no button breaks off this step: sinking and dying
   (Char_StepSinkToDeath).

   Games: File 1 only.
   Versions: Japanese. */
s32 func_00559010(void) {
    return 0;
}

/* Step 0xC0, the too-soon ending of the timed button press (choose_step_3_or_4_by_chance_or_frames sends a press that
   came too early here): plays one animation (kept in D_006D5960; others see motion kind 0x30) with no shadow and
   nothing able to hit it, then goes on to step 0xC8, the harder catch (60 presses to break free). An animation change
   ordered from outside stands it at once.
   Runs every frame while the character is in action 1, step 0xC0 (both games' step tables). In: o, the character.
   Out: nothing.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

   Games: Both games.
   Versions: Japanese. */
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
        /* runs on into piece 1 */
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

/* Step 0xC4, being freed from a catch with help (Player_WaitForHelpers moves the helper on when a caught player is
   in this step): waits a set number of frames (D_0023A7F8, at 30 a second; its value is kept in the main program),
   then plays one animation (kept in D_006D5980; others see motion kind 0x3D) with no shadow and nothing able to hit
   it, then ends the room-script interaction job for this player and stands. While it plays, the character is marked
   as one of a pair (STATUS_PAIRED) and carries flag 0x40 (not known yet). An animation change ordered from outside
   sends it back into the catch's struggle (step 0xC5).
   Runs every frame while the character is in action 1, step 0xC4 (both games' step tables). What it looks like in the
   game is not shown here. In: o, the character. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 ends the job with func_00590380, File 1 with InteractionJob_FinishForPlayer.
   The name is made of code words; it is listed for a rename.

   Games: Both games.
   Versions: Japanese. */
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
        /* runs on into piece 1 */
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

/* Step 0xC6, breaking free from a catch (the mash checks of player_held_until_mashed.c send a character here when its
   presses wear the catch down): plays one animation (kept in D_006D5988; others see motion kind 0x30), blended in
   over 20 animation frames, with no shadow and nothing able to hit it, then ends the room-script interaction job for
   this player and stands. It carries the scripted-move status bit and flag 0x40 (not known yet) while it plays.
   Runs every frame while the character is in action 1, step 0xC6 (both games' step tables). In: o, the character. Out:
   nothing.
   Name: worked out from what it does.

   How the games differ: as delay_action3d_motion (the job's end), and the status bit it sets is 0x800000 in File 1,
   0x2000 in File 2.
   The name is made of code words; it is listed for a rename.

   Games: Both games.
   Versions: Japanese. */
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
        /* runs on into piece 1 */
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

/* Starts animation number `motion` of the actor's own animation set (its third set) on every animation layer, at
   animation frame `start`, blending into it from the old pose over `blend` animation frames. Monster steps use it
   (Actor_KeepMotion, Enemy_PlayLoopingMotion and others).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_StartMotionOnAllTracks(DrawObjFull *o, s32 motion, f32 start,
                                                                           f32 blend) {
    Actor_StartMotionOnAllTracks(o, o->motions[2], motion, start, blend);
}

/* Sets one bone of the model (by number) to three angles (0x10000 a full turn): how a head, a neck or a body part is
   turned by code instead of by the animation (Char_UpdateHeadLook, Thanatos_TurnHeadToTarget and others).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Model_SetBoneAngles(Actor *o, u8 node, s16 *ang) {
    FlBone **bones = (FlBone **)((u8 *)o->model + 0x820);

    Mtx_SetAngles(ang[0], ang[1], ang[2], (Mat44 *)bones[node]->local[0]);
}

/* Moves one animation layer on by `speed` animation frames (twice as far at 30 frames a second, so animations keep
   their speed) and poses the model at the frame it reaches. A layer that plays only once (its loop byte, unkC, is 0)
   and has reached its last frame is left alone and answers 1 ("ended"). Else it answers what Actor_AdvanceTrackFrame
   says.
   Runs from Actor_StartRequestedMotion. In: model; track, the layer; speed. Out: as above.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.
   Code note: match: (kept this way to rebuild the original exactly) the code has two choices that make the same
   call; the original keeps both copies.

   Games: Both games.
   Versions: Japanese. */
s32 tick_track_frame(void *model, MotionFrames *track, f32 speed) {
    s32 result;

    if (gOptionsHalfRate[0]) {
        speed *= 2.0f;
    }
    if (track->unkC == 0 && !(track->frame < track->end)) {
        return 1;
    }
    result = Actor_AdvanceTrackFrame(track, speed);
    /* Pose the model at the new frame (see the Code note on the two copies). */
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

/* Starts animation number `motion` of the character's own animation set (its third set) on animation layer `layer`,
   at animation frame `start`; `d` is passed on unchanged to the animation code (what it sets there is not known yet).
   The Regis Licker's tongue attack uses it (RegisLicker_AimTongueSlash).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_StartMotionOnTrack(DrawObjFull *o, s32 motion, s32 layer, s32 d, f32 start) {
    Actor_StartTrackOfBank(start, o, o->motions[2], motion, layer, d);
}

/* Looks up animation number `id` in the character's own animation set (its third set): File 1 with
   lookup_first_nonzero_motion_entry (by its name, the first entry of that number that is not empty), File 2 with
   MotionSet_FindMotion. What is done with the answer is inside those functions. pick_random_available_motion calls
   it.
   Name: worked out from what it does.

   How the games differ: File 2 uses MotionSet_FindMotion, File 1 lookup_first_nonzero_motion_entry.

   Games: Both games.
   Versions: Japanese. */
void Char_LookUpMotionVariant(DrawObjFull *o, s32 id) {
#ifdef VERSION_F2
    MotionSet_FindMotion(o, o->motions[2], id);
#else
    lookup_first_nonzero_motion_entry(o, o->motions[2], id);
#endif
}

/* Moves on every item lying in the room (the chain of item things, starting at gLastItemObj), once a frame, and works
   out the room's floor-grid collision again when one of
   them asked for it (the flag D_0023BF44). Nothing while the game-wide byte gGame.unkCA is set (File 2: the byte at
   0x491370; what sets it is not known yet).
   Runs once a frame from Game_UpdateFrame. In: nothing. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 also calls func_00566DA0 and Items_RunTimers, and reads its
   flag by its address.

   Games: Both games.
   Versions: Japanese. */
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
    Items_RunTimers();
#endif
    if (D_0023BF44 != 0) {
        Grid_AddAllCollision();
    }
}

/* The control check of action 1 steps 0x13, 0x14, 0x47 and 0x62 (D_006DDB30; 0x62 is the change of look with
   condition, Player_ConditionChangeMotion; the others are scripted moves not named yet): once the animation has passed
   its break-off point (bit 0x80 of motionPassed, set by a mark in the animation), holding any of the walking and
   action controls (the four directions, run, confirm, aim, use item, and controls 0x100 and 0x200: the mask 0xF3F)
   ends the step: the character stands (action 1, step 0) at once. Answers 1 when it did.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

   How the games differ: File 2's is Char_WakeOnButton.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Sets status bit 0x400 (File 2: 0x10) and drops what the character holds. Char_EnterDownOrDead and Player_UpdateVirus
   call it when a character goes down or the virus takes it, so it lets go of its item; what the bit is for is not
   known yet (it is one of the "out of the game" bits Char_IsOutOfGame tests).
   Name: worked out from what it does. "Flag400" in the name is the bit's number; it is listed for a rename once the
   bit is named.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_DropHeldAndSetFlag400(DrawObjFull *o) {
    o->status |= VER(0x400, 0x10);
    Char_DropHeldItems(o, 0); /* drop what it holds */
}

/* NOT USED BY FILE 2: its own is in game/player/player_interaction_checks_f2.c. */
/* Gives the character bleeding (mode 1, status bit 1) or poison (mode 2, status bit 2). Poison starts only once: it
   sets bit 2, the poison's hurt timer to 1 second (poisonTick: 30 frames at 30 a second, 60 at 60 a second) and its
   length to a random 40 to 150 seconds (1200 to 4499 frames at 30 a second, twice that at 60), starts the poison
   effect and tells the other machines (update kind 0xE). A poisoned character is not poisoned again.
   Runs when a hit or a hold brings it (Char_TakeHitByKind, Char_TakePendingHit, Player_StartGrabbed). In: o; mode.
   Out: nothing.
   Name: worked out from what it does (bit 1 is bleeding: include/person_fields.h). The name is made of code words;
   it is listed for a rename.
   Code note: match: (kept this way to rebuild the original exactly) each end of the length's range is written as its
   own either-or choice (the original works the low end out twice), and the remainder is kept to 16 bits.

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

/* Sets which person a character is (`model`) and its form (`variant`: which version of the person's model it shows;
   form 1 shows model part 1, as Npc_NewFromModel's part test shows), with
   costume 0 and a shadow. Its caller is Msg_PlaceCast (in both games, not turned into C yet), so when it runs is not
   shown here.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_SetFormAndCostume(DrawObjFull *o, u8 model, u8 variant) {
    o->character = model;
    o->form = variant;
    o->costume = 0;
    o->castsShadow = 1;
}

/* Answers how many frames are left of the character's online slide (pushTime: another machine sent where its
   character is, and the copy here slides there over that many frames, Actor_StartPushTo). Char_ReceiveUpdate reads
   it when new news arrives.
   Name: worked out from what it does. The name is made of code words (the field's place and size); it is listed for
   a rename.

   Games: Both games.
   Versions: Japanese. */
u32 get_actor_d90_unsigned_halfword(DrawObjFull *o) {
    return o->pushTime;
}

/* Who hit the character: the owner's number (hitterOwnerIndex) when the hitter had an owner (a shot's shooter), else
   the hitter's own number. Scripts use it (Scr_FlagIfCharacterIn).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_GetHitterIndex(DrawObjFull *o) {
    if (o->hitterOwnerType != 0xFF) {
        return o->hitterOwnerIndex;
    }
    return o->hitterIndex;
}

/* Clears status bit 0x80000 (STATUS_PAIRED: one of a pair, such as a character carried or helped by another);
   Char_TakePendingHit calls it, so a hit ends a pair.
   Name: worked out from what it does. The name is made of code words (the field's place and the bit); it is listed
   for a rename.

   Games: File 1 only.
   Versions: Japanese. */
void clear_actor_ba0_bit_80000(DrawObjFull *o) {
    o->status &= ~0x80000;
}

/* Answers the first computer character in the room's list whose model number (npcModel) is `id`, or nothing (NULL,
   an empty pointer). Unlike Npc_FindByModel it does not check that the character is active. Online messages name
   computer characters this way (Char_SendUpdate, Char_ReceiveUpdate, Char_GetLinked).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
DrawObjFull *Npc_FindInUseByModel(s32 id) {
    DrawObjFull *p;

    for (p = gNpcList; p != NULL; p = p->next) {
        if (p->npcModel == id) {
            break;
        }
    }
    return p;
}

/* For a player character, sets its frame counter at 0xD28 (unkD28; -1 is stopped) back to 0; Char_TakePendingHit
   calls it when a hit lands. What the counter times is not known yet.
   The name is made of code words; it is listed for a rename.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void clear_nonnull_class_zero_actor_d28_word(DrawObjFull *o) {
    if (o != NULL && o->type == 0) {
        o->unkD28 = 0;
    }
}

/* While the character is firing or aiming (motion kind 0x80, as Char_StepFire and Char_StepAimAtTarget set it),
   answers its mode (the byte at 0xBCD; what each mode is is not known yet)
   counted from 1: mode 0 gives 1, 1 gives 2, 2 gives 3. Otherwise 0. The Queen Leech reads it when it is hit
   (QueenLeech_AnswerHit).
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.
   Code note: match: (kept this way to rebuild the original exactly) the cases are listed in the order 1, 0, 2.

   Games: Both games.
   Versions: Japanese. */
s32 Char_ClassifyByteBCD(DrawObjFull *o) {
    if (o->motionKind != 0x80) {
        return 0;
    }
    switch (o->aimHeight) {
    case 1:
        return 2;
    case 0:
        return 1;
    case 2:
        return 3;
    }
    return 0;
}

/* The virus points at which the character's gauge reaches band 0 to 3 (0, 50, 80 and 90 percent of its gauge). Another
   machine sends the band; Char_ReceiveUpdate turns it back into points with this.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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

/* Clears status bit 0x200000 (what it marks is not known yet). Its callers are the two lift menus of File 1
   (Job_RunLiftMenu, Job_RunSevenStopLiftMenu), when the player cancels the choice of a stop.
   Name: worked out from what it does. The name says "command", which the code does not show; it is listed for a
   rename.

   Games: File 1 only.
   Versions: Japanese. */
void Char_ClearTransientCommand(DrawObjFull *o) {
    o->status &= ~0x200000;
}

/* Does nothing: the empty entry of File 1's two action tables (the list of each action's step, D_006DEC90, for actions
   0, 4 and 6 to 12; and the list of what runs after the step, jtbl_006DECD0, for actions 8 to 13).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void actor_dispatch_noop(void) {
}

/* Does nothing: action 1, steps 0xC to 0xE in File 1's step table, three steps File 1 does not use (File 2's step
   0xC stands).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void actor_action_one_step0c_secondary_noop(void) {
}

/* Does nothing: action 1, step 0x19 in File 1's step table, a step File 1 does not use.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void actor_action_one_step19_secondary_noop(void) {
}

/* Does nothing: action 1, step 0x1F in File 1's step table, a step File 1 does not use.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void actor_action_one_step1f_secondary_noop(void) {
}

/* Gets the character to a spot by a door or room part, then plays that door's animation (the door table D_006E78F0,
   by doorAction: the door's own animation and the frame its model starts moving, per character). At that animation
   frame, steps 0x28 and 0x29 start the door model's own animation (Actor_StartDoorModelProgram: the door swinging or
   sliding open; File 1's steps 0x26 and 0x27 call Door_EmptySlotStartHook). Then it stands.
   Runs every frame while the character is in action 1, step 0x26 to 0x29, 0x69 or 0x6A (both games' step tables). You
   see the character work the door or room part. In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Pieces (act[2]): 0 the spot (standPos, standHeading); 1 getting there (Char_StepToDoorSpot); others see motion kind
   0x39 for steps 0x69, 0x6A and 0x3A for 0x28, 0x29 (both not named yet), else 0xA, busy at a door; 2 the door's
   animation, blended in over 10 animation frames given as -10 after a side step (a negative blend, which the
   animation code takes as its second way of blending), else over 2 frames; 3 until the door's frame, then stands at
   the animation's end; 4 can be hit again, stands at the end.

   How the games differ: File 2 starts no door model for steps 0x26 and 0x27 (File 1: Door_EmptySlotStartHook).

   Games: Both games.
   Versions: Japanese. */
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
        /* Piece 3: at the door's frame, start the door (by step), then stand when the animation ends. */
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

/* Step 0x30: the character stays where it is, not drawn and not able to be hit (others see motion kind 0x18, not
   named yet): it is away from the room for a while. Player_LeaveRoomTemporarily (player_7.c) tells the other machines
   a character is in this step when a room script makes the player leave for a while.
   Runs every frame while the character is in action 1, step 0x30 (both games' step tables). In: o, the character. Out:
   nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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
        /* runs on into piece 1 */
    case 1:
        o->visible = 0; /* not drawn */
        break;
    }
}

/* Does nothing: action 1, step 0x32 in File 1's step table, a step File 1 does not use.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

   How the games differ: File 2's step 0x32 is Char_StepStand.

   Games: File 1 only.
   Versions: Japanese. */
void actor_action_one_step32_noop(void) {
}

/* Action 2, step 0x11 (action 2 is readying and using weapons and items): levels the gun (aim pitch 0), plays one
   animation (kept in D_0023AC60; others see motion kind 0x80, the kind of firing and aiming), then stands. What the
   animation shows is not known yet.
   Runs every frame while the character is in action 2, step 0x11 (action 2's step lists: D_006DF100 in File 1,
   D_0071FFB0 in File 2). In: o, the character. Out: nothing.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

   Games: Both games.
   Versions: Japanese. */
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
        /* runs on into piece 1 */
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

/* Plays the cutscene's scripted animation (Char_StepScriptedMotion) while the character is in step 0x23. Runs every
   frame of action 6 (Char_StepAction6).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_StepScriptedMotionAtStep23(DrawObjFull *o) {
    if (o->act[1] == 0x23) {
        Char_StepScriptedMotion(o);
    }
}

/* The scripted animation's speed: 1, or a half while the character's byte unkB40 is set. A story scene sets that
   byte (message_actors_f1.c, its cue of kind 1 with its first number not 0), so the character's animation plays at
   half speed in that scene. Char_StepScriptedMotion asks it.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
f32 Char_MotionSpeedFactor(DrawObjFull *o) {
    return o->unkB40 == 0 ? 1.0f : 0.5f;
}

/* The scripted animation's blend time factor (how many times longer the change from one animation to the next
   takes): 1, or 2 while the character's byte unkB40 is set (by a story scene's cue, as for Char_MotionSpeedFactor),
   so the slowed animation also blends in twice as slowly.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
f32 Char_BlendTimeFactor(DrawObjFull *o) {
    return o->unkB40 == 0 ? 1.0f : 2.0f;
}

/* Empties the two queues of room-mark messages (D_0070F8B0: the queued messages and the owner changes) that
   Mark_SendChanges sends. Runs from GamePhase_PlayMessage and Game_UpdateFrame.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void clear_room_queue_counts(void) {
    ((s32 *)D_0070F8B0)[0] = 0;
    ((s32 *)D_0070F8B0)[1] = 0;
}

#ifndef VERSION_F2
/* A player whose health has run out goes down: the dying and dead status bits (8, 0x10 and 0x20) are cleared and the
   "down" bit 0x80 goes on, deathWait (frames before it falls for good) is set to 3600 frames (2 minutes at 30 a
   second), and bleeding and poison end (Char_Recover with its kind 5, the cure; Char_Recover with kind 8 only tells
   the others). Offline it dies at once (action 4) and takes status bit 0x40000000 (not known yet). Online its last
   condition is set to danger (prevCondition 2), and by `kind` it starts action 3, step 0x11 (kind 0) or 0x10 (kind 1),
   both getting-up steps, or stands (kind 2); it tells the other machines and drops what it holds.
   Runs from Player_UpdateVirus when health runs out. In: actor, the character; kind. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 uses Player_CollapseOfVirus.

   Games: File 1 only.
   Versions: Japanese. */
void Char_EnterDownOrDead(DrawObjFull *actor, u8 kind) {
    DownActorView *o = (DownActorView *)actor;

    /* Down: the status bits change, deathWait (downTimer) starts at 2 minutes, bleeding and poison end. */
    o->status &= ~0x38;
    o->status |= 0x80;
    o->downTimer = gOptions.halfRate ? 3600 : 7200;
    Char_Recover(actor, 5);
    Char_Recover(actor, 8);
    if (is_locally_controlled_actor(actor) == 1) {
        ItemMenu_CloseStatus();
    }
    /* Offline: it dies at once (action 4). */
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
    /* Online: its condition is worked out again and its last condition (lifeState, which is prevCondition) set to
       danger; then the step by `kind`. */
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
