/* BOTH GAMES | game > rooms > rooms_route_cursor.c */
/* Two things of the room.

   1. Enemies that walk from room to room on their own (File 1's copies of the route steps): placing an enemy set on
      its route in a room, waiting at a closed door, going through it into the next room, and telling the other
      players where it went. An "enemy set" is one row of gEnemySets (see rooms_route_lists.c); its "route work" is the
      small record of where it is going and how long it still waits (EnemySetRouteWork).
   2. The room's switches: up to 16 moving parts of the room (doors that swing or slide, lifts, levers), each worked by
      a door zone. A switch plays a "curve": a list of key values at set frames that turn, slide or lift its model,
      with timed sounds.

   How the games differ: the route steps (EnemySet_PlaceInRoom to EnemySet_RunRouteWork) are File 1's; File 2 has its
   own copies in enemy_set_routes_f2.c. File 2 keeps the switches further into the room's work area (0x4F40, not
   0x4730).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "model.h"
#include "route_packet.h"
#include "alpha_hunter_actions.h"
#include "crow_actions.h"
#include "game_enemies_zombie_decls.h"
#include "game_rooms_decls.h"
#include "game_types.h"
#include "sliding_model.h"
#include "enemy_set_route_work.h"

s8 Route_FindNearestPoint(f32 *pos, s8 to, s8 a, s8 b);
s8 Route_PickPointNearby(f32 *pos, s8 to, s8 a, s8 b, s32 c);

s16 EnemySet_RouteWaitValue(void *e);
s8 Enemy_PickRoutePoint(f32 *pos, s8 to, s8 from);
s32 Room_ChooseRecordStep(EnemySet *a, u8 *b);
s32 EnemySet_WriteFixedSpawnPosition(void *a, void *b);
s32 EnemySet_InitRouteWorkPhase(void *a, void *b);
s32 EnemySet_WriteFixedSpawnPositionOnce(void *a, void *b);
extern u8 *D_006D71F0[];             /* by route node: a count, then one byte per point */

/* The room's switches: 16 records of 0x60 bytes in the room's work area (D_00470090), each worked by the door zone
   of the same number (zone kind 0 or 2). */

/* The door zone's fields a switch reads. Kinds 0 and 2 keep the same things at different places. */
typedef struct {
    u8 unk0[0x30];
    u8 kind;            /* 0x30 */
    u8 unk31[0x40 - 0x31];
    s32 id;             /* 0x40 */
    u8 model2;          /* 0x44: (kind 2) */
    u8 unk45[3];
    s32 base2;          /* 0x48: (kind 2) D_0023A8F0 entry */
    u8 model0;          /* 0x4C: (kind 0) */
    u8 unk4D[0x54 - 0x4D];
    s32 base0;          /* 0x54: (kind 0) */
    u8 type2;           /* 0x58: (kind 2) */
    u8 unk59[0x60 - 0x59];
    u8 type0;           /* 0x60: (kind 0) */
    u8 unk61[0x71 - 0x61];
    u8 dir;             /* 0x71: (script op Scr_SetZoneSwitchValue) */
} SwitchZone;

/* Switch i's record. */
#define SWITCH(i) ((RoomSwitch *)(D_00470090 + (i) * 0x60 + VER(0x4730, 0x4F40)))

/* A curve's key: the value (an angle or a distance) the switch reaches at frame t. A list ends at t = -1. */
typedef struct {
    f32 v;
    s32 t;
} SwitchKey;

/* A curve's timed sound: sound a plays once the curve passes frame t. A list ends at t = -1. */
typedef struct {
    u16 a;
    s32 t;
} SwitchEv;

/* Room model k's resting place and turn (a 4x4 matrix: a grid of 16 numbers that places a model). */
#define RPART(k) ((Mat44 *)(r + (k) * 0x40 + 0xB20))

