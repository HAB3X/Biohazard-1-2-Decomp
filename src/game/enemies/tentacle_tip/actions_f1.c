// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > tentacle tip > actions_f1.c */
/* The tentacle tip (enemy type 55), File 1: crawling to an item, riding the water in one scenario's rooms, falling
   dead, dropping into the room, and clinging to a player.

The Hive is scenario 28 (0x1C). Rooms have no names in the code, so they go by number (docs/VALUES.md, "Room numbers").

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece. The
   game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by gFrameStep (2
   in play), that number is in sixtieths of a second. Distances are game units.

   Each enemy keeps four small numbers, written act[0] to act[3]: act[0] is the action it is doing, act[1] the step of
   that action, act[2] the piece of that step, and act[3] a spare number a step may use (docs/GLOSSARY.md, "action").
   Steps and pieces are numbered from 0. The "Runs every frame it is in" lines give each function's place.

   Games: File 1 only.
   Versions: Japanese. */

#include "tentacle_tip.h"
#include "enums/act_tentacle_tip.h"

/* Action 1, step 7: the tentacle tip crawls (animation 2) to the nearest item on the floor, turning towards it as it
goes. Within 20 game units it stops by the item (step 8). If no item is left it waits, then chooses another action.

   Runs every frame it is in action 1 (TentacleTip_RunMoveAction), step 7; you see it crawl across the floor to an item.
   In: t, the tentacle tip; its spare number (act[3]) holds the item's number. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_SeekItem(Thing *t) {
    u8 pick;
    f32 dx;
    f32 dz;
    f32 dist;
    s16 ang;

    switch (t->act[2]) {
 /* Piece 0: start crawling and aim at the item. D_003967D8 is the game's table of items lying in the rooms; each
       item's row starts with its place. */
    case 0:
        t->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(t, 2, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->pickup = t->act[3];
        t->goalPosVec = *(Vec3 *)D_003967D8[t->pickup];
        break;
 /* Piece 1: look again for the nearest item each frame. If none is left, go to piece 2; if another item is now
       nearer, aim at that one instead. */
    case 1:
        pick = ItemActor_FindNearestToPos(t->pos, t->goalPos);
        if (pick == 0) {
            t->act[2]++; /* on to the next piece */
            break;
        }
        if (t->pickup != pick) {
            t->pickup = pick;
            t->goalPosVec = *(Vec3 *)D_003967D8[pick];
        }
        /* How far the item is, and how far it must turn to face it (rot[1] is the way it faces). */
        dx = t->goalPos[0] - t->pos[0];
        dz = t->goalPos[2] - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        ang = Geom_HeadingTo(t->pos, t->goalPos) - t->rot[1];
        if (dist < 20.0f) {
            TentacleTip_StartActionSavingOld(t, 1, 8);
            t->act[3] = t->pickup;
        } else {
            /* turn towards it, by at most turnSpeed a frame (an angle: 0x10000 is a full turn) */
            t->rot[1] += S16_ClampAbs(ang, t->turnSpeed);
        }
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][1]); /* at its crawl speed */
        break;
    /* Piece 2: no item left. Wait, then choose again. */
    case 2:
        if (--t->timer1 < 0) {
            TentacleTip_ChooseAction(t);
        }
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][1]); /* at its crawl speed */
        break;
    }
}

/* Keeps the tentacle tip on the water in The Hive, rooms 29 and 33 (0x1D and 0x21, the rooms with pools). Over water
   (floor kind 0x81) it floats 3 game units below the surface with no shadow; over dry ground it has its normal floor
   and shadow.

   Runs every frame, from TentacleTip_Update; you see it bob on the pool's surface. In: t, the tentacle tip. Out:
   nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_CheckPoolFloor(Thing *t) {
    Vec3 probe;
    u8 kind;

    if (gOptionsScenario[0] != 0x1C) { /* only in The Hive */
        return;
    }
    if (gOptionsScenario[1] != 0x1D && gOptionsScenario[1] != 0x21) { /* only in rooms 29 and 33 */
        return;
    }
    /* Look for a water surface below a point 200 game units above the tip. */
    probe = *(Vec3 *)t->pos;
    probe.y += 200.0f;
    probe.y = Coll_GetFloorHeight(&probe.x, &kind, 0x81) - 3.0f;
    /* Over water, higher than the floor it had: float. */
    if (kind == 0x81 && probe.y > t->floorY) {
        t->inWater = 1;
        t->noFloor = 1; /* it is not put on the floor */
        t->floorY = probe.y;
        t->castsShadow = 0;
        if (t->pos[1] < probe.y) {
            t->pos[1] = probe.y;
        }
        /* While it attacks, hides or is thrown dead (action 4, step 2), it may be above the water; else it sits on
           it. */
        if (t->act[0] == TENTACLE_TIP_ACT_RUN_ATTACK_ACTION || t->act[0] == 5 || (t->act[0] == 4 && t->act[1] == 2)) {
            return;
        }
        t->pos[1] = probe.y;
    } else {
        /* Over dry ground: take the floor found under it as its new floor, unless that floor is 100 game units or
           more ABOVE the tip. A floor below it is always taken. */
        t->inWater = 0;
        probe.y = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (kind != 0xFF && probe.y - t->pos[1] < 100.0f) {
            t->floorY = probe.y;
        }
        t->castsShadow = 1;
    }
}

