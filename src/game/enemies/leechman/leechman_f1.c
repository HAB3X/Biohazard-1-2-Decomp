/* FILE 1 ONLY | game > enemies > leechman > leechman_f1.c */
/* The Leech Man (enemy type 27), File 1: the function that runs it each frame, its set-up, and several steps.

   Start with Leechman_Update: it is what the game calls once a frame for every Leech Man. The list of all the Leech
   Man's actions and steps is at the top of leechman_steps_f1.c, with the words these comments use.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "enemy_knock.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "leechman.h"
#include "object.h"
#include "options.h"
#include "vu0.h"
#include "capcom/objhead.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "game_items_inventory_decls.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "neptune_shark.h"
#include "game_enemies_alpha_hunter_decls.h"
#include "enums/act_leechman.h"
#include "enums/scenario.h"

/* Four angles, copied at once. */
typedef struct {
    s16 v[4];
} Angles;

extern void *D_0023B00C[];
extern void *D_0023B010[];
extern Vec4f *D_0023B014[];
extern s8 gCharacterCount; /* how many players are in the game */
extern s8 gRoomLeechmanPointCounts[]; /* per room: how many points it has for a leechman to come out at */
extern void (*D_006D6F20[])(Thing *t); /* its actions */
extern Vec3 D_006D7030;
extern f32 D_006E6D10[];
extern u8 D_006FC02B[];
extern s32 D_006FC0AC[];

void Char_RotatedDisplacement(Thing *t);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
void Enemy_DecayKnockDown(Thing *t);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
void Enemy_RunKnockbacks(Thing *t, void *defs, void *slots);
void Leechman_SetStepTimers(Thing *t);
s32 get_first_room_owner(s32 room);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
s32 Leechman_FindTargetOrItem(void *o);
s8 Leechman_IsRoomClosed(u8 group, u16 room);
s32 Room_ModelOfTableEntry(u8 id);
s8 Leechman_GetRememberedPlayer(Thing *t);
void Leechman_SetStartMotion(Thing *t);
void Leechman_NoticeTarget(Thing *o);
void Enemy_UpdateTargetRelation(Thing *t, ActorHead *target);
void Leechman_TrackFlaggedPlayers(Thing *t);
void Leechman_UpdatePulses(DrawObjFull *o);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);

void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);

/* Action 1, step 3: the Leech Man walks about the room.

   What the player sees: the Leech Man wanders from point to point. It stops wandering when its time is up, when it
   finds someone or an item to go for, or when it walks into one door of The Hive's room 0x20 (32; see
   Leechman_IsFacingDoor).
   When the game runs it: once a frame while the Leech Man is in action 1, step 3.
   In: t, the Leech Man. Out: nothing; the Leech Man itself is changed.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_WalkAlongRouteStep(Thing *t) {
    s32 frames; /* the wait, one less */

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 2, 0.0f); /* motion 2, the walk */
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        /* Piece 0: work out where to head: afresh (0), or carrying on (1) if it was already walking its route.
           unkB9D is which of the room's routes it walks. */
        if (t->prevAct[0] != 1 || t->prevAct[1] != 3) {
            Enemy_UpdateRouteGoal(t, 0, t->unkB9D);
        } else {
            Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
        }
        break;
    case 1:
        /* Piece 1: keep heading along the route, turning at most 0xB6 a frame (1 degree). */
        Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
        t->rot[1] += S16_ClampAbs(Geom_HeadingTo(t->pos, t->goalPos) - t->rot[1], 0xB6);
        /* Count the wait down. When it is over, pick an idle step. Otherwise, a target or an item found: react to it.
           Or, facing the special door: step 13. */
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames < 0) {
            Leechman_ChooseIdleStep(t);
        } else if (Leechman_FindTargetOrItem(t) != 0) {
            Leechman_NoticeTarget(t);
        } else if (Leechman_IsFacingDoor((DrawObjFull *)t) != 0) {
            Leechman_StartAction(t, 1, 13);
        }
        /* Play the walk at the Leech Man's own speed (gEnemySpeeds holds one speed for each kind of enemy). */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        break;
    }
}

