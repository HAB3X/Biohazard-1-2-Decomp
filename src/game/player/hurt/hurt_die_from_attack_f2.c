/* FILE 2 ONLY | game > player > hurt > hurt_die_from_attack_f2.c */
/* Characters killed by an attack, File 2: the dying character turns to face its attacker, or turns its back, and plays
   its death. Five copies of one function, A to E in address order; they differ only in the table of death animations
   each reads. File 2's hurt-action dispatcher (Char_RunHurtStep, assembly) runs them as hurt steps 0x1C (A), 0x23 (B),
   0x22 (C), 0x1F (D) and 0x2B (E), going by the order of its cases; which attacks lead to each is not traced yet.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "leechman.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "game_player_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "game_items_item_actions_decls.h"

void Char_SendUpdate(DrawObjFull *o, u8 kind);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);

/* A character is killed by an attack.

   What the player sees: the character turns to face the attacker (or, hit from behind, turns its back to them), cries
   out, falls in the death animation for that side, drops what it carries and lies dead.
   When the game runs it: once a frame while the character is in hurt step 0x1C (see the file top).
   In: o, the character. Out: nothing; at the end it is in action 4 (dead), step 4. If the attacker cannot be found, it
   goes back to standing instead.

   The pieces, by the number in act[2]: 0 turn and start the animation; 1 play it; 2 mark the character dead.

   This copy reads the death-animation table D_00718EE0 (two animations, front and behind, per body type).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_DieFromAttackA(DrawObjFull *o) {
    DrawObjFull *attacker;
    s16 yaw;
    s16 idx;

    o->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    o->unk31[1] = 0xFF; /* nothing can hit it */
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
        attacker = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
        if (attacker == NULL) {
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
        } else {
            /* Which way is the attacker? Within a quarter turn of straight ahead: face them and use the "hit from the
               front" animation. Otherwise turn its back to them and use the "hit from behind" one. Each body type
               (motionGroup) has its own pair in the table. */
            yaw = Geom_HeadingTo(o->pos, attacker->pos);
            if (flAbs((s16)(yaw - o->rot[1])) < 16384.0f) {
                idx = (u8)o->motionGroup * 2;
                o->rot[1] = yaw;
            } else {
                idx = (u8)o->motionGroup * 2 + 1;
                o->rot[1] = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00718EE0[idx]);
            request_random_actor_sound_variant(o); /* one of two sounds, at random */
            /* the hit effect on a random part of the body */
            Effect_HitOnRandomBodyPart(o);
        }
        break;
    case 1:
        /* Piece 1: play the death animation to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        /* Piece 2: dead. The "down" status marks (0x140; File 1 uses 0x120), no health, items dropped; on to action 4,
           step 4, with no movement left over from the animation (unk4E4, the animation's own movement, cleared). */
        o->status |= 0x140;
        o->hp = 0; /* no health left */
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

/* A character is killed by an attack: the same as Char_DieFromAttackA, with this copy's table of death animations
   (D_00718F50).
   When it runs: as Char_DieFromAttackA, from its own place in File 2's step tables.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_DieFromAttackB(DrawObjFull *o) {
    DrawObjFull *attacker;
    s16 yaw;
    s16 idx;

    o->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    o->unk31[1] = 0xFF; /* nothing can hit it */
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
        attacker = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
        if (attacker == NULL) {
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
        } else {
            /* Which way is the attacker? Within a quarter turn of straight ahead: face them and use the "hit from the
               front" animation. Otherwise turn its back to them and use the "hit from behind" one. Each body type
               (motionGroup) has its own pair in the table. */
            yaw = Geom_HeadingTo(o->pos, attacker->pos);
            if (flAbs((s16)(yaw - o->rot[1])) < 16384.0f) {
                idx = (u8)o->motionGroup * 2;
                o->rot[1] = yaw;
            } else {
                idx = (u8)o->motionGroup * 2 + 1;
                o->rot[1] = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00718F50[idx]);
            request_random_actor_sound_variant(o); /* one of two sounds, at random */
            /* the hit effect on a random part of the body */
            Effect_HitOnRandomBodyPart(o);
        }
        break;
    case 1:
        /* Piece 1: play the death animation to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        /* Piece 2: dead. The "down" status marks (0x140; File 1 uses 0x120), no health, items dropped; on to action 4,
           step 4, with no movement left over from the animation (unk4E4, the animation's own movement, cleared). */
        o->status |= 0x140;
        o->hp = 0; /* no health left */
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