/* The room's work area: its models' places, switches, door slots and more. */
extern u8 D_00470090[0x6D40];
extern u8 *D_006ED840[];        /* the switch programs: a move kind, then curve numbers */
extern u8 D_006ED780[][2];      /* per curve number: two bytes a switch keeps (RoomSwitch.unk1) */
extern SwitchKey *D_006ED8D0[]; /* per curve: its keys */
extern SwitchEv *D_006EDD70[];  /* per curve: its timed sounds (NULL: none) */
void *Zone_FindDoor(u8 id);
void set_door_slot_pose_from_first_key(RoomSwitch *e, u8 *anim);
void Switch_RunAnimation(u8 i);

/* Puts a wandering enemy on the route points of the room it is in, when that room has any.

   When the game runs it: when File 1 starts an enemy set's route work (Room_ChooseRecordStep, rooms_2.c). You do not
   see it: the enemy is in another room; later it may walk in through a door.
   In: rec, the enemy set; w, its route work; publish, 1 to record its new position too (0: only clear the set's
   "hidden" step). Out: nothing. It picks the route point nearest to where it stands and the point it walks to, and
   starts its wait: its wait number from the set, times 30 frames (1 second each at 30 frames a second).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void EnemySet_PlaceInRoom(EnemySet *rec, EnemySetRouteWork *w, s32 publish) {
    f32 pos[3];
    s8 count;
    s8 from;

    /* Two numbers per room from the game's route tables: how many route points the room has (0 or less: none), and
       the point the search starts from (0 or less: use the room number). */
    count = D_006D71B0[rec->room];
    if (count > 0) {
        from = D_006D71C0[rec->room];
        if (from <= 0) {
            from = rec->room;
        }
        pos[0] = rec->pos[0];
        pos[1] = rec->pos[1];
        pos[2] = rec->pos[2];
        /* The nearest route point, then the point it walks to (pos is moved there). */
        w->nearestPoint = Route_FindNearestPoint(pos, rec->room, count, from);
        w->endPoint = Route_PickPointNearby(pos, rec->room, count,
                                                                                             from, (s8)w->nearestPoint);
        w->wait = FIELD(rec, s16, 0x3C) * 30;
        /* Record where it is now (and tell the other players), or only clear its hidden step. */
        if (publish) {
            write_record_position_flag(rec, pos, 0);
        } else {
            write_record2a_and_optionally_send(rec, 0);
        }
    }
    w->step = 0;
}

/* Answers 1 when a wandering enemy may walk on past route node n, else 0. Node 2 is always open; nodes 1, 5, 11 and
   13 open once the story has set one event flag each (bits 14, 15, 16 and 22 of the first word of the game's event
   flags; which story events these are is not known yet); every other node is closed.

   Runs while File 1 moves an enemy set along its route (service_record_route_substates_...). You see it only later,
   when an enemy comes through a door it could not pass before.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s8 EnemySet_CanPassNode(s8 n) {
    s8 r = 0;

    switch (n) {
    case 1:
        if (D_0048AD94[0] & 0x4000) {
            r = 1;
        }
        break;
    case 5:
        if (D_0048AD94[0] & 0x8000) {
            r = 1;
        }
        break;
    case 0xB:
        if (D_0048AD94[0] & 0x10000) {
            r = 1;
        }
        break;
    case 0xD:
        if (D_0048AD94[0] & 0x400000) {
            r = 1;
        }
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}

/* Reads route node node's byte for the point a character has reached (its timer2 counts the points), from the
   game's list of route bytes (per node: how many points, then one byte each). Out: that byte, or 0 past the last
   point or for a node with no list. What the byte tells the enemy is not known yet.

   On node 5's fourth point (number 3) it also sets event flags 4, 16 and 17 for this player, when flag bank 6 of the
   game's saved flags has bit 3 set and bits 4, 16 and 17 clear (the same numbers it sets; which story events these
   are is not known yet).

   Runs while File 1 moves an enemy set along its route (service_record_route_substates_...).
   Name: worked out from what it does.

   Code note: match: (kept this way to rebuild the original exactly) the `goto done` for the past-the-end answer; a
   plain `return 0` there builds different code.

   Games: File 1 only.
   Versions: Japanese. */
