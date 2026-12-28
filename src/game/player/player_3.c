/* BOTH GAMES | game > player > player_3.c */
/* Shared pieces of characters and monsters: playing and blending animations on their layers (the animation engine most
   steps call), colour fades, the map's open check, the animation events of four monsters (the Regis Licker, the G
   mutant, the Queen Leech, Thanatos), a few door and scripted steps of action 1, face animations for cut-scene
   messages, the room's list of people and monsters, and NPC attachment slots.

   A layer is one animation playing on a model; a character can play several at once (legs and upper body, say), each
   with its own frame and blend. A step's pieces are act[2]. Frames: the game runs at 30 a second with gOptions.halfRate
   set (gOptionsHalfRate here), so animations step twice as far each frame; only File 2's COLLECTION clears it and runs
   at 60. Animation frames and blends are counted at 60 a second.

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
#include "enemy_splash.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "actor_motion_step.h"
#include "vu0.h"
#include "task.h"
#include "camera.h"
#include "ctrl.h"
#include "message.h"
#include "map_state.h"
#include "enemy.h"
#include "job.h"
#include "savedtarget.h"
#include "capcom/common_9.h"
#include "alpha_hunter_actions.h"
#include "collection_f2.h"
#include "enemy_update.h"
#include "giant_moth.h"
#include "game_setup.h"
#include "game_effects_pool_decls.h"
#include "shared_types.h"
#include "game_items_types.h"
#include "game_partner_ai_decls.h"
#include "game_effects_decls.h"
#include "game_player_movement_decls.h"
#include "game_player_push_and_scripted_decls.h"
#include "game_player_decls.h"
#include "player_3_decls.h"
#include "curve_matrix.h"
#include "enums/actor_type.h"
#include "game_player_types.h"
#include "enums/condition.h"

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void or_primary_motion_track_flags_82(DrawObjFull *o);

/* A character's motion layer (0x20 bytes from 0x1E4). */

/* The four motion layers inside a character. */

/* A loaded motion set: the motion ids per (motion, layer). */
typedef struct {
    u8 first;           /* 0x0: its first layer */
    u8 nlayers;         /* 0x1 */
    u8 kind;            /* 0x2: 0 and 2 by frame/100 and frame%100; 1 through an index */
    u8 pad3;
    u16 ids[1];         /* 0x4 */
} MotionSet;


/* The model's root bone: 0x70 its motion this frame. */
typedef struct {
    u8 unk0[0x70];
    Vec3f delta;        /* 0x70 */
} MotionRoot;

/* What a character's model animates with: the animation and its root bone. */
typedef struct {
    void *anim;
    MotionRoot *root;     /* 0x4 */
} ModelMotion;

/* The root positions (0x4E4, 0x4F0, 0x4FC, 0x508). */
#define R(o) ((f32 *)(o)->unk4E4)

void flCalcTransVelocity(f32 from, f32 to, f32 *out, MotionRoot *root);
void Anim_PoseLayer(void *anim, f32 frame, u16 layer); /* frame before layer: the order the original's call sites
                                                          evaluate them in */
void consume_model_root_translation_delta(DrawObjFull *o, ModelMotion *a);
u8 blend_actor_motion_track(DrawObjFull *o, u16 layer);
s32 Actor_StartMotionTrack(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start,
        f32 blend);
s32 lookup_first_nonzero_motion_entry(DrawObjFull *o, s32 m, s32 x);

/* Gives back the number it is given, unchanged. It exists only so the rebuilt code matches the original: reading a
   number through it keeps the original's order of loads.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) an inline that returns its input, for the load
   order.

   Games: Both games.
   Versions: Japanese. */
static inline f32 Value(f32 x) {
    return x;
}



/* The object whose texture is scrolled: the u and v offsets are at 0x228 and 0x22C. */
typedef struct UvOwner {
    u8 unk0[0x228];
    f32 u;              /* 0x228 */
    f32 v;              /* 0x22C */
} UvOwner;

/* Frame-by-frame sheet of a scrolled texture. */
typedef struct UvGrid {
    s16 col;            /* 0x00 */
    s16 row;            /* 0x02 */
    u8 unk4[6];
    s16 timer;          /* 0x0A: frames to the next cell */
    u8 unkC[4];
    s8 cols;            /* 0x10 */
    s8 rows;            /* 0x11 */
    s16 delay;          /* 0x12: frames before the first step */
    s16 interval;       /* 0x14: frames per cell */
} UvGrid;

/* The scalars this follow effect animates. */
typedef struct FollowFxScalars {
    u8 unk0[0x214];
    f32 unk214;         /* 0x214 */
    u8 unk218[4];
    f32 unk21C;         /* 0x21C */
    u8 unk220[0x230 - 0x220];
    f32 unk230;         /* 0x230 */
} FollowFxScalars;

/* The two key clocks of the effect (looped). */
typedef struct FollowClocks {
    u8 unk0[6];
    s16 frameA;         /* 0x06 */
    s16 frameB;         /* 0x08 */
} FollowClocks;

f32 Key_Interpolate(void *keys, s32 frame, s32 n);
void Effect_InitFollowerRender(Obj250L *p, void *scratch);

/* Returns one divided by n. Called by advance_uv_grid.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline f32 Reciprocal(s32 n) {
    return 1.0f / n;
}
s32 Enemy_PlayVariedSoundAtFrame(s32 frame, Thing *t, s32 sound, s32 vary,
    f32 speed);

void Char_StartJointAction(DrawObjFull *o, s32 a);

void Char_SendOwnUpdate(DrawObjFull *o, u8 kind);
void Char_LetGoOfItem(DrawObjFull *o, s32 slot);

void Msg_MarkPlayerAcknowledged(u8 a, u8 *b);


s16 IdList_IndexOf(s32 id);

/* A type 7 message: a header, a position and a heading. */
typedef struct {
    u8 type;            /* 0x00 */
    u8 size;            /* 0x01: up to the heading, rounded up to 4 */
    u8 unk2;
    u8 unk3;
    u8 unk4[4];
    f32 pos[3];         /* 0x08 */
    u16 yaw;            /* 0x14 */
    u8 unk16[0x10];
} PosHeadingMessage;
extern void (*D_0023B020[2])(Thing *t);

/* One row of the wait table: how many wait units the pick is worth and its weight in the roll. */

/* The two timers set when a record is relocated. */
typedef struct {
    u8 pad0[0x14];
    s16 waitTime;    /* 0x14 */
    s16 refreshTime; /* 0x16 */
} TimerView;

void MotionActor_PlayFrameSounds(Thing *t, f32 speed);

/* File 1, action 1, steps 0xCE and 0xCF: the character walks to a spot it was given, plays an animation, turns a
   quarter turn (left for 0xCE, right for 0xCF) with a second animation, and goes on to step 0xCD. Nothing can hit it
   meanwhile; others see motion kind 0x27 (not named yet). What scene uses these steps is not worked out yet. File 2's
   twin is in motion_bind_and_door_walk.c.
   Pieces (act[2]):
     0     keep the spot and heading to walk to and start walking (Char_StepToDoorSpot)
     0xF0+ keep walking until it is there, then piece 1
     1     start the first animation (from the table D_006D57D0, by the step), blended over 10 frames
     2     play it to its end
     3     turn a quarter turn and start the second animation at once
     4, 5  play it to its end twice
     0xFF  go on to step 0xCD
   In: o, the character. Out: nothing.
   Name: worked out from what it does (the name is an early guess: it walks to a spot and turns).

   Games: File 1 only.
   Versions: Japanese. */
void align_actor_to_saved_goal(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->status |= 0x800000;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x27; /* what others see it doing: number 0x27 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x27; /* what others see it doing: number 0x27 (not named yet) */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xCE ? 1 : 2) * 8);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        o->rot[1] += (s16)(o->act[1] == 0xCE ? 0x4000 : 0xC000);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006D57D0 + (o->act[1] == 0xCE ? 3 : 4) * 8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 4:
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
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Action 1, steps 0xD4 and 0xD5 (both games' step tables): the character plays two animations one after the other, then
   stands. Nothing can hit it meanwhile (noHitTimer 0xFF); others see motion kind 0x27 (not named yet). What scene uses
   these steps is not worked out yet.
   Pieces (act[2]):
     0     stop the animation's move; runs on into piece 1
     1     start the first animation (from D_006D57D0, by the step), blended over 10 frames
     2, 3  play it to its end twice
     4     start the second animation over 10 frames
     5     play it to its end
     0xFF  back to standing (action 1, step 0), blended over 20 frames
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void play_d4_d5_two_motions(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);   /* File 2 moved this bit */
    o->noHitTimer = 0xFF;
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
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xD4 ? 3 : 4) * 8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 4:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xD4 ? 7 : 8) * 8);
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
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
    }
}

/* Action 1, step 0xCB (both games): the character plays one half of a two-person animation (D_006DC2D8) while the
   character it is linked to plays the other half (D_006DC328); nothing can hit it meanwhile, and others see motion kind
   0x16 (not named yet). When its half ends it runs the trigger area's action that started it (Char_DoZoneAction). What
   the two do in the game (a carry, a lift) is not worked out yet.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void play_paired_related_actor_motion(DrawObjFull *o) {
    DrawObjFull *r = Char_GetLinked(o);

    o->moveFlags |= 0x18; /* for this frame: it moves as far as its animation does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x4000;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    o->status |= VER(0x80000, 0x8000000);
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x16; /* what others see it doing: number 0x16 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
    case 1:
        o->act[2]++; /* on to the next piece */
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC2D8);
        Char_StartMotionRef(r, 0.0f, 10.0f, D_006DC328);
        break;
    case 2:
        Actor_AdvanceMotionTracks(r, 1.0f); /* move the animation on by one frame */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->status &= ~VER(0x80000, 0x8000000);
            Char_DoZoneAction(o, 0);
        }
        break;
    }
}