/* Runs one Leech Man for one frame. This is the function the game calls for every Leech Man, every frame.

   What the player sees: everything the Leech Man does comes from here.
   When the game runs it: once a frame for each Leech Man.
   In: t, the Leech Man. Out: nothing; the Leech Man itself is changed.

   The order: remember last frame, clear this frame's flags, answer a hit, hide it if it belongs in another room, run
   the action, move, note which players it reacts to, queue it for the frame's later work, and (online) tell the others.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_Update(Thing *t) {
    Leechman *leech = (Leechman *)t; /* the same Leech Man, seen as its own part of the record */
    s32 r; /* what answering the hit did */

    /* Remember where it was and how it was turned. */
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Angles *)t->prevRot = *(Angles *)t->rot;
    /* Start the frame clean. Of the movement flags only 0x10 stays on (what it does is not known yet). It stands on
       the floor, its motion may move it, it can be hit, and there is nothing to tell the others. Enemy flag 0x100
       goes off (what it does is not known yet either). */
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x100;
    Enemy_UpdateTargetRelation(t, t->target); /* how far away its target is and in which direction */
    Enemy_DecayKnockDown(t); /* the count of hits towards a knock-down runs down a little */
    /* Its first timer counts down to 0 by itself. */
    if (t->timer0 > 0) {
        t->timer0--;
    }
    /* It has a hit to answer. Leechman_TakeHit answers 0 when nothing changed and 1 when the hit started a new step:
       then set that step's timers. With any answer but 0, (online) tell the others. */
    if (t->hitPending != 0) {
        r = Leechman_TakeHit(t) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                Leechman_SetStepTimers(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    /* Dead: players' aim skips it and partners ignore it. Alive: both off. */
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    } else {
        t->enemyFlags &= ~0x201;
    }
    /* Its record says it is in another room than the one loaded: hide it (action 5, step 0), unless it is hidden
       already or at a step 0. */
    if (t->room != gEnemySets[t->set].room && t->act[0] != LEECHMAN_ACT_HIDDEN && t->act[1] != 0) {
        t->act[0] = LEECHMAN_ACT_HIDDEN;
        t->act[1] = 0;
        t->act[3] = 0;
        t->act[2] = 0;
    }
    /* Run its action: D_006D6F20 is the list of its six action functions (step_tables_f1.c), one for each action
       number in act[0]. */
    D_006D6F20[t->act[0]](t);
    /* Unless the step said no, move it by what its motion asks. */
    if (t->skipRootMotion == 0) {
        Char_RotatedDisplacement(t);
    }
    Leechman_TrackFlaggedPlayers(t); /* note which players have the state it reacts to */
    Enemy_AddToHittableList(t); /* put it on this frame's list of things players' attacks can hit */
    /* any knock-back under way (D_006D6FC8: its knockback shapes) */
    Enemy_RunKnockbacks(t, D_006D6FC8, leech->hitSlots);
    Enemy_SendChangedMessage(t, t->tellOthers); /* (online) send what was noted in tellOthers */
    /* (online) Once in its life, tell the others one note picked by the scenario (Enemy_SendScenarioMessageOnce). */
    Enemy_SendScenarioMessageOnce(t, 3);
    /* The original asks "is this an online game?" here and does nothing with the answer. Nothing happens in the
       game. Code note: the empty test stays so it rebuilds exactly. */
    if (is_session_submode_1_or_2() == 1) {
        return;
    }
}