u8 RouteNode_PointByte(DrawObjFull *o, s8 node) {
    u8 *tbl;
    u16 idx;
    u8 r;
    u32 f;

    tbl = D_006D71F0[node];
    if (tbl != NULL) {
        idx = (u16)o->timer2;
        if (idx >= tbl[0]) {
            r = 0;
            goto done;
        }
        r = tbl[idx + 1];
        if (node == 5 && idx == 3) {
            f = gWorldState.flagBanks[6][0];
            if ((f & 8) && !(f & 0x10) && !(f & 0x10000) && !(f & 0x20000)) {
                EvFlag_PutAsOurs(4, 1);
                EvFlag_PutAsOurs(0x10, 1);
                EvFlag_PutAsOurs(0x11, 1);
            }
        }
    } else {
        r = 0;
    }
done:
    return r;
}

/* Sends a wandering enemy through the door into the next room on its way to room to.

   In: e, the enemy set; w, its route work; to, the room it is heading for. Out: 1 when it went, 0 when there is no
   way there. It sets the set's event flag for this player (Enemy_SetScenarioEventFlag), picks the route points it
   enters the next room by, then moves the set there and tells the other players (EnemySet_ArriveInRoomAndTell).
   It sends a random number 0 to 7 with it; what the other side does with it is not known yet.

   Runs from the two door waits below, when the wait is over. You may see the enemy walk in through the door.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 EnemySet_SendIntoRoom(EnemySet *e, EnemySetRouteWork *w, s8 to) {
    f32 pos[3];
    s8 edge;
    s8 from;
    s8 a;

    if (Room_NextRoomOnRoute(e->room, to, &edge) < 0) {
        return 0;
    }
    w->step = 0;
    Enemy_SetScenarioEventFlag(e->index, 1);
    from = e->room;
    a = D_006D71B0[to];
    /* Where it comes in, then (when the room has route points) the nearest point and the point it walks to. */
    w->endPoint = Enemy_PickRoutePoint(pos, to, from);
    if (a >= 0 && w->endPoint >= 0) {
        w->nearestPoint = Route_FindNearestPoint(pos, to, a, from);
        w->endPoint = Route_PickPointNearby(
            pos, to, a, from, (s8)w->nearestPoint);
    }
    EnemySet_ArriveInRoomAndTell(e, (u8)to, (u8)edge, (s16)(random_number(1) & 7));
    return 1;
}

