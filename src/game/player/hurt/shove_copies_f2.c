/* FILE 2 ONLY | game > player > hurt > shove_copies_f2.c */
/* File 2: three more copies of the step in which a character is shoved, staggers and is knocked flat. The first copy,
   Char_StepShoved in hurt.c, explains every piece; these do the same, each with its own table of stagger animations.
   Why the game has four is not known.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "talkcond.h"
#include "doormot.h"
#include "effect.h"
#include "zone.h"
#include "task.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "giant_moth.h"
#include "game_player_hurt_decls.h"
#include "shared_decls.h"
#include "game_player_hurt_types.h"
#include "game_player_hurt_f2_decls.h"
#include "game_player_decls.h"
#include "shove_copies_f2_decls.h"

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);


/* A second, older set of names for some of a character's fields (see hurt.c). */
#define V(o) ((CharView *)(o))
#define CHAR_KIND(o) ((u8)(o)->motionGroup)

/* A character is shoved by someone, staggers and falls over: the second copy (its table is D_007190A0).

   What the player sees: the character turns to face whoever shoved it (or turns its back, if they are behind it),
   staggers to one side, then is knocked flat.
   When the game runs it: once a frame while the character is in this step of the hurt action.
   In: o, the character. Out: nothing; at the end File 2's knock-down function takes over.

   The pieces, by the number in o->act[2]: 0 find who did it, turn, pick the side, start the stagger; 1 play it; 2 turn
   the body a quarter turn and knock it down.

   Games: File 2 only.
   Versions: Japanese. */
void Char_StepShoved2(DrawObjFull *o) {
    s16 side; /* which side it staggers to: 0 or 1 */
    s16 yaw; /* the direction to whoever shoved it */
    u8 *t; /* whoever shoved it */
    s16 idx; /* which animation in the table */

    o->moveFlags |= 0x18; /* for this frame: it moves as far as its animation does, flag 0x10 (not known yet) */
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
        t = Char_Get(V(o)->contact[0], V(o)->contact[1]); /* who did it, from its hit record */
        if (t == NULL) {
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
        /* Side 1 unless the hit record's "from behind" bit (0x80) is set. In front (within a quarter turn): face them
           and swap the side. Behind: turn its back to them. */
        side = !(V(o)->facingFlags & 0x80);
        yaw = Geom_HeadingTo(o->pos, (f32 *)(t + 0x38));
        if (flAbs((f32)(s16)(yaw - o->rot[1])) < 16384.0f) {
            side = !side;
            idx = (side & 1) + CHAR_KIND(o) * 2;
            o->rot[1] = yaw;
        } else {
            side = side ? 1 : 0;
            idx = side + CHAR_KIND(o) * 2;
            o->rot[1] = yaw + 0x8000;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, D_007190A0 + idx * 8);
        request_random_actor_sound_variant(o); /* one of two sounds, at random */
        /* the hit effect on a random part of the body */
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        o->act[3] = side;
        break;
    /* Piece 1: play the stagger to its end. */
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    /* Piece 2: turn the heading a quarter turn (0x4000) and the body's root bone back by the same (D_00239DD8 is minus
       a quarter turn in radians, D_00239CDC plus), so the picture does not jump; then knock it down. */
    case 2:
        if (o->act[3] == 0) {
            o->rot[1] += 0x4000;
            flmatRotY33((f32 *)(*(u8 **)((u8 *)o->model + 0x824) + 0x40), D_00239DD8);
        } else {
            o->rot[1] -= 0x4000;
            flmatRotY33((f32 *)(*(u8 **)((u8 *)o->model + 0x824) + 0x40), D_00239CDC);
        }
        Char_KnockDownF2(o, 1);
        break;
    }
}

/* The fourth copy (its table is D_00718F30). One difference from the others: besides turning the body's root bone, it
   also notes the quarter turn in that bone's posed rotation.

   What the player sees: the same shove, stagger and fall.
   In: o, the character. Out: nothing; at the end File 2's knock-down function takes over.

   Games: File 2 only.
   Versions: Japanese. */
