/* BOTH GAMES | game > player > player_3.c */
/* Shared pieces of characters and monsters: playing and blending animations on their layers (the motion engine most
   steps call), colour fades, the map's open check, the animation events of four monsters (the Regis Licker, the G
   mutant, the Queen Leech, Thanatos), a few door and scripted steps of action 1, face animations for cut-scene
   messages, the room's registry of people and monsters, and NPC attachment slots.

   A layer is one animation playing on a model; a character can play several at once (legs and upper body, say), each
   with its own frame and blend. Frames: the game runs at 30 a second, with gOptions.halfRate set
   (gOptionsHalfRate here), so animations step twice as far each frame; only File 2's COLLECTION clears it and runs
   at 60.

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

/* x itself. Reading a value through it makes MW load that operand first (the original's order). Called by
   Actor_AdvanceMainMotion, Sprites_DrawShifted, advance_avatar_anim_track, advance_track_and_extract_motion,
   step_motion_track.
   Name: worked out from what it does.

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

/* Walks to a spot, plays a motion, turns a quarter turn with the next one and goes on to step 0xCD (steps 0xCE and
   0xCF turn opposite ways). File 2's twin is in motion_bind_and_door_walk.c. Runs from table D_006DED10[0xce],
   D_006DED10[0xcf].
   Name: worked out from what it does.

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

/* Plays two motions one after the other (a pair each for steps 0xD4 and 0xD5), then holds still until told to stand
   up. Runs from table D_006DED10[0xd4], D_006DED10[0xd5], jtbl_006DED10[0xd4], jtbl_006DED10[0xd5].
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

/* Plays one half of a paired motion while the character it is linked to plays the other, then runs the zone's action.
   Runs from table D_006DED10[0xcb], jtbl_006DED10[0xcb].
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

/* Starts motion (in ms) on layer of o from frame start, blending over blend frames. 1 when there's no such motion
   (layer 2's is then cleared).
   Code note (match): the layer's address and the index-table read (the 0x7D0 entries
   behind ids) are written as byte-address sums so the operands join in the original's order; the type test is a
   switch. Both games. Called by Actor_StartMotionOnAllTracks, Actor_StartTrackMotionSet1, Actor_StartTrackMotionSet2,
   Char_ApplyMotionRef, Char_StepScriptedMotion and others.
   Name: worked out from what it does.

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

/* Starts motion on every layer the set has (from start, blending over blend frames) and notes it in each layer. Called
   by Char_PlayScriptedMotion, Enemy_StartMotionOnAllTracks, actor_action_one_states48_49_direct,
   start_motion_on_all_tracks_set_two.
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

/* Advances layer l by speed (backwards when negative). 0 within the motion; 1 when it reached an end (0x40), 2 when it
   wrapped round (looping layers; 0x20 too), 3 for an empty motion. Called by Actor_AdvanceMainMotion,
   Actor_AdvanceTrackAndEvaluate, Char_StepWalkTrack, advance_track_and_extract_motion, tick_track_frame.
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

/* Advances o's motion layer by speed (twice as fast at 30 fps) and poses the model; layer 0 also moves the root
   (0x4E4) by the motion's root travel. Returns Actor_AdvanceTrackFrame's result. Called by Actor_AdvanceMotionTracks,
   Char_StepToDoorSpot, Licker_TickBlendedMotion, RegisLicker_TickBlendedMotion, advance_motion_with_temp_track_ids.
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

/* Advances o's motion layers by speed (layer 0 last); the result is layer 0's (-1 when it is held). For players, 0xCE2
   tells whether the motion is past its frame 0xCE3 (0x80) and, for ours, whether 0xF80 has any of 0xF3F (0x40). Called
   by Actor_ChangeMotion, Actor_ChangeMotionSlow, Actor_KeepMotion, Actor_PlayMotionOnAllTracks,
   Actor_PlayOrContinueMotion and others.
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

/* Advances layer's blend: mixes the motion in (and, on layer 0, the root position). Returns the blend frames left (0
   when not blending).
   Code note (match): the layer's address is formed before the frame-count test, and the plain
   blend goes through pointers to the current and saved positions. Called by Actor_StartMotionTrack,
   Avatar_StartMotionTrack, advance_avatar_anim_track, advance_track_and_extract_motion.
   Name: worked out from what it does.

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

/* Takes the root's motion since the last frame (from where it was, 0x508) into o's 0x4E4, and clears it. Called by
   Actor_AdvanceMainMotion, Actor_StartMotionTrack, Avatar_StartMotionTrack, Char_StepDirectionalPose,
   Licker_TickBlendedMotion and others.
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

/* Builds the rotation r (x, y, z) into o's model part k's matrix (+0x40). Called by AlphaHunter_ApplyAimTurns,
   Enemy45_ApplyPushes, Enemy_RunKnockbacks, Zombie_ApplyPushes.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Model_SetPartRotation(DrawObjFull *o, u8 k, s16 *r) {
    u8 *m = (u8 *)o->model;

    Mtx_RotAngles(r[0], r[1], r[2], (f32 *)(((u8 **)(m + 0x820))[k] + 0x40));
}

/* Clears the start-over mark of every motion layer of o (both copies, 0x1F0 and 0x370). Called by
   Caterpillar_AttackDouble, Caterpillar_AttackSingle, Caterpillar_ChaseTarget, Caterpillar_ClimbAway,
   Caterpillar_KnockedDown and others.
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

/* Marks every motion layer of o (both copies, 0x1F0 and 0x370) to start over. Called by Actor_RestartMotion,
   Actor_RunCollapse, Actor_RunDash, Actor_RunDeadAction, Actor_StepFall and others.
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

/* Sets bits 1 and 7 of the first motion layer's flags (0x1F1). Called by Actor_ChangeMotion, Actor_RunCollapse,
   Actor_StepFall, Actor_StepHitTurnAway, Caterpillar_ChaseTarget and others.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void or_primary_motion_track_flags_82(DrawObjFull *o) {
    ((s8 *)o)[0x1F1] |= 0x82;
}

/* Starts motion set ms on anim's layer 0 at frame start and fills layer l: the start, the motion's length, its loop
   frame (not below 0) and loop flag. Called by Actor_StartRequestedMotion.
   Name: worked out from what it does.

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

/* Advances o's layer 0 motion by speed, adds the root travel across a wrap and poses it; the frame advance's result.
   Called by advance_motion_with_temp_track_ids.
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

/* Mixes layer's motion into o's other motion by w (and inv), when it has one. Called by Char_BlendTwoMotions,
   Char_StepDirectionalPose, Char_StepToDoorSpot, Licker_TickBlendedMotion, RegisLicker_AimTongueSlash and others.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Actor_BlendTracks(DrawObjFull *o, u16 layer, f32 w, f32 inv) {
    void **m = (void **)o->model;

    if (*(void **)m[1] != NULL) {
        flBlendMotionEx(((ModelMotion *)m[0])->anim, *(void **)m[1], layer, w, inv);
    }
}

/* Advances layer of o's first (which 0) or second motion by speed (twice at 30 fps) and poses it;
   Actor_AdvanceTrackFrame's result, -1 when there is no such motion. Called by Char_StepDirectionalPose,
   Char_StepToDoorSpot, Licker_TickBlendedMotion, RegisLicker_TickBlendedMotion, advance_four_tracks_then_blend.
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

/* lookup_first_nonzero_motion_entry with o's motion set (0x518). Called by Char_EdgeSideways, Char_StepBlownAway,
   Char_StepCddEdgeAction, Char_StepStruck, Char_StepStruckF2 and others.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_LookUpMotionVariantEntry(DrawObjFull *o, s32 x) {
#ifdef VERSION_F2
    return func_0055F9D0(o, FIELD(o, s32, 0x518), x);
#else
    return lookup_first_nonzero_motion_entry(o, FIELD(o, s32, 0x518), x);
#endif
}

/* Sets the owner's matrix from six curves at a time (translation x y z, then rotation x y z); returns 1 once a curve
   has run out of keys. Called by Char_StepShotEnd.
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

/* Update of a follow effect: for its first 600 frames a scalar rises from 0 to 75/256, then it eases to 128/256 over
   200 frames and stays at 0.5; two other scalars follow looping key tables. Stage 2 ends the effect. Called by
   Effect_StepFollowing.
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

/* Ramps a follow effect's opacity and y-scale over 300 frames while stepping two looped key curves. Called by
   Effect_StepFollowing.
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

/* Ramps a follow effect's opacity and y-scale up to 1.5 over 400 frames while stepping two looped key curves. Called
   by Effect_StepFollowing.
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

/* Steps a texture sheet by one frame: after an initial delay it moves one cell every interval frames, a column along u
   and a row along v, and starts again from the first cell. Called by Effect_RampAndStepSheet,
   lookup_first_nonzero_motion_entry.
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

/* Whether player p may open the map now (in one of its plain standing or moving actions): 0 no, 1 yes, 2 yes but hurt
   (status 0x480; File 2: 0x30, or control bit 0x200 in step 0xA3). Called by gameplay_ui_update_dispatch.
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
   once a frame. In: t, the Regis Licker; speed, how fast its animation plays. Out: nothing. How the games differ: File
   2 has its own copy (player_26_f2.c). Called by Enemy_RunMotionEvents.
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

/* Every 10th frame (every 5th with gOptionsHalfRate set) returns 10 with the character's chance in percent
   (D_006E6C30), else 0. Called by Player_MashReductionThisFrame.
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
/* Sets or clears flag 0x800000 of a computer-controlled partner at random, with the chance (in percent) the character
   table gives; every other actor always gets the flag. Called by Player_StepStruggle, Struggle_RunStepF2.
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

/* Starts a push of the actor to p over n frames (one at least), without a step or a turn yet.
   Code note (match): the
   target is copied as a Vec3 (three loads, then three stores) Called by Char_ReceiveUpdate.
   Name: worked out from what it does.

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

/* Counts down the actor's colour fade and raises its colour value by a step each call; at the end, clears the fade
   flag. Called by Char_UpdateColourFade.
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

/* Counts down the actor's colour fade and lowers its colour value by a step each call; at the end, clears the fade
   flag. Called by Char_UpdateColourFade.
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

/* Starts a fade-up of the actor's top colour byte from a value over a number of steps. Called by
   Char_PlayShortMotionThenStandF2, Player_LiftArrive, Player_LiftRecover, actor_action_one_states45_5c_consume.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void start_actor_ce8_highbyte_increase(DrawObjFull *o, s32 a, s32 b) {
    u8 k = a;

    o->flags |= 0x4000;
    o->fadeColor = (k << 24) | 0xFFFFFF;
    o->fadeTime = b;
    o->fadeStep = ((0xFF - k) / (u32)o->fadeTime) << 24;
}

/* Offers each player of another kind to the target test and returns the last result that is not 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 pick_related_actor_in_slots(DrawObjFull *o, s32 mode, f32 bound) {
    s32 found = 0;
    u32 i;
    s32 r;

    for (i = 0; i < gCharacterCount; i++) {
        if (o->kind != gPlayers[i].kind) {
            r = admit_related_actor_and_update_shared_distance_bound_candidate(o, &gPlayers[i], &bound, mode);
            if (r != 0) {
                found = r;
            }
        }
    }
    return found;
}

/* Like pick_related_actor_in_slots, then goes on through the list of NPCs in use. Called by Char_PickPlayerToHelp.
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
            r = admit_related_actor_and_update_shared_distance_bound_candidate(o, &gPlayers[i], &bound, mode);
            if (r != 0) {
                found = r;
            }
        }
    }
    for (p = gNpcList; p != NULL; p = p->next) {
        r = admit_related_actor_and_update_shared_distance_bound_candidate(o, p, &bound, mode);
        if (r != 0) {
            found = r;
        }
    }
    return found;
}

/* Whether the actor's heading is within limit of the opposite of the direction it pushes against; a zero limit always
   passes. Called by test_near_selected_waypoint_collision.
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

/* Puts our player in its terminal state (health 0, status flags set, held items dropped, action 4, step 7) and sends
   it to the others; with restore 1 the health, status, action and byte 0x54F are put back afterwards. Called by
   Scr_Message, Script_ForcePlayerDead, Script_Update.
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
/* The integer count of virus points a percentage of the character's full gauge is worth, plus 5. Called by
   Char_ChangeVirusGauge, Virus_PointsForLevel, adjust_virus_gauge_with_gates.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 actor_gauge_threshold(DrawObjFull *o, f32 percent) {
    return (u32)(percent / 100.0f * (f32)gVirusMax[o->character]) + 5;
}

/* Starts the step of action 1 that fits a requested state code (on floor kind 4 always the one for 0x2D). Called by
   Partner_EnterOrLeaveRoom.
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

/* Tells whether the actor's action code is 0x21 to 0x24. Called by Neptune_FindPlayerInTriggerBox,
   Neptune_TargetPlayerInAction21.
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

/* Starts o using item slot on p: turns towards p over a few frames and applies the effect; an item used up is taken
   from o. Returns 1 when o cannot do it now. Called by run_single_reference_request_6694c0.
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

/* Starts a request with a nearby eligible actor and clears the interaction bytes; returns 0 when it started and 1 when
   no actor was found. Called by maintain_reference_interaction.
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

/* Puts the actor at pos, now and for the last frame, and clears its speed; an AI partner (byte 0xFF0) also gets its
   goal and action reset. Called by Job_PlaySoundWhenFlagSet, Job_ReturnPlayerFromZone, Job_WalkPlayerOutOfRoom.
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
    if (o->type == ACTOR_TYPE_PLAYER && FIELD(o, u8, 0xFF0) != 0) {
        Partner_SetGoal(o, 0);
        Partner_SetAction(o, 0);
    }
}

/* Goes through a door: walks to its spot, plays motion 0x2053, marks the player as leaving at frame 500, then fades
   out and changes room. Runs from table D_006DED10[0x2b].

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

/* Goes through a door from where it stands: plays motion 0x205D (step 0x44) or 0x205E for the frames the door type's
   row gives, then fades out and changes room. Runs from table D_006DED10[0x44], D_006DED10[0x5b], jtbl_006DED10[0x44],
   jtbl_006DED10[0x5b].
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

/* Runs action 6, a scripted motion: clears the movement and the motion layers at step 0, shows the actor at step 1,
   then plays the script's motion and its callback. Runs from table jtbl_006DECD0[0x6], jtbl_006DECD0[0x6].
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

/* Empties the tables at 0x70F670, 0x70F770 and 0x70F7B0 and sets the first word of 0x70F670 to the options' word at
   0x74 plus 0x6000. Called by Msg_LoadResources.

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
/* Claims a free face-animation slot (one of 8 in D_0070F7B0) for owner and binds it: the target it plays on (the entry
   of D_0070F770 with this owner and kind) and the five animation tracks of the bank entry with this group and id
   (D_0070F670). The slot starts at frame 0. Msg_ApplyActorCommand calls it when a cut-scene message moves a face.
   Name: worked out from what it does.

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

/* The G mutant's animation events: the sounds (some by variant) and attack switches tied to frames of each animation.
   Enemy_RunMotionEvents runs it once a frame. In: t, the G mutant; speed, how fast its animation plays. Out: nothing.
   Called by Enemy_RunMotionEvents.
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

/* A player told us it got an item (byte 2 who, byte 4 on which): marks it, online only. Called by
   dispatch_received_gameplay_message.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Item_ApplyReceivedAck(u8 *p) {
    if (is_session_submode_1_or_2()) {
        Msg_MarkPlayerAcknowledged(p[2], p + 4);
    }
}

/* Removes the first room entity with the given kind and id from the registry. Called by Scr_ReleaseEnemyGroup,
   Script_RemoveNpc, script_op_object_release_and_notify.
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

/* Copies the room entity registry (0x848 bytes) to the caller's buffer, or back from it when the flag is set. Called
   by SuspendedGame_Restore, capture_game_state.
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

/* Binds an effect resource id to the actor and finds its model index in the catalogue.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void bind_effect_resource_id_model_index(Thing *t, s16 id, s16 variant) {
    u8 *catalogue = (u8 *)(*(s32 *)VER(0x3065DC, 0x3137FC) + 0x301100);

    FIELD(t, s16, 0x204) = id;
    FIELD(t, s16, 0x23A) = IdList_IndexOf(id);
    FIELD(t, s16, 0x206) = variant + catalogue[(u16)id];
}

/* Claims the first free of four attachment slots and returns its index, or 0xFF when all are taken. Called by
   Npc_NewWithOptionalAttachment.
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

/* Frees one of the four actor attachment slots when the index is valid. Called by Npcs_ReleaseModels.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void release_auxiliary_actor_attachment_slot(u8 i) {
    if (i != 0xFF && i < 4) {
        D_0023BDF8[i] = 0;
    }
}

/* Copies a list of 32-byte records into the room table and stores their count.

   Games: Both games.
   Versions: Japanese. */
void func_00652B30(s32 *p) {
    D_0023BE0C = p[0];
    flMemcpy(D_00489810, p + 1, D_0023BE0C << 5);
}

/* Sends the position and heading of an auxiliary descriptor to the other players. Called by NpcMark_UpdateRoute.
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


/* The Queen Leech's animation events: the sounds, floor marks and attack switches tied to frames of each animation.
   Enemy_RunMotionEvents runs it once a frame. In: t, the Queen Leech; speed, how fast its animation plays. Out:
   nothing. How the games differ: File 2 has its own copy (player_26_f2.c). Called by Enemy_RunMotionEvents.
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

/* Rolls a percentage against the weighted wait table to set the record's wait time, then sets its resource refresh
   time. Called by dispatch_relocation_query.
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

/* Thanatos's animation events (type 43): the sounds and attack switches tied to frames of each animation. A Thanatos
   of another variant is handed to another list. Enemy_RunMotionEvents runs it once a frame. In: t, Thanatos; speed,
   how fast its animation plays. Out: nothing. How the games differ: File 2 has its own copy (scripts_11_f2.c). Called
   by Enemy_RunMotionEvents.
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