/* A wandering enemy waits by the door, then goes through it on its way to room to.

   When the game runs it: each frame while the enemy set waits (called from service_record_route_substates_...).
   You see nothing until it comes through the door.
   In: e, the enemy set; w, its route work; to, the room it is heading for. Out: 0 while it waits (or when there is
   no way), 1 once it went through, -1 when its wait ended but the door is in use (the room's saved state marks that
   door, in its first or fourth column of door bits): it then waits again, for its type's wait (30 frames, 1 second,
   for most types; 90 frames, 3 seconds, for type 1).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 EnemySet_WaitThenSendIntoRoom(EnemySet *e, EnemySetRouteWork *w, s8 to) {
    s8 from = e->room;
    s32 r = 0;
    u8 edge;

    if (Room_NextRoomOnRoute(from, to, (s8 *)&edge) < 0) {
        return 0;
    }
    if (--w->wait <= 0) {
        if (Route_Word3BitSet((u16)from, edge) != 0 ||
            Route_Word0BitSet((u16)from, edge) != 0) {
            w->wait = EnemySet_RouteWaitValue(e);
            r = -1;
        } else if (EnemySet_SendIntoRoom(e, w, to) != 0) {
            r = 1;
        }
    }
    return r;
}

/* A wandering enemy held up at a door on its way to room to: it pushes at the door and goes through once it is free.

   When the game runs it: each frame while the enemy set waits at the door (called from
   service_record_route_substates_...). In online play it also holds the door for the other players.
   In: e, the enemy set; w, its route work; to, the next room. Out: 1 once it went through, else 0. Each time its
   wait ends it starts the wait again and holds the door's counter on both sides with a number for its enemy type
   (60 for most types; the unit is the counter's own). It goes through once the next room's saved state no longer
   marks that door in use (its first and fourth columns of door bits both clear).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 EnemySet_WaitAtDoor(EnemySet *e, EnemySetRouteWork *w, s8 to) {
    s8 from = e->room;
    s32 r = 0;
    u8 edgeA;
    u8 edgeB;
    s32 aux;

    if (Room_NextRoomOnRoute(from, to, (s8 *)&edgeA) < 0) {
        return 0;
    }
    if (Room_NextRoomOnRoute(to, from, (s8 *)&edgeB) < 0) {
        return 0;
    }
    if (--w->wait <= 0) {
        aux = (s16)get_enemy_type_route_value(e);
        w->wait = EnemySet_RouteWaitValue(e);
        Switch_HoldCounter(from, edgeA, aux);
        Switch_HoldCounter(to, edgeB, aux);
    }
    if (Route_Word3BitSet((u16)to, edgeA) == 0 &&
        Route_Word0BitSet((u16)to, edgeA) == 0) {
        if (EnemySet_SendIntoRoom(e, w, to) != 0) {
            r = 1;
        }
    }
    return r;
}

/* Runs an enemy set's route work, by its route kind (0 to 3).

   When the game runs it: when a File 1 scenario command starts or moves on an enemy set (EnemySet_RunScenarioOp).
   In: a, the enemy set; b, its route work; kind; mode, 0 to start the work, 1 to move it on one frame. Out: what the
   kind's function answers (0 for an unknown kind or mode).
   Kinds: 0 a wandering enemy (it picks a route, then walks it room to room); 1 a timer (starting does nothing; each
   frame the timer counts up and, past its limit, sets the set's event flag and stops); 2 an enemy at a fixed place
   (the scenario's fixed position is written into it, once); 3 the other route kind (its route work starts a phase,
   then moves on phase by phase and picks the next stretch of the route).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 EnemySet_RunRouteWork(void *a, void *b, u8 kind, u8 mode) {
    s32 r = 0;

    if (mode == 0) {
        switch (kind) {
        case 0:
            r = Room_ChooseRecordStep(a, b);
            break;
        case 1:
            r = func_005A1250();
            break;
        case 2:
            r = EnemySet_WriteFixedSpawnPosition(a, b);
            break;
        case 3:
            r = EnemySet_InitRouteWorkPhase(a, b);
            break;
        }
    }
    if (mode == 1) {
        switch (kind) {
        case 0:
            r = service_record_route_substates_waits_point_progress_and_pose_transitions(a, b);
            break;
        case 1:
            r = Record_AdvanceWorkTimer(a, b);
            break;
        case 2:
            r = EnemySet_WriteFixedSpawnPositionOnce(a, b);
            break;
        case 3:
            r = advance_record_route_work_phase_and_select_next_segment_candidate(a, b);
            break;
        }
    }
    return r;
}

/* Does nothing. The game calls it every frame of play, between building the blocked-squares grid and the attacks
   (game_phase_playing.c); it is empty in both games. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Play_DoNothingEachFrame(void) {
}

/* Moves one of the room's switches (a door, a lift) a frame along its curve.

   When the game runs it: every frame, for each switch (Switch_UpdateAll). You see the door swing open or the lift
   move.
   In: i, the switch. Out: nothing. Its model's place is the room model's resting place, turned or moved by the
   curve's value for this frame. The curve's value goes in a straight line between two keys. Timed sounds play as the
   curve passes them. At the last key the switch stops (runStep 0) and is marked done (state 2).

   Its run state (runStep): 0 still, nothing to do; 1 starting: go back to the first key and frame, then on as 2;
   2 running. How the value moves it (moveKind): 0 turns it about the up-down line; 1 slides it sideways (its own
   left-right); 2 lifts it; 3 slides it forwards. The curves count 60 frames a second, so in normal play (30 a
   second, gOptions.halfRate set) it moves two curve frames each game frame.
   Name: worked out from what it does (first given by a fan's label list).

   Written this way to show what the original does; it does not rebuild it byte for byte yet (the compiler picks
   different working slots, registers, for a few values and adds two numbers in the other order), so the game uses
   the original's own code.

   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* s-register numbering and add.s operand order */
