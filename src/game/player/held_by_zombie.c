// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > held_by_zombie.c */
/* A character held by a zombie (action 5, step 1), from the front or from behind: bitten until it breaks free, pushes
   the zombie off or falls to the floor, where it goes on. */

#include "grabbed.h"
#include "held_by_zombie.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"
#include "enums/character.h"

#define FLOOR_MOTIONS VER(7, 5)     /* of gZombieFloorMotions, for each motion group */

/* Picks a number by whether the zombie holds the character from the front or from behind.
   Both games. */
static inline u8 by_side(DrawObjFull *o, u8 front, u8 behind) {
    return o->act[3] ? behind : front;
}

/* Action 5, step 1: a zombie has hold of the character. It waits for the zombie to reach it (GRAB_READY), is bitten by
   the pattern of gZombieBiteOrder, and breaks free, pushes the zombie off or falls, to be bitten on the floor until it
   dies.
   The zombie is carried along by the character's own movement.
   Both games. */
void Char_HeldByZombie(DrawObjFull *o) {
    Enemy *by = NULL;
    u8 step = o->act[2];
    s32 freed;

    o->moveFlags |= VER(0xC, 8);
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        freed = 0;
        if (by == NULL) {
            freed = 1;
        } else {
            if (!by->active) {
                freed = 1;
            }
            if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
                freed = 1;
            }
            if (o->type == ACTOR_TYPE_PLAYER && by->targetIndex != o->kind && o->act[2] > 1) {
                freed = 1;
            }
        }
        if (freed) {
            switch (o->act[2]) {
            case 1:
                if (is_session_offline() == 1) {
                    o->act[2] = 0xFF;
                }
                break;
            case 11:
            case 21:
            case 30:
            case 31:
            case 32:
            case 35:
            case 36:
            case 37:
            case 38:
            case 50:
            case 51:
            case 52:
                break;
            case 33:
            case 34:
                if (o->grabSignal != GRAB_DEAD) {
                    start_step(o, 3, 0x10);
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    return;
                }
                break;
            default:
                o->act[2] = 0xFF;
                break;
            }
        }
    }
    if (o->act[2] != step) {
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB0; /* what others see it doing: 0xB0, "held by an enemy" */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->grabTimer = 0;
        o->grabSignal = 0;
        o->unkB9D[2] = 0;
        by = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
        if (by == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        o->unkB24 = (DrawObjFull *)by;
        o->grabPartner = by->set;
        by->grabHeld = 1;
        by->grabAnswer = GRAB_CAUGHT;
        by->foundIndex = o->kind;
        by->found = o;
        by->carryMove[0] = 0.0f;
        by->carryMove[1] = 0.0f;
        by->carryMove[2] = 0.0f;
        o->act[3] = Char_IsInFrontOf(o, (DrawObjFull *)by, 0) != 0;
        o->rot[1] = (o->act[3] ? 0x8000 : 0) + Geom_HeadingTo(o->pos, by->pos);
        by->hitWhere = o->act[3];
        by->grabKind = o->act[3] ? GRAB_KIND_BEHIND : GRAB_KIND_FRONT;
        o->timer0 = gOptions.halfRate ? 30 : 60;
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        o->rot[1] = (o->act[3] ? 0x8000 : 0) + Geom_HeadingTo(o->pos, by->pos);
        if (o->timer0 == 0) {
            o->act[2] = 0xFF;
        } else {
            o->timer0--;
            if (o->grabSignal == GRAB_READY) {
                o->act[2]++; /* on to the next piece */
                o->grabSignal = 0;
                if (o->act[3] == 0) {
                    Char_StartMotionRef(o, 0.0f, 10.0f, &gZombieFrontMotions[(u8)o->motionGroup * 6]);
                } else {
                    Char_StartMotionRef(o, 0.0f, 10.0f, &gZombieBehindMotions[(u8)o->motionGroup * 6]);
                }
                Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            } else {
                Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
                /* The animation must not move it this frame. */
                o->rootMove[0] = 0.0f;
                o->rootMove[1] = 0.0f;
                o->rootMove[2] = 0.0f;
            }
        }
        break;
    case 2:
        o->rot[1] = (o->act[3] ? 0x8000 : 0) + Geom_HeadingTo(o->pos, by->pos);
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
            o->timer1 = gZombieBiteOrder[0];
            o->timer2 = 1;
        }
        break;
    case 3:
    case 5:
        o->act[2]++; /* on to the next piece */
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 0.0f,
                                &gZombieFrontMotions[(gZombieBiteOrder[o->timer2] ? 2 : 1) + (u8)o->motionGroup * 6]);
        } else {
            Char_StartMotionRef(o, 0.0f, 0.0f,
                                &gZombieBehindMotions[(gZombieBiteOrder[o->timer2] ? 2 : 1) + (u8)o->motionGroup * 6]);
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 4:
        o->act[2] = 6;
        Char_TakeHitByKind(o, by_side(o, 4, 6));
    case 6:
        if (o->hp <= 1) {
            o->act[2] = 30;
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            if (o->hp > 1) {
                o->act[2] = 10;
            } else {
                o->act[2] = 30;
            }
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->timer2++;
            o->act[2] = 5;
            Char_TakeHitByKind(o, by_side(o, 5, 7));
        }
        if (is_session_submode_1_or_2() == 1) {
            switch (o->act[2]) {
            case 10:
            case 30:
                if (o->type == ACTOR_TYPE_NPC) {
                    o->status |= VER(0x10000000, 0x80000);
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    o->status &= VER(~0x10000000, ~0x80000);
                } else {
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                }
                break;
            }
        }
        break;
    case 10:
        o->act[2]++; /* on to the next piece */
        by->grabAnswer = GRAB_ESCAPED;
        if (o->character == CHARACTER_MARK && (o->hitFlags & 1)) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gKickOffMotions[0]);
        } else if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gZombieFrontMotions[(u8)o->motionGroup * 6 + 3]);
        } else {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gZombieBehindMotions[(u8)o->motionGroup * 6 + 3]);
        }
        break;
    case 11:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 20:
        o->act[2]++; /* on to the next piece */
        by->grabAnswer = GRAB_KICKED_OFF;
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gZombieFrontMotions[(u8)o->motionGroup * 6 + 4]);
        } else {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gZombieBehindMotions[(u8)o->motionGroup * 6 + 4]);
        }
        break;
    case 21:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 30:
        o->act[2]++; /* on to the next piece */
        if (by != NULL) {
            by->grabAnswer = GRAB_DOWN;
        }