void Char_StepShoved4(DrawObjFull *o) {
    s16 side;
    s16 yaw;
    u8 *t;
    s16 idx;

    o->moveFlags |= 0x18; /* for this frame: it moves as far as its animation does, flag 0x10 (not known yet) */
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
        t = Char_Get(V(o)->contact[0], V(o)->contact[1]); /* who did it, from its hit record */
        if (t == NULL) {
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
        /* Side 1 unless the "from behind" bit is set; in front, face them and swap the side; behind, turn its back. */
        side = !(V(o)->facingFlags & 0x80);
        yaw = Geom_HeadingTo(o->pos, ((DrawObjFull *)t)->pos);
        if (flAbs((f32)(s16)(yaw - o->rot[1])) < 16384.0f) {
            side = !side;
            idx = (side & 1) + CHAR_KIND(o) * 2;
            o->rot[1] = yaw;
        } else {
            side = side ? 1 : 0;
            idx = side + CHAR_KIND(o) * 2;
            o->rot[1] = yaw + 0x8000;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, D_00718F30 + idx * 8);
        request_random_actor_sound_variant(o); /* one of two sounds, at random */
        /* the hit effect on a random part of the body */
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        o->act[3] = side;
        break;
    /* Piece 1: play the stagger to its end. */
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    /* Piece 2: the quarter turn of the heading, the same turn back on the root bone, and the note of it in the bone's
       posed rotation; then knock it down. */
    case 2:
        if (o->act[3] == 0) {
            o->rot[1] += 0x4000;
            flmatRotY33(((FlBone **)((Slot1468 *)o->model)->blockTable)[1]->local[0], D_00239DD8);
            ((FlBone **)((Slot1468 *)o->model)->blockTable)[1]->cur[1][1] = D_00239DD8;
        } else {
            o->rot[1] -= 0x4000;
            flmatRotY33(((FlBone **)((Slot1468 *)o->model)->blockTable)[1]->local[0], D_00239CDC);
            ((FlBone **)((Slot1468 *)o->model)->blockTable)[1]->cur[1][1] = D_00239CDC;
        }
        Char_KnockDownF2(o, 1);
        break;
    }
}
/* The third copy (its table is D_00719100). The same as Char_StepShoved2 above.

   In: o, the character. Out: nothing; at the end File 2's knock-down function takes over.

   Games: File 2 only.
   Versions: Japanese. */
void Char_StepShoved3(DrawObjFull *o) {
    s16 side;
    s16 yaw;
    u8 *t;
    s16 idx;

    o->moveFlags |= 0x18; /* for this frame: it moves as far as its animation does, flag 0x10 (not known yet) */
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
        t = Char_Get(V(o)->contact[0], V(o)->contact[1]); /* who did it, from its hit record */
        if (t == NULL) {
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
        /* Side 1 unless the "from behind" bit is set; in front, face them and swap the side; behind, turn its back. */
        side = !(V(o)->facingFlags & 0x80);
        yaw = Geom_HeadingTo(o->pos, (f32 *)(t + 0x38));
        if (flAbs((f32)(s16)(yaw - o->rot[1])) < 16384.0f) {
            side = !side;
            idx = (side & 1) + CHAR_KIND(o) * 2;
            o->rot[1] = yaw;
        } else {
            side = side ? 1 : 0;
            idx = side + CHAR_KIND(o) * 2;
            o->rot[1] = yaw + 0x8000;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, D_00719100 + idx * 8);
        request_random_actor_sound_variant(o); /* one of two sounds, at random */
        /* the hit effect on a random part of the body */
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        o->act[3] = side;
        break;
    /* Piece 1: play the stagger to its end. */
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    /* Piece 2: the quarter turn of the heading and the same turn back on the root bone; then knock it down. */
    case 2:
        if (o->act[3] == 0) {
            o->rot[1] += 0x4000;
            flmatRotY33((f32 *)(*(u8 **)((u8 *)o->model + 0x824) + 0x40), D_00239DD8);
        } else {
            o->rot[1] -= 0x4000;
            flmatRotY33((f32 *)(*(u8 **)((u8 *)o->model + 0x824) + 0x40), D_00239CDC);
        }
        Char_KnockDownF2(o, 1);
        break;
    }
}
