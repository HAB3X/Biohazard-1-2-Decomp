/* BOTH GAMES | game > enemies > tentacle tip > shared_actions.c */
/* The tentacle tip (enemy type 55): its leap, clinging to a player and biting, being thrown off dead, dropping into the
   room, and choosing a target and a point to cling to. Both games build this file.

   How the games differ: where File 2 differs, #ifdef VERSION_F2 marks it.

When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece. The
   game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by gFrameStep (2
   in play), that number is in sixtieths of a second. Distances are game units.

   Each enemy keeps four small numbers, written act[0] to act[3]: act[0] is the action it is doing, act[1] the step of
   that action, act[2] the piece of that step, and act[3] a spare number a step may use (docs/GLOSSARY.md, "action").
   Steps and pieces are numbered from 0.

   Games: Both games.
   Versions: Japanese. */
// cc: mwcps2-3.0b52-030722 -O4,s -str readonly

#include "tentacle_tip.h"
#include "caterpillar_init_f1.h"
#include "enums/act_tentacle_tip.h"
#include "enums/actor_type.h"

/* Action 2, step 0: the tentacle tip leaps at its target. It winds up (animation 5), then jumps (animation 6). From
 frame 20 of the jump (two thirds of a second in, at 30 a second), touching a player lets it cling on (action 2,
   step 1). If the jump ends with no hold it waits (action 1, step 3).

   Runs every frame it is in action 2 (attack), step 0; you see it spring at a player. In: t, the tentacle tip. Out:
   nothing.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: only the hit mask differs: 0x848 in File 1, 0x48 in File 2. A hit mask is a set of on/off
   marks, one for each kind of thing the bite may hurt; which mark is which kind is not known yet.

   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (action 2, step 0 leap attack)
void TentacleTip_LeapAtTarget(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;

    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    /* Piece 0: wind up (animation 5, played at normal speed in piece 1). It also works out how far the leap will
       stretch (kept in unkC40): its wait (timer1) over 120, so a wait of 120 frames (4 seconds) leaps the animation's
       own distance and a longer wait leaps further. TentacleTip_ApplyRootMotion stretches the leap by it. */
    case 0:
        t->act[2]++; /* on to the next piece */
        TentacleTip_SelectMotion(t, 5, 0.0f);
        t->unkC40 = (f32)t->timer1 / 120.0f;
        break;
    case 1:
        /* Piece 1: when the wind-up ends, jump. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        /* Piece 2: start the jump; its body can now hurt what it touches (collMask2, the things its attack hits). */
        t->act[2]++; /* on to the next piece */
        t->timer3 = 0;
        TentacleTip_SelectMotion(t, 6, 0.0f);
        t->collMask2 = VER(0x848, 0x48);
        break;
    /* Piece 3: in the air. */
    case 3:
        t->noFloor = 1; /* it is not put on the floor */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            /* The jump ended with no hold: stop hurting and wait. */
            t->contactFlags |= 1;
            TentacleTip_StartActionSavingOld(t, 1, 3);
            t->collMask2 = 0;
        } else {
            /* At frame 20, once: its bite may land again (the lowest on/off mark of contactFlags, the 1, is turned
               off; while it is on, a touch does no harm) and it makes its jump sound (0x40). */
            if (t->timer3 == 0 && t->motionTracks[0].frame >= 20.0f) {
                t->timer3 = 1;
                t->contactFlags &= ~1;
                Sound_StartFromBank((SndOwner *)t, 0x40, 1);
            /* After frame 20: if it touched a player and finds a free point on them, cling on. */
            } else if (t->motionTracks[0].frame >= 20.0f &&
                       (s8)Enemy_HasTouchedCharacter(t) != 0) {
                if (TentacleTip_PickAttachNode(t) != 0) {
                    t->contactFlags |= 1;
                    TentacleTip_StartActionSavingOld(t, 2, 1);
                    t->collMask2 = 0;
                }
            /* At frame 50 (about 1.7 seconds in) it starts to fall, with the animation's own upward speed; gravity
               takes 2 game units a frame off that speed (gFrameStep, 2 in play). */
            } else if (t->motionTracks[0].frame == 50.0f) {
                tt->fallVel[1] = t->rootMove[1];
                t->accel[1] = (u32)gFrameStep;
            } else if (t->motionTracks[0].frame > 50.0f && t->pos[1] - t->floorY > 5.0f) {
                tt->fallVel[1] -= t->accel[1];
                t->pos[1] += tt->fallVel[1];
            }
        }
        /* Out of the water and about to go below the floor: land. */
        if (t->inWater == 0 && t->pos[1] + t->rootMove[1] < t->floorY) {
            t->contactFlags |= 1;
            t->noFloor = 0;
        }
        break;
    }
}

