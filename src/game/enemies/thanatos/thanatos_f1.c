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
#include "thanatos_wander_step_decls.h"

/* The door it is heading for, and where to stand for it. */
typedef struct {
    u8 pad0[0xABC];
    Vec3 saved;             /* 0xABC */
    s32 savedYaw;           /* 0xAC8 */
    s32 padACC;
    u8 link;                /* 0xAD0: the door's switch */
} LinkView;

extern void *gThanatosTarget;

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

/* Action 0, step 0: sets it up when it appears. It targets the first player in play, builds its matrix, clears its
   steps and timers, then starts the action its spawn kind (0xC2B) asks for: 0 waiting (action 5), 1 to 3 out of view
   in action 9 or its current action (1 also sets three values of its enemy set), 4 hidden, any other waiting in
   sub-step 1. Then it sets its first motion, its hp, its shadow, its hit spheres (D_0023B318) and collision.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_Init(Thing *t) {
    t->enemyFlags &= ~0x20;
    t->target = gThanatosTarget = &gPlayers[Enemy_FindFirstPlayerInPlay(t)];
    FIELD(t, u8, VER(0xD25, 0xD3D)) = 0;
    t->unkD68 = 0;
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 0;
    t->castsShadow = 0;
    t->unk_D4A = 1;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    t->timer0 = (60 / gFrameStep) * gEnemySets[t->set].startDelay;
    t->timer0 = 0xB4 / gFrameStep; /* the line above is overwritten at once */
    t->enemyFlags |= 0x201;
    t->turnSpeed = 0x71C;
    t->turnSpeed2 = 0x71C;
    FIELD(t, s16, VER(0xD52, 0xD6A)) = 1;
    FIELD(t, s16, VER(0xD54, 0xD6C)) = 0;
    switch (t->unkC2B) {
    case 0:
        t->act[0] = THANATOS_ACT_WAIT;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 1;
        t->castsShadow = 1;
        break;
    case 1:
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->moveFlags = 0xF;
        t->noHitTimer = 0xFF;
        t->timer0 = 0xA;
        D_0071A040[t->set].v = 0x12C0;
        D_0071A044[t->set].v = 0;
        D_0071A048[t->set].v = 0x21FC;
        break;
    case 2:
        t->act[0] = THANATOS_ACT_COME_INTO_ROOM;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->moveFlags = 0xF;
        t->noHitTimer = 0xFF;
        break;
    case 3:
        t->act[0] = THANATOS_ACT_COME_INTO_ROOM;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->moveFlags = 0xF;
        t->noHitTimer = 0xFF;
        break;
    case 4:
        Thanatos_Hide(t);
        break;
    default:
        t->act[0] = THANATOS_ACT_WAIT;
        t->act[1] = 0;
        t->act[2] = 1;
        t->act[3] = 0;
        t->visible = 1;
        t->castsShadow = 1;
        break;
    }
    Thanatos_SetMotion(t, 0, 0, 0.0f, 0.0f);
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    FIELD(t, s16, 0x520) = -1;
    t->knockDown = 0;
    FIELD(t, u8, VER(0xD67, 0xD83)) = 0;
    t->nextNode = 0;
    t->node = 0;
    t->targetIndex = 0;
    t->maxHp = t->hp;
    for (gSharedLoopCounter = 0; gSharedLoopCounter < ((u8 *)t->anims)[1]; gSharedLoopCounter++) {
        t->motionTracks[gSharedLoopCounter].unk1B = 0;
    }
    FIELD(t, u8, VER(0xD31, 0xD49)) = 8;
    FIELD(t, u8, VER(0xD43, 0xD5B)) = 0xC;
    t->shadowDef = D_00707D70[0];
    t->hitShape = D_0023B318[0];
    *(Vec4f *)&t->postureQuat = **D_006F4D2C[0];
    *(Vec4f *)t->sphere = *(Vec4f *)&t->postureQuat;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 0x10;
    t->lookBone = 0x16;
    t->unkC84 = 1;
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
   1 Thanatos_TurnAndWaitStep (turning round), 2 and 3 Thanatos_StepWalkAbout and 4 Thanatos_StepGoToSpot (step 4
   takes it to a jump spot, func_006C0840).
   Runs every frame it is in action 1, from its action table; you see it stalk the room.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_Roam(Thing *t) {
    jtbl_00707AE0[t->act[1]](t);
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 120 / gFrameStep;
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    /* Piece 2: then choose again, forgetting everyone so it looks afresh. */
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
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

/* The update of a Thanatos with a def entry (a scripted one), once a frame. Like Thanatos_Update it saves where it
   was (and notes in gThanatosMoved whether it moved), clears the frame's flags and motion move, measures how far its
   target is, watches for the players (not in actions 3 and 4) and answers a pending hit (not in actions 0 and 4), but
   it takes its collision sphere from the model's data until unkC80 is set, runs the functions of D_00709210, keeps
   the dead flags (0x201) in step with its health, and counts down unkD48 and unk_D50. It roars every 30 frames.
   File 2 also sets byte 0xC4A, notes in byte 0xD81 whether unkD48 is counting, and sends byte 0xC54 on itself.
   Games: File 1 only.
   Versions: Japanese. */
/* match: the action tests are && chains, not switches.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_UpdateScripted(Thing *t) {
#ifdef VERSION_F2
    FIELD(t, u8, 0xC4A) = 1;
#endif
    gScriptedThanatosTarget = t->target;
    if (t->pos[0] == t->prevPos[0] && t->pos[2] == t->prevPos[2]) {
        gThanatosMoved = 0;
    } else {
        gThanatosMoved = 1;
    }
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(ThanatosRot4 *)t->prevRot = *(ThanatosRot4 *)t->rot;
    t->moveFlags = 0x10;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x201;
    t->noHitTimer = 0;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    gThanatosUseMotionStep = 0;
    t->rootMove[0] = t->rootMove[1] = t->rootMove[2] = 0.0f;
    if ((s8)t->unkC80 == 0) {
        *(Vec4f *)&t->postureQuat = *D_006F4D2C[0][1];
        *(Vec4f *)t->sphere = *(Vec4f *)&t->postureQuat;
        *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    }
    if ((gScriptedThanatosTarget = t->target) != NULL) {
        t->targetDist = Enemy_GetPlayerDistance(t, gScriptedThanatosTarget->kind);
    }
    if (t->act[0] != THANATOS_ACT_HURT && t->act[0] != THANATOS_ACT_SLIDE_TO_SAVED_SPOT) {
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0);
    }
    if (t->act[0] != THANATOS_ACT_SET_UP && t->act[0] != THANATOS_ACT_SLIDE_TO_SAVED_SPOT && t->hitPending != 0) {
        Thanatos_TakeHitB(t);
    }
    Enemy_DecayKnockDown(t);
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    D_00709210[t->act[0]](t);
    if (t->unk_4 != 0) {
        Enemy_SpawnEffect80OnBody(t);
    }
    if (t->skipRootMotion == 0) {
        if (gThanatosUseMotionStep != 0) {
            Actor_MoveByMotionStep((DrawObjFull *)t);
        } else {
            Char_RotatedDisplacement((DrawObjFull *)t);
        }
    } else {
        memset(t->vel, 0, 12);
    }
    if (t->unkD48 > 0) {
#ifdef VERSION_F2
        FIELD(t, u8, 0xD81) = 1; /* File 2 also notes whether it is counting */
#endif
        t->unkD48--;
    } else {
#ifdef VERSION_F2
        FIELD(t, u8, 0xD81) = 0;
#endif
        t->unkD48 = 0;
    }
    if (--t->unk_D4A <= 0) {
        t->unk_D4A = 30;
        request_spatial_actor_sound_bank12((DrawObjFull *)t, 6, 0);
    }
    if (t->unk_D50 != 0) {
        if (--t->unk_D50 <= 0) {
            t->unk_D50 = 0;
        }
    }
    Thanatos_TurnHeadToTarget(t, 1);
    Thanatos_StepRampValue(t);
    Enemy_AddToHittableList(t);
    Scr_StepNodeAnglePair(t);
    Actor_StepCameraSequence(t);
