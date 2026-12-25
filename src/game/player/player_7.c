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

/* The control check of action 1, step 0xBA (File 1's list of control checks, D_006DDB30, one per step): runs every
   frame beside the step. Steps 0xB9 to 0xBD are one mash hold (others see motion kind 0x2A): the character is held
   in a scripted pose and the player breaks out by pressing buttons fast (Player_StartAction1StepB9Mash60 starts it
   with a count of 60). What holds the character is not shown here. Pressing run ends the hold at once (step 0xBC,
   the closing animation). A press that lowers the mash count (Player_ReduceMashCount) moves it on to step 0xBB. Out: 1
   when run ended it, else 0.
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

/* The control check of action 1, step 0xBB of the mash hold (D_006DDB30): runs every frame beside the step. Once the
   mash count is used up and the animation reaches the point its maker marked in it (an event mark, 0x40 on the main
   animation layer, a frame set inside the animation file), the character goes on to step 0xBC, the closing
   animation. Out: 0.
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

/* Action 1, step 0xBA of the mash hold (File 1's step table D_006DED10): the character plays the held pose's looping
   animation (kept in D_006D5928; others see motion kind 0x2A) and stays in it while the player mashes; nothing can
   hit it and walls do not stop it. Its control check (Mash_InterruptToStepBC) moves it on. An animation change ordered
   from outside starts the step again. Runs every frame while the character is in the step.
   Name: worked out from what it does.
   Pieces (act[2]): 0 sets up and runs on into 1 (no break); 1 starts the animation; 2 plays it.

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

/* Action 1, step 0xBB of the mash hold (D_006DED10): the same as step 0xBA with the second held animation (kept in
   D_006D5930), the one the character plays after the player's first press. Its control check (Mash_EnterStepBC) moves
   it on when the count is used up. Runs every frame while the character is in the step.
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

/* Action 1, step 0xBC of the mash hold (D_006DED10): the character breaks out, playing the closing animation (kept in
   D_006D5938; others see motion kind 0x2A) to its end, then goes back to normal standing (action 1, step 0, the
   standing animation 0x2050 blended in over 10 animation frames). Runs every frame while the character is in the
   step.
   Name: worked out from what it does.
   Pieces (act[2]): 0 sets up and runs on into 1 (no break); 1 starts the animation; 2 plays it to its end; 3 stands.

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
        o->actionFlags &= ~1; /* action flag 1 off: its body no longer tilts toward lying flat */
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

/* Action 1, step 0xBD of the mash hold (D_006DED10): the same as step 0xBC with a second closing animation (kept in
   D_006D5940); what makes the game pick this ending instead of 0xBC's is not shown here. Runs every frame while the
   character is in the step.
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

/* Starts animation number `motion` of the player's own animation set (its second set) on one animation layer (a
   layer moves one group of the body's parts), at animation frame `start`, blending into it from the old pose over
   `blend` animation frames, and notes the animation's number in that layer's record. The player's door and step code
   uses it (player.c, step_to_door_spot.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_StartOwnMotion(DrawObjFull *o, s32 motion,
                                                                                    u16 layer, f32 start,
                                                                                    f32 blend) {
    Actor_StartMotionTrack(o, o->motions[1], motion, layer, start, blend);
    /* note the animation's number in the layer's record (each layer's record is 32 bytes; the number sits at 0x1F2
       of the character for layer 0). match: (kept this way to rebuild the original exactly) written by its place. */
    FIELD((u8 *)(layer << 5) + (s32)o, s16, 0x1F2) = motion;
}

/* Sets up an effect (a short-lived picture, such as smoke or a spark) that follows a character or thing: its draw
   settings, a size of 1 in every direction, its timer at 0, shown; moves it on to its next stage and clears the first
   22 bytes of its own working numbers (scratch). Runs in the first stage of such effects (the following effects of
   player_following_effects.c). What it looks like on screen depends on the effect.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Effect_InitFollowerRender(DrawObjFull *o, void *scratch) {
    /* its draw settings (a set of yes-or-no choices for how it is drawn; which is which is not known yet) */
    FIELD(o, u32, 0x200) = 0x2C083;
    /* full size, and four more of its numbers at 1 or 0 (what each does is not known yet) */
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
    /* its picture's record: entry unk30 of a table of 64-byte records (D_003065F8) */
    FIELD(o, u8 *, 0x1F0) = D_003065F8[0] + (o->unk30 << 6);
    memset(scratch, 0, 0x16);
}

/* Counts how many items of one kind (`code`, the item number) a character carries: in its 4 hand slots and in the 32
   slots of its extra item store (extraItems). A room-script job (one running task of a room script) uses it to count
   our player's daylight items (item 0x138).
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

/* Answers 1 when our player (player 0 offline, this machine's player online) is in the game and has flag 0x1000, else
   0. What flag 0x1000 stands for is not known yet: the virus gauge does not grow while it is set
   (Char_ChangeVirusGauge). The same room job asks it. The name is a number; it is listed for a rename once the flag
   is named.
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
/* File 1's health change. Mode 0 takes delta off (not while status bit 0x400000 is on: then it cannot be hurt; what
   sets that bit is not known yet); mode 1 adds it. Health never goes above the most it can have (maxHp). Out: 1 when
   mode 0 left no health, else 0. Runs when a character is hurt or healed on the machine that runs it
   (Char_ChangeHealthIfOurs); the player sees the health change on the status screen.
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
   computer character online on the machine of the first player in its room (the room's owner). When the character is
   in another room, it also marks it dying when no health is left (the dying status bits: 0x18 in File 1, 0x8 in File
   2) and works out its condition (fine, caution or danger) again. Out: 1 when no health is left. Hurt steps and other
   health changes call it (hurt.c, player.c and others).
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
   (2 in File 2), run, confirm or control 0x200 (the mask 0x230) 2 (1 in File 2). A computer-run
   partner offline rolls its own amount (roll_periodic_reduction). Runs each frame
   a character is grabbed or held (Player_ReduceMashCount and the enemies' grab steps).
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

/* For a player in another room, so you hear what it does: mode 0 plays the sound of the item in its hand (its first
   item sound); mode 1 plays its second item sound while it is in action 2, step 2 (what that step is
   in the game is not known yet). Runs when an online update about that player arrives (receive_char_update.c).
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
   marks it out (status bit 4, File 2 0x200, and flag 0x20000000; both stay on afterwards), sends its state as room 0
   and action 1, step 0x30 (hiding, Char_HideAtAction1Step30), drops what it holds and sends that too, then puts back
   its action and room here, so on this machine it carries on where it was.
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

/* Once a frame for an effect that sets off another effect again and again: when
   its delay (timer0, in frames at 30 a second) runs out, it starts the effect whose number it keeps (unk23E) at its
   own place and turn, and starts the delay again from timer1. Its callers are not in C yet, so which effects use it is
   not shown here.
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