/* Action 2, step 1: the tentacle tip clings to a player and bites.

    What the player sees: the tip sticks to one point on the player's body (animation 7). Its bite animation repeats;
   it holds on for at most eleven times round and bites (sound 0x41) on the fifth and tenth, so two bites at most. The
   player can shake it off by pressing buttons fast; it also lets go when the player cannot be touched, goes down, or
   plays animation kind 0xA0 or 0xB0 (which moves those are is not known yet). It then drops off (animation 8), turns
   round (animation 9) and waits (action 1, step 3); if it has no health left it fades out.
   Runs every frame it is in action 2 (attack), step 1. In: t, the tentacle tip; its spare number (act[3]) holds the
   player and the point, packed as two numbers from 0 to 15 in one (TentacleTip_PickStepVariant packs them). Out:
   nothing.
   Name: worked out from what it does (first given by a fan's label list).

   The pieces, by the number in act[2]:
     0  start: unpack the player and the point; let go at once if it cannot follow them
     1  cling and bite
     2  let go and start the fall
     3  fall; at the end, fade out if dead
     4  turn round
     5  turn, then wait

   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (action 2, step 1 cling and bite)
void TentacleTip_ClingAndBite(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;
    Thing *target = t->target;
    f32 h;

    if (target == NULL) {
        return;
    }
    /* While it clings, walls do not stop it and nothing can hit it. */
    if (t->act[2] < 2) {
        t->moveFlags |= 1; /* for this frame: walls do not stop it */
        t->noHitTimer = 0xFF; /* nothing can hit it */
    }
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    /* Piece 0: start clinging. timer1 counts how many more times the bite animation may go round (10); timer0 is
       the grip left (60), which the player's button presses wear down. */
    case 0:
        t->act[2]++; /* on to the next piece */
        TentacleTip_SelectMotion(t, 7, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->timer1 = 10;
        t->timer0 = 60;
        tt->attachPlayer = (t->act[3] >> 4) & 0xF;
        tt->attachNode = t->act[3] & 0xF;
        if (TentacleTip_FollowAttachNode(t) == 0) {
            t->act[2] = 2;
        }
        break;
    case 1:
        /* Piece 1: let go when the player cannot be disturbed or is not on the floor, plays animation kind 0xA0 or
           0xB0, or has shaken it off (timer0 below 0). */
        if ((u8)Char_CannotBeDisturbed(
                (DrawObjFull *)target) != 0 ||
            Enemy_BothOnUnmarkedFloor(t) == 0) {
            t->act[2]++; /* on to the next piece */
        } else if (target->motionKind == 0xA0 || target->motionKind == 0xB0) {
            t->act[2]++; /* on to the next piece */
        } else if (t->timer0 < 0) {
            t->act[2]++; /* on to the next piece */
        /* Each time the bite animation goes round (Actor_AdvanceMotionTracks answers 2 when a repeating animation
           starts over): one time fewer left. When the count left is 5 or 0, the bite may land again (the lowest mark
           of contactFlags, the 1, turned off) with its sound. Below 0 it lets go. */
        } else if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            if (--t->timer1 < 0) {
                t->act[2]++; /* on to the next piece */
            } else if (t->timer1 % 5 == 0) {
                t->contactFlags &= ~1;
                Sound_StartFromBank((SndOwner *)t, 0x41, 1);
            }
        }
        t->timer0 -= /* the player's button presses this frame shake it loose */
            Player_MashReductionThisFrame((DrawObjFull *)target);
        TentacleTip_FollowAttachNode(t); /* stay on the point as the player moves */
        break;
    case 2:
        /* Piece 2: let go. Stand upright and drop from where it is, with no upward speed. The drop animation's
           speed (kept in unkC40): 20 sixtieths of a second of it (10 frames at 30 a second, after the divide by
           gFrameStep), shared over the frames of the fall. It no longer holds anyone. */
        t->act[2]++; /* on to the next piece */
        t->rot[0] = 0;
        TentacleTip_SelectMotion(t, 8, 0.0f);
        t->contactFlags |= 1;
        tt->fallVel[2] = 0.0f;
        tt->fallVel[0] = 0.0f;
        h = t->pos[1] - t->floorY;
        if (h <= 0.001f) {
            h = 0.001f;
        }
        TentacleTip_StartJumpOrFall(t, h, 0.0f);
        if (t->timer1 > 0) {
            f32 r = 20.0f;

            r /= (u32)gFrameStep;
            t->unkC40 = r / t->timer1;
        } else {
            t->unkC40 = 1.0f;
        }
        tt->attachPlayer = 0;
        tt->attachNode = 0;
        break;
    case 3:
        /* Piece 3: fall. When the drop ends: alive, go on; dead, fade out. */
        tt->fallVel[1] -= t->accel[1];
        Vec3_Add(t->pos, t->pos, tt->fallVel);
        if (--t->timer1 < 0) {
            t->pos[1] = t->floorY;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, t->unkC40) > 0) {
            if (t->hp > 0) {
                t->act[2]++; /* on to the next piece */
            } else {
                TentacleTip_StartActionSavingOld(t, 4, 3);
            }
        }
        break;
    case 4:
        /* Piece 4: turn round (half a turn) with animation 9. */
        t->act[2]++; /* on to the next piece */
        t->rot[1] += -0x8000;
        TentacleTip_SelectMotion(t, 9, 0.0f);
        break;
    case 5:
        /* Piece 5: when the turn ends, wait. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            TentacleTip_StartActionSavingOld(t, 1, 3);
        }
        break;
    }
}

/* Action 4, step 2: the tentacle tip, killed, is thrown. It flies (animation 0xC) at 10 game units a frame along the
   line between it and the one who killed it (partner), lands, then splashes (animation 0xD, three effects and sound
   0xC) and fades out (step 3).

    Runs every frame it is in action 4 (dying), step 2; you see it thrown off and splash down. In: t, the tentacle
   tip. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (action 4, step 2 recoil and death)
void TentacleTip_RecoilAndDie(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;
    Vec3 dir = {0.0f, 0.0f, 0.0f};
    Thing *src = t->partner;
    f32 len;
    f32 h;

    if (src == NULL) {
        return; /* nobody killed it: wait */
    }
    switch (t->act[2]) {
    case 0:
        /* Piece 0: face the killer and start the throw. The fall takes timer1 frames; the animation's speed (kept
           in unkC40) shares the whole animation over them. */
        t->act[2]++; /* on to the next piece */
        t->noFloor = 1; /* it is not put on the floor */
        t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)src->kind);
        TentacleTip_SelectMotion(t, 0xC, 0.0f);
        PointToPoint(&dir.x, t->pos, src->pos);
        len = flvecCalcLength(&dir.x);
        if (len > 0.0f) {
            Vec3_Scale(&dir.x, &dir.x, 10.0f / len);
        }
        *(Vec3 *)tt->fallVel = dir;
        h = t->pos[1] - t->floorY;
        if (h <= 0.001f) {
            h = 0.001f;
        }
        TentacleTip_StartJumpOrFall(t, h, 0.0f);
        if (t->timer1 > 0) {
            t->unkC40 = t->motionTracks[0].endFrame / (f32)t->timer1;
        } else {
            t->unkC40 = 1.0f;
        }
        Enemy_ForgetTargets(t);
        t->hp = 0; /* no health left */
        break;
    case 1:
        /* Piece 1: fall a frame; stop at the floor or when the time is up. */
        t->noFloor = 1; /* it is not put on the floor */
        tt->fallVel[1] -= t->accel[1];
        Vec3_Add(t->pos, t->pos, tt->fallVel);
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
        } else if (t->pos[1] < t->floorY) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, t->unkC40); /* move the animation on by one frame */
        break;
    case 2:
        /* Piece 2: the splash. */
        t->act[2]++; /* on to the next piece */
        TentacleTip_SelectMotion(t, 0xD, 0.0f);
        spawn_linked_effects_72_73_74((DrawObjFull *)t);
        request_spatial_actor_sound_bank12((DrawObjFull *)t, 0xC, 0);
        break;
    case 3:
        /* Piece 3: when the splash animation ends, fade out. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            TentacleTip_StartActionSavingOld(t, 4, 3);
        }
        break;
    }
}

/* How many players there are. */
extern s8 gCharacterCount;                   /* how many players */