/* Action 4, step 4: the tentacle tip, killed while it waited for an item (action 5, step 4), is thrown. It flies
   sideways (animation 0xC) with a small hop until it lands, then splashes (animation 0xD, three effects and sound 0xC)
   and fades out (step 3).

   Runs every frame it is in action 4 (TentacleTip_RunDyingAction), step 4; you see it thrown and splash down.
   In: t, the tentacle tip. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_FallDead(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;
    f32 h;

    if (t->partner == NULL) { /* partner: the player it clung to. If that player is gone, wait */
        return;
    }
    switch (t->act[2]) {
    case 0:
        /* Piece 0: start the throw. In room 26 (0x1A) it is first turned to face one fixed way (-0x4000, a quarter
           turn: 0x10000 is a full turn). */
        t->act[2]++; /* on to the next piece */
        t->noFloor = 1; /* it is not put on the floor */
        if (t->room == 0x1A) {
            t->rot[1] = -0x4000;
        }
        Variant_KeepOrPickMotion(t, 0xC, 0.0f);
        tt->fallVel[0] = 5.0f; /* 5 game units a frame along the room's x direction */
        tt->fallVel[2] = 0.0f;
        /* The hop: up at 4 game units a frame, from its height above the floor. TentacleTip_StartJumpOrFall works
           out how many frames the fall takes and puts it in timer1. */
        h = t->pos[1] - t->floorY;
        if (h <= 0.001f) {
            h = 0.001f;
        }
        TentacleTip_StartJumpOrFall(t, h, 4.0f);
        /* The animation's speed (kept in unkC40), so that the animation ends as it lands: its length in frames
           shared over the frames of the fall. */
        if (t->timer1 > 0) {
            t->unkC40 = t->motionTracks[0].endFrame / (f32)t->timer1;
        } else {
            t->unkC40 = 1.0f;
        }
        Enemy_ForgetTargets(t); /* it no longer goes for anyone */
        t->hp = 0; /* no health left */
        break;
    case 1:
        /* Piece 1: fall a frame (gravity pulls on the upward speed); stop at the floor or when the time is up. */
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
        Variant_KeepOrPickMotion(t, 0xD, 0.0f);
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

/* Action 5, step 1: the tentacle tip climbs out of hiding (animation 0xE), drops to the floor (animation 0xF), lands
   (animation 0x10), then is back in play and idles.

   Runs every frame it is in action 5 (TentacleTip_RunHiddenAction), step 1; you see it climb out and drop down.
   In: t, the tentacle tip. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_ClimbOutAndDrop(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;
    f32 h;

    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        /* Piece 0: show it and climb out. */
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Variant_KeepOrPickMotion(t, 0xE, 0.0f);
        break;
    case 1:
        /* Piece 1: when the climb ends, go on. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        /* Piece 2: drop straight down (no sideways speed). It starts with a small upward speed of 1 game unit a
           frame, and the fall is timed to end 14.8 game units above the floor; piece 3 then sets it on the floor. */
        t->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(t, 0xF, 0.0f);
        tt->fallVel[2] = 0.0f;
        tt->fallVel[0] = 0.0f;
        h = t->pos[1] - (14.8f + t->floorY);
        if (h <= 0.001f) {
            h = 0.001f;
        }
        TentacleTip_StartJumpOrFall(t, h, 1.0f);
        /* The drop animation's speed (kept in unkC40): 16 sixtieths of a second of it (8 frames at 30 a second,
           after the divide by gFrameStep), shared over the frames of the fall. */
        if (t->timer1 > 0) {
            f32 r = 16.0f;

            r /= (u32)gFrameStep;
            t->unkC40 = r / t->timer1;
        } else {
            t->unkC40 = 1.0f;
        }
        break;
    case 3:
        /* Piece 3: fall a frame; when the time is up, stand on the floor and land. */
        tt->fallVel[1] -= t->accel[1];
        Vec3_Add(t->pos, t->pos, tt->fallVel);
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
            Variant_KeepOrPickMotion(t, 0x10, 0.0f);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, t->unkC40); /* move the animation on by one frame */
        }
        break;
    case 4:
        /* Piece 4: when the landing ends, it is no longer hidden: clear the hidden step it remembers (unkC2B, the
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

/* Action 5, step 3: the tentacle tip drops in from the ceiling (animation 6). At frame 50 of the animation (about
   1.7 seconds in at 30 a second), if it is still above the floor, it falls the rest of the way; then the animation ends
   and it waits (action 1, step 0).

   Runs every frame it is in action 5 (TentacleTip_RunHiddenAction), step 3; you see it drop from the ceiling.
   In: t, the tentacle tip. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_DropFromCeiling(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;

    t->moveFlags |= 1; /* for this frame: walls do not stop it */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        /* Piece 0: show it and start dropping. */
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Variant_KeepOrPickMotion(t, 6, 0.0f);
        break;
    case 1:
        /* Piece 1: at frame 50, fall if it is still more than 1 game unit up, keeping the sideways speed it had and
           the upward speed the animation itself gives it (rootMove[1]); else go straight to piece 3. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (t->motionTracks[0].frame == 50.0f) {
            if (t->pos[1] - t->floorY > 1.0f) {
                t->act[2] = 2;
                tt->fallVel[0] = t->vel[0];
                tt->fallVel[2] = t->vel[2];
                TentacleTip_StartJumpOrFall(
                    t, (t->pos[1] - t->floorY <= 0.001f) ? 0.001f : (t->pos[1] - t->floorY), t->rootMove[1]);
            } else {
                t->act[2] = 3;
            }
        }
        break;
    case 2:
        /* Piece 2: fall a frame, the animation held still, until the time is up. */
        tt->fallVel[1] -= t->accel[1];
        Vec3_Add(t->pos, t->pos, tt->fallVel);
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 3:
        /* Piece 3: when the animation ends, it is no longer hidden: clear the hidden step it and its set remember
           (unkC2B, the step plus one); tell the others and wait. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            Enemy_SendChangedMessage(t, 0x32);
            TentacleTip_StartActionSavingOld(t, 1, 0);
        }
        break;
    }
}

/* Action 5, step 5: the tentacle tip turns to face an item (animation 5), leaps at it (animation 6) and falls if it is
   still in the air, then crawls to it (action 1, step 7).

   Runs every frame it is in action 5 (TentacleTip_RunHiddenAction), step 5; you see it leap out towards an item.
   In: t, the tentacle tip; its spare number (act[3]) holds the item's number. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_LeapToItem(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;

    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        /* Piece 0: show it and start turning. The turn animation's speed (kept in unkC40) comes from the enemy's set
           number: full, half or a third speed by the set number's remainder after dividing by 3, so tips from
           different sets turn at different speeds. spin[1] keeps the direction to the item; in room 26 (0x1A) it never
           turns past one side. */
        t->visible = 1; /* drawn */
        t->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(t, 5, 0.0f);
        t->unkC40 = 1.0f / (f32)(t->set % 3 + 1);
        t->pickup = t->act[3];
        t->goalPosVec = *(Vec3 *)D_003967D8[t->pickup];
        t->spin[1] = Geom_HeadingTo(t->pos, t->goalPos);
        if (t->room == 0x1A && t->spin[1] < 0) {
            t->spin[1] = 0;
        }
        break;
    case 1:
        /* Piece 1: turn until the animation ends, then face the item exactly. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, t->unkC40) > 0) {
            t->act[2]++; /* on to the next piece */
            t->rot[1] = t->spin[1];
        } else {
            t->rot[1] += S16_ClampAbs(t->spin[1] - t->rot[1], t->turnSpeed);
        }
        break;
    case 2:
        /* Piece 2: leap. */
        t->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(t, 6, 0.0f);
        break;
    case 3:
        /* Piece 3: at frame 50, fall if still in the air (as TentacleTip_DropFromCeiling). */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (t->motionTracks[0].frame == 50.0f) {
            if (t->pos[1] - t->floorY > 1.0f) {
                t->act[2] = 4;
                tt->fallVel[0] = t->vel[0];
                tt->fallVel[2] = t->vel[2];
                TentacleTip_StartJumpOrFall(
                    t, (t->pos[1] - t->floorY <= 0.001f) ? 0.001f : (t->pos[1] - t->floorY), t->rootMove[1]);
            } else {
                t->act[2] = 5;
            }
        }
        break;
    case 4:
        /* Piece 4: fall a frame until the time is up. */
        tt->fallVel[1] -= t->accel[1];
        Vec3_Add(t->pos, t->pos, tt->fallVel);
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 5:
        /* Piece 5: when the animation ends, it is no longer hidden; tell the others and crawl to the item. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            Enemy_SendChangedMessage(t, 0x32);
            TentacleTip_StartActionSavingOld(t, 1, 7);
            t->act[3] = t->pickup;
        }
        break;
    }
}

/* Keeps the tentacle tip stuck on the player it clings to. It sits at one of ten points on the player's body
   (gTentacleAttachNodes). A bone is one moving part of a character's skeleton (an upper arm, a shin): the game moves
   the body's shape with it. Points 0 to 5 follow one bone; points 6 to 9 sit half way between two bones of a limb and
   are tilted along it. Each point has an offset: how far, and which way, the point sits from its bone.

   Runs every frame while it clings, from TentacleTip_ClingAndBite; you see it stay on the player as they move.
   In: t, the tentacle tip (target is the player, attachPlayer which player, attachNode which point). Out: 1 when it
   was placed; 0 when it clings to no one.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s8 TentacleTip_FollowAttachNode(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;
    TentacleAttachNode *node;
    Thing *target = t->target;
    TentaclePairBones pairBones = gTentaclePairBones;
    Vec3 rotOfs;
    Vec3 axis;
    Vec3 mid;
    if (target == NULL) {
        return 0;
    }
    if (tt->attachPlayer <= 0) {
        return 0;
    }
    /* A point on one bone: the offset, sized and turned with the player, added to the bone's place. Angles run 0 to
       65535 for a full turn; the turn tool wants radians (a full turn is two pi, about 6.28), and kTwoPi turns one
       into the other. */
    node = &gTentacleAttachNodes[tt->attachNode];
    if (tt->attachNode < 6) {
        Vec3_Scale(&rotOfs.x, &node->offset.x, target->scale[2]);
        flvecRotY(&rotOfs.x, kTwoPi * (s32)(u16)target->rot[1] / 65536.0f);
        Vec3_Add(t->pos, &rotOfs.x, ((FlBone **)target->model->blockTable)[node->bone]->world[3]);
    } else {
        /* A point on a limb: the offset turned by the bone, added to the point half way between the two bones. */
        flvecApplyMat33(&rotOfs.x, &node->offset.x, ((TentacleModelView *)target->model)->bones[node->bone]->world);
        Vec3_Add(&mid.x,
                      ((FlBone **)target->model->blockTable)[pairBones.b[tt->attachNode - 6]]->world[3],
                      ((FlBone **)target->model->blockTable)[node->bone]->world[3]);
        Vec3_Scale(&mid.x, &mid.x, 0.5f);
        Vec3_Add(t->pos, &rotOfs.x, &mid.x);
        /* Tilt it along the limb: the direction from one bone to the other, seen from the player's front, gives its
           tilt (rot[0]). A quarter turn (0x4000) less that angle stands it along the limb. */
        PointToPoint(&axis.x,
                      ((FlBone **)target->model->blockTable)[node->bone]->world[3],
                      ((FlBone **)target->model->blockTable)[pairBones.b[tt->attachNode - 6]]->world[3]);
        flvecRotY(&axis.x, kTwoPi * (s32)(u16)(-target->rot[1]) / 65536.0f);
        if (axis.y != 0.0f && axis.z != 0.0f) {
            axis.x = 0.0f;
            flvecNormalize(&axis.x);
            /* the limb's slope (flArcTan2 gives it in radians), turned into the game's angle units and rounded */
            t->rot[0] = 0x4000 - (u16)(s16)(s32)(0.5f + 65536.0f * flArcTan2(axis.y, axis.z) / kTwoPi);
        }
    }
    t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)target->kind); /* turn to face the player */
    return 1;
}