/* Is the Leech Man walking into the special door?

   What the player sees: in the scenario "The Hive", room 0x20 (32), a Leech Man that walks up to one particular door
   goes through it (step 13 handles that).
   When the game runs it: from the Leech Man's walking and chasing steps, each frame.
   In: o, the Leech Man. Out: 1 when the door 50 units ahead of it is that door; otherwise 0. Only the machine that
   runs the room answers 1.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Leechman_IsFacingDoor(DrawObjFull *o) {
    Vec3 p = D_006D7030; /* a point 50 units ahead of the Leech Man (action_offsets_f1.c) */

    /* Only in The Hive, room 0x20. */
    if (gOptions.scenario != SCENARIO_THE_HIVE || o->room != 0x20) {
        return 0;
    }
    /* Only on the machine of the first player in the room. */
    if (gGame.playerNo != get_first_room_owner(o->room)) {
        return 0;
    }
    /* Turn the "ahead" offset by the way it faces and add its position. */
    flvecRotY(&p.x, kTwoPi * (s32)(u16)o->rot[1] / 65536.0f);
    Vec3_Add(&p.x, &p.x, o->pos);
    /* Clear its door notes, then look for a door within 20 units of that point. A room's doors are marked by
       invisible boxes (trigger zones); kind 4 is the door kind. */
    o->doorModel = 0;
    o->doorAction = 0;
    o->doorPending = 0;
    Zone_Trigger(20.0f, &p.x, o, 4);
    /* No door there: no. A door: yes if it is the room's second listed door model (entry 1 of the room's table;
       which door that is in the room is not known yet). */
    if (o->doorPending == 0) {
        return 0;
    }
    return (u8)o->doorModel == (Room_ModelOfTableEntry(1) & 0xFF);
}

/* Should the Leech Man leave its room now?

   What the player sees: a Leech Man with nothing to do here walks off and turns up in another room.
   When the game runs it: when the Leech Man chooses what to do next.
   In: t, the Leech Man. Out: 1 to leave (it then starts step 11), 0 to stay.

   How it decides, in this order:
      its set is not marked "always" (only those Leech Men roam)     stay
      this machine does not run the room                             stay
      it is still playing its entering motion (5)                    stay
      no player is in this room                                      leave
      an item it goes for lies in another open room, none here       leave
                 (item type 0x3200; which item that is in the game is not known yet)
      it remembers a player                                          leave
      its minimum stay in this room is over ("wait" below 0)         leave

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Leechman_ShouldLeaveRoom(Thing *t) {
    s32 i; /* a player's number */
    s32 found = 0; /* 1 when a player is in this room */
    DrawObjFull *p = gPlayers; /* a player */
    s32 hit; /* 0 no such item anywhere, 1 one in another room, 2 one in this room */
    s32 room; /* a room's number */

    if (t->always == 0) {
        return 0;
    }
    if (gGame.playerNo != get_first_room_owner(t->room)) {
        return 0;
    }
    if (t->motion == 5) {
        return 0;
    }
    /* Is any player here: in the game, visible and in this room? */
    for (i = 0; i < gCharacterCount; i++, p++) {
        if (p->active != 0 && p->visible != 0 && Char_IsOutOfGame(p, 0) == 0 && p->room == t->room) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        return 1;
    }
    hit = 0;
    /* Look through rooms 1 to 34 for one that has Leech Man points, is open to this Leech Man, and holds an item of
       type 0x3200 that nobody carries. One in its own room ends the search. */
    for (room = 1; room < 35; room++) {
        if (gRoomLeechmanPointCounts[room] != 0 && Leechman_IsRoomClosed(t->group, room) == 0 &&
            ItemSlot_FindUnownedFlagged(room, 0x3200) != 0) {
            hit = 1;
            if (room == t->room) {
                hit = 2;
                break;
            }
        }
    }
    if (hit == 1) {
        return 1;
    }
    if (Leechman_GetRememberedPlayer(t) != 0) {
        return 1;
    }
    return ((Leechman *)t)->wait < 0;
}

