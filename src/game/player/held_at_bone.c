// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > held_at_bone.c */
/* A character caught and held up by an enemy.

   How to read it: act[0] is the character's action (5 is "hurt by a strong hit"), act[1] the step of that action (4
   here) and act[2] how far through the step it is. The game calls the step's function once a frame. A "bone" is one
   joint of a model's skeleton; the held character is kept at one bone of the enemy, HOLD_BONE.

   How the games differ: File 2 fixes the bone as number 20 and adds a sound.

   Games: Both games.
   Versions: Japanese. */

#include "grabbed.h"
#include "held_at_bone.h"
#include "enums/actor_type.h"

/* A character is held up by the enemy that caught it.

   What the player sees: the enemy catches the character and holds it; the character is pulled to the enemy's grip and
   is hurt once, then again each time the held animation loops, until the enemy lets go (when it says so, or when
   it is hurt itself). The character falls and, if it still has more than 1 health point, gets up; if not it stays
   down and dies.
   When the game runs it: once a frame while the character is in action 5, step 4 (entry 4 of the tables the games
   run for a character held by an enemy).
   In: o, the character. Out: nothing; the character itself is changed.

   The pieces, by the number in o->act[2]:
        0        get ready: find the enemy and tie the two together
        1, 2     start the "held" animation and move towards the enemy's grip (1 runs straight on into 2)
        3        first hurt
        4        held: hurt again each time the animation comes round; wait for the enemy to let go
        5        let go: start the falling animation
        6        fall; with health left, start getting up (7); without, go to 8
        7        get up, then finished (0xFF)
        8, 9     lie down for good, then die
        0xFF     finished: stand again
   Name: worked out from what it does.

   How the games differ: File 2 plays the character's sound 24 at each hurt, and sets one movement flag fewer.

   Games: Both games.
   Versions: Japanese. */