/* Starts animation motion of animation set ms on one layer of a character or monster, from frame start, blending in
   over blend animation frames (halved at 30 a second, as the animation steps twice as far; a blend below 0 blends the
   other way). On layer 0 it also sets up the animation's move for this frame. It notes the animation's length and loop
   point in the layer.
   In: o, the character; ms, its animation set; motion, the animation; layer; start, the first frame; blend. Out: 1 when
   there is no such animation (with set kind 1, an empty layer 2 is also cleared), else 0.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the layer's address and the table read are written
   as sums of byte addresses, and the set's kind is tested with a switch, to keep the original's order.

   Games: Both games.
   Versions: Japanese. */
s32 Actor_StartMotionTrack(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start,
        f32 blend) {
    ActorMotionTrack *l = (ActorMotionTrack *)((s32)o + ((u32)layer << 5) + 0x1E4);
    ModelMotion *a = *(ModelMotion **)o->model;
    f32 speed;
    f32 scale;
    u32 id;

    if (motion & 0x4000) {
        return 1;
    }
    if (motion >= 2000) {
        return 1;
    }
    switch (ms->kind) {
    case 0:
    case 2:
        id = ms->ids[(layer - ms->first) + (motion / 100 * 200 + motion % 100 * ms->nlayers)];
        break;
    case 1:
#ifdef VERSION_F2
        id = ms->ids[(*(u16 *)((u8 *)ms + 0xFA4 + (motion & 0x7FFF) * 2) & 0x7FFF) + layer];
#else
        id = ms->ids[*(u16 *)((u8 *)ms + 0xFA4 + (motion & 0x7FFF) * 2) + layer];
#endif
        if (id == 0 && layer == 2) {
            find_and_clear_animation_track_links(a->anim, layer);
            memset(l, 0, sizeof(ActorMotionTrack));
            return 1;
        }
        break;
    }
    if (id == 0) {
        return 1;
    }
    l->motion = motion;
    l->start = start;
    if (gOptions.halfRate) {
        speed = 2.0f;
    } else {
        speed = 1.0f;
    }
    blend /= speed;
    l->blendFrames = blend;
    l->flags &= ~8;
    l->flags &= ~0x10;
    if (blend != 0.0f) {
        if (blend < 0.0f) {
            l->flags |= 0x10;
            blend = flAbs(blend);
            l->blendFrames = blend;
        }
        l->flags |= 8;
        l->blendStep = 1.0f / (1.0f + blend);
        l->blendPos = 0.0f;
        Char_CopyMotionTrackBones(o, layer);
        if (layer == 0) {
            *(Vec3f *)&R(o)[6] = *(Vec3f *)&R(o)[0];
        }
    }
    id = (u16)id;
    flSetMotionEx(a->anim, id, layer);
    Anim_PoseLayer(a->anim, start, layer);
    if (layer == 0) {
        if (start < speed) {
            R(o)[9] = 0.0f;
            R(o)[10] = 0.0f;
            R(o)[11] = 0.0f;
            consume_model_root_translation_delta(o, a);
        } else {
            switch (o->type) {
            case ACTOR_TYPE_PLAYER:
            case ACTOR_TYPE_NPC:
                scale = o->motionSpeed;
                break;
            default:
                scale = 1.0f;
            }
            flCalcTransVelocity(start - speed * scale, start, R(o), a->root);
            *(Vec3f *)&R(o)[9] = a->root->delta;
            a->root->delta.x = 0.0f;
            a->root->delta.y = 0.0f;
            a->root->delta.z = 0.0f;
        }
        *(Vec3f *)&R(o)[3] = *(Vec3f *)&R(o)[0];
    }
    blend_actor_motion_track(o, layer);
    l->unk4 = flGetMotionSetTime(id);
    l->unkC = flGetMotionSetLoopInfo(id, &l->unk8);
    if (l->unk8 < 0.0f) {
        l->unk8 = 0.0f;
    }
    if ((s32)l->unk4 % 2 != 0) {
        l->unk4 -= 1.0f;
    }
#ifndef VERSION_F2
    if (l->unkC % 2 != 0) {
        l->unkC -= 1.0f;
    }
#endif
    return 0;
}

/* Starts animation motion on every layer of a character's animation set, from frame start, blended over blend animation
   frames, and notes it in each layer. Used when a whole-body animation starts (a scripted animation, a monster's set
   motion).
   In: o, the character; ms, its animation set; motion; start; blend. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Actor_StartMotionOnAllTracks(DrawObjFull *o, MotionSet *ms, s32 motion,
        f32 start, f32 blend) {
    u32 i;

    for (i = 0; i < ms->nlayers; i++) {
        Actor_StartMotionTrack(o, ms, motion, i, start, blend);
        ((ActorMotionTrack *)((u8 *)o + i * 0x20 + 0x1E4))->motion = motion;
    }
}

/* Moves one animation layer on by speed animation frames (backwards when below 0). A layer held still (flag 0x10)
   answers 0 at once. It marks the layer when it reaches an end (flag 0x40) and when it went round (flag 0x20).
   In: l, the layer; speed. Out: 0 inside the animation; 1 at its end; 2 when a looping animation went round to its loop
   point; 3 for an empty animation.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 Actor_AdvanceTrackFrame(ActorMotionTrack *l, f32 speed) {
    f32 over;

    l->flags &= ~0x60;
    if (l->flags & 0x10) {
        return 0;
    }
    if (l->unk4 == 0.0f) {
        l->flags |= 0x40;
        if (l->unkC) {
            l->flags |= 0x20;
        }
        return 3;
    }
    if (!(speed < 0.0f)) {
        l->start += speed;
        over = l->start - l->unk4;
        if (!(over <= 0.0f)) {
            if (l->unkC) {
                l->start = l->unk8 + over;
                if (!(l->start <= l->unk4)) {
                    l->start = l->unk4;
                }
                l->flags |= 0x20;
                return 2;
            }
            l->start = l->unk4;
            l->flags |= 0x40;
            return 1;
        }
        if (over == 0.0f) {
            l->flags |= 0x40;
            return 1;
        }
        if (l->start + speed > l->unk4) {
            l->flags |= 0x40;
            return 1;
        }
    } else {
        l->start += speed;
        if (l->start == 0.0f) {
            l->start = l->unk4;
            l->flags |= 0x40;
            if (l->unkC) {
                l->flags |= 0x20;
            }
            return 1;
        }
        if (l->start < 0.0f) {
            over = l->start;
            l->start = l->unk4 + over;
            l->flags |= 0x40;
            if (l->unkC) {
                l->flags |= 0x20;
            }
            return 2;
        }
    }
    return 0;
}

/* Moves one of a character's animation layers on by speed (doubled at 30 a second) and sets the model's pose for it. On
   layer 0 it also takes the animation's move for this frame (how far the animation walks the character) into rootMove,
   also when a looping animation goes round. The step code uses it through Actor_AdvanceMotionTracks; the player sees
   the character animate.
   In: o, the character; layer; speed. Out: Actor_AdvanceTrackFrame's answer.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 advance_track_and_extract_motion(DrawObjFull *o, u16 layer, f32 speed) {
    ModelMotion **m;
    ActorMotionTrack *l;
    f32 prev;
    Vec3f tmp;
    s32 r;

    l = &((struct {
             u8 pad[484];
             ActorMotionTrack l[4];
         } *)o)
             ->l[layer];
    m = (ModelMotion **)o->model;

    if (gOptions.halfRate) {
        speed *= 2.0f;
    }
    prev = l->start;
    r = Actor_AdvanceTrackFrame(l, speed);
    if (r >= 2 && layer == 0) {
        if (l->start != 0.0f) {
            Anim_PoseLayer((*m)->anim, l->start, layer);
            flCalcTransVelocity(prev, l->unk4, &tmp.x, (*m)->root);
            flCalcTransVelocity(l->unk8, l->start, R(o), (*m)->root);
            R(o)[0] += tmp.x;
            R(o)[1] += Value(tmp.y);
            R(o)[2] += Value(tmp.z);
            *(Vec3f *)&R(o)[9] = (*m)->root->delta;
            (*m)->root->delta.x = 0.0f;
            (*m)->root->delta.y = 0.0f;
            (*m)->root->delta.z = 0.0f;
            blend_actor_motion_track(o, layer);
            return r;
        }
        R(o)[9] = 0.0f;
        R(o)[10] = 0.0f;
        R(o)[11] = 0.0f;
    }
    Anim_PoseLayer((*m)->anim, l->start, layer);
    if (layer == 0) {
        consume_model_root_translation_delta(o, *m);
    }
    blend_actor_motion_track(o, layer);
    return r;
}

/* Moves all of a character's or monster's animations on one frame; almost every step calls it ("move the animation on
   by one frame"). First it runs the animation's timed events (sounds, hits: Actor_RunMotionEvents), then moves every
   layer not held still, layer 0 last. For a player it also notes whether the main animation has passed its marked frame
   (motionPassed 0x80) and, for this machine's player, whether any of the move, action, aim or use-item buttons is held
   (0x40).
   In: o, the character; speed, animation frames a 60th of a second (1 normal). Out: layer 0's answer (0 playing, 1 at
   its end, 2 gone round), or -1 when layer 0 is held still.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed) {
    s8 i;
    s8 r;

    Actor_RunMotionEvents(o, speed);
    for (i = 1; i < (u8)o->layerCount; i++) {
        if (!(((u8 *)o)[0x1FE + i * 0x20] & 1)) {
            advance_track_and_extract_motion(o, i, speed);
        }
    }
    if (((u8 *)o)[0x1FE] & 1) {
        r = -1;
    } else {
        r = advance_track_and_extract_motion(o, 0, speed);
    }
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (o->motionMark != 0) {
            o->motionPassed = (o->motionTracks[0].frame >= (f32)(u32)o->motionMark) ? 0x80 : 0;
            if (o->kind == gGame.playerNo) {
                o->motionPassed |= (u8)(((s32)o->ctrl.cur & 0xF3F) ? 0x40 : 0);
            }
        } else {
            o->motionPassed = 0;
        }
    }
    return r;
}

/* Moves one layer's blend on a frame: mixes the new animation in over the old by a smooth curve, and on layer 0 also
   mixes the place the animation puts the character. When the blend is done its marks are cleared.
   In: o, the character; layer. Out: the blend frames left (0 when it is not blending).
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the layer's address is worked out before the
   frame-count test, and the plain blend reads the two places through pointers (addresses).

   Games: Both games.
   Versions: Japanese. */
