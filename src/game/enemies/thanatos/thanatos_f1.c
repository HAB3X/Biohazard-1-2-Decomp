/* FILE 1 ONLY | game > enemies > thanatos > thanatos_f1.c */
/* Thanatos Tyrant (enemy type 43, the huge tyrant that hunts the players), File 1: its frame update and most of its
   actions.

   t->act[0] is its action, t->act[1] the step of that action and t->act[2] the piece, where in the step it is (0xFF,
   255: a start chosen by its step pickers, which also tells the other machines). The functions of its actions are in
   D_00707AB0, in order: Thanatos_SetUp (setting up),
   Thanatos_Roam (walking its route), Thanatos_Attack, Thanatos_Hurt (hurt), Thanatos_SlideToSavedSpot (sliding to a
   saved place), Thanatos_Wait (waiting), Thanatos_Chase, Thanatos_RunTargetAction, Thanatos_GoToNextRoom (heading for
   the next room), Thanatos_ComeIntoRoom (coming into a room) and Thanatos_Hidden (hidden).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

    Its route map: each room has a set of route points (nodes) joined by paths, and Thanatos walks from point to point
   (Nav_GetNodePos gives a point's place, Nav_RandomNeighbour picks a joined one). Rooms 80 and 86 (0x50 and 0x56)
   have more than one level; Thanatos_GetRoomFloorBand numbers them.
   Player flag 0x50: several of its actions set it every frame; what it marks is not known yet.
   Waits: D_0023B2F0 holds 120, 180, 180 and 300 sixtieths (2, 3, 3 and 5 seconds); D_0023B2F8 holds 120, 240, 480
   and 600 (2, 4, 8 and 10 seconds). A wait picks one of the four at random.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "thing.h"
#include "thanatos.h"
#include "object.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "vu0.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_thanatos_decls.h"
#include "game_rooms_decls.h"
#include "enemy_splash.h"
#include "hit_shapes_decls.h"
#include "enums/act_thanatos.h"
#include "thanatos_f1_decls.h"
#include "game_enemies_thanatos_types.h"

/* The next point of its route. */

/* The door it is heading for, and where to stand for it. */
typedef struct {
    u8 pad0[0xABC];
    Vec3 saved;             /* 0xABC */
    s32 savedYaw;           /* 0xAC8 */
    s32 padACC;
    u8 link;                /* 0xAD0: the door's switch */
} LinkView;

extern u8 gFrameStep;
extern void *gThanatosTarget;

s32 Enemy_PickTarget(Thing *t, s32 range);
u32 func_006C21E0(Thing *t);
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
u8 flGetHierarchySI(f32 *pos, s32 idx);
void Nav_GetNodePos(f32 *out, s32 i);
void Thanatos_ChooseNext(Thing *t);
s16 Enemy_TurnTowardPos(Thing *t, void *pos, s32 a, u16 view,
                                                                                 s8 frames);
void Enemy_ForgetTargets(Thing *t);
s32 Char_StartDoorOrPose(s32 mode, s32 id, Thing *t);
void Camera_AskForKind5View(f32 a, s32 b, s32 c, s16 d);
s32 Enemy_IsRunByThisMachine(Thing *t);

/* Hands back the number it is given. Thanatos_SlideToSavedSpot passes the slide's frame count through it as it
   splits the turn into equal parts.
   Code note: passing it through makes the rebuilt program read the count first, as the original does; the game
   plays the same. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s16 Identity_S16(s16 v) {
    return v;
}

/* Action 0, setting up: runs its set-up step (the table D_0023B298: step 0 Thanatos_Init, still in machine code,
   which sets it up as it is placed; step 1 Thanatos_LeapIntoRoom, its leap down into the room).
   Runs every frame it is in action 0, from its action table; you see it appear.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_SetUp(Thing *t) {
    D_0023B298[t->act[1]](t);
}

/* Action 10, hidden: Thanatos is not drawn and nothing can touch it.
   Runs every frame it is in action 10 (Thanatos_Hide puts it there when its room is not the one being played).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_Hidden(Thing *t) {
    t->visible = 0; /* not drawn */
    t->moveFlags = 0xF; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves by
                           its motion's own distance */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
}

