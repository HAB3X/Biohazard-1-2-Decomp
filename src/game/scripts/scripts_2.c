/* BOTH GAMES | game > scripts > scripts_2.c */
/* Room script ops (instructions of the small program each room carries to run its events) that switch the room's
   zones on and off and set their values, plus claims, sounds, NPC places, masks, the on-screen countdown, and a few
   enemy steps placed here. A zone is an invisible area of the room: kinds 0 and 2 are doors. Each op gets the numbers
   after its code (args[0], args[1] ...) and answers 0 to go on, or 2 when an if failed and it jumped.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "gamedecl.h"
#include "thing.h"
#include "script.h"
#include "zonerec.h"
#include "object.h"
#include "enemy.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "actor_step.h"
#include "actor_motion_step.h"
#include "room_change_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "game_player_commands_decls.h"
#include "offline_mode_decls.h"
#include "shared_decls.h"
#include "neptune_shark.h"
#include "hit_shapes_decls.h"
#include "game_enemies_alpha_hunter_decls.h"

void Claim_RequestOrRelease(u32 i, u8 take, u32 value);
void *ItemPlace_PutBack(s32 place, s32 a);


s32 classify_timed_claim_slot_against_local(s32 n);

/* A sound source of D_003941A0 (0x68 bytes): in use, and its flags. */
typedef struct {
    u8 used;
    u8 flags;
    u8 unk2[0x66];
} SoundSrcRec;

extern SoundSrcRec D_003941A0[];

extern u32 gExtendedFlags[];
void set_control_gate_4bae8d(void);

extern u8 D_0048AEA7[];

void set_shared_control_byte(s32 index, u8 value);

extern u8 D_0048C019[];

void Sound_StepPositional(void);

typedef struct {
    u8 pad0[0xC];
    s16 id;
    u8 pad0E[0x70 - 0xE];
    f32 x;
    f32 y;
    f32 z;
} CallbackTask;
extern u8 gRoomNpcIds[];

/* An entry of gNpcRecords (0x78 bytes), the NPCs' records. */
typedef struct {
    u8 unk0[4];
    u16 model; /* 0x04 */
    u8 unk6[0x78 - 6];
} NpcRecord;

/* The linked task record the script ops fill (0x2C bytes at least). */
typedef struct {
    u8 used;
    u8 unk1;
    u8 type;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[0xE];
    void *callback;
    s32 unk18;
    u8 unk1C[0xC];
    s32 unk28;
} LinkedTask;
extern NpcRecord gNpcRecords[];

s32 Npc_UnplaceModel(u32 model);
void unregister_first_room_actor_matching(u8 type, s32 id);
void *resolve_scenario_callback_pointer(u8 id);
LinkedTask *Task_Alloc(s32 last);


void Effect_NewHiddenPerPlayer(void);

extern s32 gSessionCounters[][2];
ZoneRec *Zone_FindDoorSub(u8 id, s32 which);

extern u8 D_0023C02C;

extern void (*D_00709230[])(Thing *);