u8 blend_actor_motion_track(DrawObjFull *o, u16 layer) {
    void **m;
    ActorMotionTrack *l;
    f32 w;
    f32 inv;

    if (!(((ActorMotionTrack *)&o->motionTracks[0].frame)[layer].flags & 8)) {
        return 0;
    }
    m = (void **)o->model;
    l = &((ObjLayers *)o)->l[layer];
    if (((ObjLayers *)o)->l[layer].blendFrames == 0) {
        return 0;
    }
    l->blendPos += l->blendStep;
    w = plFCVFcurveInterpolateHermite(l->blendPos, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    inv = 1.0 - w;
    if (*(void **)m[1] != NULL) {
        flBlendMotionEx(((ModelMotion *)m[0])->anim, *(void **)m[1], layer, w, inv);
    }
    if (!(l->flags & 2) && layer == 0) {
        if (l->flags & 0x10) {
            R(o)[0] = R(o)[3] * l->blendPos + R(o)[6] * (1.0f - l->blendPos);
            R(o)[1] = R(o)[4] * l->blendPos + R(o)[7] * (1.0f - l->blendPos);
            R(o)[2] = R(o)[5] * l->blendPos + R(o)[8] * (1.0f - l->blendPos);
        } else {
            f32 *cur = R(o);
            f32 *saved = cur + 6;

            cur[0] = cur[0] * l->blendPos + saved[0] * (1.0f - l->blendPos);
            cur[1] = cur[1] * l->blendPos + saved[1] * (1.0f - l->blendPos);
            cur[2] = cur[2] * l->blendPos + saved[2] * (1.0f - l->blendPos);
        }
    }
    l->blendFrames--;
    if (l->blendFrames == 0) {
        l->flags &= ~8;
        l->flags &= ~0x10;
        l->flags &= ~2;
    }
    return l->blendFrames;
}

/* Takes how far the animation moved the character since last frame (the model's root move, less what was already taken,
   kept at 0x508) into the character's move for this frame (rootMove, 0x4E4), and clears the model's count. The walk
   code then moves the character by it.
   In: o, the character; a, its model's animation. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void consume_model_root_translation_delta(DrawObjFull *o, ModelMotion *a) {
    R(o)[0] = a->root->delta.x - R(o)[9];
    R(o)[1] = a->root->delta.y - R(o)[10];
    R(o)[2] = a->root->delta.z - R(o)[11];
    *(Vec3f *)&R(o)[9] = a->root->delta;
    a->root->delta.x = 0.0f;
    a->root->delta.y = 0.0f;
    a->root->delta.z = 0.0f;
}

/* Turns one part of a character's or monster's model (part k: a head, a body) by three angles r (x, y, z; 0x10000 a
   full turn), into that part's own place-and-turn table. Knock-backs, pushes and an alpha hunter's aim use it; the
   player sees that part of the body turn.
   In: o, the character; k, the part; r, the three angles. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Model_SetPartRotation(DrawObjFull *o, u8 k, s16 *r) {
    u8 *m = (u8 *)o->model;

    Mtx_RotAngles(r[0], r[1], r[2], (f32 *)(((u8 **)(m + 0x820))[k] + 0x40));
}

/* Takes off every animation layer's "start over" mark (on both copies of the layers, at 0x1F0 and 0x370), so the next
   animation change blends from where the animation is. Many monsters' steps call it.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Actor_ClearTrackRestartMarks(Actor *o) {
    u32 i;

    for (i = 0; i < (u8)o->layerCount; i++) {
        ((u8 *)o)[0x1F0 + i * 0x20] = 0;
        ((u8 *)o)[0x370 + i * 0x20] = 0;
    }
}

/* Puts a "start over" mark on every animation layer (on both copies, at 0x1F0 and 0x370), so each layer begins its next
   animation from the start. Most steps call it right after starting an animation ("mark every animation layer to start
   over").
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Actor_SetTrackRestartMarks(DrawObjFull *o) {
    u32 i;

    for (i = 0; i < (u8)o->layerCount; i++) {
        ((u8 *)o)[0x1F0 + i * 0x20] = 1;
        ((u8 *)o)[0x370 + i * 0x20] = 1;
    }
}

/* Puts two marks (2 and 0x80) on the main animation layer's flags (0x1F1); what they do is not known yet. Many steps
   call it just before they start an animation.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void or_primary_motion_track_flags_82(DrawObjFull *o) {
    ((s8 *)o)[0x1F1] |= 0x82;
}

/* Starts animation ms on layer 0 of an animation at frame start and fills the layer: its frame, the animation's length,
   its loop point (not below 0) and whether it loops. Actor_StartRequestedMotion uses it.
   In: anim, the model's animation; l, the layer; ms, the animation; start, the first frame. Out: nothing.
   Name: worked out from what it does (the name is an early guess).

   Games: Both games.
   Versions: Japanese. */
void initialize_scalar_frame_record_bind(void *anim, ActorMotionTrack *l, s32 ms, f32 start) {
    l->start = start;
    flSetMotionEx(anim, ms, 0);
    Anim_PoseLayer(anim, l->start, 0);
    l->unk4 = flGetMotionSetTime(ms);
    l->unkC = flGetMotionSetLoopInfo(ms, &l->unk8);
    if (l->unk8 < 0.0f) {
        l->unk8 = 0.0f;
    }
}

/* Moves a character's main animation (layer 0) on by speed (doubled at 30 a second), poses the whole model, and takes
   the animation's move for this frame, also when a looping animation goes round. File 1's
   advance_motion_with_temp_track_ids uses it.
   In: o, the character; speed. Out: Actor_AdvanceTrackFrame's answer.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 Actor_AdvanceMainMotion(DrawObjFull *o, f32 speed) {
    ModelMotion **m = (ModelMotion **)o->model;
    ActorMotionTrack *l = (ActorMotionTrack *)&o->motionTracks[0].frame;
    f32 prev;
    Vec3f tmp;
    s8 r;

    if (gOptions.halfRate) {
        speed *= 2.0f;
    }
    prev = l->start;
    r = Actor_AdvanceTrackFrame(l, speed);
    if (r >= 2) {
        if (l->start != 0.0f) {
            sample_whole_node_tree_tail_adapter((*m)->anim, l->start);
            flCalcTransVelocity(prev, l->unk4, &tmp.x, (*m)->root);
            flCalcTransVelocity(l->unk8, l->start, R(o), (*m)->root);
            R(o)[0] += tmp.x;
            R(o)[1] += Value(tmp.y);
            R(o)[2] += Value(tmp.z);
            *(Vec3f *)&R(o)[9] = (*m)->root->delta;
            (*m)->root->delta.x = 0.0f;
            (*m)->root->delta.y = 0.0f;
            (*m)->root->delta.z = 0.0f;
            return r;
        }
        R(o)[9] = 0.0f;
        R(o)[10] = 0.0f;
        R(o)[11] = 0.0f;
    }
    sample_whole_node_tree_tail_adapter((*m)->anim, l->start);
    consume_model_root_translation_delta(o, *m);
    return r;
}

/* Mixes one layer of a character's main animation with its second animation (some characters play two at once, as when
   turning while walking): w of the first and inv of the second (inv is 1 - w). With no second animation it does
   nothing.
   In: o, the character; layer; w, inv: how much of each. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Actor_BlendTracks(DrawObjFull *o, u16 layer, f32 w, f32 inv) {
    void **m = (void **)o->model;

    if (*(void **)m[1] != NULL) {
        flBlendMotionEx(((ModelMotion *)m[0])->anim, *(void **)m[1], layer, w, inv);
    }
}

/* Moves one layer of a character's first (which 0) or second animation on by speed (doubled at 30 a second) and poses
   the model for it. Characters that blend two animations (a walk and a turn, the lickers) use it.
   In: o, the character; layer; speed; which, 0 the first animation or 1 the second. Out: Actor_AdvanceTrackFrame's
   answer, or -1 when there is no such animation.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 Actor_AdvanceTrackAndEvaluate(DrawObjFull *o, u16 layer, f32 speed, s32 which) {
    void **m = (void **)o->model;
    s32 first = (which != 0) ^ 1;
    void *anim;
    s8 r;
    ActorMotionTrack *l;

    if (first) {
        anim = ((ModelMotion *)m[0])->anim;
    } else {
        anim = *(void **)m[1];
    }
    if (first) {
        l = (ActorMotionTrack *)((u8 *)o + (layer << 5) + 0x1E4);
    } else {
        l = (ActorMotionTrack *)((u8 *)o + (layer << 5) + 0x364);
    }
    if (anim == NULL) {
        return -1;
    }
    if (gOptions.halfRate) {
        speed *= 2.0f;
    }
    r = Actor_AdvanceTrackFrame(l, speed);
    Anim_PoseLayer(anim, l->start, layer);
    return r;
}

/* Looks up the first animation entry that is not 0 for x in the character's own animation table (at 0x518), for the
   hurt and edge steps: File 1 through lookup_first_nonzero_motion_entry, File 2 through
   MotionSet_FindMotion.
   In: o, the character; x, the entry asked for. Out: the animation found.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_LookUpMotionVariantEntry(DrawObjFull *o, s32 x) {
#ifdef VERSION_F2
    return MotionSet_FindMotion(o, FIELD(o, s32, 0x518), x);
#else
    return lookup_first_nonzero_motion_entry(o, FIELD(o, s32, 0x518), x);
#endif
}

/* Places a thing by six animation curves at a time (where it is along x, y and z, then its three turns), at the given
   time, into its place-and-turn table (matrix). Char_StepShotEnd uses it as a shot ends (what it moves is not worked
   out yet).
   In: owner, the thing; curves, the six curves; time, the frame. Out: 1 once a curve has run out of keys, else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
u8 evaluate_curve_matrix(CurveMatrixOwner *owner, CurveRef *curves, f32 time) {
    f32 v[6];
    s32 i;
    CurveRef *c;
    s32 frame;
    s32 end;

    end = 0;
    flmatInit(owner->matrix);
    frame = time;
    for (i = 0; i < 6; i++) {
        v[i] = 0.0f;
        c = &curves[i];
        if (c->keys != NULL && c->count != 0) {
            v[i] = interpolate_key_pairs_and_mark_end(c->keys, frame, c->count, &end);
        }
    }
    flmatSetXYZ33(owner->matrix, v[3], v[4], v[5]);
    flmatSetTrans(owner->matrix, v[0], v[1], v[2]);
    return end;
}

/* One of the "Outbreak" scenario's following effects in room 0x14 (Effect_StepFollowing runs it once a frame): its
   strength (unk214) rises from 0 to 75/256 over its first 600 frames (20 seconds at 30 a second), then to 128/256 over
   200 more (about 7 seconds), and stays at half; two other values follow looping curves. Stage 2 hides it and stage 3
   frees it. What it looks like is not worked out yet.
   In: p, the effect; clocks, its curve frames. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void update_ramp_follow_effect(Obj250L *p, FollowClocks *clocks) {
    FollowFxScalars *fx = (FollowFxScalars *)p;
    s16 age;
    s16 life;

    switch (p->act[0]) {
    case 0:
        Effect_InitFollowerRender(p, clocks);
        p->flags |= 0x240;
        p->timer1 = 600;
    case 1:
        life = p->timer1;
        age = p->timer0;
        if (age <= life - 1) {
            fx->unk214 = 75.0f * ((f32)age / (f32)(life - 1)) / 256.0f;
        } else if (age <= life + 200) {
            fx->unk214 = (75.0f + 53.0f * ((f32)(age - life) / 200.0f)) / 256.0f;
        } else {
            fx->unk214 = 0.5f;
        }
        if (p->timer0 < 0x4B1) {
            p->timer0++;
        }
        fx->unk21C = Key_Interpolate(D_006D5A20, clocks->frameA, 4) / 100.0f;
        clocks->frameA++;
        if (clocks->frameA >= 0x37) {
            clocks->frameA = 0;
        }
        fx->unk230 = D_00239D44 * (Key_Interpolate(D_006D5A30, clocks->frameB, 5) / 100.0f);
        clocks->frameB++;
        if (clocks->frameB >= 0xB5) {
            clocks->frameB = 0;
        }
        break;
    case 2:
        p->act[0]++;
        p->visible = 0; /* not drawn */
        break;
    case 3:
    default:
        Effect_Free(p);
        break;
    }
}

