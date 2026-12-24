/* FILE 2 ONLY | game > player > hurt > hurt_die_from_attack_f2.c */
/* Characters killed by an attack (File 2): each turns toward or away from the attacker and plays its death. */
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

/* Kills a character with an attack: turns it toward or away from the attacker, plays the motion its own table gives
   for that side, then drops its items and leaves it dead (action 4, step 4). Without an attacker it goes back to
   standing. One of five copies that differ only in that table (A to E, in address order).
   File 2 only. */
void Char_DieFromAttackA(DrawObjFull *o) {
    DrawObjFull *attacker;
    s16 yaw;
    s16 idx;

    o->moveFlags |= 8; /* for this frame: its animation moves it unscaled */
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x90; /* what others see it doing: "being shoved or knocked over" */
        o->unk_D10 = 1; /* 1 while a special animation is being started */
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
            yaw = Geom_HeadingTo(o->pos, attacker->pos);
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = (u8)o->motionGroup * 2;
                o->unk92 = yaw;
            } else {
                idx = (u8)o->motionGroup * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00718EE0[idx]);
            request_random_actor_sound_variant(o); /* one of two sounds, at random */
            /* the hit effect on a random part of the body */
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        o->status |= 0x140;
        o->hp = 0; /* no health left */
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: "dying" */
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

/* Kills a character with an attack, the same as Char_DieFromAttackA with the motion table of the second copy.
   File 2 only. */
void Char_DieFromAttackB(DrawObjFull *o) {
    DrawObjFull *attacker;
    s16 yaw;
    s16 idx;

    o->moveFlags |= 8; /* for this frame: its animation moves it unscaled */
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x90; /* what others see it doing: "being shoved or knocked over" */
        o->unk_D10 = 1; /* 1 while a special animation is being started */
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
            yaw = Geom_HeadingTo(o->pos, attacker->pos);
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = (u8)o->motionGroup * 2;
                o->unk92 = yaw;
            } else {
                idx = (u8)o->motionGroup * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00718F50[idx]);
            request_random_actor_sound_variant(o); /* one of two sounds, at random */
            /* the hit effect on a random part of the body */
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        o->status |= 0x140;
        o->hp = 0; /* no health left */
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: "dying" */
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

/* Kills a character with an attack, the same as Char_DieFromAttackA with the motion table of the third copy.
   File 2 only. */
void Char_DieFromAttackC(DrawObjFull *o) {
    DrawObjFull *attacker;
    s16 yaw;
    s16 idx;

    o->moveFlags |= 8; /* for this frame: its animation moves it unscaled */
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x90; /* what others see it doing: "being shoved or knocked over" */
        o->unk_D10 = 1; /* 1 while a special animation is being started */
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
            yaw = Geom_HeadingTo(o->pos, attacker->pos);
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = (u8)o->motionGroup * 2;
                o->unk92 = yaw;
            } else {
                idx = (u8)o->motionGroup * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00718FD0[idx]);
            request_random_actor_sound_variant(o); /* one of two sounds, at random */
            /* the hit effect on a random part of the body */
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        o->status |= 0x140;
        o->hp = 0; /* no health left */
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: "dying" */
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

/* Kills a character with an attack, the same as Char_DieFromAttackA with the motion table of the fourth copy.
   File 2 only. */
void Char_DieFromAttackD(DrawObjFull *o) {
    DrawObjFull *attacker;
    s16 yaw;
    s16 idx;

    o->moveFlags |= 8; /* for this frame: its animation moves it unscaled */
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x90; /* what others see it doing: "being shoved or knocked over" */
        o->unk_D10 = 1; /* 1 while a special animation is being started */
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
            yaw = Geom_HeadingTo(o->pos, attacker->pos);
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = (u8)o->motionGroup * 2;
                o->unk92 = yaw;
            } else {
                idx = (u8)o->motionGroup * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00719020[idx]);
            request_random_actor_sound_variant(o); /* one of two sounds, at random */
            /* the hit effect on a random part of the body */
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        o->status |= 0x140;
        o->hp = 0; /* no health left */
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: "dying" */
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

/* Kills a character with an attack, the same as Char_DieFromAttackA with the motion table of the fifth copy.
   File 2 only. */
void Char_DieFromAttackE(DrawObjFull *o) {
    DrawObjFull *attacker;
    s16 yaw;
    s16 idx;

    o->moveFlags |= 8; /* for this frame: its animation moves it unscaled */
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x90; /* what others see it doing: "being shoved or knocked over" */
        o->unk_D10 = 1; /* 1 while a special animation is being started */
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
            yaw = Geom_HeadingTo(o->pos, attacker->pos);
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = (u8)o->motionGroup * 2;
                o->unk92 = yaw;
            } else {
                idx = (u8)o->motionGroup * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_007190C0[idx]);
            request_random_actor_sound_variant(o); /* one of two sounds, at random */
            /* the hit effect on a random part of the body */
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        o->status |= 0x140;
        o->hp = 0; /* no health left */
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: "dying" */
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}