/* Action 1, roaming: runs its roam step, from the table jtbl_00707AE0: 0 Thanatos_WanderStep (walking its route),
   1 Thanatos_TurnAndWaitStep (turning round), 2 and 3 func_006BFE80 and 4 func_006C0220 (still in machine code;
   step 4 takes it to a jump spot, func_006C0840).
   Runs every frame it is in action 1, from its action table; you see it stalk the room.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_Roam(Thing *t) {
    jtbl_00707AE0[t->act[1]](t);
}

/* Action 1, step 0: Thanatos walks its route, from route point to route point.

   What the player sees: it stalks from point to point, turning towards each, until it notices a player. Within 100
   game units of a point it picks the next (2 times in 16 it stops to wait instead, action 5). When the first point
   is behind it, it turns round first. When Thanatos_ShouldLeaveForTarget says so it goes to a jump spot (step 4).
   When its walk time (timer1, from D_0023B2F8: 2 to 10 seconds) runs out it chooses again.
   Runs every frame it is in action 1, step 0 (from Thanatos_Roam).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_WanderStep(Thing *t) {
    GoalView *g = (GoalView *)t;
    f32 speed;
    s8 from;

    t->parts[33] |= 1; /* its attack is off: mark 1 of parts[33] on (motion_events.c switches attacks the same way) */
    /* It notices a player (interest 250 or more) and unkD65 (the extra byte its pickers copy) is 0: pick what to do
       about them. When the pick is to keep roaming, func_006C21E0 may give a frame to start its stride from (see
       there): then it goes to step 1 with motion 4 started at that frame. */
    if (t->unkD65 == 0 && Enemy_PickTarget(t, 0xFA)) {
        Thanatos_PickSpottedAction(t);
        if (t->act[0] == THANATOS_ACT_ROAM) {
            if (t->act[1] == 0) {
                speed = (f32)func_006C21E0(t);
                if (speed) {
                    t->act[1] = 1;
                    t->parts[33] = 0;
                    /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
                    or_primary_motion_track_flags_82(t);
                    Thanatos_SetMotion(t, 4, 0, speed, 10.0f);
                    return;
                }
            }
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        return;
    }
    switch (t->act[2]) {
    /* Piece 0xFF: chosen by its pickers. Take the nearest route point on its level as the next; none: choose again.
       Walk (motion 3, unless it is in motion 0xC8 already). With the point outside its view (0x7FF8, about half of
       all round) turn round first (motion 7, piece 2); else walk (piece 1) for a wait from D_0023B2F8 and tell the
       others (event 0x3B). */
    case 0xFF:
        t->nextNode = flGetHierarchySI(t->pos, Thanatos_GetRoomFloorBand(t->room, t->pos));
        Nav_GetNodePos(&g->goal.x, t->nextNode);
        if (t->nextNode == 0xFF) {
            Thanatos_ChooseNext(t);
            return;
        }
        if ((u16)t->layers[0].motion != 0xC8) {
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        }
        if (Enemy_IsInView(&t->actor, &g->goal.x, 0x7FF8) == 0) {
            t->act[2] = 2;
            Thanatos_SetMotion(t, 7, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(t);
            return;
        }
        t->act[2] = 1;
        t->act[3] = 0;
        t->timer1 = D_0023B2F8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        t->tellOthers = 0x3B;
        return;
    /* Piece 0: start walking (motion 3, unless it is in motion 0x6E already). */
    case 0:
        t->act[2]++; /* on to the next piece */
        if ((u16)t->layers[0].motion != 0x6E) {
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        }
        break;
    /* Piece 1: walk to the point. Within 100 game units: 2 times in 16 wait (action 5, step 0 or 1); else take a
       joined point at random as the next (none: choose again), tell the others (event 0x44) and roll a new walk
       time. */
    case 1:
        gThanatosDx = g->goal.x - t->pos[0];
        gThanatosDz = g->goal.z - t->pos[2];
        gThanatosDistance = Math_SafeSqrt(gThanatosDx * gThanatosDx + gThanatosDz * gThanatosDz);
        if (gThanatosDistance <= 100.0f) {
            gThanatosRandom = random_number(1) & 0xF;
            if (gThanatosRandom > 0xD) {
                t->act[0] = THANATOS_ACT_WAIT;
                t->act[1] = gThanatosRandom & 1;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
                return;
            }
            from = t->node;
            t->node = t->nextNode;
            t->nextNode = Nav_RandomNeighbour(&g->goal.x, t->pos, from, 0);
            if (t->nextNode == 0xFF) {
                Thanatos_ChooseNext(t);
                return;
            }
            t->tellOthers = 0x44;
            t->act[2] = 1;
            t->timer1 = D_0023B2F8[random_number(1) & 3];
            t->timer1 = t->timer1 / gFrameStep;
        }
        /* Turn towards the point: with its target hidden, at turnSpeed2 within a 0xE38 view (about 20 degrees);
           else at turnSpeed within 0x6AA4 (about 150 degrees), over unkC84 frames. */
        if (t->targetHidden != 0) {
            t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
                t->turnSpeed2, 0xE38, 0);
        } else {
            t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
                t->turnSpeed, 0x6AA4, t->unkC84);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (Thanatos_ShouldLeaveForTarget(t) != 0) {
            t->act[0] = THANATOS_ACT_ROAM;
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        break;
    /* Piece 2: when the turning motion ends, walk again (motion 3) and wait 4 sixtieths (2 frames). */
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 4 / gFrameStep;
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        }
        return;
    /* Piece 3: after those frames, face the other way (half a turn) and walk on (piece 1). */
    case 3:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer0 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= 0x8000;
        }
        return;
    }
    /* Pieces 0 and 1 end here: when the walk time runs out, choose again. */
    if (--t->timer1 <= 0) {
        Thanatos_ChooseNext(t);
    }
}