void Switch_RunAnimation(u8 i) {
    u8 *r = D_00470090;
    RoomSwitch *e = SWITCH(i);
    SwitchKey *k;
    SwitchEv *ev;
    SwitchEv *evs;
    s32 n;
    s32 j;
    f32 f;
    f32 *vz;
    f32 *vy;
    f32 *oz;
    f32 v[3];
    f32 out[4];
    Mat44 m;

    switch (e->runStep) {
    case 0:
        return;
    case 1:
        e->frame = 0;
        e->key = 0;
        e->ev = 0;
        e->runStep++;
        e->mtx = *RPART(e->model);
        /* fall through: it starts running this same frame */
    case 2:
        break;
    }
    n = gOptions.halfRate != 0 ? 2 : 1;
    vz = &v[2];
    vy = &v[1];
    oz = &out[2];
    for (j = 0; j < n; j++) {
        /* This frame's value: part way from this key to the next, by how far the frame is between them. */
        k = D_006ED8D0[e->curve] + e->key;
        f = (k[1].v - k[0].v) * (f32)(e->frame - k[0].t) / (f32)(k[1].t - k[0].t);
        f += k[0].v;
        switch (e->moveKind) {
        case 0: /* turn about the up-down line by the angle f (in radians, where a full turn is 6.28; turned into
                   the game's angle units, 0x10000 a full turn) */
            Mtx_SetAngles(0, flConvertRtoS(f) & 0xFFFF, 0, &m);
            flmatInit((f32 *)&e->mtx);
            flmatMul33((f32 *)&e->mtx, (f32 *)&m, (f32 *)RPART(e->model));
            e->mtx.m[3][0] = RPART(e->model)->m[3][0];
            e->mtx.m[3][1] = RPART(e->model)->m[3][1];
            e->mtx.m[3][2] = RPART(e->model)->m[3][2];
            e->mtx.m[3][3] = RPART(e->model)->m[3][3];
            break;
        case 1: /* slide sideways by f along its own left-right line */
            e->mtx = *RPART(e->model);
            v[0] = f;
            *vz = 0.0f;
            *vy = 0.0f;
            flvecApplyMat33(out, v, (f32 *)&e->mtx);
            e->mtx.m[3][0] = out[0] + RPART(e->model)->m[3][0];
            e->mtx.m[3][2] = *oz + RPART(e->model)->m[3][2];
            break;
        case 2: /* lift by f */
            e->mtx = *RPART(e->model);
            e->mtx.m[3][1] = f + RPART(e->model)->m[3][1];
            break;
        case 3: /* slide forwards by f along its own front-back line */
            e->mtx = *RPART(e->model);
            *vz = f;
            *vy = 0.0f;
            v[0] = 0.0f;
            flvecApplyMat33(out, v, (f32 *)&e->mtx);
            e->mtx.m[3][0] = out[0] + RPART(e->model)->m[3][0];
            e->mtx.m[3][2] = *oz + RPART(e->model)->m[3][2];
            break;
        }
        e->frame++;
        /* The next timed sound, once the curve passes its frame (sound slot of the room model, at the switch). */
        evs = D_006EDD70[e->curve];
        if (evs != NULL && e->ev != -1) {
            ev = &evs[e->ev];
            if (ev->t < e->frame) {
                Scenario_PlaySoundAtPosition(e->mtx.m[3], r[e->model + 0x2E80], ev->a);
                if (ev[1].t == -1) {
                    e->ev = -1;
                } else {
                    e->ev++;
                }
            }
        }
        /* Past the next key: on to it; past the last key, stop. */
        if (k[1].t < e->frame) {
            e->key++;
            if (k[2].t == -1) {
                e->runStep = 0;
                e->state = 2;
                return;
            }
        }
    }
}
#endif