#ifdef VERSION_F2
    /* File 2 copies byte 0xC54 to 0xBCC and sends it on itself */
    FIELD(t, u8, 0xBCC) = FIELD(t, u8, 0xC54);
    Enemy_SendChangedMessage(t, FIELD(t, s8, 0xC54));
#else
    func_006D34D0(t);
#endif
}


f32 Enemy_GetPlayerDistance(Thing *t, s8 p);
void forward_actor_6f18a0_one(Thing *t);
s32 Enemy_IsSetInOtherRoom(DrawObjFull *t);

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
            Actor_MoveByMotionStep((DrawObjFull *)t);
        } else {
            Char_RotatedDisplacement((DrawObjFull *)t);
        }
    } else {
        memset(t->vel, 0, 12);
    }
    if (t->act[0] != THANATOS_ACT_HIDDEN) {
        if (--t->unk_D4A <= 0) {
            t->unk_D4A = 30;
            request_spatial_actor_sound_bank12((DrawObjFull *)t, 6, 0);
        }
    }
    Thanatos_TurnHeadToTarget(t, 0);
    Enemy_AddToHittableList(t);
    forward_actor_6f18a0_one(t);
    if (t->act[0] != THANATOS_ACT_SET_UP && t->act[0] != THANATOS_ACT_HIDDEN &&
        Enemy_IsSetInOtherRoom((DrawObjFull *)t)) {
        Thanatos_Hide(t);
    }
}