/* Whether an attack Thanatos picked (kind 1, 2 or 3; which swing each is has not been checked) still reaches its
   target: the answer is the kind, or 0 when the target is further than 300, 150 or 200 game units for kinds 1, 2 and
   3. While its interest in the target is under 250 (interest builds up to 8191 as it sees and hears someone), the
   kind always comes back unchanged.
   Called by Thanatos_ChaseRunStep (still in machine code), as it runs at a player.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 filter_kind_by_distance(Thing *t, s32 kind) {
    if (t->interest[0][t->targetIndex] < 250) {
        return kind;
    }
    switch ((u8)kind) {
    case 1:
        if (t->targetDist <= 300.0f) {
            return 1;
        }
        break;
    case 2:
        if (t->targetDist <= 150.0f) {
            return 2;
        }
        break;
    case 3:
        if (t->targetDist <= 200.0f) {
            return 3;
        }
        break;
    }
    return 0;
}

/* Action 8, heading for the next room: runs its step, from the table D_0023B2A0: step 0 Thanatos_WalkToDoorStep
   (walking to the door), step 1 Thanatos_OpenAndCrossDoor (going through it).
   Runs every frame it is in action 8, from its action table; you see it walk to a door and leave.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_GoToNextRoom(Thing *t) {
    D_0023B2A0[t->act[1]](t);
}

/* Action 9, coming into a room: while it comes in, nothing can hit it and the players' aim (and partners') skips
   it. Then it runs its step, from the table jtbl_00707B38: 0 Thanatos_StepDoorBreakthrough, 1 Thanatos_BurstIntoRoom,
   2 Thanatos_PauseAfterEntryStep.
   Runs every frame it is in action 9, from its action table; you see it break into the room.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_ComeIntoRoom(Thing *t) {
    t->moveFlags = 0xF; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves by
                           its motion's own distance */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    jtbl_00707B38[t->act[1]](t);
}