/* Gets switch n ready to move, as its door zone says: which program it plays (by the zone's type), its model, and the
   first move kind and curve. It is left at runStep 1, so it starts moving on the next frame.

   When the game runs it: when an enemy opens or breaks through a door (zombies, Thanatos, File 2's alpha hunter) or
   a held pair lets go (Char_StepReleasePair). You see the door start to swing.
   In: unused, the enemy (not read); n, the switch. Out: nothing; nothing happens when the room has no door zone n.
   A "program" is one entry of the game's list of door moves (each a move kind, then curves); which swing each
   number plays is not known yet. Type 0 doors play program "the zone's base number + 7"; type 1 program 9; type 3
   program 23 (type 2: the program is left as it was).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Switch_SetUpFromZone(s32 unused, u8 n) {
    RoomSwitch *e;
    SwitchZone *z;
    u8 model;
    u8 type;
    u8 base;
    u8 *a;

    e = (RoomSwitch *)(D_00470090 + n * 0x60 + VER(0x4730, 0x4F40));
    z = Zone_FindDoor(n);
    if (z == NULL) {
        return;
    }
    switch (z->kind) {
    case 0:
        model = z->model0;
        base = D_0023A8F0[z->base0];
        type = z->type0;
        break;
    case 2:
        model = z->model2;
        base = D_0023A8F0[z->base2];
        type = z->type2;
        break;
    }
    switch (type) {
    case 0:
        e->anim = base + 7;
        break;
    case 1:
        e->anim = 9;
        break;
    case 3:
        e->anim = 0x17;
        break;
    }
    bind_model_slot_to_pose(model, &e->mtx);
    e->model = model;
    e->state = 1;
    e->runStep = 1;
    /* The program's first byte is the move kind, the next its first curve. Curves come in groups of four in the
       curve list, so the byte times 4 is the curve's place in that list. */
    a = D_006ED840[e->anim];
    e->step = 0;
    e->moveKind = a[e->step];
    e->step++;
    e->part = D_006ED780[a[e->step]][0];
    e->curve = a[e->step] << 2;
}

/* Sets switch n at rest at the start of the program its door zone's direction picks, when the room's saved state
   marks switch n (its bit in the room's third column of door bits).

   When the game runs it: when a room script sets a door zone's switch value (script command 0xB5,
   Scr_SetZoneSwitchValue). You see the door already in place, with no movement.
   In: n, the switch. Out: nothing. Programs (entries of the game's list of door moves): type 0 the zone's base
   number + 18 + twice its direction; type 1 program 26; type 2 program 17; type 3 program 27; any other type:
   nothing. It is marked done (state 2, runStep 0) and its model put at the curve's first key.
   Name: worked out from what it does (first given by a fan's label list).

   Written this way to show what the original does; it does not rebuild it byte for byte yet (the compiler picks
   different working slots, registers, in the flag test and orders door kind 0's reads differently), so the game uses
   the original's own code.

   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* regalloc in the flag test; kind 0's loads scheduled differently */