/* Another of those following effects: its see-through level rises from 32/256 to 64/256 over its first 300 frames (10
   seconds), then to full over 300 more; its height grows to full over the first 100 frames (a little over 3 seconds);
   two other values follow looping curves. Stage 2 hides it, stage 3 frees it.
   In: p, the effect; clocksIn, its curve frames. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Eff_StepFollowCurveSix(Obj250L *p, void *clocksIn) {
    FollowFxScalars *fx = (FollowFxScalars *)p;
    FollowClocks *clocks = (FollowClocks *)clocksIn;
    s16 age;
    s16 life;

    switch (p->act[0]) {
    case 0:
        Effect_InitFollowerRender(p, clocks);
        p->flags |= 0x240;
        p->timer1 = 300;
    case 1:
        life = p->timer1;
        age = p->timer0;
        if (age <= life - 1) {
            fx->unk214 = (32.0f + 32.0f * ((f32)age / (f32)(life - 1))) / 256.0f;
        } else if (age <= life * 2) {
            fx->unk214 = (64.0f + 191.0f * ((f32)(age - life) / (f32)life)) / 256.0f;
        } else {
            fx->unk214 = 1.0f;
        }
        life = p->timer1;
        age = p->timer0;
        if (age <= life / 3) {
            ((FollowFxScaleY *)p)->scaleY = D_00239D80 + D_00239CF0 * ((f32)age / ((f32)life / 3.0f));
        } else {
            ((FollowFxScaleY *)p)->scaleY = 1.0f;
        }
        if (p->timer0 < 1201) {
            p->timer0++;
        }
        fx->unk21C = Key_Interpolate(D_006D5A50, clocks->frameA, 4) / 100.0f;
        clocks->frameA++;
        if (clocks->frameA >= 55) {
            clocks->frameA = 0;
        }
        fx->unk230 = D_00239D44 * (Key_Interpolate(D_006D5A60, clocks->frameB, 5) / 100.0f);
        clocks->frameB++;
        if (clocks->frameB >= 181) {
            clocks->frameB = 0;
        }
        break;
    case 2:
        p->act[0]++;
        p->visible = 0; /* not drawn */
        break;
    case 3:
    default:
        Effect_Free(p);
        break;
    }
}

/* Another of those following effects: its see-through level rises from 0 to 64/256 over its first 400 frames (13
   seconds), then to full over 400 more; its height grows to one and a half times over the first 400 frames; two other
   values follow looping curves. Stage 2 hides it, stage 3 frees it.
   In: p, the effect; clocksIn, its curve frames. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Eff_StepFollowCurveSeven(Obj250L *p, void *clocksIn) {
    FollowFxScalars *fx = (FollowFxScalars *)p;
    FollowClocks *clocks = (FollowClocks *)clocksIn;
    s16 age;
    s16 life;

    switch (p->act[0]) {
    case 0:
        Effect_InitFollowerRender(p, clocks);
        p->flags |= 0x240;
        p->timer1 = 400;
    case 1:
        life = p->timer1;
        age = p->timer0;
        if (age <= life - 1) {
            fx->unk214 = 64.0f * ((f32)age / (f32)(life - 1)) / 256.0f;
        } else if (age <= life * 2) {
            fx->unk214 = (64.0f + 191.0f * ((f32)(age - life) / (f32)life)) / 256.0f;
        } else {
            fx->unk214 = 1.0f;
        }
        life = p->timer1;
        age = p->timer0;
        if (age <= life) {
            ((FollowFxScaleY *)p)->scaleY = kTinyX + 1.5f * ((f32)age / (f32)life);
        } else {
            ((FollowFxScaleY *)p)->scaleY = 1.5f;
        }
        if (p->timer0 < 1201) {
            p->timer0++;
        }
        fx->unk21C = Key_Interpolate(D_0023A800, clocks->frameA, 2) / 100.0f;
        clocks->frameA++;
        if (clocks->frameA >= 40) {
            clocks->frameA = 0;
        }
        fx->unk230 = D_00239D44 * (Key_Interpolate(D_006D5A80, clocks->frameB, 5) / 100.0f);
        clocks->frameB++;
        if (clocks->frameB >= 181) {
            clocks->frameB = 0;
        }
        break;
    case 2:
        p->act[0]++;
        p->visible = 0; /* not drawn */
        break;
    case 3:
    default:
        Effect_Free(p);
        break;
    }
}

/* Flips an animated picture on one picture: the picture is a sheet of small pictures in rows and columns, and the
   effect shows one at a time. After a first wait it moves to the next picture every interval frames, along the row and
   then to the next row, and starts again after the last. Following effects use it (Effect_RampAndStepSheet).
   In: owner, the effect (its picture place, u across and v down); grid, the sheet. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void advance_uv_grid(UvOwner *owner, UvGrid *grid) {
    s16 col;
    s16 row;

    if (grid->delay != 0) {
        grid->delay--;
        return;
    }
    if (grid->timer <= 0) {
        grid->timer = grid->interval;
        col = grid->col + 1;
        grid->col = col;
        if (col >= grid->cols) {
            owner->u = 0;
            grid->col = 0;
            row = grid->row + 1;
            grid->row = row;
            if (row >= grid->rows) {
                owner->v = 0.0f;
                grid->row = 0;
            } else {
                owner->v += Reciprocal(grid->rows);
            }
        } else {
            owner->u += Reciprocal(grid->cols);
        }
    }
    grid->timer--;
}

/* File 2 also keeps the map shut while gGame.unkBD is set. */
#ifdef VERSION_F2
#define PLAYERS_HELD_FROM_MAP (gGame.unkBD != 0)
#else
#define PLAYERS_HELD_FROM_MAP 0
#endif

/* Whether a player may open the map now, from the in-game screen code. Not while it is held from the map (unkBD0; File
   2 also gGame.unkBD), the map is shut (gGame.unkB9 bit 1), it is down or dying (status 0x160; File 2 0x1C0), or out of
   action 1. In action 1 only some steps allow it: standing, the door and lift steps and a few others (0, 0x1A, 0x34,
   0x4A, 0x6D, 0x74, 0x81, 0x98, 0xA3, 0xC5, 0xCD; File 2 also 0xBA).
   In: p, the player. Out: 0 no; 1 yes; 2 yes, hurt (status 0x480; File 2 0x30), and in File 2 step 0xA3 also while
   control bit 0x200 is pressed.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Player_CanOpenMap(DrawObjFull *p) {
    if (p->unkBD0 != 0 || PLAYERS_HELD_FROM_MAP) {
        return 0;
    }
    if (gGame.unkB9 & 1) {
        return 0;
    }
    if (p->status & VER(0x160, 0x1C0)) {
        return 0;
    }
    if (p->act[0] != 1) {
        return 0;
    }
    switch (p->act[1]) {
#ifdef VERSION_F2
    case 0xA3:
        /* File 2: in step 0xA3, "hurt" also while control bit 0x200 is pressed. */
        if (p->ctrl.pressed & 0x200) {
            return 2;
        }
#endif
    case 0:
    case 0x1A:
    case 0x34:
    case 0x4A:
    case 0x6D:
    case 0x74:
    case 0x81:
    case 0x98:
#ifndef VERSION_F2
    case 0xA3:
#endif
    case 0xC5:
    case 0xCD:
#ifdef VERSION_F2
    case 0xBA:
#endif
        if (p->status & VER(0x480, 0x30)) {
            return 2;
        }
        return 1;
    }
    return 0;
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* The Regis Licker's animation events: the sounds tied to frames of its main animations. Enemy_RunMotionEvents runs it
   once a frame; the player hears it move and strike.
   In: t, the Regis Licker; speed, how fast its animation plays. Out: nothing.

   How the games differ: File 2 has its own copy (player_26_f2.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void RegisLicker_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0x32, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 8, 2, speed);
        break;
    case 0xFA:
    case 0xFB:
        Enemy_PlaySoundAtFrame(0x10, t, 0xC, 0, speed);
        break;
    case 0xFC:
        Enemy_PlaySoundAtFrame(0, t, 5, 0, speed);
        break;
    case 0xFD:
        Enemy_PlaySoundAtFrame(0x28, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x44, t, 0xA, 0, speed);
        break;
    case 0xFE:
        Enemy_PlaySoundAtFrame(0xA, t, 0xA, 0, speed);
        break;
    case 0x131:
        Enemy_PlaySoundAtFrame(2, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 4, 0, speed);
        break;
    case 0x133:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(8, t, 0, 3, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 3, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 3, speed);
        Enemy_PlaySoundAtFrame(0x9E, t, 4, 0, speed);
        break;
    case 0x15E:
        Enemy_PlaySoundAtFrame(0x10, t, 0xC, 0, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(0x32, t, 0xD, 0, speed);
        break;
    case 0x160:
        Enemy_PlaySoundAtFrame(0x20, t, 0xC, 0, speed);
        break;
    }
}
#endif

/* How much an offline computer partner takes off its button-mash count this frame while a monster holds it
   (Player_MashReductionThisFrame): every 10th frame (every 5th at 30 a second, so every sixth of a second) it has its
   character's chance in per cent (D_006E6C30) to take off 10.
   In: o, the partner. Out: 10 or 0.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u8 roll_periodic_reduction(DrawObjFull *o) {
    u8 r = 0;
    s32 period = gOptionsHalfRate[0] ? 5 : 10;

    if (gGameTimeF[0] % period == 0) {
        if ((f32)(random_number(1) % 100) < D_006E6C30[o->character]) {
            r = 10;
        }
    }
    return r;
}

/* NOT USED BY FILE 2: its own is in game/player/player_30_f2.c. */
/* At the start of a struggle (Player_StepStruggle, Struggle_RunStepF2): decides whether the player may use the item in
   hand while held (status bit 0x800000). An offline computer partner gets it by chance (its character's per cent in
   D_006E6C50); everyone else always gets it.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void choose_actor_gauge_flag(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && is_session_offline() == 1 && o->isNpc != 0) {
        if ((f32)(random_number(1) % 100) < D_006E6C50[o->character]) {
            o->flags |= 0x800000;
        } else {
            o->flags &= ~0x800000;
        }
        return;
    }
    o->flags |= 0x800000;
}

/* Online: starts moving a character smoothly to the place p another machine sent (Char_ReceiveUpdate), over n frames (1
   at least); its step and turn for the move are worked out later.
   In: o, the character; p, the place; n, the frames. Out: nothing.
   Name: worked out from what it does (the d90 is where the move is kept).
   Code note: match: (kept this way to rebuild the original exactly) the place is copied as one block of three numbers.

   Games: File 1 only.
   Versions: Japanese. */
void set_actor_d90_target_xyz(DrawObjFull *o, f32 *p, u16 n) {
    o->pushTime = n ? n : 1;
    *(Vec3 *)o->pushEnd = *(Vec3 *)p;
    o->pushStep[0] = 0;
    o->pushStep[1] = 0;
    o->pushStep[2] = 0;
    o->pushTurn = 0;
}

/* One frame of a character fading in (Char_UpdateColourFade, flag 0x4000): its colour (fadeColor) rises by a step; when
   the fade's frames are spent the fade ends and the colour is full. The player sees the character appear.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_FadeColourUp(DrawObjFull *o) {
    if (--o->fadeTime != 0) {
        /* one step brighter (match: the signed add gives the original's operand order) */
        o->fadeColor = (s32)o->fadeColor + o->fadeStep;
    } else {
        o->flags &= ~0x4000;
        o->fadeColor = -1;
        o->fadeStep = 0;
    }
}

/* One frame of a character fading out (flag 0x8000): its colour falls by a step; when the fade's frames are spent the
   fade ends. The player sees the character fade away, as through a door.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_FadeColourDown(DrawObjFull *o) {
    if (--o->fadeTime != 0) {
        o->fadeColor = o->fadeColor - o->fadeStep;
    } else {
        o->flags &= ~0x8000;
        o->fadeColor = 0xFFFFFF;
        o->fadeStep = 0;
    }
}

/* Starts a character fading in: its see-through level (the top byte of fadeColor) starts at a and rises to full over b
   frames (Char_FadeColourUp runs it). Used as a character comes out of a lift or a door.
   In: o, the character; a, the start level (0 to 255); b, the frames. Out: nothing.
   Name: worked out from what it does (ce8 is where the colour is kept).

   Games: Both games.
   Versions: Japanese. */
void start_actor_ce8_highbyte_increase(DrawObjFull *o, s32 a, s32 b) {
    u8 k = a;

    o->flags |= 0x4000;
    o->fadeColor = (k << 24) | 0xFFFFFF;
    o->fadeTime = b;
    o->fadeStep = ((0xFF - k) / (u32)o->fadeTime) << 24;
}