/* Make the nearest player in its room its target: one who is in play, drawn, and in danger (the 2 mark of the
   player's status is on; what else that mark covers is not known yet). Its interest in that player goes to 0x1FFF
   (8191), the most.

   Runs when the tentacle tip looks for a target, from TentacleTip_PickTarget. In: t, the tentacle tip.
   Out: 1 when it found a player, 0 when not.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u8 TentacleTip_PickNearestPlayer(Thing *t) {
    u8 found = 0;
    s8 i;
    s8 best = -1;
    f32 bestDist = 10000; /* 10000 game units: further than any room, so the first player found is nearer */
    DrawObjFull *p = gPlayers;

    /* Each player in turn: keep the nearest who qualifies. */
    for (i = 0; i < gCharacterCount; i++, p++) {
        if (p->active != 0 && p->visible != 0 && Char_IsOutOfGame(p, 0) == 0 && p->room == t->room &&
            (p->status & 2)) {
            f32 d = flvecCalcDistance(t->pos, p->pos);

            if (d < bestDist) {
                bestDist = d;
                best = i;
            }
        }
    }
    if (best >= 0) {
        t->target = &gPlayers[best];
        t->targetIsNpc = 0;
        t->targetIndex = best;
        t->interest[0][best] = 0x1FFF;
        found = 1;
    }
    return found;
}