/* Action 5, step 3: the Leech Man comes out in a room.

   What the player sees: the room's effect at one of its Leech Man points starts; a moment later the Leech Man appears
   there and plays its entering motion.
   When the game runs it: once a frame while the Leech Man is in action 5, step 3.
   In: t, the Leech Man. Out: nothing; at the end it is no longer hidden and picks an idle step.

   How it differs from Leechman_EnterAtPlace (leechman_steps_f1.c): the point is the one its room script gave it when
   it was placed (params[0]), and there is no first one-second wait.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_EmergeAtSpawnPoint(Thing *t) {
    Leechman *leech = (Leechman *)t; /* the same Leech Man, seen as its own part of the record */
    ReenterDelays delays; /* a small table of waiting times */
    s8 point; /* which of the room's points */
    u8 room; /* the room */

    /* For this frame: walls do not stop it (1), nothing can hit it (4), it moves as far as its animation does (8). */
    t->moveFlags |= 0xD;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        /* Piece 0: hidden. If the room has points for it: put it at its point, 221 units up; start the room's effect
           at the point. The effect's answer picks how long to wait from a small table (D_0023A8A8). (Online) tell
           the others its new place (message 0x35). A room with no points sets the piece to 0xFF, which no piece
           handles: the step then does nothing until another part of the game moves it on. */
        if (gRoomLeechmanPointCounts[t->room] > 0) {
            room = t->room;
            delays = D_0023A8A8;
            point = t->params[0];
            Leechman_GetSpawnPoint(t->pos, room, point);
            t->pos[1] += 221.0f;
            t->timer1 = delays.frames[Room_StartPairCurveOnce(
                (s8)t->room, point)];
            Enemy_SendChangedMessage(t, 0x35);
        } else {
            t->act[2] = 0xFF;
        }
        leech->wait = 3600 / gFrameStep; /* it will stay in this room at least a minute before it may leave */
        /* Start its trail of leech effects, unless that was done before. */
        if (leech->unkD33 == 0) {
            Leechman_SpawnLeechEffects(t);
        }
        break;
    case 1:
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        /* Piece 1: after the wait, show it and start the entering motion (5). */
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Leechman_PlayMotion(t, 5, 0.0f);
        }
        break;
    case 2:
        /* Piece 2: when the motion ends, clear the hidden-step note (unkC2B: the hidden step it was at, plus 1; 0 is
           not hidden) in the Leech Man and in its record, tell the others (message 0x32 carries that note), and pick
           an idle step. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            Enemy_SendChangedMessage(t, 0x32);
            Leechman_ChooseIdleStep(t);
        }
        break;
    }
}

/* Action 0: sets a new Leech Man up.

   What the player sees: when a room loads, its Leech Man is hidden, lying down, or up and about, as it was left.
   When the game runs it: once, on the Leech Man's first frame.
   In: t, the Leech Man. Out: nothing; it is set up and in action 5 (hidden), 4 (down) or 1 (moving about).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_Init(Thing *t) {
    Leechman *leech = (Leechman *)t; /* the same Leech Man, seen as its own part of the record */
    Vec4f *src; /* the sphere that goes with its hit shape */
    u8 c; /* its row in the room's list of enemies */

    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx); /* build its turn from its three angles */
    t->visible = 1; /* drawn */
    t->shadow = 1; /* it has a shadow */
    t->moveScale = 1.0f;
    /* No motion yet (unkC80 is cleared too; what it holds is not known yet). Its shadow shape, the shape attacks can
       hit and the sphere that goes with it (the sphere is copied into postureQuat and its two copies). What it bumps
       into (collMask: one bit for each kind of wall or floor; which kinds 0x20FFFF picks is not known yet). unk551
       is set to 0xB (not known yet). The bone others look at is 0x15. */
    t->unkC80 = 0;
    t->motion = -1;
    t->shadowDef = D_0023B00C[0];
    t->hitShape = D_0023B010[0];
    src = D_0023B014[0];
    t->postureQuat = *src;
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 0xB;
    t->lookBone = 0x15;
    /* Both its knock-backs off; its last action (4 bytes) and its four timers (8 bytes, timer0 to timer3) at 0. */
    leech->hitSlots[0].state = 0;
    leech->hitSlots[1].state = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    /* How it senses people: it sees and hears within 150 units, all round (0x10000 is a full turn). unkBD0 and
       unkC90 are a second range and angle, set the same. Its two turning speeds. */
    t->unkBD0 = 150.0f;
    t->sightRange = 150.0f;
    t->unkC90 = 0x10000;
    t->sightAngle = 0x10000;
    t->turnSpeed = 0x2D8; /* its turn speed: about 4 degrees a frame (0x10000 a full turn) */
    t->turnSpeed2 = 0x71C; /* its fast turn speed: about 10 degrees a frame */
    t->unkC37 = 0; /* its attack note (see Leechman_RunAction1) */
    leech->wait = 3600 / gFrameStep; /* it stays in a room at least a minute */
    leech->rememberedSlot = -1; /* it remembers no player */
    /* How fast it falls, from a table by its set-up entry (def; entries 8 and up do not fall). */
    if (t->def < 8) {
        t->gravity = D_006E6D10[t->def]; /* its pull down, by its kind (D_006E6D10) */
    } else {
        t->gravity = 0;
    }
    c = t->set;
    /* Its record says it is in another room than the one loaded: hidden (action 5, step 0). */
    if (gEnemySets[c].room != gOptions.room) {
        t->act[0] = LEECHMAN_ACT_HIDDEN;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
    /* It was hidden at some step when the players left: hidden again, at that step (the note holds the step plus 1). */
    } else if (t->unkC2B != 0) {
        t->act[0] = LEECHMAN_ACT_HIDDEN;
        t->act[1] = t->unkC2B - 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
    } else {
        /* Its record says it is dead: down (action 4), at the step its record kept (unkB9E) if that is one of the
           lying steps (0, 2, 4, 6), else step 0; piece 5 starts the lying motion afresh. */
        if (gEnemySets[c].dead & 3) {
            t->act[0] = LEECHMAN_ACT_DOWN;
            t->act[1] = t->unkB9E;
            t->act[2] = 5;
            t->act[3] = 0;
            if (t->act[1] != 0 && t->act[1] != 2 && t->act[1] != 4 && t->act[1] != 6) {
                t->act[1] = 0;
            }
            Leechman_SetStepTimers(t);
            t->tellOthers = 1; /* (online) tell the other players' machines */
        } else {
            /* Otherwise up and about: action 1, step 0, with full health if it had none. */
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            if (t->hp <= 0) {
                t->hp = t->maxHp;
            }
            Leechman_SetStepTimers(t);
            t->tellOthers = 1; /* (online) tell the other players' machines */
        }
    }
    Leechman_SetStartMotion(t); /* the motion that goes with that action and step */
    /* Its trail of leech effects, unless started before (unkD33 counts up once they start). Then a task (a small job
       the game runs each frame beside it) for its two pulse countdowns (Leechman_UpdatePulses). */
    if (leech->unkD33 == 0) {
        Leechman_SpawnLeechEffects(t);
    }
    create_callback_task(t, Leechman_UpdatePulses);
    /* Offline, room 27 (0x1B) gets no Leech Man points: D_006FC02B is room 27's count in gRoomLeechmanPointCounts
       and D_006FC0AC its list in gLeechmanRoomPoints (room_points_f1.c). */
    if (is_session_offline() == 1) {
        D_006FC02B[0] = 0;
        D_006FC0AC[0] = 0;
    }
}