#ifdef VERSION_F1
/* The target test of pick_related_actor: other, when it is in use and shown, no farther than *bound (measured flat)
   and passes the mode's test, becomes the pick and its distance the new bound. Mode 1 wants it in front of o, 2 also
   not down or dying, 3 also more than 20 apart in height, 4 not dead, within 30 in height and in front (and, for an o
   in
   danger, only a dying one), 5 a form 0x1B or 0x3C one below sub-step 40 and more than 20 apart in height, 6 none of
   the
   0x28942F8 states; other modes take anyone. 0 when other is not taken.
   Name: a guess from what it does, not checked.
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_TestPickTarget(DrawObjFull *o, DrawObjFull *other, f32 *bound,
    s32 mode) {
    DrawObjFull *found = NULL;
    Vec3 p;
    f32 d;

    if (other->active == 0 || other->visible == 0) {
        return 0;
    }
    *(Vec3 *)&p = *(Vec3 *)o->pos;
    p.y = other->pos[1];
    d = flvecCalcDistance(&p, other->pos);
    if (!(d <= *bound)) {
        return 0;
    }
    switch ((u8)mode) {
    case 0:
    default:
        *bound = d;
        found = other;
        break;
    case 4:
        if (other->status & 0x10000E0) {
            break;
        }
        if (other->pos[1] <= o->pos[1] + 30.0f && !(other->pos[1] < o->pos[1] - 30.0f)) {
            if (Char_IsInFrontOf(o, other, 1)) {
                *bound = d;
                found = other;
            }
            if (found != NULL && o->condition == CONDITION_DANGER && !(other->status & 0x10)) {
                found = NULL;
            }
        }
        break;
    case 2:
        if (other->status & 0x10001E0) {
            break;
        }
    case 1:
        if (Char_IsInFrontOf(o, other, 1)) {
            *bound = d;
            found = other;
        }
        break;
    case 3:
        if (!(other->status & 0x10001E0) && Char_IsInFrontOf(o, other, 1) &&
            !(flAbs(other->pos[1] - o->pos[1]) <= 20.0f)) {
            *bound = d;
            found = other;
        }
        break;
    case 5:
        if (!(other->status & 0x10001E0) &&
            (other->motionKind == 0x1B || other->motionKind == 0x3C) && other->act[2] < 0x28 &&
            Char_IsInFrontOf(o, other, 1) && !(flAbs(other->pos[1] - o->pos[1]) <= 20.0f)) {
            *bound = d;
            found = other;
        }
        break;
    case 6:
        if (!(other->status & 0x28942F8) && Char_IsInFrontOf(o, other, 1)) {
            *bound = d;
            found = other;
        }
        break;
    }
    return (s32)found;
}
#endif

/* Asks Char_TestPickTarget (not named yet; bound is the reach) about each
   other player in turn, and gives the last answer that was not 0. Nothing names this function in the C yet.
   In: o, the character; mode, passed on; bound, the reach. Out: the last answer that was not 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 pick_related_actor_in_slots(DrawObjFull *o, s32 mode, f32 bound) {
    s32 found = 0;
    u32 i;
    s32 r;

    for (i = 0; i < gCharacterCount; i++) {
        if (o->kind != gPlayers[i].kind) {
            r = Char_TestPickTarget(o, &gPlayers[i], &bound, mode);
            if (r != 0) {
                found = r;
            }
        }
    }
    return found;
}

/* The same as pick_related_actor_in_slots over every other player and then every NPC. Char_PickPlayerToHelp uses it to
   pick a player in danger this character can help.
   In: o, the character; mode, passed on; bound, the reach. Out: the last answer that was not 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 pick_related_actor(DrawObjFull *o, s32 mode, f32 bound) {
    s32 found = 0;
    u32 i;
    DrawObjFull *p;
    s32 r;

    for (i = 0; i < gCharacterCount; i++) {
        if (o->kind != gPlayers[i].kind) {
            r = Char_TestPickTarget(o, &gPlayers[i], &bound, mode);
            if (r != 0) {
                found = r;
            }
        }
    }
    for (p = gNpcList; p != NULL; p = p->next) {
        r = Char_TestPickTarget(o, p, &bound, mode);
        if (r != 0) {
            found = r;
        }
    }
    return found;
}

/* Whether a character faces the wall it touched: its heading is within limit (0x10000 a full turn) of straight into the
   wall (opposite the wall's outward side); a limit of 0 always passes. A partner's walk uses it to see whether it may
   open or push what is in front of it (test_near_selected_waypoint_collision).
   In: o, the character; limit. Out: 1 or 0.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 check_yaw_opposite_heading(DrawObjFull *o, s32 limit) {
    f32 zero[3];
    s16 heading;

    zero[0] = 0.0f;
    zero[1] = 0.0f;
    zero[2] = 0.0f;
    heading = Geom_HeadingTo(zero, o->probeNormal);
    if ((s16)limit != 0) {
        if (!(flAbs((s16)(o->rot[1] - ((s16)heading + 0x8000))) <= limit)) {
            return 0;
        }
    }
    return 1;
}

/* Kills this machine's player (the first one offline) for a room script (Script_ForcePlayerDead, Scr_Message,
   Script_Update) or as a room starts (Player_RoomStartOwn). The player sees their character die. It marks our character
   out (gGameOwnCharOut), closes the status screen, notes event 0x26 in the play record, takes the health to 0, marks it
   dead (status bits 0x40000000, 0x120, 0x1000), drops what it holds, starts dying (action 4, step 7; others see
   "dying", 0xA0) and sends that to the other machines. With restore 1 it then puts back the health, status, action and
   what others see, so only the other machines see the death.
   In: restore, 1 to put it all back. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_ForceDead(s32 restore) {
    DrawObjFull *p;
    s32 status;
    s16 health;
    u8 unk54F;
    u8 act0;
    u8 act1;
    u8 act2;
    u8 act3;

    if (is_session_offline() == 1) {
        p = gPlayers;
    } else {
        p = &gPlayers[gGamePlayerNo[0]];
    }
    gGameOwnCharOut[0] = 1;
    ItemMenu_CloseStatus();
    Log_EventRecordWithValues(0x26, 0, 0);
    if (restore == 1) {
        health = p->hp;
        status = p->status;
        act0 = p->act[0];
        act1 = p->act[1];
        act2 = p->act[2];
        act3 = p->act[3];
        unk54F = p->motionKind;
    }
    p->status |= 0x40000000;
    p->hp = 0; /* no health left */
    p->status |= 0x120;
    p->itemEvents = 0;
    Char_DropHeldItems(p, 0); /* drop what it holds */
    p->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
    p->act[0] = 4;
    p->act[1] = 7;
    p->act[2] = 0;
    p->act[3] = 0;
    Char_SaveStart(p); /* remember where it stands as this begins */
    p->status |= 0x1000;
    Char_SendOwnUpdate(p, 1);
    if (p->itemEvents != 0) {
        Char_SendOwnUpdate(p, 7);
        p->itemEvents = 0;
    }
    if (restore == 1) {
        p->hp = health;
        p->status = status;
        p->act[0] = act0;
        p->act[1] = act1;
        p->act[2] = act2;
        p->act[3] = act3;
        p->motionKind = unk54F;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_30_f2.c. */
/* The virus count that is percent of what the character can take, plus 5 (so the gauge passes the level, not just
   reaches it). The virus gauge code uses it to set levels.
   In: o, the character; percent, 0 to 100. Out: the count.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 actor_gauge_threshold(DrawObjFull *o, f32 percent) {
    return (u32)(percent / 100.0f * (f32)gVirusMax[o->character]) + 5;
}

/* Starts a computer partner on the step of action 1 that fits how it comes into a room (Partner_EnterOrLeaveRoom): the
   way it was moving (request, a motion kind) picks it. On floor kind 4 it always takes step 0x74.
     0x2D-0x2F  step 0x74
     0x1A       step 0x34 (riding a lift)
     0x21-0x24  step 0x4A (after a door spot)
     0x27       step 0xCD
     0x31       step 0x81
     any other  step 0 (standing)
   What steps 0x74, 0x4A, 0xCD and 0x81 show is not worked out yet.
   In: o, the partner; request, the way it was moving. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void start_action_one_for_request(DrawObjFull *o, s32 request) {
    u8 floorKind;
    u8 kind;

    kind = request;
    Coll_GetFloorHeight(o->pos, &floorKind, 0xFF);
    switch (floorKind) {
    case 4:
        kind = 0x2D;
        break;
    }
    switch (kind) {
    case 0x2D:
    case 0x2E:
    case 0x2F:
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    case 0x1A:
        o->act[0] = 1;
        o->act[1] = 0x34;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    case 0x27:
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    case 0x31:
        o->act[0] = 1;
        o->act[1] = 0x81;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    default:
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Whether others see the character doing motion kind 0x21 to 0x24 (the door-spot steps and the ones beside them). The
   Neptune shark's target checks use it.
   In: o, the character. Out: 1 or 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_IsMotionKind21To24(DrawObjFull *o) {
    switch (o->motionKind) {
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
        return 1;
    }
    return 0;
}

/* A character uses an item on another (as handing a herb to a friend), when the help code asks
   (run_single_reference_request_6694c0). It starts action 1, step 0x21 (others see motion kind 0x12), turns toward the
   other over 10 frames at 60 a second (5 at 30, a sixth of a second), and the item works on them (Item_UseOnCharacter);
   an item used up is taken out of its hands.
   In: o, the character; p, the other; slot, the item's place in the room's items. Out: 1 when it cannot now (no item,
   or item use blocked), else 0.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_UseItemOnCharacter(DrawObjFull *o, DrawObjFull *p,
                                                                              s32 slot) {
    u16 ang[4];
    s8 r;

    if (gRoomItems[(u8)slot].active == 0) {
        return 1;
    }
    if (Char_ItemActionBlocked(o, 9) != 0) {
        return 1;
    }
    o->motionKind = 0x12; /* what others see it doing: number 0x12 (not named yet) */
    o->act[0] = 1;
    o->act[1] = 0x21;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    get_angles_between_characters(o, p, (s16 *)ang);
    o->timer0 = gOptions.halfRate ? 5 : 10;
    *(s16 *)o->unkC4E = (s16)(ang[1] - (u16)o->rot[1]) / o->timer0;
    r = Item_UseOnCharacter(slot, p);
    switch (r) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        Char_LetGoOfItem(o, slot);
        Char_TidyItems(o);
        break;
    case 3:
        break;
    }
    return 0;
}

/* A computer partner starts helping a player near it: it picks a player in danger it can help (Char_PickPlayerToHelp)
   and starts the joint action with them (Char_StartJointAction), then clears its door, pick-up and action requests.
   maintain_reference_interaction calls it.
   In: o, the partner. Out: 0 when it started, 1 when no one was found.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_StartRequestWithNearbyActor(DrawObjFull *o) {
    s32 a = Char_PickPlayerToHelp(o);

    if (a == 0) {
        return 1;
    }
    Char_StartJointAction(o, a);
    o->doorPending = 0;
    o->pickUpAsked = 0;
    o->actionAsked = 0;
    return 0;
}

/* Puts a character at pos, now and as last frame's place, and stops the animation's move; a computer partner (byte
   0xFF0) also gets its goal and action reset. The room jobs use it to put a player back at a spot (walking out of a
   room, coming back from a trigger area).
   In: o, the character; pos, the place. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void set_actor_xyz_and_clear_delta(DrawObjFull *o, Vec3 *pos) {
    *(Vec3 *)o->pos = *pos;
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    /* The animation must not move it this frame. */
    o->rootMove[0] = 0;
    o->rootMove[1] = 0;
    o->rootMove[2] = 0;
    if (o->type == ACTOR_TYPE_PLAYER && FIELD(o, u8, CHR(0xFF0)) != 0) {
        Partner_SetGoal(o, 0);
        Partner_SetAction(o, 0);
    }
}

/* File 1, action 1, step 0x2B: the character goes out through a door. Nothing can hit it meanwhile. The player sees it
   walk to the door, play the go-through animation (motion 0x2053) and fade out.
   Pieces (act[2]):
     0     others see motion kind 0xB; a player at a door tells the other machines it has left its room; it keeps the
           door spot and heading and starts walking there
     0xF0+ keep walking until it is there, then piece 2
     2     start motion 0x2053
     3     at animation frame 500 a player stops (Char_SetStopStatus); when it ends the character fades out over half a
           second (15 frames at 30 a second)
     4     an NPC goes back to standing; a player, once its fade is done, takes its partner through the door
           (Npc_TakePartnerThroughDoor)
   In: o, the character. Out: nothing.

   Games: File 1 only.
   Versions: Japanese. */
void func_0063F5D0(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x10000;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xB; /* what others see it doing: number 0xB (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (o->atDoor != 0 && o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind); /* tell the other players' machines it has left its room */
        }
        o->status |= 0x10000;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 2;
        }
        break;
    case 2:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB; /* what others see it doing: number 0xB (not named yet) */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        Char_StartMotion(o, 0x2053, 0.0f, 0.0f);
        break;
    case 3:
        if (Motion_PassesFrame(o, 0, 500.0f, o->motionSpeed) && o->type == ACTOR_TYPE_PLAYER) {
            Char_SetStopStatus(o);
        }
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++; /* on to the next piece */
            Char_StartColorFade(o, 0xFF, gOptions.halfRate ? 0xF : 0x1E);
        }
        break;
    case 4:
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

/* Action 1, steps 0x44 and 0x5B (both games): the character goes through a door from where it stands. Nothing can hit
   it meanwhile. The player sees it play animation 0x205D (step 0x44) or 0x205E, blended over 6 frames, then fade out.
   Pieces (act[2]):
     0  others see motion kind 0x1A (door or lift); a player at a door tells the other machines it has left its room;
        runs on into piece 1
     1  its time from the door type's row (D_006E78FC, halved at 30 a second), and start the animation
     2  when the time runs out a player stops (Char_SetStopStatus) and it fades out over half a second
     3  an NPC goes to step 0x34 (riding the lift); a player, once its fade is done, takes its partner through
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_GoThroughDoor(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x10000;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* What others see it doing: 0x1A, "going through a door or a lift, or dropping to another place". */
        o->motionKind = 0x1A;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[2]++; /* on to the next piece */
        if (o->atDoor != 0 && o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind); /* tell the other players' machines it has left its room */
        }
        o->status |= VER(0x10000, 0x2000000);
    case 1:
        o->act[2]++; /* on to the next piece */
        o->timer0 = D_006E78FC[o->doorAction * 4];
        o->timer0 = o->timer0 / (s16)(gOptions.halfRate ? 2 : 1);
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        if (o->act[1] == 0x44) {
            if (o->motion != 0x205D) {
                Char_StartMotion(o, 0x205D, 0.0f, 6.0f);
            }
        } else if (o->motion != 0x205E) {
            Char_StartMotion(o, 0x205E, 0.0f, 6.0f);
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        if (o->timer0 != 0) {
            if (--o->timer0 == 0) {
                if (o->type == ACTOR_TYPE_PLAYER) {
                    Char_SetStopStatus(o);
                }
                o->act[2]++; /* on to the next piece */
                Char_StartColorFade(o, 0xFF, gOptions.halfRate ? 0xF : 0x1E);
            }
        }
        break;
    case 3:
        if (o->type == ACTOR_TYPE_NPC) {
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        } else if (o->fadeTime == 0) {
            Npc_TakePartnerThroughDoor(o);
        }
        break;
    }
}

