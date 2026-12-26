/* BOTH GAMES | game > not sorted yet > room_switches_and_routes.c */
/* The room's switches and routes: where a switch's zone link leads, a switch's state from the room's rows, the
   route records of kind 0, and the once-a-frame update of doors, switches, model styles and texture animations. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "model.h"
#include "doormot.h"
#include "vu0.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "char_action_steps.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "low_detail_zombie.h"
#include "npc_script_f1.h"
#include "player_movement.h"
#include "actor_motion_step.h"
#include "room_change_decls.h"
#include "room_model_task.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "game_enemies_common_update_decls.h"
#include "game_items_inventory_decls.h"
#include "game_rooms_decls.h"
#include "game_not_sorted_yet_types.h"
#include "prompt_wait_step.h"
#include "room_model_turn.h"
#include "game_talk_speech_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "character_steps_and_update_lists_decls.h"
#include "enums/scenario.h"

s32 EnemySet_InitRouteWorkPhase(void *a, void *b);
/* The room's switches (16 of 0x60 bytes at D_00470090 + 0x4730), each worked by a zone of
   kind 0 or 2 with its number. */
typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x01: (D_006ED780) */
    u8 unk2;
    u8 state;           /* 0x03: 2 running */
    u8 unk4;            /* 0x04 */
    u8 unk5;
    u8 model;           /* 0x06: its room model */
    u8 anim;            /* 0x07: D_006ED840 entry */
    u8 step;            /* 0x08: in the anim */
    u8 unk9;            /* 0x09 */
    u8 unkA;            /* 0x0A */
    u8 unkB;            /* 0x0B */
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E: in D_006ED8D0[unk9] */
    s16 ev;             /* 0x10: in D_006EDD70[unk9] (-1 done) */
    u8 unk12[3];
    u8 unk15;           /* 0x15: (File 2) cleared when unk16 runs out */
    s16 unk16;          /* 0x16: (File 2) a countdown */
    u8 unk18[0x20 - 0x18];
    Mat44 mtx;          /* 0x20 */
} RoomSwitch;
/* D_00470090 seen as the switches and the players' pending flags. */
typedef struct {
    u8 unk0[VER(0x4730, 0x4F40)];
    RoomSwitch sw[0x10];        /* 0x4730 / 0x4F40 */
    u8 unk4D30[VER(0x6D35 - 0x4D30, 0x7545 - 0x5540)];
    u8 pend[8];                 /* 0x6D35 / 0x7545: per player, Door_ReleaseForPlayer to run */
} RoomSw;
#define ROOMSW ((RoomSw *)D_00470090)
/* (In D_00470090) the room object models' matrices: model k's is copied to m, and m is
   remembered (with a bit) as where k is drawn from. */
extern u32 D_00472D00[];
extern Mat44 *D_00472D10[];
extern u16 D_0048AFB4[][6];      /* (gRoomState column 2: the room's switches) */
extern u8 D_006ED780[][2];
extern u32 gCharacterCount;          /* players */
void Crowd_DebugMoveFigure(void);
void start_door_slot_program_from_zone(u8 i);
void Switch_UpdateAll(void);
void *Zone_FindDoor(u8 id);
void *Zone_FindKind1ById(u8 id);
void Door_ReleaseForPlayer(DrawObjFull *o);
void Char_StartThroughDoor(s32 a, u8 b, s32 c);
void Actor_PlaceAtSwitch();

/* Runs the route of a record of kind 0: y 0 starts it, y 1 moves it on. Other kinds return 0.
   File 1 only. */
s32 Route_StepKind0Record(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = EnemySet_InitRouteWorkPhase(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = advance_record_route_work_phase_and_select_next_segment_candidate(a, b);
            break;
        }
    }
    return r;
}

/* Switch id's zone (ids from 0x10 are pooled objects, Zone_FindKind1ById): *kind, *room and *bit as the
   switch flags take them; 0 when there is none.
   Both games. */