void Char_HeldAtBone(DrawObjFull *o) {
    Vec3 to; /* where the enemy's grip is */
    Vec3 dir; /* the way from the character to the enemy */
    Enemy *by = NULL; /* the enemy that holds it */
    DrawObjFull *who; /* the enemy, as first looked up */
    f32 near; /* how far from the enemy it is, as a share of 150 units (0 to 1) */
    u8 step = o->act[2]; /* the piece this frame began at, to see whether it changes */

    /* For this frame: it moves as far as its animation does (flag 8); File 1 also makes it impossible to hit (flag
       4). */
    o->moveFlags |= VER(0xC, 8);
    o->noHitTimer = NO_HIT_FOREVER;
    /* If it was just told to change its animation, the hold is over: stand again. */
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    /* After the first piece, check each frame whether the hold must end early. */
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj]; /* the enemy, from the table of enemy groups */
        /* No enemy: finished. (by is a place in the enemy table, so it is never NULL; the test is the original's.) */
        if (by == NULL) {
            o->act[2] = 0xFF;
        }
        /* A player's character the enemy is no longer after: finished. */
        if (o->type == ACTOR_TYPE_PLAYER) {
            if (by->targetIndex != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        /* The enemy has stopped its holding move: go to "let go" (piece 5), unless already there. */
        if (!Enemy_HasActionTwoFlag(by) && o->act[2] < 5) {
            o->act[2] = 5;
        }
        /* The enemy was hurt while the held animation is at its end: let go. */
        if (o->grabSignal == GRAB_ENEMY_HURT && o->act[2] == 4 &&
            !(o->motionTracks[0].frame < o->motionTracks[0].unk8)) {
            o->act[2] = 5;
        }
    }
    /* (Online) if the piece changed, tell the other players' machines. */
    if (o->act[2] != step) {
        Char_SendUpdate(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: get ready. */
        o->act[2]++;
        o->motionKind = 0xB0; /* what others see it doing: 0xB0, "held by an enemy" */
        o->startingMotion = 1;
        Char_SaveStart(o);
        o->grabTimer = 0; /* the timer and the signal between the two start clear */
        o->grabSignal = 0;
        o->unkB9D[2] = 0;
        who = Char_Get(o->hitterType, o->hitterIndex); /* who caught it: from its hit record */
        /* Nobody there: stand again. */
        if (who == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        /* Tie the two together: each notes the other, the enemy is marked as holding someone, told "caught", and told
           this is hold number 5. */
        o->unkB24 = who;
        o->grabPartner = who->character;
        who->grabHeld = 1;
        who->grabSignal = GRAB_CAUGHT;
        who->grabPartner = o->kind;
        who->unkB24 = o;
        who->grabKind = 5;
        /* The animation must not move the character this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 1:
        /* Piece 1 runs straight on into piece 2 (no "break"). */
        o->act[2]++;
    case 2:
        /* Piece 2: start the "held" animation. */
        o->act[2]++;
        o->timer1 = 0;
        o->timer2 = 0;
        or_primary_motion_track_flags_82(o);
        /* How far is the enemy, on the flat (up-down is left out)? As a share of 150 units, at most 1. */
        dir.x = by->pos[0] - o->pos[0];
        dir.y = by->pos[1] - o->pos[1];
        dir.z = by->pos[2] - o->pos[2];
        /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: the height is
           cleared through the list form, which keeps the three numbers where the original keeps them. */
        ((f32 *)&dir)[1] = 0.0f;
        near = flAbs(flvecCalcLength((f32 *)&dir)) / 150.0f;
        near = near > 1.0f ? 1.0f : near;
        flvecNormalize((f32 *)&dir);
        /* Blend two animations, "held from near" and "held from afar", by that distance. */
        Char_BlendTwoMotions(o, &gHeldAtBoneMotions[(u8)o->motionGroup * 4],
                             &gHeldAtBoneMotions[(u8)o->motionGroup * 4 + 1], 1.0f - near);
        /* Move towards the enemy's grip (the bone's place), keeping the character's own height. Each call moves it
           part of the way. */
        to.x = ACTOR_BONES(by)[HOLD_BONE]->world[3][0];
        to.z = ACTOR_BONES(by)[HOLD_BONE]->world[3][2];
        to.y = o->pos[1];
        interpolate_position_smooth(o->pos, o->pos, (f32 *)&to, 1.0f, 2.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 3:
        /* Piece 3: keep the animation and the easing going, and take the first hurt (hit kind 0x10). */
        o->act[2]++;
        advance_four_tracks_then_blend(o, 1.0f, o->motionTracks[0].weight);
        to.x = ACTOR_BONES(by)[HOLD_BONE]->world[3][0];
        to.z = ACTOR_BONES(by)[HOLD_BONE]->world[3][2];
        to.y = o->pos[1];
        interpolate_position_smooth(o->pos, o->pos, (f32 *)&to, 1.0f, 2.0f);
        Char_TakeHitByKind(o, 0x10);
#ifdef VERSION_F2
        request_class0_actor_sound(o, 24);
#endif
        break;
    case 4:
        /* Piece 4: each time the animation comes round (the answer 2: the animation has looped), another hurt (hit
           kind 0x11). */
        if ((u8)advance_four_tracks_then_blend(o, 1.0f, o->motionTracks[0].weight) == 2) {
            Char_TakeHitByKind(o, 0x11);
#ifdef VERSION_F2
            request_class0_actor_sound(o, 24);
#endif
        }
        /* Now exactly at the grip. */
        o->pos[0] = ACTOR_BONES(by)[HOLD_BONE]->world[3][0];
        o->pos[2] = ACTOR_BONES(by)[HOLD_BONE]->world[3][2];
        /* The enemy signals the end of the hold: let go next frame. */
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2]++;
        }
        break;
    case 5:
        /* Piece 5: tell the enemy the character is free, and start the falling animation. */
        by->grabAnswer = GRAB_ESCAPED;
        or_primary_motion_track_flags_82(o);
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldAtBoneMotions[(u8)o->motionGroup * 4 + 2]);
        break;
    case 6:
        /* Piece 6: play the fall. If it ends, go to piece 8 (stay down). */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 8;
            return;
        }
        /* With more than 1 health point, at frame 21 of the fall: start getting up (piece 7). */
        if (o->hp > 1 && IS_AT_RISING_FRAME(o)) {
            o->act[2]++;
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldAtBoneMotions[(u8)o->motionGroup * 4 + 3]);
        }
        return;
    case 7:
        /* Piece 7: play the get-up to its end; then finished. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 8:
        /* Piece 8: lower the head to the ground and start the lying animation (0x1043). */
        o->act[2]++;
        set_head_node_height_by_mode(o, 0);
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
        break;
    case 9:
        /* Piece 9: when it ends, take off the "falling dead" mark (status bit 0x40000; File 2 0x100000), which the
           Leechman's hold puts on as a character falls dead (what else reads it is not traced yet). A computer-run
           person drops what it holds and goes to the dead action (4). A player's character is handed to
           Char_PickEndAction, which decides between dying and being put down. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->status &= VER(~0x40000, ~0x100000);
            if (o->type == ACTOR_TYPE_NPC) {
                Char_DropHeldItems(o, 0);
                o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 10;
                o->act[3] = 0;
                Char_SaveStart(o);
                Char_SendUpdate(o, 1);
            } else {
                Char_PickEndAction(o, 10);
            }
        }
        break;
    case 0xFF:
        /* Finished: one second in which it cannot be hit, and stand again. */
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 10.0f);
        break;
    }
}