/* Action 1, moving about: decides whether the Leech Man should give up and leave the room, then runs the step.

   When the game runs it: once a frame while the Leech Man is in action 1.
   In: t, the Leech Man. Out: nothing.

   When it leaves (step 11): only a roaming Leech Man, on the machine that runs the room, in steps 4 to 6 past the
   step's first frame, with a target. Then either: the target is bleeding (status 2) and has flag 0x10000 (not known
   yet), the room is not 0x20, and a computer-run partner is also in the room; or it has found nothing and remembers a
   player; or it has spent over two minutes (7200 ticks) on this target.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_RunAction1(Thing *t) {
    Leechman *leech = (Leechman *)t; /* the same Leech Man, seen as its own part of the record */

    /* How well it knows each player, from what it sees and hears (it looks from bone 0x15 of its skeleton). */
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x15);
    /* A roaming Leech Man in the calm steps 0 to 3: its minimum stay counts down. */
    if (t->always != 0 && t->act[1] >= 0 && t->act[1] < 4) {
        leech->wait--;
    } else if (t->act[1] >= 4 && t->act[1] < 7) {
        DrawObjFull *target = t->target;
        u8 found = Leechman_FindTargetOrItem(t);

        if (t->always != 0 && gGame.playerNo == get_first_room_owner(t->room) && t->act[2] != 0 && target != NULL) {
            if ((target->status & 2) && (target->flags & 0x10000) && t->room != 0x20) {
                s32 i;
                s32 count = 0;

                /* Count the computer-run partners in the room, other than its target. match: the original reads the
                   number of players as a bigger number than it is kept as; this line does the same. */
                for (i = 0; i < *(s32 *)&gCharacterCount; i++) {
                    DrawObjFull *p = &gPlayers[i];

                    if (Char_IsOutOfGame(p, 0) == 0 && p->isNpc != 0 && p != target && t->room == p->room) {
                        count++;
                    }
                }
                if (count > 0) {
                    Leechman_StartAction(t, 1, 11);
                    return;
                }
            } else {
                if (found == 0 && Leechman_GetRememberedPlayer(t) != 0) {
                    Leechman_StartAction(t, 1, 11);
                    return;
                }
                if (leech->chaseTime > 7200 / gFrameStep) {
                    Leechman_StartAction(t, 1, 11);
                    return;
                }
            }
        }
    }
    /* Its attack note (unkC37): 0 while it takes an item (step 10), 1 otherwise. Its attack steps set more bits in
       it; what reads it is not known yet. */
    if (t->act[1] == 10) {
        t->unkC37 = 0;
    } else {
        t->unkC37 = 1;
    }
    /* On the step's first frame, make sure it is drawn. */
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
    }
    D_006D6F40[t->act[1]](t); /* run its step: D_006D6F40 lists the 16 step functions of action 1 */
}