/* Puts Thanatos where it comes into the room, when it does not come through a door.
   In rooms 81, 83, 86 and 91 (0x51, 0x53, 0x56, 0x5B) it stands at a fixed place (in game units) and heading. In room
   83 until event flag 0x3E is set, and in room 91 until event flag 0x6C is set, it stands a little further back and
   the answer is 1: it then bursts into the room (step 1, Thanatos_BurstIntoRoom, which sets that flag, so it does
   this only the first time). Otherwise the answer is 0: it pauses and goes on (step 2). In any other room it takes
   fixed pose number id - 16 (Char_StartDoorOrPose mode 2) and the answer is 2 (also step 2).
   The event flags sit in gWorldState.flagBanks[6]: word 1's 0x40000000 mark is flag 0x3E (32 plus 30) and word 3's
   0x1000 mark is flag 0x6C (96 plus 12).
   Called by Thanatos_StepDoorBreakthrough and Thanatos_StepDoorBreakthroughF2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Thanatos_PlaceAtRoomEntry(Thing *t, u8 id) {
    switch (t->room) {
    case 0x51:
        t->pos[0] = 6945.0f;
        t->pos[1] = 0.0f;
        t->pos[2] = 9168.0f;
        t->rot[1] = -0x8000;
        return 0;
    case 0x53:
        if (gWorldState.flagBanks[6][1] & 0x40000000) {
            t->pos[0] = 6945.0f;
            t->pos[1] = 0.0f;
            t->pos[2] = 8954.0f;
            t->rot[1] = 0;
            return 0;
        }
        t->pos[0] = 6945.0f;
        t->pos[1] = 0.0f;
        t->pos[2] = 8918.0f;
        t->rot[1] = 0;
        return 1;
    case 0x56:
        t->pos[0] = 8429.0f;
        t->pos[1] = 400.0f;
        t->pos[2] = 8156.0f;
        t->rot[1] = -0x8000;
        return 0;
    case 0x5B:
        if (gWorldState.flagBanks[6][3] & 0x1000) {
            t->pos[0] = 8429.0f;
            t->pos[1] = 400.0f;
            t->pos[2] = 8043.0f;
            t->rot[1] = 0;
            return 0;
        }
        t->pos[0] = 8428.0f;
        t->pos[1] = 400.0f;
        t->pos[2] = 7985.0f;
        t->rot[1] = 0;
        return 1;
    default:
        Char_StartDoorOrPose(2, (u8)(id - 0x10), t);
        return 2;
    }
}

/* Action 9, step 1: Thanatos bursts into room 83 or 91 (0x53 or 0x5B) the first time.

   What the player sees: at frame 26 of its motion (under a second in) it sets the room's event flag (0x3E in room
   83, 0x6C in room 91, so this happens only once) and the camera changes view (Camera_AskForKind5View: view kind 5
   for 30 sixtieths, half a second; what the view looks like has not been checked). After the motion it stands for
   two seconds (120 sixtieths), then picks its next action, having forgotten everyone.
   Runs every frame it is in action 9 (Thanatos_ComeIntoRoom), step 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_BurstIntoRoom(Thing *t) {
    switch (t->act[2]) {
    /* Piece 0: play the burst; at frame 26, the room's flag and the camera. */
    case 0:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 26.0f)) {
            t->act[2]++; /* on to the next piece */
            switch (t->room) {
            case 0x53:
                EvFlag_PutAsOurs(0x3E, 1);
                Camera_AskForKind5View(2.0f, 0, 0, 30 / gFrameStep);
                break;
            case 0x5B:
                EvFlag_PutAsOurs(0x6C, 1);
                Camera_AskForKind5View(2.0f, 0, 0, 30 / gFrameStep);
                break;
            }
        }
        break;
    /* Piece 1: at the motion's 0x40 event mark (where it may end), stand (motion 3) for 2 seconds. */
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 120 / gFrameStep;
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    /* Piece 2: then choose again, forgetting everyone so it looks afresh. */
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer0 <= 0) {
            Thanatos_ChooseNext(t);
            Enemy_ForgetTargets(t);
        }
        break;
    }
}