void Enemy_StartMotionForSet(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
extern u8 gFrameStep;

/* Turns the actor towards its route point: picks the left or right turn motion, then spins until the point is in
   view. */
void Enemy_StepTurnToPoint(Thing *t);
extern void (*D_00709250[])(Thing *t);

/* A wait of the actor's. */
typedef struct {
    u8 pad[VER(0xD56, 0xD6E)];
    s16 timer; /* 0xD56 */
} TimerView;

extern DrawObjFull *D_0023C028;   /* the target */

extern s16 D_0070951C[];
extern s16 D_0070958E[];
s32 Enemy_PlayVariedSoundAtFrame(s32 frame, Thing *t, s32 sound, s32 vary,
    f32 speed);
s32 Enemy_SetAttackAtFrame(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);

/* Room script op 0x46: asks for or gives back timed claim args[0] (a numbered place one player at a time may hold for a
   while; Claim_RequestOrRelease, args[1] take or give, args[2] the value). Returns 0 (the script goes on). (Written
   this way so it rebuilds the original exactly; the game plays the same. match: without the cast of the last argument
   the three load in another order.)
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_ClaimRequestOrRelease(u32 *args) {
    Claim_RequestOrRelease(args[0], *(u8 *)&args[1], (s32)args[2]);
    return 0;
}

/* Room script op 0x47, an if: passes when we hold timed claim args[0] and args[1] is not 0, or do not and args[1] is 0.
   When the test fails it skips to the matching else or endif and returns 2 (the script reads on from there); when it
   passes it returns 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_condition_predicate_nonzero(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (classify_timed_claim_slot_against_local(n) != 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (classify_timed_claim_slot_against_local(n) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0x48, an if: passes when timed claim args[0] is held by someone else (state 1) and args[1] is not 0,
   or is not and args[1] is 0. When the test fails it skips to the matching else or endif and returns 2 (the script
   reads on from there); when it passes it returns 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_condition_predicate_equals_one(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (classify_timed_claim_slot_against_local(n) != 1) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (classify_timed_claim_slot_against_local(n) == 1) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0x4B: on every kind 1 zone (an invisible area of the room) with id args[0], sets its mark (byte 0x88)
   and stores args[1] times 4096 plus args[2] (word 0x84). Nothing happens in a room with no zones. Returns 0 (the
   script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_set_type_one_packed_parameter(u32 *args) {
    ZoneRec *a;
    u32 id = args[0];
    u32 hi = args[1];
    u32 lo = args[2];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL; a = a->prev) {
        if (a->kind == 1 && a->id == id) {
            a->unk88 = 1;
            a->unk84 = (hi << 12) | lo;
        }
    }
    return 0;
}

/* Room script op 0x4D, an if: passes when map floor args[0] has been shown (its bit in gWorldState.shownMapLevels) and
   args[1] is not 0, or has not and args[1] is 0. When the test fails it skips to the matching else or endif and returns
   2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_IfGlobalMaskBit(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if ((gWorldState.shownMapLevels & (1 << n)) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if ((gWorldState.shownMapLevels & (1 << n)) != 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0x50: sets word 0x6C of every door zone (kind 0) with id args[0] to args[1], clearing its byte 0x72,
   and of every kind 2 zone with that id whose sub number (0x50) is args[2]. Nothing happens in a room with no zones.
   Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_SetDoorValue(u32 *args) {
    ZoneRec *a;
    s32 v;
    s32 id;
    s32 sub;

    id = args[0];
    v = args[1];
    sub = args[2];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 0) {
            if (a->id == id) {
                a->unk6C = v;
                a->unk72 = 0;
            }
            a = a->prev;
        } else if (a->kind == 2) {
            if (a->id == id && a->unk50 == sub) {
                a->unk6C = v;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Room script op 0x51: sets word 0x86 of every kind 1 zone with id args[0] to args[1]. Nothing happens in a room with
   no zones. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_SetZone1Value(s32 *args) {
    ZoneRec *a;
    s32 id = args[0];
    s32 v = args[1];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL; a = a->prev) {
        if (a->kind == 1 && a->id == id) {
            a->unk86 = v;
        }
    }
    return 0;
}

/* Room script op 0x52: switches on every kind 3 zone with id args[0] and second id 0 or 2 (those with 2 also get
   args[1] at 0x58), and every kind 4 zone with that id whose word 0x64 is 0. Nothing happens in a room with no zones.
   Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_EnableZonesGroupA(s32 *args) {
    ZoneRec *a;
    s32 id;
    u16 v;
    s32 mode;

    id = args[0];
    v = args[1];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    a = gZoneList;
    while (a != NULL) {
        if (a->kind == 3 && ((mode = a->at44.id2) == 0 || mode == 2)) {
            if (a->id == id) {
                a->enabled = 1;
                if (a->at44.id2 == 2) {
                    FIELD(a, u16, 0x58) = v;
                }
            }
            a = a->prev;
        } else if (a->kind == 4 && FIELD(a, s32, 0x64) == 0) {
            if (a->id == id) {
                a->enabled = 1;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Room script op 0x53: switches off the same zones op 0x52 switches on. Nothing happens in a room with no zones.
   Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_DisableZonesGroupA(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 3 && (a->at44.id2 == 0 || a->at44.id2 == 2)) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else if (a->kind == 4 && FIELD(a, s32, 0x64) == 0) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Room script op 0x54: sets word 0x6C of every door zone (kind 0) with id args[0] to args[1] and byte 0x72 to args[2].
   Nothing happens in a room with no zones. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_SetDoorValueAndByte(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];
    s32 v = args[1];
    u8 b = args[2];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 0) {
            if (a->id == id) {
                a->unk6C = v;
                a->unk72 = b;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Room script op 0x58: switches on every kind 3 zone with id args[0] and second id 1 or 3 (those with 3 also get
   args[1] at 0x58), and every kind 4 zone with that id whose word 0x64 is 1. Nothing happens in a room with no zones.
   Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_enable_type_three_four_odd(s32 *args) {
    ZoneRec *a;
    s32 id;
    u16 v;
    s32 mode;

    id = args[0];
    v = args[1];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    a = gZoneList;
    while (a != NULL) {
        if (a->kind == 3 && ((mode = a->at44.id2) == 1 || mode == 3)) {
            if (a->id == id) {
                a->enabled = 1;
                if (a->at44.id2 == 3) {
                    FIELD(a, u16, 0x58) = v;
                }
            }
            a = a->prev;
        } else if (a->kind == 4 && FIELD(a, s32, 0x64) == 1) {
            if (a->id == id) {
                a->enabled = 1;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Room script op 0x59: switches off the same zones op 0x58 switches on. Nothing happens in a room with no zones.
   Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_disable_type_three_four_odd(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 3 && (a->at44.id2 == 1 || a->at44.id2 == 3)) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else if (a->kind == 4 && FIELD(a, s32, 0x64) == 1) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Room script op 0x5B: switches on every kind 1 zone with id args[0]. Nothing happens in a room with no zones. Returns
   0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_EnableZone1(s32 *args) {
    ZoneRec *a;
    s32 id = args[0];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 1) {
            if (a->id == id) {
                a->enabled = 1;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Room script op 0x5C: switches off every kind 1 zone with id args[0]. Nothing happens in a room with no zones. Returns
   0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_DisableZone1(s32 *args) {
    ZoneRec *a;
    s32 id = args[0];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 1) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Room script op 0x5D: switches on every door zone (kinds 0 and 2) with id args[0]. Nothing happens in a room with no
   zones. Returns 0 (the script goes on).
   Games: Both games.
   Versions: Japanese. */
s32 func_0065CE50(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 0) {
            if (a->id == id) {
                a->enabled = 1;
            }
            a = a->prev;
        } else if (a->kind == 2) {
            if (a->id == id) {
                a->enabled = 1;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Room script op 0x5E: switches off every door zone (kinds 0 and 2) with id args[0]. Nothing happens in a room with no
   zones. Returns 0 (the script goes on).
   Games: Both games.
   Versions: Japanese. */
s32 func_0065CED0(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 0) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else if (a->kind == 2) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Room script op 0x63: with args[0] not 0 closes the control gate (set_control_gate_4bae8d); with 0 clears the gates
   and loads the screen again (reset_screen_load_flags_and_reload). Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_select_paired_control_action(s32 *args) {
    if (args[0] != 0) {
        set_control_gate_4bae8d();
    } else {
        reset_screen_load_flags_and_reload();
    }
    return 0;
}

/* Room script op 0x65: stores args[0] in the byte at 0x48AEA7. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_store_global_byte_4b9d17(u32 *args) {
    D_0048AEA7[0] = args[0];
    return 0;
}

/* Room script op 0x71: stops the music (stream channel 0). Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_call_1ae190_zero(u32 *args) {
    stop_stream_channel(0);
    return 0;
}

/* Room script op 0x72: switches on every kind 9 zone with id args[0] and sets its second id to args[1]. Nothing happens
   in a room with no zones. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_EnableZone9(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];
    s32 v = args[1];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 9) {
            if (a->id == id) {
                a->enabled = 1;
                a->at44.id2 = v;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Room script op 0x74: starts a task that plays sound args[0] from the point args[1], args[2], args[3] (game units;
   Sound_StepPositional). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_PlaySoundAtPosition(u32 *args) {
    CallbackTask *task;

    task = create_callback_task(NULL, Sound_StepPositional);
    if (task != NULL) {
        task->id = args[0];
        task->x = (f32)args[1];
        task->y = (f32)args[2];
        task->z = (f32)args[3];
    }
    return 0;
}

/* Room script op 0x7E: sets flag 1 of sound source args[0] (one of 32, D_003941A0) when it is in use. Returns 0 (the
   script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_set_record32_flag1(u32 *args) {
    u32 n = args[0];

    if (n >= 0x20) {
        return 0;
    }
    if (D_003941A0[n].used == 0) {
        return 0;
    }
    D_003941A0[n].flags |= 1;
    return 0;
}

/* Room script op 0x7F: clears flag 1 of sound source args[0] when it is in use. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_clear_record32_flag1(u32 *args) {
    u32 n = args[0];

    if (n >= 0x20) {
        return 0;
    }
    if (D_003941A0[n].used == 0) {
        return 0;
    }
    D_003941A0[n].flags &= ~1;
    return 0;
}

/* Room script op 0x80: places the NPC of model args[0] (200 and up: one of the room's own) at 0, 0, 0. Returns 0 (the
   script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_PlaceNpc(u32 *args) {
    u32 model = args[0];

    if (model >= 0xC8) {
        model = gRoomNpcIds[model] + 0xC8;
    }
    Npc_PlaceModel(model, 0, 0, 0);
    return 0;
}

/* Room script op 0x81: takes the NPC of model args[0] (200 and up: one of the room's own) out of the room and removes
   it from the room's list of actors. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_object_release_and_notify(u32 *args) {
    u32 model = args[0];
    NpcRecord *e;
    s32 i;

    if (model >= 0xC8) {
        model = gRoomNpcIds[model] + 0xC8;
    }
    Npc_UnplaceModel(model);
    for (i = 0, e = gNpcRecords; i < 64; i++, e++) {
        if (e->model == model) {
            unregister_first_room_actor_matching(1, i);
            break;
        }
    }
    return 0;
}

/* Room script op 0x86: takes NPC model args[0] out of every room's list of four NPC places (D_0048A010; 0xFFFF is
   empty). Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_remove_object_pairs_all_rows(u32 *args) {
    u16 id = args[0];
    s32 i;
    s32 j;

    for (i = 0; i < 128; i++) {
        for (j = 0; j < 4; j++) {
            if (D_0048A010[i][j].model == id) {
                D_0048A010[i][j].model = 0xFFFF;
                D_0048A010[i][j].unk2 = 0xFFFF;
            }
        }
    }
    return 0;
}

/* Room script op 0x87: takes NPC model args[1] out of room args[0]'s list of four NPC places. Returns 0 (the script
   goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_remove_object_pairs_row(u32 *args) {
    s32 row = args[0];
    u16 id = args[1];
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == D_0048A010[row][i].model) {
            D_0048A010[row][i].model = 0xFFFF;
            D_0048A010[row][i].unk2 = 0xFFFF;
        }
    }
    return 0;
}

/* Room script op 0x90: starts a colour fade of the screen (Task_StepColorFade) with args[0]. Returns 0 (the script goes
   on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_StartColorFade(u32 *args) {
    u8 *task = create_callback_task(NULL, Task_StepColorFade);

    if (task != NULL) {
        task[3] = args[0];
    }
    return 0;
}

/* Room script op 0x91: stores args[0] in the word at 0x470924. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_store_global_word_49f784(u32 *args) {
    D_00470924[0] = args[0];
    return 0;
}

/* Room script op 0x94: starts a task (type 5) running the scenario's function number args[0], with args[1] and args[2].
   Nothing happens when the scenario has no such function or no task place is free. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_create_linked_task_type_five(u32 *args) {
    void *cb;
    u8 id = args[0];
    LinkedTask *t;

    if ((cb = resolve_scenario_callback_pointer(id)) == NULL) {
        return 0;
    }
    t = Task_Alloc(1);
    if (t == NULL) {
        return 0;
    }
    t->used = 1;
    t->type = 5;
    t->unk18 = 0;
    t->unk3 = id;
    t->unk28 = 0;
    t->unk4 = args[1];
    t->unk5 = args[2];
    t->callback = cb;
    return 0;
}

/* Room script op 0xA0: sets bit args[0] of the scene's script mask (gWorldState.scriptGlobalMask). Returns 0 (the
   script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_SetGlobalMaskBit(u32 *args) {
    gWorldState.scriptGlobalMask |= 1 << args[0];
    return 0;
}

/* Room script op 0xA1: clears bit args[0] of the scene's script mask. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_ClearGlobalMaskBit(u32 *args) {
    gWorldState.scriptGlobalMask &= ~(1 << args[0]);
    return 0;
}

/* Room script op 0xA3: clears every bit of the scene's script mask. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_clear_global_mask_all(u32 *args) {
    gWorldState.scriptGlobalMask = 0;
    return 0;
}

/* Room script op 0xA5: clears bit args[0] of the extended flags (gExtendedFlags). Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_clear_extended_flag_bit(u32 *args) {
    u32 n = args[0];

    gExtendedFlags[n >> 5] &= ~(1 << (n & 0x1F));
    return 0;
}

/* Room script op 0xA8: with args[0] 1, switches on the scene's tint (effect flag 1), sets its four values from args[1]
   to args[4] given in thousandths (1000 is 1.0), and starts the hidden per-player effect. Other args[0] do nothing.
   Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_set_scaled_parameters(u32 *args) {
    switch (args[0]) {
    case 1:
        gWorldState.effectFlags |= 1;
        gWorldState.effectTint[0] = (f32)args[1] / 1000.0f;
        gWorldState.effectTint[1] = (f32)args[2] / 1000.0f;
        gWorldState.effectTint[2] = (f32)args[3] / 1000.0f;
        gWorldState.effectTint[3] = (f32)args[4] / 1000.0f;
        Effect_NewHiddenPerPlayer();
        break;
    default:
        break;
    }
    return 0;
}

/* Room script op 0xE8: sets use counter args[0] to args[1]; offline each player has their own, online all share player
   0's. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_store_session_counter(u32 *args) {
    s32 n = args[0];
    s32 v = args[1];
    s32 p;

    if (is_session_offline() == 1) {
        p = gGamePlayerNo[0];
    } else {
        p = 0;
    }
    gSessionCounters[p][n] = v;
    return 0;
}

/* Room script op 0xF3: sets word 0x66 of the door zone with id args[0] to args[1]; a kind 2 door has two zones and both
   get it. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_SetDoorValueBySub(u32 *args) {
    ZoneRec *z;
    u32 id = args[0];
    u16 v = args[1];

    z = Zone_FindDoorSub(id, 0);
    if (z == NULL) {
        return 0;
    }
    if (z->kind == 0) {
        z->unk66 = v;
    } else if (z->kind == 2) {
        z->unk66 = v;
        z = Zone_FindDoorSub(id, 1);
        z->unk66 = v;
    }
    return 0;
}

/* Room script op 0xF6: switches on every kind 13 zone whose second id is args[0] and sets its word 0x62 to args[1].
   Nothing happens in a room with no zones. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_EnableZoneD(u32 *args) {
    s32 id = args[0];
    s16 v = args[1];
    ZoneRec *a;

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 0xD) {
            if (a->at44.id2 == id) {
                a->enabled = 1;
                a->unk62 = v;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Room script op 0x101: switches on every zone with id args[0] and second id args[1]. Nothing happens in a room with no
   zones. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_EnableZoneByIds(s32 *args) {
    ZoneRec *a;
    s32 id = args[0];
    s32 id2 = args[1];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->id == id) {
            if (a->at44.id2 == id2) {
                a->enabled = 1;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Room script op 0x102: stores args[0] in place args[0] of the shared control bytes. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_SetSharedControlByte(u8 *args) {
    set_shared_control_byte(args[0], args[0]);
    return 0;
}

/* Room script op 0x107: sets word 0x68 of every kind 4 zone whose second id is args[0] to args[1]. Returns 0 (the
   script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_SetZone4Value(s32 *args) {
    s32 id = args[0];
    s32 v = args[1];
    ZoneRec *a;

    for (a = gZoneList; a != NULL; a = a->prev) {
        if (a->kind == 4 && a->at44.id2 == id) {
            a->unk68 = v;
        }
    }
    return 0;
}

/* Room script op 0x10A: sets bit 0 of the byte at 0x48C019. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_set_global_byte_4bae89_bit1(u32 *args) {
    D_0048C019[0] |= 1;
    return 0;
}

/* Room script op 0x132: shows text message args[0] on screen for 60 frames (2 seconds). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_ShowTimedText(u16 *args) {
    TimedText_ShowMode0WithPriority(args[0], 0x3C, 1);
    return 0;
}

/* Room script op 0x140: sets place args[1] of area list args[0] (gWorldState.area) to args[2]. Returns 0 (the script
   goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_store_banked_halfword_4ba420(u32 *args) {
    gWorldState.area[args[0]][args[1]] = args[2];
    return 0;
}

/* Room script op 0x165: brings enemy group args[0] back (its gone bit in gWorldState.setFlags cleared) and takes that
   group's always-present enemies out of the room's list of actors. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_ReleaseEnemyGroup(u32 *args) {
    EnemySet *s = gEnemySets;
    u32 n = args[0];
    s32 i;

    gWorldState.setFlags[n >> 5] &= ~(1 << (n & 0x1F));
    for (i = 0; i < 256; i++, s++) {
        if (s->always != 0 && s->flag == n) {
            unregister_first_room_actor_matching(2, i);
        }
    }
    return 0;
}

/* Room script op 0x174: puts the item back at item place args[0] (ItemPlace_PutBack, with args[1]). Returns 0 (the
   script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_PutBackItem(s16 *args) {
    ItemPlace_PutBack(args[0], args[2]);
    return 0;
}

/* Room script op 0x5A: sets room args[0]'s variant (which version of the room loads) to args[1] and runs
   func_00825E30(2). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_SetRoomVariantAndRefresh(s32 *args) {
    gWorldState.roomVariant[args[0]] = args[1];
    func_00825E30(2);
    return 0;
}

/* Sends the actor's one-time event for the scenario and runs the handler for its current substate. Runs every frame
   while the enemy is in that action.
   Games: Both games.
   Versions: Japanese. */
void func_006D0360(Thing *t) {
    Enemy_SendScenarioMessageOnce(t, 0);
    D_00709230[t->act[1]](t);
}

/* Turns the actor toward the point at 0xC44 (motion 7 or 8, whichever way is shorter) until it sees it, then goes back
   to action 1 with motion 3. It turns 0xB6 angle units (one degree; 0x10000 is a full turn) per frame step. Runs every
   frame while it turns.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_StepTurnToPoint(Thing *t) {
    u32 diff;
    u32 rot;

    t->parts[33] |= 1;
    switch (t->act[2]) {
    case 0:
    case 0xFF:
        t->act[2] = 1;
        diff = (u16)Geom_HeadingTo(t->pos, t->goalPos);
        rot = (u16)t->rot[1];
        if (diff < rot) {
            diff += 0x10000;
        }
        diff -= rot;
        if (diff > 0x8000) {
            t->turnStep = -(gFrameStep * 0xB6);
            Enemy_StartMotionForSet(t, 7, 0, 0.0f, 10.0f);
        } else {
            t->turnStep = gFrameStep * 0xB6;
            Enemy_StartMotionForSet(t, 8, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        t->rot[1] += t->turnStep;
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: a switch on the view
           check keeps the original's empty delay slot */
        switch (Enemy_IsInView(&t->actor, t->goalPos, 0x71C)) {
        case 0:
            break;
        default:
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 1;
            t->act[3] = 0;
            if ((u16)t->layers[0].motion != 0xC8) {
                Enemy_StartMotionForSet(t, 3, 0, 0.0f, 10.0f);
            }
            break;
        }
        break;
    }
}

/* Runs the handler for the actor's current substate and counts down the timer at 0xD56; byte 0x32 stays 0xFF until it
   runs out. Nothing can hit it while the timer runs.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_RunActionWithTimer(Thing *t) {
    TimerView *v = (TimerView *)t;
    s16 n;

    D_00709250[t->act[1]](t);
    if (v->timer != 0) {
        n = v->timer - 1;
        v->timer = n;
        if (n > 0) {
            t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
            return;
        }
        v->timer = 0;
    }
}

/* Tells whether the target is close enough: within 200 units when its condition is 2 or 3 or the actor's byte 0xD6B is
   set, otherwise within 150. Answers 1 or 0; distances in game units.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Enemy_IsTargetClose(Thing *t) {
    if ((((u32)(D_0023C028->condition - 2) <= 1U) || FIELD(t, u8, VER(0xD6B, 0xD87)) != 0) && t->targetDist <= 200.0f) {
        return 1;
    }
    if (t->targetDist <= 150.0f) {
        return 1;
    }
    return 0;
}

/* Picks a random value for a session variable and puts the actor in action 2, substate 3. (The random value is 0 to
   15.)
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_StartRandomAttack(Thing *t) {
    D_0023C02C = random_number(1) & 0xF;
    t->act[0] = 2;
    t->act[1] = 3;
    t->act[2] = 0xFF;
}

/* Returns 2 while the actor plays the second of two motions between frames 110 and 240, 1 in the rest of it or in the
   first motion, else 0. Frames are the animation's own.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Enemy_ClassifyMotion(Thing *t) {
    u16 motion = (u16)t->layers[0].motion;
    f32 frame;

    if (D_0070951C[0] == motion) {
        return 1;
    }
    if (D_0070958E[0] == motion) {
        frame = t->layers[0].frame;
        if (frame >= 110.0f && frame <= 240.0f) {
            return 2;
        }
        return 1;
    }
    return 0;
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the sounds and applies the collision and descriptor changes of the 703300 actor's motions as their listed
   frames pass. Runs every frame its animation plays.
   Name: worked out from what it does.
   How the games differ: File 2 has its own copy.
   Games: File 1 only.
   Versions: Japanese. */
void MotionActor_PlayFrameSounds(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0xD2:
        Enemy_PlayVariedSoundAtFrame(0x38, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x60, t, 0, 1, speed);
        break;
    case 0xD3:
        Enemy_PlayVariedSoundAtFrame(0x18, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x2A, t, 0, 1, speed);
        break;
    case 0xCB:
        Enemy_SetAttackAtFrame(0x14, t, 0, 0x6E, speed);
        Enemy_PlayVariedSoundAtFrame(0x16, t, 7, 0, speed);
        break;
    case 0x136:
        Enemy_PlayVariedSoundAtFrame(0x24, t, 3, 0, speed);
        Enemy_SetAttackAtFrame(0x3C, t, 0, 0x83, speed);
        break;
    case 0x137:
        Enemy_PlayVariedSoundAtFrame(0, t, 2, 0, speed);
        Enemy_SetAttackAtFrame(8, t, 2, 0, speed);
        break;
    case 0x140:
        Enemy_PlayVariedSoundAtFrame(0, t, 0x33, 1, speed);
        Enemy_SetAttackAtFrame(0x32, t, 0, 0x7A, speed);
        Enemy_SetAttackAtFrame(0x32, t, 0, 0x7E, speed);
        Enemy_PlayVariedSoundAtFrame(0x38, t, 8, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x46, t, 0, 1, speed);
        Enemy_SetAttackAtFrame(0x48, t, 2, 0, speed);
        Enemy_SetAttackAtFrame(0x5E, t, 0, 0x7A, speed);
        Enemy_SetAttackAtFrame(0x5E, t, 0, 0x7E, speed);
        Enemy_PlayVariedSoundAtFrame(0x6C, t, 8, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x70, t, 0, 1, speed);
        Enemy_SetAttackAtFrame(0x7C, t, 2, 0, speed);
        break;
    case 0x141:
        Enemy_PlayVariedSoundAtFrame(0, t, 0x33, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x2E, t, 8, 0, speed);
        Enemy_SetAttackAtFrame(0x5E, t, 0, 0x7C, speed);
        Enemy_PlayVariedSoundAtFrame(0x6C, t, 0xC, 0, speed);
        break;
    case 0x190:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x30, 1, speed);
        break;
    case 0x191:
        Enemy_PlayVariedSoundAtFrame(6, t, 0x30, 1, speed);
        break;
    case 0x192:
        Enemy_PlayVariedSoundAtFrame(6, t, 0x30, 1, speed);
        break;
    case 0x193:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x30, 1, speed);
        break;
    case 0x194:
        Enemy_PlayVariedSoundAtFrame(8, t, 0x30, 1, speed);
        break;
    case 0x195:
        Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        break;
    case 0x196:
        Enemy_PlayVariedSoundAtFrame(6, t, 0x30, 1, speed);
        break;
    case 0x199:
        Enemy_PlayVariedSoundAtFrame(0, t, 0x32, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x4A, t, 5, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0xFE, t, 4, 0, speed);
        break;
    }
}
#endif