/* Action 1, step 0: the Leech Man stands idle.

   What the player sees: the Leech Man stands still, until it gets bored or notices someone or an item.
   When the game runs it: once a frame while the Leech Man is in action 1, step 0.
   In: t, the Leech Man. Out: nothing; the Leech Man itself is changed.

   The pieces, by the number in t->act[2]: 0 start the standing motion; 1 stand, counting a wait and looking about; 5
   and 6 play motion 10 once first; 10 and 11 play motion 11 once first (other steps come in at 5 or 10). Motions 10
   and 11 are two short idle animations; what they show is not known yet.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_IdleStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 0, 0.0f); /* motion 0, standing */
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Piece 1: each time the motion comes round (the answer 2: the animation has looped), count the wait
           (timer1) down; when it is over, pick another idle step. Otherwise look for a target or an item, and react
           to one found. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                Leechman_ChooseIdleStep(t);
            }
        } else if (Leechman_FindTargetOrItem(t) != 0) {
            Leechman_NoticeTarget(t);
        }
        break;
    case 5:
        /* Piece 5: play motion 10 first. */
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 10, 0.0f);
        break;
    case 6:
        /* Piece 6: when it ends, start the step from piece 0. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    case 10:
        /* Piece 10: play motion 11 first. */
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 11, 0.0f);
        break;
    case 11:
        /* Piece 11: when it ends, start the step from piece 0. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
}
