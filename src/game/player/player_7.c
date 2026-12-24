/* BOTH GAMES | game > player > player_7.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "job.h"
#include "game.h"
#include "zonerec.h"
#include "relation.h"
#include "uiscreen.h"
#include "motion.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "hurt_terminal_step.h"
#include "caterpillar_init_f1.h"
#include "game_player_decls.h"
#include "player_7_decls.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void memset(void *dst, int c, u32 n);
s32 Char_ChangeHealth(DrawObjFull *o, s32 delta, s32 mode);

void Char_SendOwnUpdate(DrawObjFull *o, u8 kind);

/* Puts the actor in substate 0xBC when a control bit is held, or in 0xBB when its metric has changed; returns 1
   for 0xBC and 0 otherwise.
   File 1 only. */
s32 Mash_InterruptToStepBC(DrawObjFull *o) {
    u8 metric = o->struggle;

    if (o->ctrl.pressed & CTRL_RUN) {
        ENTER_ACTION_ONE(o, 0xBC);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    if (metric != Player_ReduceMashCount(o)) {
        ENTER_ACTION_ONE(o, 0xBB);
        Char_SaveStart(o); /* remember where it stands as this begins */
    }
    return 0;
}

/* Puts the actor in action 1, substate 0xBC once its metric has run out and a flag is set; returns 0.
   File 1 only. */
s32 Mash_EnterStepBC(DrawObjFull *o) {
    if (Player_ReduceMashCount(o) <= 0) {
        if (o->motionTracks[0].event & 0x40) {
            ENTER_ACTION_ONE(o, 0xBC);
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
    }
    return 0;
}

/* Plays the motion D_006D5928 of action 0x2A and stays in it.
   File 1 only. */
void Char_PlayHoldMotion1(DrawObjFull *o) {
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
        o->motionKind = 0x2A; /* what others see it doing: number 0x2A (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5928);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Plays the motion D_006D5930 of action 0x2A and stays in it.
   File 1 only. */
void Char_PlayHoldMotion2(DrawObjFull *o) {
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
        o->motionKind = 0x2A; /* what others see it doing: number 0x2A (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5930);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Plays the motion D_006D5938 of action 0x2A, then puts the actor back in action 1, standing (motion 0x2050).
   File 1 only. */
void Char_PlayMotionThenIdle1(DrawObjFull *o) {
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
        o->motionKind = 0x2A; /* what others see it doing: number 0x2A (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5938);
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

/* As Char_PlayMotionThenIdle1, with the motion D_006D5940.
   File 1 only. */
void Char_PlayMotionThenIdle2(DrawObjFull *o) {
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
        o->motionKind = 0x2A; /* what others see it doing: number 0x2A (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5940);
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

/* Starts a motion of the player's own set (motions[1]) on a layer and records its id there.
   File 1 only. */
void Player_StartOwnMotion(DrawObjFull *o, s32 motion,
                                                                                    u16 layer, f32 start,
                                                                                    f32 blend) {
    Actor_StartMotionTrack(o, o->motions[1], motion, layer, start, blend);
    FIELD((u8 *)(layer << 5) + (s32)o, s16, 0x1F2) = motion;
}

/* Sets up a follower's render fields (scale 1, visible), moves it to its next action and clears a 22-byte scratch
   area.
   Both games. */
void Effect_InitFollowerRender(DrawObjFull *o, void *scratch) {
    FIELD(o, u32, 0x200) = 0x2C083;
    o->scale[2] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[0] = 1.0f;
    FIELD(o, f32, 0x210) = 1.0f;
    FIELD(o, f32, 0x20C) = 1.0f;
    o->motionTracks[1].endFrame = 1.0f;
    FIELD(o, f32, 0x214) = 0.0f;
    o->timer0 = 0;
    o->visible = 1; /* drawn */
    o->motionTracks[2].frame = 1.0f;
    FIELD(o, f32, 0x220) = 1.0f;
    o->act[0]++;
    FIELD(o, u8 *, 0x1F0) = D_003065F8[0] + (o->unk30 << 6);
    memset(scratch, 0, 0x16);
}

/* How many items of id code are among the character's 4 extra items and the 32 at 0xC88.
   File 1 only. */
s32 Char_CountItem(DrawObjFull *o, u16 code) {
    s32 n = 0;
    u32 i;
    u8 id;

    for (i = 0; i < 4; i++) {
        id = o->items[i];
        if (id != 0 && code == gRoomItems[id].itemId) {
            n++;
        }
    }
    for (i = 0; i < 32; i++) {
        id = o->extraItems[i];
        if (id != 0 && code == gRoomItems[id].itemId) {
            n++;
        }
    }
    return n;
}

/* Whether our player is active and has flag 0x1000.
   File 1 only. */
s32 Player_ActiveWithFlag1000(void) {
    u8 who;

    if (is_session_offline() == 1) {
        if (gPlayers[0].active != 0 && (gPlayers[0].flags & 0x1000)) {
            return 1;
        }
    } else {
        who = gGamePlayerNo[0];
        if (gPlayers[who].active != 0 && (gPlayers[who].flags & 0x1000)) {
            return 1;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/player_38_f2.c. */
/* Takes delta off the health (mode 0, not with status 0x400000) or adds it (mode 1), up to the maximum; returns 1
   when none is left.
   File 1 only. */
s32 Char_ChangeHealth(DrawObjFull *o, s32 delta, s32 mode) {
    switch ((s8)mode) {
    case 0:
        if (o->status & 0x400000) {
            return 0;
        }
        o->hp -= (s16)delta;
        if (o->hp <= 0) {
            o->hp = 0; /* no health left */
            return 1;
        }
        if (o->maxHp < o->hp) {
            o->hp = o->maxHp;
        }
        return 0;
    case 1:
        o->hp += (s16)delta;
        if (o->maxHp < o->hp) {
            o->hp = o->maxHp;
        }
        return 0;
    }
    return 0;
}

/* Changes the health of a character that is ours to run; for one in another room
   also its condition. Returns 1 when no health is left.
   Both games. */
s8 Char_ChangeHealthIfOurs(DrawObjFull *o, s32 delta, s32 mode) {
    s8 r;

    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        if (o->kind != gGamePlayerNo[0]) {
            return 0;
        }
        break;
    case ACTOR_TYPE_NPC:
        if (is_session_submode_1_or_2() == 1 && test_first_room_owner_by_session_mode(gGamePlayerNo[0]) == 0) {
            return 0;
        }
        break;
    }
    r = Char_ChangeHealth(o, delta, mode);
    if (o->room != gOptionsRoom[0]) {
        if (r == 1) {
            o->status |= VER(0x18, 0x8);
        }
        Player_SetHealthClass(o); /* work out fine / caution / danger from its health */
    }
    return r;
}

/* How much this frame's buttons take off the button-mash count: a direction 1 (File 2: 2) and an action button 2
   (File 2: 1). A partner's is rolled.
   Both games. */
u8 Player_MashReductionThisFrame(DrawObjFull *o) {
    u8 n = 0;
    u32 f;

    if (o->type == ACTOR_TYPE_PLAYER && is_session_offline() == 1 && o->isNpc != 0) {
        return roll_periodic_reduction(o);
    }
    f = o->ctrl.pressed;
    if (f & 0xF) {
        n += VER(1, 2);
    }
    if (f & 0x230) {
        n += VER(2, 1);
    }
    return n;
}

/* For a player in another room, plays the sound of the item in hand (mode 0), or sound 1 while in action 2, step 2
   (mode 1).
   Both games. */
void Player_PlayOffRoomSound(DrawObjFull *o, u8 mode) {
    if (o->room != gOptionsRoom[0]) {
        switch (mode) {
        case 0:
            play_other_room_character_sound(o, 0);
            break;
        case 1:
            if (o->act[0] == 2 && o->act[1] == 2) {
                play_other_room_character_sound(o, 1);
            }
            break;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_30_f2.c. */
/* Tells the other players that our character is out: sends its state as room 0 and action 1, substate 0x30, then what
   it drops, and puts back its status, action and room.
   File 1 only. */
void Player_LeaveRoomTemporarily(DrawObjFull *o) {
    u8 act0;
    u8 act1;
    u8 act2;
    u8 act3;
    s32 status;
    u16 room;

    if (is_locally_controlled_actor(o) != 0) {
        o->status |= VER(4, 0x200);
        o->flags |= 0x20000000;
        announce_own_player_left_room(o->kind); /* tell the other players' machines it has left its room */
        status = o->status;
        act0 = o->act[0];
        act1 = o->act[1];
        act2 = o->act[2];
        act3 = o->act[3];
        room = o->room;
        o->room = 0;
        o->act[0] = 1;
        o->act[1] = 0x30;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendOwnUpdate(o, 1);
        o->itemEvents = 0;
        Char_DropHeldItems(o, 0); /* drop what it holds */
        if (o->itemEvents != 0) {
            Char_SendOwnUpdate(o, 7);
            o->itemEvents = 0;
        }
        o->status = status;
        o->act[0] = act0;
        o->act[1] = act1;
        o->act[2] = act2;
        o->act[3] = act3;
        o->room = room;
    }
}

/* Counts down a delay and, when it runs out, starts an effect at its own position and reloads the delay.
   Both games. */
void tick_delayed_effect_spawner(Obj250L *e) {
    if (e->timer0-- < 0) {
        instantiate_table_driven_render_effect_or_delayed_effect_spawner(e->unk23E, (s32)e->mtx, (f32 *)&e->pos,
                                                                         (s16 *)e->unk90);
        e->timer0 = e->timer1;
    }
}