/* Room script op 0x133: draws the on-screen countdown as MM:SS:CC (minutes, seconds, hundredths) from timer args[2]
   (gScriptOptions, counted at 30 a second), with picture set 0x2500. Draws nothing while D_0048BF7E is set. Returns 0
   (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 ScriptOp_DrawTickTimer(s32 *args) {
    u32 tex;
    s32 ticks;
    s32 mins;
    s32 secs;
    s32 csecs;

    if (D_0048BF7E[0] != 0) {
        return 0;
    }
    tex = rescache_lookup_current(0x2500);
    flSetRenderState(0x6C, 1);
    set_blend_mode(4, 5);
    flReloadTexture(1, &tex);
    flSetRenderState(4, tex);
    SetFilterMode(0);
    /* Split the count (30 a second) into minutes, seconds and hundredths, each kept to two digits. */
    ticks = gScriptOptions[args[2]];
    mins = ticks / 1800;
    secs = (ticks % 1800) / 30;
    csecs = ((ticks % 30) * 100) / 30;
    if (mins > 99) {
        mins = 99;
    }
    if (mins < 0) {
        mins = 0;
    }
    if (secs > 59) {
        secs = 59;
    }
    if (secs < 0) {
        secs = 0;
    }
    if (csecs > 99) {
        csecs = 99;
    }
    if (csecs < 0) {
        csecs = 0;
    }
    /* Eight places: two digits, a colon (picture 10), two digits, a colon, two digits. */
    Hud_DrawTimerDigit(0, mins / 10);
    Hud_DrawTimerDigit(1, mins % 10);
    Hud_DrawTimerDigit(2, 10);
    Hud_DrawTimerDigit(3, secs / 10);
    Hud_DrawTimerDigit(4, secs % 10);
    Hud_DrawTimerDigit(5, 10);
    Hud_DrawTimerDigit(6, csecs / 10);
    Hud_DrawTimerDigit(7, csecs % 10);
    flSetRenderState(0x6C, 0);
    return 0;
}