/* Action 6, a scripted animation played on a character (both games' action tables). Its own piece counter is unkB36[2],
   not the step: 0 clears its movement and its twelve animation layers, 1 shows it and runs on into 2, which plays the
   script's place and animation (Char_StepScriptedOffset, Char_StepScriptedMotionAtStep23). While its flag 2 is set its
   animation moves it (moveFlags 0x40).
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_StepAction6(DrawObjFull *o) {
    u8 i;

    switch (*(s8 *)&o->unkB36[2]) {
    case 0:
        o->act[0] = 6;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        for (i = 0; i < 12; i++) {
            memset((u8 *)o + (i << 5) + 0x1E4, 0, 0x20);
        }
        break;
    case 1:
        o->visible = 1; /* drawn */
        (*(s8 *)&o->unkB36[2])++;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
    case 2:
        Char_StepScriptedOffset((Character *)o);
        Char_StepScriptedMotionAtStep23(o);
        break;
    }
    if (o->flags & 2) {
        o->moveFlags |= 0x40;
    }
}

/* Gets the face animations ready as a cut-scene message loads (Msg_LoadResources): it empties the three face tables
   (the eight playing slots D_0070F7B0, the faces D_0070F770 and the animations D_0070F670), sets their two counts to 0,
   and points the first animation at the message's face data (the options' word at 0x74, plus 0x6000).

   Games: Both games.
   Versions: Japanese. */
void func_0064A670(void) {
    D_0023BF1C = 0;
    D_0023BF18 = 0;
    memset(D_0070F7B0, 0, 0x100);
    memset(D_0070F770, 0, 0x40);
    memset(D_0070F670, 0, 0x100);
    D_0070F670[0].offsets = (s32 *)(*(s32 *)&gOptions.unk70[4] + 0x6000);
}

/* match: optimization_level 4 keeps the scaled slot offset live across the inner target and bank loops. */
#pragma push
#pragma optimization_level 4
/* Claims a free face-animation slot (one of 8 in D_0070F7B0) and sets it up: the face it plays on (the entry of
   D_0070F770 with this owner and kind) and the five animation tracks of the face animation with this group and id
   (D_0070F670), from frame 0. Msg_ApplyActorCommand calls it when a cut-scene message moves a character's face.
   In: owner, the character; kind, the face; group, id: the animation. Out: nothing.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) built at optimisation level 4, as the original was.

   Games: Both games.
   Versions: Japanese. */
void Char_BindFaceMotionSlot(void *owner, u16 kind, u16 group, u16 id) {
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 8; i++) {
        if (D_0070F7B0[i].active == 0) {
            for (j = 0; j < D_0023BF1C; j++) {
                if (D_0070F770[j].owner == owner && D_0070F770[j].kind == kind) {
                    D_0070F7B0[i].targetIdx = j;
                    break;
                }
            }
            for (j = 0; j < D_0023BF18; j++) {
                if (D_0070F670[j].group == group && D_0070F670[j].id == id) {
                    s32 *base = D_0070F670[j].offsets;
                    for (k = 0; k < 5; k++) {
                        D_0070F7B0[i].tracks[k] = (u8 *)base + base[k];
                    }
                    break;
                }
            }
            D_0070F7B0[i].active = 1;
            D_0070F7B0[i].frame = 0;
            D_0070F7B0[i].owner = owner;
            break;
        }
    }
}
#pragma pop

/* The G mutant's animation events: the sounds (some by variant) tied to frames of each animation, and the frames at
   which its blows can hurt. Enemy_RunMotionEvents runs it once a frame; the player hears it and is hit at those frames.
   In: t, the G mutant; speed, how fast its animation plays. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void GMutant_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        if ((t->rot[1] & 1) != 0) {
            Enemy_PlaySoundAtFrame(0x2C, t, 0x33, 0, speed);
            Enemy_PlaySoundAtFrame(0xC8, t, 0x34, 0, speed);
        } else {
            Enemy_PlaySoundAtFrame(0x30, t, 0x33, 0, speed);
            Enemy_PlaySoundAtFrame(0xC8, t, 0x34, 0, speed);
        }
        break;
    case 0x65:
        Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        break;
    case 0x69:
        Enemy_PlaySoundAtFrame(0x32, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0xC8, t, 0x34, 0, speed);
        break;
    case 0x6E:
        Enemy_PlayEitherSoundAtFrame(0x18, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x72, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0xB8, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x112, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x170, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x1D2, t, 0, 0xF, 1, speed);
        break;
    case 0x73:
        Enemy_PlayEitherSoundAtFrame(0x5C, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x96, t, 0, 0xF, 1, speed);
        break;
    case 0xC8:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x33, 1, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0xA, 0, speed);
        Enemy_SetAttackAtFrame(0x2C, t, 0, 0x1D, speed);
        Enemy_SetAttackAtFrame(0x56, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 9, 0, speed);
        Enemy_SetAttackAtFrame(0x6A, t, 0, 0x1E, speed);
        Enemy_SetAttackAtFrame(0x8A, t, 2, 0, speed);
        break;
    case 0xC9:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0xA, 0, speed);
        Enemy_PlayEitherSoundAtFrame(0x50, t, 0, 0xF, 1, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 9, 0, speed);
        Enemy_PlayEitherSoundAtFrame(0x94, t, 0, 0xF, 1, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 0xA, 0, speed);
        Enemy_PlayEitherSoundAtFrame(0xDA, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x116, t, 0, 0xF, 1, speed);
        Enemy_SetAttackAtFrame(0x2A, t, 0, 0x1D, speed);
        Enemy_SetAttackAtFrame(0x48, t, 2, 0, speed);
        Enemy_SetAttackAtFrame(0x68, t, 0, 0x1E, speed);
        Enemy_SetAttackAtFrame(0x80, t, 2, 0, speed);
        Enemy_SetAttackAtFrame(0xB2, t, 0, 0x1D, speed);
        Enemy_SetAttackAtFrame(0xCC, t, 2, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
    case 0x12F:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
        if (t->hitterType == 2) {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x32, 0, speed);
        } else {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        }
        Enemy_PlayEitherSoundAtFrame(0x18, t, 4, 0x11, 0, speed);
        break;
    case 0x136:
        if (t->hitterType == 2) {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x32, 0, speed);
        } else {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        }
        Enemy_PlayEitherSoundAtFrame(0x50, t, 4, 0x11, 0, speed);
        break;
    case 0x13D:
    case 0x13E:
        if (t->hitterType == 2) {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x32, 0, speed);
        } else {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        }
        Enemy_PlayEitherSoundAtFrame(0x50, t, 4, 0x11, 0, speed);
        break;
    }
}

/* Online: another player's machine says that player asked to skip the message (cut-scene) on screen (the message
   Item_SendAck sends): it marks that player's skip (Msg_MarkPlayerAcknowledged; byte 2 the player, the bytes from 4 the
   five numbers of the message), in session sub-modes 1 and 2. The received-message code runs it.
   In: p, the received message. Out: nothing.
   Name: worked out from what it does (a name chosen early; it is about skipping a message, not an item).

   Games: Both games.
   Versions: Japanese. */
void Item_ApplyReceivedAck(u8 *p) {
    if (is_session_submode_1_or_2()) {
        Msg_MarkPlayerAcknowledged(p[2], p + 4);
    }
}

