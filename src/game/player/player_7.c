/* BOTH GAMES | game > player > player_7.c */
/* The steps of one button-mash hold (action 1, steps 0xBA to 0xBD, File 1) and odds and ends of players: changing
   health, how much a press counts against a grab, sounds of a player in another room, leaving for a while, counting
   items, and two effect helpers. Frames are 30 a second.

   Games: Both games.
   Versions: Japanese. */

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

/* Action 1, step 0xBA's control check (File 1's table D_006DDB30), once a frame while the character holds motion kind
   0x2A (steps 0xB9 to 0xBD, a sequence where the player mashes buttons). Pressing run ends the hold: step 0xBC. Any
   button press that lowers the mash count (Player_ReduceMashCount) moves it to step 0xBB. Out: 1 when run ended it,
   else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Action 1, step 0xBB's control check (D_006DDB30): once the mash count is used up and the animation reaches its event
   mark 0x40, the character goes on to step 0xBC. Out: 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Mash_EnterStepBC(DrawObjFull *o) {
    if (Player_ReduceMashCount(o) <= 0) {
        if (o->motionTracks[0].event & 0x40) {
            ENTER_ACTION_ONE(o, 0xBC);
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
    }
    return 0;
}

/* Action 1, step 0xBA (File 1's step table D_006DED10): the character plays the held animation D_006D5928 (motion kind
   0x2A) and stays in it, cannot be hit, and is not stopped by walls. Its control check (Mash_InterruptToStepBC) moves
   it on. An animation change ordered from outside starts the step again.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Action 1, step 0xBB (D_006DED10): the same as step 0xBA with the animation D_006D5930. Its control check
   (Mash_EnterStepBC) moves it on.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Action 1, step 0xBC (D_006DED10): the character plays the closing animation D_006D5938 (motion kind 0x2A) to its end,
   then goes back to normal standing (action 1, step 0, the standing animation 0x2050 blended in over 10 animation
   frames).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Action 1, step 0xBD (D_006DED10): the same as step 0xBC with the animation D_006D5940.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Starts animation motion from the player's own animation set (motions[1]) on one animation layer, from frame start
   with a blend of blend animation frames, and writes the motion's number on that layer. The player's door and step code
   uses it (player.c, step_to_door_spot.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_StartOwnMotion(DrawObjFull *o, s32 motion,
                                                                                    u16 layer, f32 start,
                                                                                    f32 blend) {
    Actor_StartMotionTrack(o, o->motions[1], motion, layer, start, blend);
    FIELD((u8 *)(layer << 5) + (s32)o, s16, 0x1F2) = motion;
}

/* Sets up an effect that follows something: drawn at full size (scale 1) and shown, its counters at the start; moves it
   on to its next action and clears 22 bytes of its work area (scratch). The effects' first steps call it.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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

/* Counts the items of kind code a character carries: its 4 item slots and the 32 slots of extraItems. A room job uses
   it to count our player's daylight items (item 0x138).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Whether our player (player 0 offline, this machine's player online) is in the game and has flag 0x1000. Out: 1 yes, 0
   no. The same room job asks it.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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
/* Changes a character's health. Mode 0 takes delta off (not while status bit 0x400000 is on: then it cannot be hurt);
   mode 1 adds it. Health never goes above the most it can have (maxHp). Out: 1 when mode 0 left no health, else 0.
   Name: worked out from what it does.
   How the games differ: File 2's is in player_38_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Changes a character's health (Char_ChangeHealth) only on the machine that runs it: a player on its own machine, a
   partner (NPC) on the room's owner online. When the character is in another room, it also marks it dying when no
   health is left (status 0x18 in File 1, 0x8 in File 2) and works out its condition (fine, caution or danger) again.
   Out: 1 when no health is left. Hurt steps and other health changes call it (hurt.c, player.c and others).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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

/* How much this frame's presses take off a held character's button-mash count: a direction pressed counts 1 in File 1
   (2 in File 2), an action button (0x230) 2 (1 in File 2). A computer-run partner offline rolls its own amount
   (roll_periodic_reduction). Player_ReduceMashCount and the enemies' grab steps use it.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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

/* For a player in another room, so you hear what it does: mode 0 plays the sound of the item in hand, mode 1 plays its
   sound 1 while it is in action 2, step 2. Runs when an online update about that player arrives
   (receive_char_update.c).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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
/* Tells the other players' machines that our character has left (a room script makes the player leave for a while):
   marks it out (status 4, flag 0x20000000), sends its state as room 0 and action 1, step 0x30, drops what it holds and
   sends that too, then puts back its real status, action and room here.
   Name: worked out from what it does.
   How the games differ: File 2's is in player_30_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Once a frame for an effect that sets off another effect again and again: when its delay (timer0, frames at 30 a
   second) runs out, it starts effect unk23E at its own place and turn, and starts the delay again from timer1. Its
   callers are not in C yet.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void tick_delayed_effect_spawner(Obj250L *e) {
    if (e->timer0-- < 0) {
        instantiate_table_driven_render_effect_or_delayed_effect_spawner(e->unk23E, (s32)e->mtx, (f32 *)&e->pos,
                                                                         (s16 *)e->unk90);
        e->timer0 = e->timer1;
    }
}