s32 read_zone_link_endpoint(u8 id, u8 *kind, u8 *room, u8 *bit) {
    u8 *z;

    if (id >= 0x10) {
        if ((z = Zone_FindKind1ById(id - 0x10)) == NULL) {
            return 0;
        }
    } else {
        if ((z = Zone_FindDoor(id)) == NULL) {
            return 0;
        }
    }
    switch (z[0x30]) {
    case 0:
        *kind = 1;
        *room = FIELD(z, s32, 0x44);
        *bit = FIELD(z, s32, 0x48);
        return 1;
    case 2:
        *kind = 0;
        return 1;
    case 1:
        *kind = 1;
        *room = FIELD(z, s32, 0x44);
        *bit = FIELD(z, s32, 0x48) + 0x10;
        return 1;
    }
    return 0;
}

/* Char_StartThroughDoor for a below 0x10, Actor_PlaceAtSwitch for the rest (from 0).
   Both games. */
void Switch_PlaceById(u8 a, s32 b) {
    if (a >= 0x10) {
        Actor_PlaceAtSwitch((u8)(a - 0x10), b);
    } else {
        Char_StartThroughDoor(0, a, b);
    }
}

/* Whether bit of row's word 3 is set.
   Both games. */
s32 Route_Word3BitSet(u16 row, u8 bit) {
    u16 w = gRoomState[row][3];

    return (w & (1 << bit)) != 0;
}

/* Whether bit of row's word 0 is set.
   Both games. */
s32 Route_Word0BitSet(u16 row, u8 bit) {
    u16 w = gRoomState[row][0];

    return (w & (1 << bit)) != 0;
}

/* The state of the room's switch id: 1 / 2 / 3 by its flags (columns 2, 0, 3 of the room's row);
   else by its kind (4-6), 0 if the room has no such switch.
   Both games. */
s32 Switch_GetStatus(s32 id) {
    s32 bit = 1 << (u16)id;
    u16 room = gOptions.room;
    u16 *w;

    w = &D_0048AFB4[room][0];
    if (*w & bit) {
        return 1;
    }
    w = &gRoomState[room][0];
    if (*w & bit) {
        return 2;
    }
    w = &D_0048AFB6[room][0];
    if (*w & bit) {
        return 3;
    }
    if (Zone_FindDoor(id) == NULL) {
        return 0;
    }
    switch (D_004747C0[(u16)id][1]) {
    case 0:
        return 4;
    case 1:
        return 5;
    case 2:
        return 6;
    }
    return 0;
}

/* The same as Route_StepKind0Record, for another caller.
   File 1 only. */
s32 Route_StepKind0RecordOther(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = EnemySet_InitRouteWorkPhase(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = advance_record_route_work_phase_and_select_next_segment_candidate(a, b);
            break;
        }
    }
    return r;
}

/* Clears byte 2 of the room's 16 texture animations (0x60 each at 0x4730).
   Both games. */
void Room_ClearTextureAnimations(void) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        (D_00470090 + VER(0x4730, 0x4F40) + i * 0x60)[2] = 0;
    }
}

/* Written this way so it rebuilds the original exactly; the game plays the same. match: built at optimization level
   4 (89 of 151 words differ without it, checked with tools/try.py). */
#pragma push

#pragma optimization_level 4

/* Each frame: runs each player's pending Door_ReleaseForPlayer (all players offline, our own online), then steps the 16
   switches' animations (File 2 also counts down each switch's unk16 and clears its unk15 at 0).
   Both games. */