/* Takes a person or monster group out of the room's list (64 entries; kind and number name it): the first match is
   emptied. Room scripts that send an NPC away or release an enemy group call it, so the room no longer keeps it.
   In: kind, what it is; id, its number. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void unregister_first_room_actor_matching(s32 kind, s64 id) {
    s32 i;
    s32 found;
    RoomActor *e;

    found = 0;
    i = 0;
    e = gRoomEntityRegistry;
    while (i < 0x40) {
        if (e->used != 0 && e->kind == (u8)kind && e->id == (s16)id) {
            found = 1;
            break;
        }
        i++;
        e++;
    }
    if (found != 0) {
        e->used = 0;
        e->kind = 0;
        e->id = 0;
        e->unk16 = 0;
        e->unk14 = 0;
        e->unk12 = 0;
        e->unk10 = 0;
    }
}

/* Saves the room's list of people and monsters (0x848 bytes) into buf, or puts it back from buf when fromCaller is set.
   The suspend save uses it (capture_game_state) and putting a suspended game back (SuspendedGame_Restore).
   In: buf; fromCaller, 0 save or 1 put back. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void copy_entire_room_entity_registry_state(void *buf, s8 fromCaller) {
    if (fromCaller == 0) {
        memcpy(buf, D_0070F8B0, 0x848);
    } else {
        memcpy(D_0070F8B0, buf, 0x848);
    }
}

/* Gives a thing its effect's number (id), finds that effect's place in the list of loaded effects (IdList_IndexOf), and
   sets its model from the effect's first model plus variant. Nothing names this function in the C yet.
   In: t, the thing; id, the effect; variant. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void bind_effect_resource_id_model_index(Thing *t, s16 id, s16 variant) {
    u8 *catalogue = (u8 *)(*(s32 *)VER(0x3065DC, 0x3137FC) + WORK(0x301100));

    FIELD(t, s16, 0x204) = id;
    FIELD(t, s16, 0x23A) = IdList_IndexOf(id);
    FIELD(t, s16, 0x206) = variant + catalogue[(u16)id];
}

/* Takes the first free one of four slots for a helper character's extra model, when a helper character is made
   (Npc_NewWithOptionalAttachment).
   Out: the slot (0 to 3), or 0xFF when all four are taken.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u8 Npc_ClaimAttachmentSlot(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (D_0023BDF8[i] == 0) {
            D_0023BDF8[i] = 1;
            return i;
        }
    }
    return 0xFF;
}

/* Frees one of the four extra-model slots (Npc_ClaimAttachmentSlot) when the room's models are let go
   (Npcs_ReleaseModels).
   In: i, the slot (0xFF or more than 3: nothing). Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void release_auxiliary_actor_attachment_slot(u8 i) {
    if (i != 0xFF && i < 4) {
        D_0023BDF8[i] = 0;
    }
}

/* Copies a room's list of 32-byte entries into the table D_00489810 and keeps how many (the first word). What the
   entries are is not worked out yet; nothing names this function in the C yet.
   In: p, the list. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void func_00652B30(s32 *p) {
    D_0023BE0C = p[0];
    flMemcpy(D_00489810, p + 1, D_0023BE0C << 5);
}

/* Online: sends the other machines (message 7) where an NPC's route mark is and which way it faces
   (NpcMark_UpdateRoute), so every machine moves the NPC alike.
   In: d, the mark. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void route_auxiliary_descriptor_position(u8 *d) {
    PosHeadingMessage m;

    m.type = 7;
    m.unk3 = 0;
    m.unk2 = 0;
    m.size = 0x18;
    m.pos[0] = *(f32 *)(d + 8);
    m.pos[1] = *(f32 *)(d + 0xC);
    m.pos[2] = *(f32 *)(d + 0x10);
    m.yaw = *(u16 *)(d + 0x14);
    Session_SendMessage(9, (u8 *)&m, 0, 4);
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */


/* The Queen Leech's animation events: the sounds, the marks it leaves on the floor and the frames its blows can hurt,
   tied to frames of each animation. Enemy_RunMotionEvents runs it once a frame.
   In: t, the Queen Leech; speed, how fast its animation plays. Out: nothing.

   How the games differ: File 2 has its own copy (player_26_f2.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void QueenLeech_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x66:
        if (t->act[1] == 6) {
            Enemy_SpawnFloorEffectAtFrame(0x4E, t, 4, 0, 0x10, speed);
        }
        Enemy_PlayVariedSoundAtFrame(8, t, 0, 1, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 4, 0, speed);
        break;
    case 0x68:
        Enemy_PlayVariedSoundAtFrame(8, t, 0, 1, speed);
        break;
    case 0x6E:
        Enemy_PlayVariedSoundAtFrame(0x82, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xC2, t, 0, 1, speed);
        break;
    case 0x6F:
        Enemy_PlayVariedSoundAtFrame(0x24, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x56, t, 0, 1, speed);
        break;
    case 0xC8:
        Enemy_PlayVariedSoundAtFrame(4, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x30, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x40, t, 9, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x4C, t, 0, 1, speed);
        Enemy_SpawnFloorEffectAtFrame(0x42, t, 4, 0, 0x10, speed);
        Enemy_SpawnFloorEffectAtFrame(0x48, t, 4, 0, 0x10, speed);
        Enemy_SpawnFloorEffectAtFrame(0x4E, t, 4, 0, 0x10, speed);
        Enemy_SetAttackAtFrame(0x44, t, 0, 0x46, speed);
        Enemy_PlayVariedSoundAtFrame(0x72, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x86, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xAC, t, 0, 1, speed);
        break;
    case 0xC9:
        Enemy_SetAttackAtFrame(0x12, t, 0, 0x8A, speed);
        Enemy_PlayVariedSoundAtFrame(0x14, t, 0, 1, speed);
        Enemy_SpawnFloorEffectAtFrame(0x14, t, 1, 0, 0x11, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 2, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x54, t, 0, 1, speed);
        Enemy_SetAttackAtFrame(0x4A, t, 0, 0x47, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x32, t, 5, 0, speed);
        break;
    case 0xD2:
        if (t->act[0] == 3) {
            Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        }
        Enemy_PlayVariedSoundAtFrame(0x36, t, 0, 1, speed);
        break;
    case 0xD3:
        Enemy_PlayVariedSoundAtFrame(0xC, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x3C, t, 0, 1, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 7, 0, speed);
        break;
    case 0xD4:
        Enemy_PlaySoundAtFrame(0xE, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x90, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0xDE, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0x10, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x3E, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x78, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x9E, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xEC, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x11C, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x152, t, 0, 1, speed);
        Enemy_PlaySoundAtFrame(0x172, t, 0xF, 0, speed);
        Enemy_SpawnFloorEffectAtFrame(0x172, t, 0, 0, 0x11, speed);
        break;
    }
}
#endif

/* The rat's action 1, moving about: runs its current step from the table D_0023B020 (0 stand still, Rat_IdleStep; 1
   run about, Rat_Wander; both in src/game/enemies/rat/rat.c). When the game runs it: once a frame, from Rat_Update.
   In: t, the rat. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Rat_RunMoveAction(Thing *t) {
    D_0023B020[t->act[1]](t);
}

/* Sets the waits of a record that moves (dispatch_relocation_query asks; what moves is not worked out yet): a random
   roll against four weighted rows (D_0023B0D0) picks a wait of that row's number of seconds (30 frames each at 30 a
   second); when no row is picked the wait is left as it was. Its refresh time is set to 40 seconds (1200 frames).
   In: unused; r, the NPC's timers. Out: 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 roll_relocation_timers(s32 unused, TimerView *r) {
    s32 i;
    s32 roll = (s8)((s32)(random_number(1) & 0xFFFF) % 100);

    for (i = 0; i < 4; i++) {
        roll = (s8)(roll - D_0023B0D0[i].weight);
        if (roll < 0) {
            r->waitTime = (s16)(gOptionsHalfRate[0] ? 0x1E : 0x3C) * D_0023B0D0[i].mult;
            break;
        }
    }
    r->refreshTime = gOptionsHalfRate[0] ? 0x4B0 : 0x960;
    return 0;
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Thanatos's animation events (enemy type 43): the sounds and the frames its blows can hurt, tied to frames of each
   animation. Enemy_RunMotionEvents runs it once a frame. A Thanatos of another kind (def not 0) uses the general list
   (MotionActor_PlayFrameSounds).
   In: t, Thanatos; speed, how fast its animation plays. Out: nothing.

   How the games differ: File 2 has its own copy (scripts_11_f2.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_PlayMotionEvents(Thing *t, f32 speed) {
    if (t->def != 0) {
        MotionActor_PlayFrameSounds(t, speed);
        return;
    }

    switch ((u16)t->layers[0].motion) {
    case 0x65:
        switch (t->act[0]) {
        case 9:
            Enemy_SetAttackAtFrame(0x14, t, 0, 0x87, speed);
            Enemy_SetAttackAtFrame(0x16, t, 2, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x16, t, 7, 0, speed);
            break;
        }
        break;
    case 0x66:
        Enemy_PlayVariedSoundAtFrame(0, t, 0x35, 0, speed);
        break;
    case 0xC8:
        Enemy_PlayVariedSoundAtFrame(0x2A, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x58, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x80, t, 0, 1, speed);
        break;
    case 0xC9:
        Enemy_PlayVariedSoundAtFrame(0x18, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x2A, t, 0, 1, speed);
        break;
    case 0xCB:
        switch (t->act[0]) {
        case 9:
            Enemy_SetAttackAtFrame(0x14, t, 0, 0x87, speed);
            Enemy_PlayVariedSoundAtFrame(0x16, t, 7, 0, speed);
            break;
        case 8:
            Enemy_SetAttackAtFrame(0x14, t, 0, 0x87, speed);
        default:
            Enemy_SetAttackAtFrame(0x14, t, 0, 0x6E, speed);
            Enemy_PlayVariedSoundAtFrame(0x16, t, 7, 0, speed);
            break;
        }
        break;
    case 0xCD:
        break;
    case 0x12C:
        Enemy_PlayVariedSoundAtFrame(4, t, 0x33, 1, speed);
        Enemy_SetAttackAtFrame(0x20, t, 0, 0x6C, speed);
        Enemy_PlayVariedSoundAtFrame(0x22, t, 7, 0, speed);
        break;
    case 0x12D:
        Enemy_PlayVariedSoundAtFrame(4, t, 0x33, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x9A, t, 8, 0, speed);
        Enemy_SetAttackAtFrame(0xA0, t, 0, 0x79, speed);
        break;
    case 0x136:
        Enemy_PlayVariedSoundAtFrame(0x24, t, 3, 0, speed);
        break;
    case 0x137:
        Enemy_SetAttackAtFrame(0, t, 2, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0, t, 0, 1, speed);
        break;
    case 0x138:
        Enemy_SetAttackAtFrame(0, t, 0, 0x89, speed);
        break;
    case 0x139:
        Enemy_PlayVariedSoundAtFrame(4, t, 0x33, 1, speed);
        Enemy_SetAttackAtFrame(0x18, t, 0, 0x82, speed);
        Enemy_PlayVariedSoundAtFrame(0x1E, t, 7, 0, speed);
        break;
    case 0x190:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x30, 1, speed);
        break;
    case 0x191:
        Enemy_PlayVariedSoundAtFrame(6, t, 0x30, 1, speed);
        break;
    case 0x192:
        Enemy_PlayVariedSoundAtFrame(6, t, 0x30, 1, speed);
        break;
    case 0x193:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x30, 1, speed);
        break;
    case 0x194:
        Enemy_PlayVariedSoundAtFrame(8, t, 0x30, 1, speed);
        break;
    case 0x195:
        Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        break;
    case 0x196:
        Enemy_PlayVariedSoundAtFrame(0, t, 0x32, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x4A, t, 5, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0xC2, t, 4, 0, speed);
        break;
    }
}
#endif