void Switch_StartFromZone(u8 n) {
    RoomSwitch *e;
    SwitchZone *z;
    u8 model;
    u8 base;
    u8 type;
    u8 dir;
    u8 *a;

    if (!(gWorldState.rooms[gOptions.room][2] & (1 << n))) {
        return;
    }
    e = SWITCH(n);
    z = Zone_FindDoor(n);
    if (z == NULL) {
        return;
    }
    switch (z->kind) {
    case 0:
        type = z->type0;
        dir = z->dir;
        base = D_0023A8F0[z->base0];
        model = z->model0;
        break;
    case 2:
        model = z->model2;
        type = z->type2;
        dir = z->dir;
        base = D_0023A8F0[z->base2];
        break;
    }
    switch (type) {
    case 0:
        e->anim = base + (dir * 2 + 0x12);
        break;
    case 1:
        e->anim = 0x1A;
        break;
    case 2:
        e->anim = 0x11;
        break;
    case 3:
        e->anim = 0x1B;
        break;
    default:
        return;
    }
    bind_model_slot_to_pose(model, &e->mtx);
    e->model = model;
    e->state = 2;
    e->runStep = 0;
    a = D_006ED840[e->anim];
    e->step = 0;
    e->moveKind = a[e->step];
    e->step++;
    e->part = D_006ED780[a[e->step]][0];
    e->curve = a[e->step] << 2;
    set_door_slot_pose_from_first_key(e, a);
}
#endif

/* Starts switch i moving again on the curve its program has reached (its program and step stay as they are).

   Runs from the once-a-frame switch update (Switch_UpdateAll) when a switch's program moves on to its next curve:
   you see the door's next movement. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Switch_RestartCurve(u8 i) {
    RoomSwitch *e = SWITCH(i);

    e->runStep = 1;
    e->curve = D_006ED840[e->anim][e->step] << 2;
}

/* Starts switch i moving on curve v, whatever its program says (a fixed list in the game turns v into the curve).

   Runs from the once-a-frame switch update (Switch_UpdateAll). You see the door or lift move.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Switch_StartCurveNumber(u8 v, u8 i) {
    RoomSwitch *e = SWITCH(i);

    e->runStep = 1;
    e->curve = D_006ED800[v] << 2;
}

/* Moves a wandering enemy into room node and tells the other players.

   When the game runs it: when an enemy set goes through a door on its route (EnemySet_SendIntoRoom, and both games'
   advance_enemy_set_route). In online play, the others' games then show it in the new room.
   In: rec, the enemy set; node, the room it goes into; place, which of that room's places it comes in at; aux, a
   number sent with it (a random 0 to 7 from EnemySet_SendIntoRoom). Out: nothing.
   Only while the game session's sub-mode is 1 or 2 (a session setting; which play modes those are is not known
   yet), and not for a set a script moves. It picks the point it comes in at (its old position when there is none),
   sends the other players network message 58 (0x3A) with the set, room, place, aux and position,
   then writes them into the set; when the enemy is in play its record is brought up to date too.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void EnemySet_ArriveInRoomAndTell(EnemySet *rec, s32 node, s32 place, s16 aux) {
    f32 pos[3];
    s8 spare;

    if (is_session_submode_1_or_2() != 0 && rec->unk2B != 1) {
        if (Enemy_PickRoutePoint(pos, (s8)node, rec->room) < 0) {
            pos[0] = (f32)rec->pos[0];
            pos[1] = (f32)rec->pos[1];
            pos[2] = (f32)rec->pos[2];
        }
        gNetMsg[0] = 0x3A;
        gNetMsg[1] = 0x10;
        gNetMsg[3] = rec->index;
        spare = 0;
        gNetMsg[4] = node;
        gNetMsg[5] = place;
        D_0071A006[0] = aux;
        encode_float_xyz(pos, &gNetMsg[8], 0, &spare);
        Session_SendMessage(8, gNetMsg, 0, 4);
        rec->pos[0] = (s32)pos[0];
        rec->pos[1] = (s32)pos[1];
        rec->pos[2] = (s32)pos[2];
        rec->room = node;
        rec->unk23[1] = place;
        ((RouteSetAux *)rec)->msgAux = aux;
        rec->unk39 = 0;
        if (rec->obj != 0xFF) {
            EnemySet_ApplyToEnemy((Enemy *)gEnemyPool[rec->obj], rec);
        }
    }
}