void Switch_UpdateAll(void) {
    s32 i;
    u8 p;
    u8 *a;
    u8 *c;

    if (is_session_offline() == 1) {
        for (i = 0; i < gCharacterCount; i++) {
            if (ROOMSW->pend[i] != 0 && gPlayers[i].motionKind != 0x32) {
                ROOMSW->pend[i] = 0;
                Door_ReleaseForPlayer(&gPlayers[i]);
            }
        }
    } else {
        p = gGame.playerNo;
        a = ROOMSW->pend;
        if (a[p] != 0 && gPlayers[p].motionKind != 0x32) {
            a[p] = 0;
            Door_ReleaseForPlayer(&gPlayers[p]);
        }
    }
    for (i = 0; i < 16; i++) {
        Switch_RunMotion(i);
#ifdef VERSION_F2
        if (ROOMSW->sw[i].unk16 != 0) {
            ROOMSW->sw[i].unk16--;
            if (ROOMSW->sw[i].unk16 == 0) {
                ROOMSW->sw[i].unk15 = 0;
            }
        }
#endif
        if (ROOMSW->sw[i].state != 2) {
            continue;
        }
        a = D_006ED840[ROOMSW->sw[i].anim];
        if (ROOMSW->sw[i].unk2 != 0 && ROOMSW->sw[i].unk1 == 2) {
            c = a + ROOMSW->sw[i].step;
            if ((a + ROOMSW->sw[i].step)[1] != 0xFF) {
                if (D_006ED780[c[1]][0] != 2) {
                    ROOMSW->sw[i].state = 1;
                    Switch_StartCurveNumber(a[ROOMSW->sw[i].step], i);
                }
            } else {
                ROOMSW->sw[i].unk1 = D_006ED780[c[-1]][1];
                ROOMSW->sw[i].state = 0;
            }
        } else {
            ROOMSW->sw[i].step++;
            c = a + ROOMSW->sw[i].step;
            if (*c != 0xFF) {
                ROOMSW->sw[i].unk1 = D_006ED780[*c][0];
                ROOMSW->sw[i].state = 1;
                Switch_RestartCurve(i);
            } else {
                ROOMSW->sw[i].unk1 = D_006ED780[c[-1]][1];
                ROOMSW->sw[i].state = 0;
            }
        }
    }
}

#pragma pop

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/motion_set9_and_room_records_f2.c. */
/* Once a frame while playing: fills the 128 model style slots with the override when one is set, makes a special
   call in scenario 1, room 0x19, starts each pending door slot's program once the slot is idle, updates the
   switches, then clears 24 halfwords at 0x4700.
   File 1 only. */
void Room_UpdateDoorsAndSwitches(void) {
    s32 i;
    u8 *g;
    u8 *f;
    u8 *e;

    g = D_00470090;
    if (FIELD(D_00470090, s32, 0x894) != -1) {
        for (i = 0; i < 128; i++) {
            *(s32 *)(g + i * 4 + 0x920) = FIELD(g, s32, 0x894);
        }
    }
    if (disabled_feature_query_zero(0x64) != 0 && gOptions.scenario == SCENARIO_OUTBREAK && gOptions.room == 0x19) {
        Crowd_DebugMoveFigure();
    }
    for (i = 0; i < 16; i++) {
        e = g + i * 0x60;
        if (*(f = e + 0x473B) != 0 && e[0x4733] == 0) {
            start_door_slot_program_from_zone(i);
            *f = 0;
        }
    }
    Switch_UpdateAll();
    for (i = 23; i >= 0; i--) {
        *(s16 *)(D_00470090 + i * 2 + 0x4700) = 0;
    }
}

/* Marks pose slot k as bound to an external pose, stores the pose pointer, and copies the slot's current pose into
   it.
   Both games. */
void bind_model_slot_to_pose(u8 k, Mat44 *m) {
    D_00472D00[k >> 5] |= 1 << (k & 0x1F);
    D_00472D10[k] = m;
    *m = D_00470BB0[k];
}

/* Sets the room's 0x80 words at 0x920 to -1.
   File 1 only. */
void Room_ResetModelStyles(void) {
    s32 i;

    for (i = 127; i >= 0; i--) {
        *(s32 *)(D_00470090 + i * 4 + 0x920) = -1;
    }
}