/* Action 5, steps 7 and 9: the tentacle tip drops into the room (animation 0xF) from 14.8 game units above the floor,
   lands (animation 0x10) and starts to idle. It comes back with full health.

 Runs every frame it is in action 5 (TentacleTip_RunHiddenAction), steps 7 and 9 in File 1, and step 1 in File 2;
   you see it drop into the room. In: t, the tentacle tip. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 also tells the other machines (message 8) and clears its knock-down count (knockDown,
   the hits it has taken towards being knocked down).

   Games: Both games.
   Versions: Japanese. */
void TentacleTip_DropAndEnterRoom(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;
    f32 h;

    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        /* Piece 0: show it, full health, and start the drop (1 game unit a frame up to start, timed to end 14.8
           game units above the floor). The drop animation's speed (kept in unkC40): 16 sixtieths of a second of it,
           shared over the fall. Its set's unk45 number, which TentacleTip_Init reads to start it hidden, is cleared. */
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        t->hp = t->maxHp;
#ifdef VERSION_F2
        Enemy_SendChangedMessage(t, 8);
        t->knockDown = 0;
#endif
        gEnemySets[t->set].unk45 = 0;
        TentacleTip_SelectMotion(t, 0xF, 0.0f);
        tt->fallVel[2] = 0.0f;
        tt->fallVel[0] = 0.0f;
        h = t->pos[1] - (14.8f + t->floorY);
        if (h <= 0.001f) {
            h = 0.001f;
        }
        TentacleTip_StartJumpOrFall(t, h, 1.0f);
        if (t->timer1 > 0) {
            f32 r = 16.0f;

            r /= (u32)gFrameStep;
            t->unkC40 = r / t->timer1;
        } else {
            t->unkC40 = 1.0f;
        }
        break;
    case 1:
        /* Piece 1: fall a frame; when the time is up, stand on the floor and land. */
        tt->fallVel[1] -= t->accel[1];
        Vec3_Add(t->pos, t->pos, tt->fallVel);
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
            TentacleTip_SelectMotion(t, 0x10, 0.0f);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, t->unkC40); /* move the animation on by one frame */
        }
        break;
    case 2:
        /* Piece 2: when the landing ends, it is no longer hidden: clear the hidden step it remembers (unkC2B, the
           step plus one) and its set's (step 0); tell the others (message 0x32: its hidden step) and idle. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            Enemy_SendChangedMessage(t, 0x32);
            Enemy_StartRandomAction1Step(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Choose the point on its target's body that the tentacle tip will cling to: the nearest free one of the ten in
   gTentacleAttachNodes. Points another tip holds on the same player are not free.

   Which points it may take: when the player faces within a quarter turn of the way the tip faces, points 3 to 9 (3 to 5
   when the player is in water); else points 0 to 2.

   Runs when the leap touches a player, from TentacleTip_LeapAtTarget. In: t, the tentacle tip. Out: 1 when it found a
   point (attachPlayer and attachNode are set), 0 when not.
   Name: worked out from what it does (first given by a fan's label list).

    How the games differ: only File 1 builds this function from this C. The VERSION_F2 lines below are File 2's two
   extra checks, but the rest of File 2's copy still differs, so File 2 keeps its own copy in machine code.

   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (attachment node selection)
s8 TentacleTip_PickAttachNode(Thing *t) {
    s8 found = 0;
    s8 i;
    s8 best = -1;
    u8 taken = 0;
    Thing *target = t->target;
    TentacleTipActor *tt = (TentacleTipActor *)t;
    Thing *other;
    f32 bestDist = (f32)10000;
    s16 relYaw;
    s8 first;
    s8 last;
    Vec3 worldPos;
    f32 dist;

    if (target == NULL) {
        return 0;
    }
#ifdef VERSION_F2
    /* File 2: only a player (not another character). */
    if (target->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
#endif
    /* Only when both stand on an unmarked floor; File 2 also needs a player who can be disturbed. */
    if (Enemy_BothOnUnmarkedFloor(t) == 0) {
        return 0;
    }
#ifdef VERSION_F2
    if ((u8)Char_CannotBeDisturbed((Character *)target)) {
        return 0;
    }
#endif
    /* Mark the points other tentacle tips hold on this player. `taken` has one on/off mark for each point, but only
       eight marks (points 0 to 7), so points 8 and 9 always count as free. */
    for (other = gEnemyList; other != NULL; other = other->next) {
        /* @bug: checks t->act[1] == 1 instead of other->act[1] == 1 when scanning other tentacle tips. */
        if (other != t && other->active != 0 && other->visible != 0 && other->kind == 0x37 &&
            other->act[0] == TENTACLE_TIP_ACT_RUN_ATTACK_ACTION && t->act[1] == 1 &&
            ((TentacleTipActor *)other)->attachPlayer - 1 == target->kind) {
            taken |= (u8)(1 << ((TentacleTipActor *)other)->attachNode);
        }
    }
    /* Which points it may take, from how the two face. */
    relYaw = target->rot[1] - t->rot[1];
    if (relYaw >= -0x4000 && relYaw <= 0x4000) {
        first = 3;
        if (target->inWater != 0) {
            last = 5;
        } else {
            last = 9;
        }
    } else {
        first = 0;
        last = 2;
    }
    /* The nearest free point: each point's offset turned with the player and added to its bone's place. */
    for (i = first; i <= last; i++) {
        if (!(taken & (1 << i))) {
            TentacleAttachNode *node = &gTentacleAttachNodes[i];

            worldPos = node->offset;
            flvecRotY(&worldPos.x, kTwoPi * (s32)(u16)target->rot[1] / 65536.0f);
            Vec3_Add(&worldPos.x, &worldPos.x, ((TentacleModelView *)target->model)->bones[node->bone]->world[3]);
            dist = flvecCalcDistance(t->pos, &worldPos.x);
            if (bestDist > dist) {
                best = i;
                bestDist = dist;
            }
        }
    }
    if (best >= 0) {
        found = 1;
        tt->attachPlayer = target->kind + 1; /* players are counted from 1 here; 0 is none */
        tt->attachNode = best;
    }
    return found;
}