/* When a new motion starts while Thanatos plays the motion named in D_0070950A, between its frames 240 and 770 (8
   to about 26 seconds in): Thanatos is turned a quarter turn (0x4000) and the turn kept in its bone 1 (a bone is one
   moving part of its skeleton) is reset to none. So the facing that long motion had built up in the bone moves to
   the body before the next motion starts. Which motion that is has not been checked.
   Called by Thanatos_SetMotion each time it starts a motion (once per motion change, not every frame). It is given
   the same five values Thanatos_SetMotion is given and reads only t.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void turn_yaw_quarter_in_frame_window(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    if (D_0070950A[0] == (u16)t->layers[0].motion) {
        if (!(t->layers[0].frame < 240.0f) && t->layers[0].frame <= 770.0f) {
            t->rot[1] += 0x4000;
            flmatInit33(((FlBone **)t->model->blockTable)[1]->local[0]);
            return;
        }
    }
}

/* Online: sends the other machines this frame's news about Thanatos (tellOthers, an event number its steps set;
   0 sends nothing), while a game is under way (the session's sub-mode, gOptions.unk3B, is 1 or 2).
   Runs every frame, near the end of Thanatos_Update; the other players see Thanatos do what it does here.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void forward_actor_6f18a0_one(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        Enemy_SendChangedMessage(t, t->tellOthers);
    }
}

/* When another player's machine runs this enemy, makes it wait (action 5, step 0) for 2, 3 or 5 seconds (at random,
   from D_0023B2F0) and answers 1: the machine that runs it decides what it does. Else it answers 0.
   Called by Thanatos_ChooseNext, Thanatos_PickAttack, Thanatos_PickCalmAction and Thanatos_PickSpottedAction.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Thanatos_WaitIfNotRoomOwner(Thing *t) {
    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        t->act[0] = THANATOS_ACT_WAIT;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->timer1 = D_0023B2F0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        return 1;
    }
    return 0;
}

/* Whether the hit that landed carries the 0x40 mark of hitFlags (what makes a hit carry it has not been checked).
   Out: 1 when it does. Thanatos_TakeHit calls it: such a hit staggers Thanatos (hurt step 4).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 func_006C4DA0(Thing *t) {
    return (t->hitFlags & 0x40) != 0;
}

/* Online: whether the action another machine sent for Thanatos (slideAct[0]) is one it may slide into: 1 (roam), 5
   (wait) or 6 (chase). Out: 1 when it is. The name's "target class is one" is a fan's label; what it tests is the
   sent action.
   Code note: both branches test the same actions, as the original has two copies; the game plays the same.
   Called by test_actor_6f18a0_cached_target_range.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 test_actor_6f18a0_target_class_is_one(Thing *t) {
    u8 act = t->slideAct[0];

    if (act == 1) {
        return 1;
    }
    if (t->def != 0) {
        if (act == 6) {
            return 1;
        }
        if (act == 5) {
            return 1;
        }
    } else {
        if (act == 6) {
            return 1;
        }
        if (act == 5) {
            return 1;
        }
    }
    return 0;
}

/* Action 4: online, Thanatos slides to the place another machine sent, over 20 frames (two thirds of a second),
   moving and turning in equal parts, playing motion 3 when the place is near (200 game units or less) and motion 4
   when it is far. Then it takes up the action, step and timers that were sent.
   Runs every frame it is in action 4, from its action table; you see it glide into place.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_SlideToSavedSpot(Thing *t) {
    u8 step;
    s16 n;

    t->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    step = t->act[2];
    switch (step) {
    case 0:
        t->act[2] = step + 1;
        t->slideTime = 20;
        t->slideStep[0] /= (f32)t->slideTime;
        t->slideStep[1] /= (f32)t->slideTime;
        t->slideStep[2] /= (f32)t->slideTime;
        t->slideTurn /= Identity_S16(t->slideTime);
        if (((SavedTargetThing *)t)->farBand != 0) {
            Thanatos_SetMotion(t, 4, 0, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        } else {
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        n = t->slideTime - 1;
        t->slideTime = n;
        if (n <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            *(s16 *)t->unkC = t->slideTimer0; /* its first timer (the two bytes at unkC, timer0) */
            t->timer1 = t->slideTimer1;
        }
        break;
    }
}


f32 Enemy_GetPlayerDistance(Thing *t, s8 p);
void Actor_MoveByMotionStep(Thing *t);
void Char_RotatedDisplacement(Thing *t);
void request_spatial_actor_sound_bank12(Thing *t, s32 se, s32 unused);
void forward_actor_6f18a0_one(Thing *t);
s32 Enemy_IsSetInOtherRoom(Thing *t);