#ifdef VERSION_F1
        o->moveFlags |= 4; /* for this frame: nothing can hit it */
#endif
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 0.0f, &gZombieFrontMotions[(u8)o->motionGroup * 6 + 5]);
        } else {
            Char_StartMotionRef(o, 0.0f, 0.0f, &gZombieBehindMotions[(u8)o->motionGroup * 6 + 5]);
        }
        break;
    case 31:
#ifdef VERSION_F1
        o->moveFlags |= 4; /* for this frame: nothing can hit it */
#endif
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
            o->timer1 = gZombieBiteOrder[0];
            o->timer2 = 1;
        }
        break;
    case 32:
        o->act[2]++; /* on to the next piece */
        if (o->act[3] != 0) {
            o->rot[1] += 0x8000;
        }
    case 33:
        o->act[2]++; /* on to the next piece */
        Char_StartMotionRef(o, 0.0f, 0.0f,
                            &gZombieFloorMotions[(gZombieBiteOrder[o->timer2] != 0) +
                                                 (u8)o->motionGroup * FLOOR_MOTIONS]);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 34:
        if (o->grabSignal == GRAB_DEAD) {
            o->grabSignal = 0;
            o->hp = 0; /* no health left */
            o->act[2] = 50;
        } else if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->timer2++;
            if (--o->timer1 == 0) {
                o->timer1 = gZombieBiteOrder[0];
                o->timer2 = 1;
            }
            o->act[2] = 33;
        }
        break;
    case 35:
        o->act[2]++; /* on to the next piece */
        if (by != NULL) {
            by->grabAnswer = GRAB_ESCAPED;
        }
        Char_StartMotionRef(o, 0.0f, 0.0f, &gZombieFloorMotions[(u8)o->motionGroup * FLOOR_MOTIONS + 2]);
        break;
    case 36:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 37:
        o->act[2]++; /* on to the next piece */
        if (by != NULL) {
            by->grabAnswer = GRAB_KICKED_OFF;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, &gZombieFloorMotions[(u8)o->motionGroup * FLOOR_MOTIONS + 3]);
        break;
    case 38:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 50:
        o->act[2]++; /* on to the next piece */
        Char_StartMotionRef(o, 0.0f, 0.0f, &gZombieFloorMotions[(u8)o->motionGroup * FLOOR_MOTIONS + 4]);
        break;
    case 51:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 52:
        o->status &= VER(~0x40000, ~0x100000);
        if (o->type == ACTOR_TYPE_NPC) {
            Char_DropHeldItems(o, 0); /* drop what it holds */
            o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
            o->act[0] = 4;
            o->act[1] = 0;
            o->act[2] = 10;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        } else {
            Char_PickEndAction(o, 10);
        }
        break;
    case 0xFF:
        /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        if (o->character == CHARACTER_MARK && (o->hitFlags & 1) && o->kind == gGamePlayerNo[0] &&
            (o->ctrl.cur & CTRL_RUN) &&
            (o->ctrl.cur & CTRL_AIM_ANY)) {
            o->act[0] = 2;
            o->act[1] = VER(0x15, 0x1F);
            o->act[2] = 10;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return;
        }
        stand_again(o, 15.0f);
        return;
    }
    if (by != NULL) {
        *(Vec3 *)by->carryMove = *(Vec3 *)o->lastMove;
    }
}