/* A character is killed by an attack: the same as Char_DieFromAttackA, with this copy's table of death animations
   (D_00718FD0).
   When it runs: as Char_DieFromAttackA, from its own place in File 2's step tables.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_DieFromAttackC(DrawObjFull *o) {
    DrawObjFull *attacker;
    s16 yaw;
    s16 idx;

    o->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    o->unk31[1] = 0xFF; /* nothing can hit it */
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
        attacker = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
        if (attacker == NULL) {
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
        } else {
            /* Which way is the attacker? Within a quarter turn of straight ahead: face them and use the "hit from the
               front" animation. Otherwise turn its back to them and use the "hit from behind" one. Each body type
               (motionGroup) has its own pair in the table. */
            yaw = Geom_HeadingTo(o->pos, attacker->pos);
            if (flAbs((s16)(yaw - o->rot[1])) < 16384.0f) {
                idx = (u8)o->motionGroup * 2;
                o->rot[1] = yaw;
            } else {
                idx = (u8)o->motionGroup * 2 + 1;
                o->rot[1] = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00718FD0[idx]);
            request_random_actor_sound_variant(o); /* one of two sounds, at random */
            /* the hit effect on a random part of the body */
            Effect_HitOnRandomBodyPart(o);
        }
        break;
    case 1:
        /* Piece 1: play the death animation to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        /* Piece 2: dead. The "down" status marks (0x140; File 1 uses 0x120), no health, items dropped; on to action 4,
           step 4, with no movement left over from the animation (unk4E4, the animation's own movement, cleared). */
        o->status |= 0x140;
        o->hp = 0; /* no health left */
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

/* A character is killed by an attack: the same as Char_DieFromAttackA, with this copy's table of death animations
   (D_00719020).
   When it runs: as Char_DieFromAttackA, from its own place in File 2's step tables.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_DieFromAttackD(DrawObjFull *o) {
    DrawObjFull *attacker;
    s16 yaw;
    s16 idx;

    o->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    o->unk31[1] = 0xFF; /* nothing can hit it */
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
        attacker = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
        if (attacker == NULL) {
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
        } else {
            /* Which way is the attacker? Within a quarter turn of straight ahead: face them and use the "hit from the
               front" animation. Otherwise turn its back to them and use the "hit from behind" one. Each body type
               (motionGroup) has its own pair in the table. */
            yaw = Geom_HeadingTo(o->pos, attacker->pos);
            if (flAbs((s16)(yaw - o->rot[1])) < 16384.0f) {
                idx = (u8)o->motionGroup * 2;
                o->rot[1] = yaw;
            } else {
                idx = (u8)o->motionGroup * 2 + 1;
                o->rot[1] = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00719020[idx]);
            request_random_actor_sound_variant(o); /* one of two sounds, at random */
            /* the hit effect on a random part of the body */
            Effect_HitOnRandomBodyPart(o);
        }
        break;
    case 1:
        /* Piece 1: play the death animation to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        /* Piece 2: dead. The "down" status marks (0x140; File 1 uses 0x120), no health, items dropped; on to action 4,
           step 4, with no movement left over from the animation (unk4E4, the animation's own movement, cleared). */
        o->status |= 0x140;
        o->hp = 0; /* no health left */
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

/* A character is killed by an attack: the same as Char_DieFromAttackA, with this copy's table of death animations
   (D_007190C0).
   When it runs: as Char_DieFromAttackA, from its own place in File 2's step tables.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_DieFromAttackE(DrawObjFull *o) {
    DrawObjFull *attacker;
    s16 yaw;
    s16 idx;

    o->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    o->unk31[1] = 0xFF; /* nothing can hit it */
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
        attacker = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
        if (attacker == NULL) {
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
        } else {
            /* Which way is the attacker? Within a quarter turn of straight ahead: face them and use the "hit from the
               front" animation. Otherwise turn its back to them and use the "hit from behind" one. Each body type
               (motionGroup) has its own pair in the table. */
            yaw = Geom_HeadingTo(o->pos, attacker->pos);
            if (flAbs((s16)(yaw - o->rot[1])) < 16384.0f) {
                idx = (u8)o->motionGroup * 2;
                o->rot[1] = yaw;
            } else {
                idx = (u8)o->motionGroup * 2 + 1;
                o->rot[1] = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_007190C0[idx]);
            request_random_actor_sound_variant(o); /* one of two sounds, at random */
            /* the hit effect on a random part of the body */
            Effect_HitOnRandomBodyPart(o);
        }
        break;
    case 1:
        /* Piece 1: play the death animation to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        /* Piece 2: dead. The "down" status marks (0x140; File 1 uses 0x120), no health, items dropped; on to action 4,
           step 4, with no movement left over from the animation (unk4E4, the animation's own movement, cleared). */
        o->status |= 0x140;
        o->hp = 0; /* no health left */
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}