/* Thanatos's whole frame: everything it does starts here.
   Runs every frame for each Thanatos in play, from row 22 of the enemy update table D_006D7110.
   A Thanatos with a def entry (the variant a room script drives) runs Thanatos_UpdateScripted instead. Otherwise, in
   order, it:
     counts how long it has been stuck against a wall (count_frames_in_same_cell);
     saves where it was and clears this frame's marks and motion move;
     measures how far its target is;
     watches for the players (not while hidden, sliding or hurt: actions 10, 4 and 3);
     answers a hit that landed (not while sliding or setting up: actions 4 and 0);
     lets its knock-down count fade (Enemy_DecayKnockDown, not while hurt; then once more in every action);
     counts how long its target has been on another level (Thanatos_CountTargetApartFrames);
     tells the other players, once, a message from the scenario's table (Enemy_SendScenarioMessageOnce, not
     while setting up);
     runs its action (the table D_00707AB0);
     shows its model parts (Thanatos_ShowModelParts);
     moves by its motion (by its motion's step when D_0023BFE0 is set; its speed is cleared when the step said not to
     move);
     plays sound 6 of its sound bank every 30 frames (one second; not while hidden);
     turns its head to its target (Thanatos_TurnHeadToTarget), joins the list of things that can be hit, tells the
     other machines what changed, and hides when its enemy set's room is not the one being played.
   Code note: the action tests are switches with the cases in the original's order, so the rebuilt program matches.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_Update(Thing *t) {
    if (t->def != 0) {
        Thanatos_UpdateScripted(t);
        return;
    }
    gThanatosTarget = t->target;
    count_frames_in_same_cell(t);
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(ThanatosRot4 *)t->prevRot = *(ThanatosRot4 *)t->rot;
    t->moveFlags = 0x10; /* this frame's move marks start afresh: only 0x10 (not known yet) */
    t->tellOthers = 0;
    t->enemyFlags &= ~0x201;
    t->noHitTimer = 0;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    D_0023BFE0 = 0;
    t->rootMove[0] = t->rootMove[1] = t->rootMove[2] = 0.0f;
    if ((gThanatosTarget = t->target) != NULL) {
        t->targetDist = Enemy_GetPlayerDistance(t, ((Thing *)gThanatosTarget)->kind);
    }
    switch (t->act[0]) {
    case THANATOS_ACT_HIDDEN:
    case THANATOS_ACT_SLIDE_TO_SAVED_SPOT:
    case THANATOS_ACT_HURT:
        break;
    default:
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0);
        break;
    }
    switch (t->act[0]) {
    case THANATOS_ACT_SLIDE_TO_SAVED_SPOT:
    case THANATOS_ACT_SET_UP:
        break;
    default:
        if (t->hitPending != 0) {
            Thanatos_TakeHit(t);
        }
        break;
    }
    switch (t->act[0]) {
    case THANATOS_ACT_HURT:
        break;
    default:
        Enemy_DecayKnockDown(t);
        break;
    }
    Thanatos_CountTargetApartFrames(t, t->targetIndex);
    if (t->act[0] != THANATOS_ACT_SET_UP) {
        Enemy_SendScenarioMessageOnce(t, 0);
    }
    Enemy_DecayKnockDown(t);
    D_00707AB0[t->act[0]](t);
    Thanatos_ShowModelParts(t);
    if (t->skipRootMotion == 0) {
        if (D_0023BFE0 != 0) {
            Actor_MoveByMotionStep(t);
        } else {
            Char_RotatedDisplacement(t);
        }
    } else {
        memset(t->vel, 0, 12);
    }
    if (t->act[0] != THANATOS_ACT_HIDDEN) {
        if (--t->unk_D4A <= 0) {
            t->unk_D4A = 30;
            request_spatial_actor_sound_bank12(t, 6, 0);
        }
    }
    Thanatos_TurnHeadToTarget(t, 0);
    Enemy_AddToHittableList(t);
    forward_actor_6f18a0_one(t);
    if (t->act[0] != THANATOS_ACT_SET_UP && t->act[0] != THANATOS_ACT_HIDDEN && Enemy_IsSetInOtherRoom(t)) {
        Thanatos_Hide(t);
    }
}

