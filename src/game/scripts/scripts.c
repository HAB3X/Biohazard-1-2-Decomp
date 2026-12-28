// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > scripts > scripts.c */
/* The room script's instructions, one function per op code (the table gScriptOpHandlers). A room script is the
   small program each room carries that runs its events: doors, cameras, lights, items, messages, flags. Each
   instruction is an op code followed by numbers, args[0], args[1] and so on.
   Each function answers 0 when the script goes on to the next instruction, 1 when it set the next instruction
   itself, or 2 when it jumped (the interpreter reads on from the new place).
   An "if" instruction counts one more level of ifs (gScript.ifDepth) and, when its test fails, skips to the matching
   else or endif (Script_SkipFalseIf).
   A zone is an invisible area of the room: kinds 0 and 2 hold doors (op 0x5F sets their lock), kind 5 spots the
   player can check (op 0x55).
   Games: Both games (File 2 has its own copies of some, in the scripts_*_f2.c files).
   Versions: Japanese. */

#include "common.h"
#include "script_args.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "collection_f2.h"
#include "prompt_wait_step.h"
#include "engine_text_decls.h"
#include "game_scripts_decls.h"
#include "game_types.h"
#include "shared_types.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "game_items_room_items_decls.h"
#include "enums/character.h"
#include "world_state.h"

/* Used by the US and PAL code below only. */
extern u32 D_0048ACD0[];

#define CUR ((u8)gScript.cur)
#define BIT_SET(a, n) ((a)[(u32)(n) >> 5] |= 1 << ((n) & 0x1F))
#define BIT_CLR(a, n) ((a)[(u32)(n) >> 5] &= ~(1 << ((n) & 0x1F)))

/* (0x198 bytes each; the first also holds the globals) */
#ifdef VERSION_F2
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x30 - 0x26];
    s8 unk34;           /* 0x30 in File 2 */
    u8 unk35[0x198 - 0x31];
} Unk3AEF50;
#else
#ifdef VERSION_F2
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x30 - 0x26];
    s8 unk34;           /* 0x30 in File 2 */
    u8 unk35[0x198 - 0x31];
} Unk3AEF50;
#else
#ifdef VERSION_F2
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x30 - 0x26];
    s8 unk34;           /* 0x30 in File 2 */
    u8 unk35[0x198 - 0x31];
} Unk3AEF50;
#else
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x34 - 0x26];
    s8 unk34;           /* 0x34 */
    u8 unk35[0x198 - 0x35];
} Unk3AEF50;
#endif
#endif
#endif

typedef struct {
    s8 unk0;
    u8 unk1[0x24 - 1];
    s16 unk24;          /* 0x24 */
} Unk584500;

typedef struct {
    u8 unk0;
    u8 unk1[3];
    u16 unk4;           /* 0x04 */
    u8 unk6[0x4C - 6];
    u8 unk4C[4];        /* 0x4C */
    u8 unk50[0x78 - 0x50];
} Unk3614F0;

/* Room table entry [args[0]][args[1]] = the difficulty's value args[2] (< 100), or the script's
   own table's (100 and up). */
typedef struct {
    u16 v[0x10];
} DiffVals;

/* Adds (args[1], args[2]) to room args[0]'s 4 pairs (in the first free one). */
typedef struct {
    u16 a;
    u16 b;
} RoomPair;

/* The scene's bytes 0x294-0x295 (in gWorldState). */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[0xE];
} Scene294;





/* Script op: if placed thing (D_003967B0[args[0]][3]) is in state args[1] and not moving. */
typedef struct {
    u8 unk0[2];
    u8 state;           /* 0x02 */
    u8 unk3[0x24 - 3];
    s32 flags;          /* 0x24: 2 moving */
    u8 unk28[0x3C - 0x28];
} PlacedView;


extern u32 gEventFlags[];        /* the event flags */
extern u32 gGlobalFlags[];
extern Unk3AEF50 gRoomCameras[];
extern s8 gCharacterCount;                   /* characters in the game */
extern Unk3614F0 gNpcRecords[0x40];
extern u8 D_00470090[];
extern DiffVals D_006E36D0[];
extern void (*D_006D67A0[])(Job *j);      /* the jobs' functions by kind (us) */
extern void (*D_006D67D0[])(Job *j);      /* (the other players, offline) */

extern void (*D_006D66F0[])(Job *j); /* the scenario's job runner, by scenario (Scr_StartEvent) */
extern s16 gScriptOptions[8];
extern RoomPair D_0048A010[][4];
extern Scene294 D_0048AEA4;
extern PlacedView gRoomObjects[32];

void EvFlag_PutAsOurs(s32 id, u8 arg);
void EvFlag_PutAsScenario(s32 id, u8 arg);
void Camera_AskForKind5View(f32 scale, s16 a, u8 b, s16 c);
ItemSlot *ItemPlace_Take(s16 place);
s8 ItemPlace_IsTaken(s16 a);
Unk584500 *ItemSlot_FindOwned(s16 id, s16 *out);
ItemSlot *ItemPlace_SetGlint(s16 place, s32 on);
s32 Scr_IfFlagAB(u32 *args);
void install_job(u8 slot, u8 kind, void (*fn)(Job *j), u8 player);
u8 resolve_resource_byte_id_table32(u8 model);
s32 Scr_GiveCindyExtraItems(u32 *args);
void Npc_SetUnplacedPosition(u16 id, s32 a, f32 *pos, u16 b);
void Npc_FindRecord(u16 id, s32 a, s32 flags);
void Zone_ResetKind5(Zone *z);
#ifdef PLATFORM_PC
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
#else
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);   /* (returns u8, but this file saw s32: no masking) */
#endif
s32 Zone_Contains(Zone *z, f32 *p);
void create_periodic_effect_task(Zone *z);
void set_first_matching_record2e_and_emit(u8 a, u8 b, u8 c);
s32 get_first_room_owner(s32 room);

/* Room script op 0x00, and every unused op code: does nothing. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_Nop(u32 *args) {
    return 0;
}

/* Room script op 0x01: marks the next instruction as the place a loop goes back to. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_LoopStart(u32 *args) {
    gScript.loop[CUR] = gScript.pc[CUR] + SCRIPT_LEN(*gScript.pc[CUR]);
    return 0;
}

/* Room script op 0x02: jumps back to the loop start op 0x01 marked. Returns 1 (it set the next instruction itself).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_LoopBack(u32 *args) {
    gScript.pc[CUR] = gScript.loop[CUR];
    return 1;
}

/* Room script op 0x03: jumps forward args[0] instructions. Returns 1 (it set the next instruction itself).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_Skip(u32 *args) {
    gScript.pc[CUR] = Script_SkipInstructions(gScript.pc[CUR], args[0]);
    return 1;
}

/* Room script op 0x04: this script waits args[0] frames (30 a second) before its next instruction. Returns 0 (the
   script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_Sleep(u32 *args) {
    gScript.wait[CUR] = args[0];
    return 0;
}

/* Room script op 0x05: starts our player's script timer args[0] to count args[1] frames (30 a second), with args[2]
   kept beside it (what the game does with that number is not known yet); a timer already running is left alone.
   It is a hidden timer: the script tests it later; nothing shows on screen. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_StartTimer(u32 *args) {
    u32 i = args[0];
    s32 c = args[1];
    u8 a = args[2];

    if (gScriptTimers[gGame.playerNo].on[i] != 0) {
        return 0;
    }
    gScriptTimers[gGame.playerNo].on[i] = 1;
    gScriptTimers[gGame.playerNo].arg[i] = a;
    gScriptTimers[gGame.playerNo].count[i] = c;
    return 0;
}

/* Room script op 0x06: stops our player's script timer args[0]. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_StopTimer(u32 *args) {
    gScriptTimers[gGame.playerNo].on[args[0]] = 0;
    return 0;
}

/* Room script op 0x07: ends this routine (one of the script's numbered parts) and jumps to the start of the next.
   Returns 1 (it set the next instruction itself).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_NextRoutine(u32 *args) {
    gScript.entry[CUR]++;
    gScript.pc[CUR] = gScript.base[CUR][gScript.entry[CUR]];
    return 1;
}

/* Room script op 0x08, an if: passes when event flag args[0] (a story switch, such as "this door was opened") is set
   and args[1] is 1, or is clear and args[1] is 0. When the test fails it skips to the matching else or endif and
   returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_IfEventFlag(u32 *args) {
    u32 n = args[0];
    s8 v = args[1];
    u32 *w;

    gScript.ifDepth[CUR]++;
    if (v != 0) {
        w = &gEventFlags[n >> 5];
        if (!(*w & (1 << (n & 0x1F)))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        w = &gEventFlags[n >> 5];
        if (*w & (1 << (n & 0x1F))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0x0A: jumps back to the loop start, as op 0x02 does; the interpreter stops this script for the frame.
   Returns 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_LoopBackAndYield(u32 *args) {
    gScript.pc[CUR] = gScript.loop[CUR];
    return 1;
}

/* Room script op 0x0B: sets (args[2] 1) or clears (0) flag args[1]. args[0] picks the kind of flag: 0 an event flag
   set by us (the story's flags; the other players are told our player set it); 1 a scene flag (flags kept in the
   world state for this play-through); 2 an event flag set by the scenario itself (the other players are told it came
   from no player). The story then reacts to the flag (a door opens, a scene plays). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_FlagOp(u32 *args) {
    u32 n = args[1];
    u8 v = args[2];

    switch (args[0]) {
    case 0:
        EvFlag_PutAsOurs(n, v);
        break;
    case 1:
        if (v == 0) {
            BIT_CLR(gWorldState.flags, n);
        } else {
            BIT_SET(gWorldState.flags, n);
        }
        break;
    case 2:
        EvFlag_PutAsScenario(n, v);
        break;
    }
    return 0;
}
#ifdef VERSION_F2_PAL
/* Scr_SetFlag: room script command set flag.
   The PAL build reads the list into locals through a stepping copy of its pointer.
   Games: File 2 only.
   Versions: The PAL release only. */
s32 Scr_SetFlag(u32 *args) {
    u32 *q = args;
    u32 a0 = *q++;
    u32 a1 = *q++;
    u32 a2 = *q++;

    u32 n = a1;
    s32 v = a2;

    if (a0 == 0) {
        if (v == 0) {
            gGlobalFlags[n >> 5] &= ~(1 << (n & 0x1F));
        } else {
            gGlobalFlags[n >> 5] |= 1 << (n & 0x1F);
        }
    } else if (v == 0) {
        D_0048ACD0[n >> 5] &= ~(1 << (n & 0x1F));
    } else {
        D_0048ACD0[n >> 5] |= 1 << (n & 0x1F);
    }
    return 0;
}
#else

/* Room script op 0x0C: sets (args[2] not 0) or clears (0) flag number args[1] of the game-wide flags (args[0] 0), or
   of the world state's fourth group of flags (any other args[0]). Unlike op 0x0B it reaches these two other groups
   of flags, and notes no player. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
s32 Scr_SetFlag(u32 *args) {
    u32 n = args[1];
    s32 v = args[2];

    if (args[0] == 0) {
        if (v == 0) {
            gGlobalFlags[n >> 5] &= ~(1 << (n & 0x1F));
        } else {
            gGlobalFlags[n >> 5] |= 1 << (n & 0x1F);
        }
    } else if (v == 0) {
        gWorldState.flagBanks[3][n >> 5] &= ~(1 << (n & 0x1F));
    } else {
        gWorldState.flagBanks[3][n >> 5] |= 1 << (n & 0x1F);
    }
    return 0;
}
#endif

/* Room script op 0x0D: jumps to the start of the next routine, as op 0x07 does; the interpreter stops this script for
   the frame. Returns 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_NextRoutineAndYield(u32 *args) {
    gScript.entry[CUR]++;
    gScript.pc[CUR] = gScript.base[CUR][gScript.entry[CUR]];
    return 1;
}

/* Room script op 0x10: lets room camera args[0] be used (its "on" mark set to 1): the view can now cut to it when you
   walk into its area. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_CameraOn(u32 *args) {
    gRoomCameras[args[0]].unk34 = 1;
    return 0;
}

/* Room script op 0x11: stops room camera args[0] being used. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_CameraOff(u32 *args) {
    gRoomCameras[args[0]].unk34 = 0;
    return 0;
}

/* Room script op 0x12: lets every room camera be used. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_AllCamerasOn(u32 *args) {
    Unk3AEF50 *p = gRoomCameras;
    s32 i;

    for (i = 0; i < p->count; i++) {
        p[i].unk34 = 1;
    }
    return 0;
}

/* Room script op 0x13: cuts the view to room camera args[0] and holds it for args[1] frames (30 a second; 0xFFFF
   holds it until the script lets go). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_ForceCamera(u32 *args) {
    Camera_ForceRoomCamera(args[0], args[1]);
    return 0;
}

/* Room script op 0x15: when room camera args[0] is the one in use, lets go of it (its hold cleared) and switches it
   off, so the normal camera choice takes over again. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_ReleaseCamera(u32 *args) {
    u8 cur = gRoomCameras[0].cur;

    if (cur == *(u8 *)args) {
        gRoomCameras[0].unk6 = 0;
        gRoomCameras[cur].unk34 = 0;
    }
    return 0;
}

/* Room script op 0x14, an if: asks whether a camera is being held by force (its override kind is 4, set when a script
   or job cuts to a camera, as op 0x13 does). It passes when no camera is held and args[0] is 1, or one is and args[0]
   is 0. When the test fails it skips to the matching else or endif and returns 2 (the script reads on from there);
   when it passes it returns 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_IfCameraKind4(u32 *args) {
    s32 v = args[0];

    gScript.ifDepth[CUR]++;
    if (v != 0) {
        if (gRoomCameras[0].unk25 == 4) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (gRoomCameras[0].unk25 != 4) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0x16: shakes the camera: it asks for the room camera's kind 5 view, a short up-and-down move of the
   camera's height along one of the game's stored shake curves. args[0] picks the curve; args[1] and args[2] are two
   more numbers the shake takes (what they hold is not known yet); args[3] is its
   strength as a percentage (100 is full strength). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_CameraView(u32 *args) {
    Camera_AskForKind5View((f32)args[3] / 100.0f, (s16)args[1], (u8)args[0], (s16)args[2]);
    return 0;
}

/* Room script op 0x17, an if: passes when room camera args[0] is the one in use and args[1] is 1, or is not and args[1]
   is 0. When the test fails it skips to the matching else or endif and returns 2 (the script reads on from there); when
   it passes it returns 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_IfCamera(u32 *args) {
    s32 a = args[0];
    s32 b = args[1];

    gScript.ifDepth[CUR]++;
    if ((gRoomCameras[0].unk3 == a && b == 1) || (gRoomCameras[0].unk3 != a && b == 0)) {
        return 0;
    }
    Script_SkipFalseIf();
    return 2;
}

/* Room script op 0x20: switches the room to light set args[0] (RoomLightSet_Select). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_SelectLightSet(u32 *args) {
    RoomLightSet_Select(*(u8 *)args);
    return 0;
}

/* Room script op 0x23: turns on light args[0] of the room's light set. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_LightOn(u32 *args) {
    RoomLightSet_LightOn(*(u8 *)args);
    return 0;
}

/* Room script op 0x24: turns off light args[0] of the room's light set. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_LightOff(u32 *args) {
    RoomLightSet_LightOff(*(u8 *)args);
    return 0;
}

/* Room script op 0x25: turns on all 32 lights of the room's light set. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_AllLightsOn(u32 *args) {
    s32 i;

    for (i = 0; i < 32; i++) {
        RoomLightSet_LightOn(i);
    }
    return 0;
}

/* Room script op 0x30: puts the item back at item place args[0] (ItemPlace_Restore). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_RestoreItem(u32 *args) {
    ItemPlace_Restore(*(s16 *)args);
    return 0;
}

/* Room script op 0x31: takes away the item at item place args[0], as if picked up. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_TakeItem(u32 *args) {
    ItemPlace_Take(*(s16 *)args);
    return 0;
}

/* Room script op 0x32: makes the item at item place args[0] show. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_ShowItem(u32 *args) {
    ItemPlace_Show(*(s16 *)args);
    return 0;
}

/* Room script op 0x33: places the item at item place args[0] again; lying in this room, it gets its pick-up area back
   (ItemSlot_PlaceAgain). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_PlaceItemAgain(u32 *args) {
    ItemSlot_PlaceAgain(*(s16 *)args);
    return 0;
}

/* Room script op 0x34, an if: passes when the item at item place args[0] has been taken. When the test fails it skips
   to the matching else or endif and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_IfItemTaken(u32 *args) {
    s16 a = *(s16 *)args;

    gScript.ifDepth[CUR]++;
    if (ItemPlace_IsTaken(a) == 0) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Room script op 0x35: takes item args[0] from whoever holds it (Item_TakeFromHolder). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_ItemTakeFromHolder(u32 *args) {
    Item_TakeFromHolder(*(s16 *)args);
    return 0;
}

/* Room script op 0x36, an if: compares the count of the carried item with id args[0] (how many it holds, such as the
   bullets in a gun) with args[1]. args[2] is the test: 0 equal, 1 not equal, 2 at least, 3 at most, 4 more than, 5
   less than. Fails when nobody carries the item. When the test fails it skips to the matching else or endif and returns
   2 (the script reads on from there); when it passes it returns 0.
   Unlike the other ifs, it does not count one more level of ifs. The skip only compares levels from where it starts,
   so this does no harm.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_IfItemCount(u32 *args) {
    s16 v = *(s16 *)&args[1];
    s16 mode = *(s16 *)&args[2];
    s16 tmp;
    Unk584500 *e;

    e = ItemSlot_FindOwned(*(s16 *)&args[0], &tmp);
    if (e == NULL || e->unk0 == 0) {
        Script_SkipFalseIf();
        return 2;
    }
    switch (mode) {
    case 0:
        if (e->unk24 != v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 1:
        if (e->unk24 == v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 2:
        if (e->unk24 < v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 3:
        if (e->unk24 > v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 4:
        if (e->unk24 <= v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 5:
        if (e->unk24 >= v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    }
    return 0;
}

/* Room script op 0x37: turns the glint (the sparkle on an item you can pick up) of item place args[0] on or off
   (args[1]). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_ItemPlaceGlint(u32 *args) {
    ItemPlace_SetGlint((s16)args[0], (s8)args[1]);
    return 0;
}

/* Room script op 0x38: makes item args[1] (args[2] items of it, such as rounds in a gun) for player args[0] and puts
   it in their first empty place: ids 400 to 420 go in the list of 32 more items, other ids in the four item places.
   Nothing happens for a negative player or id, or when no item could be made. Returns 0 (the script goes on).
   Runs from a room's script: you see the item in that player's items.
   @bug: the item is made before the player is checked. For a player who is not in the game, a player number past the
   last player, or a player with no empty place, the item is still made (owned by that number) but goes in none of
   their places. Op 0x39 checks the player first.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_GiveCharExtraItem(u32 *args) {
    s16 n = *(s16 *)&args[0];
    s16 id = *(s16 *)&args[1];
    s16 c = *(s16 *)&args[2];
    ItemSlot *e;
    DrawObjFull *obj;
    s32 i;

    if (n < 0 || id < 0) {
        return 0;
    }
    e = ItemSlot_NewOwned(n, id, c);
    if (e == NULL) {
        return 0;
    }
    if (n < gCharacterCount) {
        obj = &gPlayers[n];
        if (obj->active == 0) {
            return 0;
        }
        /* Ids 400 to 420 are extra items; the rest go in the four item places. */
        if (id >= 400 && id < 421) {
            for (i = 0; i < 32; i++) {
                if (obj->extraItems[i] == 0) {
                    obj->extraItems[i] = e->index;
                    return 0;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (obj->items[i] == 0) {
                    obj->items[i] = e->index;
                    return 0;
                }
            }
        }
    }
    return 0;
}

/* Room script op 0x39: as op 0x38, for the first active player whose character is args[0] (args[2]: how many);
   it makes the item only once it has found such a player. Returns 0 (the script goes on).
   The name says "kind", but it picks a player by character.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_GiveKindExtraItem(u32 *args) {
    s32 i;
    s16 id = *(s16 *)&args[1];
    s32 n;
    s16 arg = *(s16 *)&args[2];
    s8 kind = *(s8 *)&args[0];
    ItemSlot *e;
    DrawObjFull *obj;

    if (kind < 0 || id < 0) {
        return 0;
    }
    obj = gPlayers;
    for (n = 0; n < gCharacterCount; n++, obj++) {
        if (obj->active == 0 || obj->character != kind) {
            continue;
        }
        e = ItemSlot_NewOwned(n, id, arg);
        if (e == NULL) {
            return 0;
        }
        if (id >= 400 && id < 421) {
            for (i = 0; i < 32; i++) {
                if (obj->extraItems[i] == 0) {
                    obj->extraItems[i] = e->index;
                    return 0;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (obj->items[i] == 0) {
                    obj->items[i] = e->index;
                    return 0;
                }
            }
        }
    }
    return 0;
}

/* Room script op 0x3A: makes item args[1] (args[2] items of it) for the first NPC (a person the game runs) of model
   args[0] and puts it in that NPC's first empty item place (an NPC has four). The item's owner is model args[0] plus
   4 (owners 0 to 3 are the players). Returns 0 (the script goes on). You may later see the person use or hand over
   the item.
   The name says "Enemy", but it gives the item to an NPC: File 2's copy is Scr_GiveItemToNpc, and that name would fit
   here too.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_GiveEnemyExtraItem(u32 *args) {
    s32 k;
    ItemSlot *e;
    s32 i;
    s16 n = *(s16 *)&args[0];
    s16 id = *(s16 *)&args[1];
    s16 arg = *(s16 *)&args[2];
    Unk3614F0 *q;

    if (n < 0 || id < 0) {
        return 0;
    }
    e = ItemSlot_NewOwned(n + 4, id, arg);
    if (e == NULL) {
        return 0;
    }
    q = gNpcRecords;
    for (k = 0; k < 64; k++, q++) {
        if (q->unk0 != 0 && q->unk4 == n) {
            for (i = 0; i < 4; i++) {
                if (q->unk4C[i] == 0) {
                    q->unk4C[i] = e->index;
                    return 0;
                }
            }
        }
    }
    return 0;
}

/* Room script op 0x62: shows a story message on screen (args[0] to args[4]: which text, and four numbers for how it
   shows). When our character has status mark 0x80 (a status is a set of on/off marks the game keeps for each player;
   what this mark stands for is not known yet), a fixed message shows once instead and our character is marked out;
   when our character is dead or down (status marks 0x20 and 0x100), they are marked out with no message. A character
   marked out is then made dead (Player_ForceDead). Last it clears the "we move" mark (the byte the room script
   raises when it sends our player on, op 0x69). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_Message(u32 *args) {
    EventMsg m;

    /* Our character cannot see it: show the stock message, once. */
    if (gPlayers[gGame.playerNo].status & 0x80) {
        if (gGame.msgPlaying == 0) {
            args = D_006E3510;
            gGame.ownCharOut = 1;
        } else {
            return 0;
        }
    }
    gGame.msgPlaying = 1;
    if (gPlayers[gGame.playerNo].status & 0x120) {
        gGame.ownCharOut = 1;
    } else {
        gGame.msgPlaying = 1;
        m.v[0] = args[0];
        m.v[1] = args[1];
        m.v[2] = args[2];
        m.v[3] = args[3];
        m.v[4] = args[4];
        m.v[7] = 0;
        m.v[6] = 0;
        m.v[5] = 0;
        Msg_Queue(&m);
    }
    /* A character marked out dies here. */
    if (gGame.ownCharOut != 0) {
        Player_ForceDead(0);
    }
    D_0048BF50[0] = 0;
    return 0;
}

/* Room script op 0xE7: sets our event flag args[0] when the area (zone) of kind 3 with that id holds every player
   (args[1] 0; players out of the game count as inside) or holds no player still in the game (args[1] 1). Kind 3 is a
   plain area of the room; it only counts when its own second kind number is 0 or 2. Used for "everyone reached the
   exit" and "everyone left the room" checks. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_SetFlagByZone(u32 *args) {
    s32 id = args[0];
    s32 found;
    u32 i;
    Zone *z;
    s32 n;
    DrawObjFull *p;

    /* Case 0: every player inside; case 1: no player inside. Both first find the zone. */
    switch (args[1]) {
    case 0:
        /* All 128 zone places free: the room has no zones. */
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        found = 0;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 0 || z->unk44 == 2)) {
                if (z->u.id == id) {
                    found = 1;
                    break;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
        n = 0;
        if (found != 0) {
            for (i = 0; i < *(u32 *)&gCharacterCount; i++) {
                p = &gPlayers[i];
                if (Char_IsOutOfGame(p, 0) != 0) {
                    n++;
                } else if (Zone_Contains(z, p->pos) != 0) {
                    n++;
                }
            }
            if (*(u32 *)&gCharacterCount == n) {
                EvFlag_PutAsOurs(id, 1);
            }
        }
        break;
    case 1:
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        found = 0;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 0 || z->unk44 == 2)) {
                if (z->u.id == id) {
                    found = 1;
                    break;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
        n = 0;
        if (found != 0) {
            for (i = 0; i < *(u32 *)&gCharacterCount; i++) {
                p = &gPlayers[i];
                if (Char_IsOutOfGame(p, 0) == 0 && Zone_Contains(z, p->pos) != 0) {
                    n++;
                }
            }
            if (n == 0) {
                EvFlag_PutAsOurs(id, 1);
            }
        }
        break;
    }
    return 0;
}

/* Room script op 0x157: switches on zone args[0] of kind 12 (an area of the room this op watches) and, when one
   player stands in it, sets flag args[2] (our event flag when args[1] is 0, else a scene flag). args[3] 0 picks the
   player by number args[4] (4 is ours), any other args[3] by character args[4]. Players out of the game never count.
   Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_SetFlagWhenInZone(u32 *args) {
    u32 flag;
    s32 scene;
    u8 who;
    s32 id;
    s32 bySlot;
    Zone *z;
    DrawObjFull *p;

    id = SCR_NEXT(args, 0);
    scene = SCR_NEXT(args, 1);
    flag = SCR_NEXT(args, 2);
    bySlot = SCR_NEXT(args, 3);
    who = SCR_NEXT(args, 4);

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    /* Find the kind 12 zone with this number. */
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 0xC && z->u.id == 0 && z->unk44 == id) {
            break;
        }
        z = z->next;
    }
    if (z != NULL) {
        z->on = 1;
        /* Pick the player, by number or by character. */
        if (bySlot == 0) {
            if (who == 4) {
                who = gGame.playerNo;
            }
            p = &gPlayers[who];
        } else {
            for (p = gPlayers; p < &gPlayers[4]; p++) {
                if (p->character == who) {
                    break;
                }
            }
        }
        /* Nobody found, or out of the game. */
        if (p > &gPlayers[3] || (u8)Char_IsOutOfGame(p, 0) != 0) {
            return 0;
        }
        if (Zone_Contains(z, p->pos) == 1) {
            if (scene == 0) {
                EvFlag_PutAsOurs(flag, 1);
            } else {
                gWorldState.flags[flag >> 5] |= 1 << (flag & 0x1F);
            }
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_12_f2.c. */
/* Room script op 0xEA, an if: passes when some player plays character args[0] and args[1] is 1, or none does and
   args[1] is 0. When the test fails it skips to the matching else or endif and returns 2 (the script reads on from
   there); when it passes it returns 0.
   Name: worked out from what it does.
   How the games differ: File 2 has its own copy in scripts_12_f2.c.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_IfKindInGame(u32 *args) {
    u8 kind = *(u8 *)&args[0];
    u32 i;
    u8 v = *(u8 *)&args[1];
    u8 found = 0;

    gScript.ifDepth[CUR]++;
    for (i = 0; i < *(u32 *)&gCharacterCount; i++) {
        if (kind == gPlayers[i].character) {
            found = 1;
            break;
        }
    }
    if ((v == 1 && found == 0) || (v == 0 && found == 1)) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Room script op 0xE4, the else: reached at the end of a passed if's block, it skips to the matching endif. Returns 2
   (the script reads on from there).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_Else(u32 *args) {
    Script_SkipElse();
    return 2;
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_12_f2.c. */
/* Room script op 0x155, an if: passes when our character is character args[0] and args[1] is not 0, or is not and
   args[1] is 0. When the test fails it skips to the matching else or endif and returns 2 (the script reads on from
   there); when it passes it returns 0.
   Name: worked out from what it does.
   How the games differ: File 2 has its own copy in scripts_12_f2.c.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_IfOurKind(u32 *args) {
    u8 kind = *(u8 *)&args[0];
    s32 v = args[1];

    gScript.ifDepth[CUR]++;
    if (v != 0) {
        if (kind != gPlayers[gGame.playerNo].character) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (kind == gPlayers[gGame.playerNo].character) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0x156, an if that asks one question about one player. args[0] picks the player: 0 by number args[1] (4
   is ours), 1 by character args[1]. args[2] is the question, args[3] the value it uses, and the if passes when the
   answer is args[4] (1 yes, 0 no): 0 the player's number is args[3] (or, when args[3]'s top bit is set, args[3] is a
   list of player numbers, one on/off mark each, and the player is among them); 1 the character is args[3] (or is in
   such a list); 2 the player's motion group (the set of moves it is using) is args[3]; 3 out of the game (with args[3]
   1, a dying player counts too: status mark 8); 4 in the game and in room args[3]; 5 the player set event flag
   args[3]; 6 dead (status mark 0x20 in single play; 0x100, down, online); 7 single play and a computer-controlled
   partner. A player who is not found gives the answer that fails. When the test fails it skips to the matching else
   or endif and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_IfPlayerTest(u32 *args) {
    u32 by = args[0];
    u32 key = args[1];
    u32 test = args[2];
    s32 val = args[3];
    s32 want = args[4];
    u32 i;
    u32 idx = 0xFF;
    DrawObjFull *p;
    s32 hit;

    gScript.ifDepth[CUR]++;
    /* Find the player: by number, or the first playing the character. */
    if (by == 0) {
        idx = key;
        if (key == 4) {
            idx = gGame.playerNo;
        }
    } else if (by == 1) {
        for (i = 0; i < *(u32 *)&gCharacterCount; i++) {
            if (key == gPlayers[i].character) {
                idx = i;
                break;
            }
        }
    }
    hit = 0;
    if (idx < *(u32 *)&gCharacterCount) {
        p = &gPlayers[idx];
        /* Ask the question. */
        switch (test) {
        case 0:
            if (val & 0x80000000) {
                if ((val & 0xF) & (1 << p->kind)) {
                    hit = 1;
                }
            } else if (p->kind == val) {
                hit = 1;
            }
            break;
        case 1:
            if (val & 0x80000000) {
                if ((val & 0xFF) & (1 << p->character)) {
                    hit = 1;
                }
            } else if (p->character == val) {
                hit = 1;
            }
            break;
        case 2:
            if ((u8)p->motionGroup == val) {
                hit = 1;
            }
            break;
        case 6:
            if (is_session_offline() == 1) {
                if (p->status & 0x20) {
                    hit = 1;
                }
            } else if (p->status & 0x100) {
                hit = 1;
            }
            break;
        case 4:
            if ((u8)Char_IsOutOfGame(p, 0) == 0 && p->room == val) {
                hit = 1;
            }
            break;
        case 5:
            if (p->kind + 1 == gEventFlagOwners[val]) {
                hit = 1;
            }
            break;
        case 3:
            if (Char_IsOutOfGame(p, 0) != 0) {
                hit = 1;
            }
            if (val == 1 && hit == 0 && (p->status & 8)) {
                hit = 1;
            }
            break;
        case 7:
            if (is_session_offline() == 1 && p->isNpc != 0) {
                hit = 1;
            }
            break;
        }
    } else {
        /* No such player: the answer that fails. */
        hit = want ^ 1;
    }
    if (hit == want) {
        return 0;
    }
    Script_SkipFalseIf();
    return 2;
}

/* Room script op 0x150, an if: passes when player args[0] (4 is ours) is in the game and in room args[1] and args[2] is
   not 0, or is out of the game or elsewhere and args[2] is 0. When the test fails it skips to the matching else or
   endif and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_IfPlayerInRoom(u32 *args) {
    s32 n = SCR_NEXT(args, 0);
    u16 id = SCR_NEXT(args, 1);
    s32 v = SCR_NEXT(args, 2);

    if (n == 4) {
        n = gGame.playerNo;
    }
    gScript.ifDepth[CUR]++;
    if (v != 0) {
        if ((u8)Char_IsOutOfGame(&gPlayers[n], 0) == 0 && id == gPlayers[n].room) {
            return 0;
        }
    } else {
        if ((u8)Char_IsOutOfGame(&gPlayers[n], 0) != 0 || id != gPlayers[n].room) {
            return 0;
        }
    }
    Script_SkipFalseIf();
    return 2;
}

/* Room script op 0xE5, the endif that closes an if block. It counts the if depth up, not down; the skips only compare
   depths, so this does no harm. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_EndIf(u32 *args) {
    gScript.ifDepth[CUR]++;
    return 0;
}

/* Room script op 0xE6, an if: passes when flag args[0] of the game-wide flags is set and args[1] is 1, or is clear and
   args[1] is 0. Game-wide flags are a second group of flags beside the event flags (op 0x0C sets them). When the test
   fails it skips to the matching else or endif and returns 2 (the script reads on from there); when it passes it
   returns 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_IfFlagB(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];
    u32 *w;

    gScript.ifDepth[CUR]++;
    if (v != 0) {
        w = &gGlobalFlags[n >> 5];
        if (!(*w & (1 << (n & 0x1F)))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        w = &gGlobalFlags[n >> 5];
        if (*w & (1 << (n & 0x1F))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Tests flag n of a list of flags; not 0 when it is set. Used by op 0xEC below. match: (kept this way to rebuild the
   original exactly) it reads the flag's word first and tests it after, as the original does.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline u32 FlagTest(u32 *flags, u32 n) {
    u32 w = flags[n >> 5];
    return w & (1 << (n & 0x1F));
}

/* Room script op 0xEC, an if: passes when event flag args[0] is set while the game-wide flag of the same number is
   clear, and args[1] is 1; with args[1] 0 it passes in every other case. When the test fails it skips to the
   matching else or endif and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_IfFlagAB(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[CUR]++;
    if (v != 0) {
        if (FlagTest(gEventFlags, n)) {
            if (FlagTest(gGlobalFlags, n)) {
                Script_SkipFalseIf();
                return 2;
            }
        } else {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (FlagTest(gEventFlags, n) && !FlagTest(gGlobalFlags, n)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0xEE, an if: compares the difficulty (gGame.difficulty) with args[0]. args[1] is the test: 0 equal, 1
   not equal, 2 at least, 3 at most, 4 more than, 5 less than. When the test fails it skips to the matching else or
   endif and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_IfDifficulty(u32 *args) {
    u8 v = *(u8 *)&args[0];
    u8 op = *(u8 *)&args[1];

    gScript.ifDepth[CUR]++;
    switch (op) {
    case 0:
        if (gGame.difficulty == v) {
            return 0;
        }
        break;
    case 1:
        if (gGame.difficulty != v) {
            return 0;
        }
        break;
    case 2:
        if (gGame.difficulty >= v) {
            return 0;
        }
        break;
    case 3:
        if (gGame.difficulty <= v) {
            return 0;
        }
        break;
    case 4:
        if (gGame.difficulty > v) {
            return 0;
        }
        break;
    case 5:
        if (gGame.difficulty < v) {
            return 0;
        }
        break;
    }
    Script_SkipFalseIf();
    return 2;
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_f2.c. */
/* Room script op 0xF2: sets countdown args[1] of room args[0] (a room countdown holds frames left, 30 a second; such
   as a time limit) to a value picked by the difficulty: args[2] under 100 picks one of 16 values from the game's own
   table of numbers by difficulty, 100 and up one of 16 from the scenario's own table (a list the loaded scenario
   script carries). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_SetCounterByDifficulty(s32 *args) {
    s32 a = SCR_NEXT(args, 0);
    s32 b = SCR_NEXT(args, 1);
    s32 v = SCR_NEXT(args, 2);

    if (v < 100) {
        gRoomCounters[a][b] = D_006E36D0[gGame.difficulty].v[v & 0xF];
    } else {
        gRoomCounters[a][b] = ((s32 *)(*(s32 *)(gOptions.script + 0x34) + (gGame.difficulty << 6)))[(v - 100)
                & 0xF];
    }
    return 0;
}

/* Room script op 0xD0: starts job args[1] (a small task that runs every frame beside the script) of kind args[0],
   running this scenario's job runner (the game keeps one per scenario) with args[2] to args[6]. A job already running
   is left alone. In single play, players 1 and 2 have their own job lists; player 3 starts nothing. Returns 0 (the
   script goes on). You see what the job does: a model turning, a question, a timer.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_StartEvent(u32 *args) {
    s32 p = 0;
    u8 slot;
    u8 kind;
    Job *j;
    s32 me;

    /* Offline, each of the first three players has a job list. */
    if (is_session_offline() == 1) {
        me = gGame.playerNo;
        if (me != 0) {
            if (me > 2) {
                return 0;
            }
            p = me;
        }
    }
    slot = *(u8 *)&args[1];
    j = &gJobs[p][slot];
    kind = *(u8 *)&args[0];
    if (j->active != 0) {
        return 0;
    }
    memset(j, 0, sizeof(Job));
    install_job(slot, kind,
            D_006D66F0[gOptions.scenario], gGame.playerNo);
    j->args[0] = args[2];
    j->args[1] = args[3];
    j->args[2] = args[4];
    j->args[3] = args[5];
    j->args[4] = args[6];
    return 0;
}

/* Room script op 0xD1: as op 0xD0, but the job's function comes from the kind args[0]: from the game's list of job
   functions for the first player's list, or from a second list for the other players' lists (single play). Returns 0
   (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_SetupEvent(u32 *args) {
    u8 slot;
    u8 kind;
    Job *j;
    u32 p = 0;
    u32 me;

    /* Offline, each of the first three players has a job list. */
    if (is_session_offline() == 1) {
        me = gGame.playerNo;
        if (me != 0) {
            if (me > 2) {
                return 0;
            }
            p = me;
        }
    }
    slot = *(u8 *)&args[1];
    j = &gJobs[p][slot];
    kind = *(u8 *)&args[0];
    if (j->active != 0) {
        return 0;
    }
    memset(j, 0, sizeof(Job));
    if (p == 0) {
        install_job(slot, kind, D_006D67A0[kind],
                gGame.playerNo);
    } else {
        install_job(slot, kind, D_006D67D0[kind],
                gGame.playerNo);
    }
    j->args[0] = args[2];
    j->args[1] = args[3];
    j->args[2] = args[4];
    j->args[3] = args[5];
    j->args[4] = args[6];
    return 0;
}

/* Room script op 0xF4: in room args[0]'s saved door state, sets door or switch args[1]'s mark in the sixth column of
   marks (one mark per door or switch, 0 to 15). While that mark is set, that switch's countdown does not run and a
   lock-pick does not wear its lock down (door_flags.c). Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list). The name does not fit: it holds a room
   switch.
   Games: Both games.
   Versions: Japanese. */
s32 script_op_set_strided_halfword_bank(s32 *args) {
    u32 b = args[1];

    gRoomState[args[0]][5] |= 1 << b;
    return 0;
}

/* Room script op 0x40: in room args[0]'s saved door state, sets door args[1]'s mark in the first column of marks (one
   mark per door or switch, 0 to 15; this column probably marks a door open). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_FlagWordSet(s32 *args) {
    FlagWord_Set(args[0], *(s32 *)((s32)args + 4), 0);
    return 0;
}

/* Room script op 0x41: clears what op 0x40 sets: door args[1]'s mark in the first column of room args[0]'s saved door
   state. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_FlagWordClear(s32 *args) {
    FlagWord_Clear(args[0], *(s32 *)((s32)args + 4), 0);
    return 0;
}

/* Room script op 0x42: as op 0x40 (sets door args[1]'s mark in room args[0]'s first column), and tells the other
   players' games, so the door opens for them too. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_FlagWordSetTold(s32 *args) {
    FlagWord_SetTold(args[0], *(s32 *)((s32)args + 4), 0);
    return 0;
}

/* Room script op 0x43: as op 0x41 (clears door args[1]'s mark in room args[0]'s first column), and tells the other
   players' games. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_FlagWordClearTold(s32 *args) {
    FlagWord_ClearTold(args[0], *(s32 *)((s32)args + 4), 0);
    return 0;
}

#ifdef VERSION_F2
extern u16 D_0048AFB4[][6];
#endif
/* Room script op 0xB8, an if: passes when door args[1]'s mark in the first column of room args[0]'s saved door state
   (what ops 0x40 to 0x43 change) is set and args[2] is not 0, or is clear and args[2] is 0. When the test fails it
   skips to the matching else or endif and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does (first given by a fan's label list). The name does not fit: it tests a door mark.
   How the games differ: File 2 reads the same table under its own name (D_0048AFB4).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_condition_strided_halfword(u32 *args) {
    s32 row = SCR_NEXT(args, 0);
    s32 bit = SCR_NEXT(args, 1);
    s32 v = SCR_NEXT(args, 2);
    u16 *w;

    gScript.ifDepth[CUR]++;
    if (v != 0) {
#ifdef VERSION_F2
        w = &D_0048AFB4[row][0];
#else
        w = &gRoomState[row][0];
#endif
        if (!(*w & (1 << bit))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
#ifdef VERSION_F2
        w = &D_0048AFB4[row][0];
#else
        w = &gRoomState[row][0];
#endif
        if (*w & (1 << bit)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0x45: fills place args[2] of the script's eight value places: its setting becomes args[1] (with the
   mark 0x8000 added when args[0] is not 0) and its count becomes args[3]. The on-screen countdown (op 0x133) shows a
   place's count, at 30 a second, and the places are kept in the game's saves. A place of 8 or more is ignored.
   Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_SetOption(s32 *args) {
    s32 f = SCR_NEXT(args, 0);
    s32 a = SCR_NEXT(args, 1);
    u32 i = SCR_NEXT(args, 2);
    s32 w = SCR_NEXT(args, 3);
    u16 v;

    if (i >= 8) {
        return 0;
    }
    v = a;
    if (f != 0) {
        v |= 0x8000;
    }
    D_0048BF28[i] = v;
    gScriptOptions[i] = w;
    return 0;
}

/* Room script op 0x68: for each player playing character args[0], sets where they go next in the world state: room
   args[1], start point args[2] (one of that room's start points, the spots where players appear), and "not placed
   yet", so the room start puts them on that point. When that player is us, it also raises the script's "we move"
   mark. Returns 0 (the script goes on). You see that character appear at the start point.
   Name: worked out from what it does (first given by a fan's label list). The name does not fit: it sends a character
   to a start point.
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_queue_actor_type_control(u32 *args) {
    u8 kind;
    u8 me;
    s32 i;
    u8 b;
    u8 c;
    DrawObjFull *p;

    kind = args[0];
    b = args[1];
    c = args[2];
    me = gGame.playerNo;

    for (i = 0; i < 4; i++) {
        p = &gPlayers[i];
        if (kind == p->character) {
            gWorldState.players[i].placed = 0;
            gWorldState.players[i].room = b;
            gWorldState.players[i].point = c;
            if (me == p->kind) {
                gScript.unkE0 = 1;
            }
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_f2.c. */
/* Room script op 0x173: gives Cindy's player args[1] herbs of kind args[0] (green, blue or red: item ids 300 to 302)
   for her herb case. Only when she carries the herb case (item 413) and holds fewer than 3 of that herb; she never
   ends with more than 3. Returns 0 (the script goes on). You see the herbs in Cindy's herb case.
   Name: worked out from what it does.
   How the games differ: File 2 has its own copy (Scr_GiveCindyExtraItems).
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_GiveCindyExtraItems(u32 *args) {
    s32 n = 0;
    u8 has = 0;
    s32 count = args[1];
    s32 who = -1;
    u16 id = args[0];
    DrawObjFull *p;
    s32 i;
    s32 k;
    ItemSlot *e;
    u16 it;
    u8 slot;

    if (count == 0) {
        return 0;
    }
    if (!(id >= 0x12C && id <= 0x12E)) {
        return 0;
    }
    /* Find Cindy; look for her herb case and count the herbs of this kind she has. */
    for (p = gPlayers, i = 0; i < *(s32 *)&gCharacterCount; i++, p++) {
        if (p->active != 0 && p->character == CHARACTER_CINDY) {
            who = i;
            for (k = 0; k < 32; k++) {
                if ((slot = p->extraItems[k]) != 0) {
                    it = gRoomItems[slot].itemId;
                    if (it == 0x19D) {
                        has = 1;
                    } else if (id == it) {
                        n++;
                    }
                }
            }
            break;
        }
    }
    if (who < 0 || has == 0 || n >= 3) {
        return 0;
    }
    /* Give only as many as bring her to 3. match: (kept this way to rebuild the original exactly) written as one
       "a ? b : c" choice, so the compiler orders the steps as the original does. */
    count = count + n > 3 ? 3 - n : count;
    /* Make each herb and add it to her extra items. */
    for (k = 0; k < count; k++) {
        e = ItemSlot_NewOwned(who, id, 1);
        if (e == NULL) {
            return 0;
        }
        Char_AddExtraItem(p, e->index);
    }
    return 0;
}

/* Room script op 0x85: adds a person to room args[0]: it puts the pair of numbers args[1], args[2] (the first is a
   person's model number) in the first empty one of the room's four NPC places (an empty place holds 0xFFFF twice).
   Nothing happens when all four are used. Returns 0 (the script goes on). You may later meet that person there.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_AddRoomPair(u32 *args) {
    s32 room = SCR_NEXT(args, 0);
    s32 i;
    u16 a = SCR_NEXT(args, 1);
    u16 b = SCR_NEXT(args, 2);

    for (i = 0; i < 4; i++) {
        if (D_0048A010[room][i].a == 0xFFFF && D_0048A010[room][i].b == 0xFFFF) {
            D_0048A010[room][i].a = a;
            D_0048A010[room][i].b = b;
            break;
        }
    }
    return 0;
}

/* Room script op 0x6B: sets one byte of the game's state to 1. Nothing in the C read so far reads that byte, so what
   the player sees is not known yet. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_raise_global_request_4bae30(u32 *args) {
    gGame.unk60 = 1;
    return 0;
}

/* Room script op 0x82: hands the person with id args[0] to a function that is not turned into C yet (func_00652820),
   so what the person does is not known yet. Ids of 200 and up name one of the room's own people, turned into its
   model id. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_NpcAction(u32 *args) {
    u32 id = args[0];

    if (id >= 200) {
        id = gRoomNpcIds[id] + 200;
    }
    func_00652820(id);
    return 0;
}

/* Room script op 0x89: sets where person args[0] (200 and up: one of the room's own) will appear: the point args[2],
   args[3], args[4] (game units), for a record of theirs not yet placed. args[1] and args[5] are two more numbers the
   placing takes (what they hold is not known yet). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_SetNpcPosition(u32 *args) {
    s32 id = *(u16 *)args;
    f32 pos[3];
    s32 a;

    if (id >= 200) {
        id = (u16)(gRoomNpcIds[id] + 200);
    }
    a = args[1];
    pos[0] = (s32)args[2];
    pos[1] = (s32)args[3];
    pos[2] = (s32)args[4];
    Npc_SetUnplacedPosition(id, a, pos, args[5]);
    return 0;
}

/* Room script op 0x8A: finds the first record of person args[0] (200 and up: one of the room's own) that is not
   placed yet and hands it args[1] and the setting 0x40000000. caprado's notes (a fan's notes on the scripts) say op
   0x8B brings a person into play; what each setting changes is not known yet. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_NpcFindA(u16 *args) {
    s32 id = args[0];

    if (id >= 200) {
        id = (u16)(gRoomNpcIds[id] + 200);
    }
    Npc_FindRecord(id, *(s32 *)((s32)args + 4), 0x40000000);
    return 0;
}

/* Room script op 0x8B: as op 0x8A, with -1 in place of args[1] (fans' notes: no set place) and the setting
   0x40000008. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_NpcFindB(u32 *args) {
    s32 id = *(u16 *)args;

    if (id >= 200) {
        id = (u16)(gRoomNpcIds[id] + 200);
    }
    Npc_FindRecord(id, -1, 0x40000008);
    return 0;
}

/* Room script op 0x8C: as op 0x8B, with the setting 0x10 plus 0x80000000 when args[1] is not 0, or plus 0x40000000
   when it is 0. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_NpcFindC(u32 *args) {
    s32 id = *(u16 *)args;

    if (id >= 200) {
        id = (u16)(gRoomNpcIds[id] + 200);
    }
    Npc_FindRecord(id, -1, (args[1] != 0 ? 0x80000000 : 0x40000000) | 0x10);
    return 0;
}

/* Room script op 0x83: stores args[1] in place args[0] of a table of bytes in the world state (File 2's notes: the
   table that follows the room variants). What reads it is not known yet. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_store_indexed_byte_4b9da0(u32 *args) {
    D_0048AF30[args[0]] = args[1];
    return 0;
}

/* Room script op 0x110: sets script variable args[0] (a number the script keeps for itself) to args[1]; a number past
   the last variable is ignored. Returns 0 (the script goes on).
   Name: worked out from what it does.
   How the games differ: File 1 has 4 variables (0 to 3), File 2 has 8 (0 to 7).
   Games: Both games.
   Versions: Japanese. */
s32 Scr_SetVar(u32 *args) {
    s32 i = args[0];

    if ((u32)i > VER(3, 7)) {
        return 0;
    }
    (&gScript.unkC8)[i] = args[1];
    return 0;
}

/* Room script op 0x114: sets every script variable to 0. Returns 0 (the script goes on).
   Name: worked out from what it does.
   How the games differ: File 1 clears 4, File 2 clears 8.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_ClearVars(u32 *args) {
    s32 i;

    for (i = VER(3, 7); i >= 0; i--) {
        (&gScript.unkC8)[i] = 0;
    }
    return 0;
}

/* Room script op 0x120: starts timer args[0]: it switches on that timer's "running" flag
   (set_or_clear_auxiliary_spk_bit, a name from a fan's list that does not fit). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_TimerOn(u32 *args) {
    set_or_clear_auxiliary_spk_bit(args[0], 1);
    return 0;
}

/* Room script op 0x121: stops timer args[0]: it switches that timer's "running" flag off. Returns 0 (the script goes
   on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_TimerOff(u32 *args) {
    set_or_clear_auxiliary_spk_bit(args[0], 0);
    return 0;
}

/* Room script op 0x122: picks which row of the room script's speech table is in use (args[0]). When that changes the
   row, the world state's "speech played" mark becomes 0xFF, so the speech of the new row plays from the start.
   Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_change_global_byte(u32 *args) {
    if (D_0048AEA4.unk1 != args[0]) {
        D_0048AEA4.unk1 = args[0];
        D_0048AEA4.unk0 = 0xFF;
    }
    return 0;
}

/* Room script op 0x4A: for every door zone (an invisible area of the room, kind 0 or 2) with id args[0], switches on
   one of its marks and stores in it one number made of two: args[1] in the top 4 bits and args[2] in the low 12 bits
   (args[1] times 4096 plus args[2]). What the door does with that number is not known yet. Returns 0 (the script
   goes on).
   Name: worked out from what it does.
   How the games differ: the two games keep the number at different places in the zone's record.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_SetZoneFlags(u32 *args) {
    Zone *z;
    s32 id = SCR_NEXT(args, 0);
    s32 a = SCR_NEXT(args, 1);
    s32 b = SCR_NEXT(args, 2);

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (z = gZoneList; z != NULL; z = z->next) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                z->unk73 = 1;
#ifdef VERSION_F2
                FIELD(z, u16, 0x6A) = (a << 12) | b;
#else
                *(u16 *)&z->unk74 = (a << 12) | b;
#endif
            }
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                z->unk72 = 1;
#ifdef VERSION_F2
                FIELD(z, u16, 0x6A) = (a << 12) | b;
#else
                *(u16 *)&z->unk74 = (a << 12) | b;
#endif
            }
        }
    }
    return 0;
}

/* Room script op 0x5F: sets the lock value of every door zone (kind 0 or 2) with id args[0] to args[1]. Which values
   lock and which unlock is not known yet. Returns 0 (the script goes on). You find the door locked or open.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_SetDoorLock(u32 *args) {
    Zone *z;
    s32 id = args[0];
    u16 v = args[1];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                z->unk5A[7] = v;
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                z->unk5A[7] = v;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Room script op 0xB5: sets the direction value of every door zone of kind 0 with id args[0] to args[1] and puts its
   switch (the moving door) in place (Switch_StartFromZone); door zones of kind 2 get the value too, and put their
   switch in place only when they have one. You see the door already standing in the position the value picks, with
   no movement. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_SetZoneSwitchValue(u32 *args) {
    Zone *z;
    s32 id;
    u8 v;

    id = args[0];
    v = *(u8 *)&args[1];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                z->unk71 = v;
                Switch_StartFromZone(*(u8 *)&z->u.id);
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                z->unk71 = v;
                if (*(s32 *)&z->unk50 != 0) {
                    Switch_StartFromZone(*(u8 *)&z->u.id);
                }
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_14_f2.c. */
/* Room script op 0x135: puts a file (one of the documents you can find and read) in a spot you can check: it
   switches on the kind 5 zone with id args[0] and gives it one of args[1] to args[4], picked at random through a
   fixed table by difficulty. Nothing happens when this player does not control their own character, when 8 files are
   already found, or when the pick is -1, is a file already found, or is meant for another character (the number's
   top 16 bits name the character; 8 is anyone). Returns 0 (the script goes on). You may find that file there.
   Name: worked out from what it does.
   How the games differ: File 2 has its own copy in scripts_14_f2.c.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_ArmZoneRandom(u32 *args) {
    Zone *z;
    s32 id = args[0];
    s32 c[4];
    s32 *e;
    s32 i;
    u32 k;

    c[0] = args[1];
    c[1] = args[2];
    c[2] = args[3];
    c[3] = args[4];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    /* Only the game that controls our character arms it. */
    if (is_locally_controlled_actor(&gPlayers[gGame.playerNo]) == 0) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id != id) {
                z = z->next;
            } else {
                if (D_0048AEA9[0] >= 8) {
                    return 0;
                }
                /* Pick one of the four by the difficulty and a random number (0 to 3). */
                e = &c[D_006E3860[gGameDifficulty[0]][random_number(2) & 3]];
                if (*e == -1) {
                    return 0;
                }
                for (i = 0; i < D_0048AEA9[0]; i++) {
                    if (gWorldState.files[i] == *(u16 *)e) {
                        return 0;
                    }
                }
                /* The top half names the character it is for; 8 is anyone. */
                k = (*e & 0xFFFF0000) >> 16;
                if (k != 8 && k != gPlayers[gGame.playerNo].character) {
                    return 0;
                }
                Zone_ResetKind5(z);
                z->on = 1;
                z->unk32--;
                z->unk52 = *(u16 *)e | 0x4000;
                return 0;
            }
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Room script op 0x131: resets and switches on every spot you can check (kind 5 zone) with id args[0], gives it three
   numbers (args[1] to args[3]), and starts an effect there that repeats (a task the game runs each frame). Which
   effect the numbers pick is not known yet. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_ArmZoneEffect(u32 *args) {
    Zone *z;
    s32 id;
    u16 b;
    u16 a;
    u16 c;

    id = args[0];
    a = args[1];
    b = args[2];
    c = args[3];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                Zone_ResetKind5(z);
                z->on = 1;
                z->unk32--;
                z->unk50 = a;
                z->unk52 = b;
                z->unk54 = c;
                create_periodic_effect_task(z);
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Room script op 0x136: resets and switches on every spot you can check (kind 5 zone) with id args[0], gives it the
   number args[1] (what checking it then gives; not known yet), and switches on one more of its marks (what that mark
   does is not known yet). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_ArmZoneA(u32 *args) {
    Zone *z;
    s32 id;
    u16 v;

    id = args[0];
    v = args[1];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                Zone_ResetKind5(z);
                z->on = 1;
                z->unk50 = v;
                ((u8 *)&z->unk6C)[2] = 1;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Room script op 0x55: resets and switches on every kind 5 zone (a spot the player can check) with id args[0], with
   two numbers for what checking it does (args[1] and args[2]), and clears what it held before. Returns 0 (the script
   goes on). You can now check that spot.
   Name: worked out from what it does.
   How the games differ: the two games keep args[2] at different places in the zone's record.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_SetExamine(u32 *args) {
    Zone *z;
    s32 id;
    u16 v;
    s16 w;

    id = SCR_NEXT(args, 0);
    v = SCR_NEXT(args, 1);
    w = SCR_NEXT(args, 2);
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                Zone_ResetKind5(z);
                z->on = 1;
                z->unk50 = v;
#ifdef VERSION_F2
                FIELD(z, s16, 0x68) = w;
                z->unk6A = 0;
#else
                z->unk6A = w;
                *(s16 *)&z->unk6C = 0;
#endif
                z->unk74 = -1;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Room script op 0x130: resets and switches on every spot you can check (kind 5 zone) with id args[0], gives it the
   number args[1], and also puts args[1] in one of the zone's 8 places (place args[2]), marking that place used. What
   the 8 places hold for the player is not known yet. Returns 0 (the script goes on).
   Name: worked out from what it does.
   How the games differ: the two games keep the places at different places in the zone's record.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_ArmZoneSlot(u32 *args) {
    Zone *z;
    s32 id;
    u16 v;
    s32 slot;

    id = SCR_NEXT(args, 0);
    v = SCR_NEXT(args, 1);
    slot = SCR_NEXT(args, 2);
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                Zone_ResetKind5(z);
                slot &= 7;
                z->on = 1;
                z->unk50 = v;
#ifdef VERSION_F2
                FIELD(z, u8, 0x6D) |= 1 << slot;
                *(u16 *)((u8 *)z + slot * 2 + 0x58) = v;
#else
                z->unk59 |= 1 << slot;
                z->unk5A[slot] = v;
#endif
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Room script op 0x88: places the person of model args[0] (200 and up: one of the room's own) at the point args[1],
   args[2], args[3] (game units). Returns 0 (the script goes on). You see the person standing there.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_PlaceNpc(u32 *args) {
    u32 id = args[0];

    if (id >= 200) {
        id = gRoomNpcIds[id] + 200;
    }
    Npc_PlaceModel(id, args[1], args[2], args[3]);
    return 0;
}

#ifdef VERSION_F2
#endif
/* Room script op 0x164: in File 1, switches enemy group args[0] on: it sets the group's mark in the world state's
   list of switched-on enemy groups (gWorldState.setFlags, which this code also calls gEnemyGroupsGone: the same
   place). When the room's enemies are made, a set whose group mark is clear is left out (gamework.c), so after this
   op the group's enemies can appear. In File 2 it sets mark args[0] of a different list (gExtendedFlags); File 2's
   switch-on is Script_SetBit (scripts_f2.c). Returns 0 (the script goes on).
   Name: worked out from what it does. The name says "gone", but in File 1 the code switches the group on.
   How the games differ: File 2 sets the mark in gExtendedFlags, File 1 in gEnemyGroupsGone (the switched-on list).
   Games: Both games.
   Versions: Japanese. */
s32 Scr_SetEnemyGroupGone(u32 *args) {
    u32 n = args[0];

#ifdef VERSION_F2
    gExtendedFlags[n >> 5] |= 1 << (n & 0x1F);
#else
    gEnemyGroupsGone[n >> 5] |= 1 << (n & 0x1F);
#endif
    return 0;
}

/* Room script op 0x166: hands its three numbers to set_first_matching_record2e_and_emit, a function not turned into C
   yet: from its fan-given name, it changes the first matching record and sends a message about it. What
   the player sees is not known yet. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_three_byte_adapter_5a8f40(u32 *args) {
    set_first_matching_record2e_and_emit(args[0], args[1], args[2]);
    return 0;
}

/* Room script op 0x151, an if: passes when every player still in the game is in room args[0] (args[1] 1), or none of
   them is (args[1] 0). Fails when no player is left in the game. When the test fails it skips to the matching else or
   endif and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_IfAllPlayersInRoom(u32 *args) {
    s32 n = 0;
    u16 room = args[0];
    s32 v = args[1];
    s32 i;
    DrawObjFull *p;

    gScript.ifDepth[CUR]++;
    if (v != 0) {
        for (i = 0; i < *(s32 *)&gCharacterCount; i++) {
            p = &gPlayers[i];
            if (Char_IsOutOfGame(p, 0) == 0) {
                if (room != p->room) {
                    Script_SkipFalseIf();
                    return 2;
                }
                n++;
            }
        }
    } else {
        for (i = 0; i < *(s32 *)&gCharacterCount; i++) {
            p = &gPlayers[i];
            if (Char_IsOutOfGame(p, 0) == 0) {
                if (room == p->room) {
                    Script_SkipFalseIf();
                    return 2;
                }
                n++;
            }
        }
    }
    /* Nobody left in the game: fail. */
    if (n == 0) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Room script op 0x158, an if: passes when we are the room's first owner (the player whose game runs this room, so
   only one game runs its events) and args[0] is not 0, or we are not and args[0] is 0. When the test fails it skips
   to the
   matching else or endif and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_IfRoomOwner(u32 *args) {
    s32 v = args[0];

    gScript.ifDepth[CUR]++;
    if (v != 0) {
        if (gGame.playerNo != get_first_room_owner(gOptions.room)) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (gGame.playerNo == get_first_room_owner(gOptions.room)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0x180, an if: passes when the game is offline (args[0] 0) or online (args[0] 1). When the test fails
   it skips to the matching else or endif and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_IfOffline(u32 *args) {
    s32 r;

    gScript.ifDepth[CUR]++;
    r = 2;
    switch (args[0]) {
    case 0:
        if (is_session_offline() == 1) {
            r = 0;
        }
        break;
    case 1:
        if (is_session_offline() == 0) {
            r = 0;
        }
        break;
    }
    if (r != 0) {
        Script_SkipFalseIf();
    }
    return r;
}

/* Room script op 0x190: calls an empty function of the main program (func_001B2C70), which does nothing in this
   release. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_file1_return_only(u32 *args) {
    func_001B2C70();
    return 0;
}

/* Room script op 0x191: calls a second empty function of the main program (func_001B2C80), which does nothing in this
   release either. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_call_1b3c40(u32 *args) {
    func_001B2C80();
    return 0;
}

/* Room script op 0xA2: switches every mark of the script's global mask back on (the mask is a row of on/off marks
   that ops 0xA0 and 0xA1 change one at a time; the scene's drawing tests it each frame, and lights.c resets it the
   same way on some frames). What each mark shows or hides is not known yet. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_set_global_mask_all(u32 *args) {
    gScriptGlobalMask[0] = -1;
    return 0;
}

/* Room script op 0x70: starts music track args[0]. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_PlayMusic(u32 *args) {
    request_stream_or_prior_transition(0, args[0], 0);
    return 0;
}

/* Room script op 0xB1: hides the room part (a piece of the room's scenery) of model args[0]: it switches on that
   part's "hidden" mark (0x80). Returns 0 (the script goes on). You see that piece of the room vanish.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_HideRoomPart(u32 *args) {
    D_00470090[0x8A0 + resolve_resource_byte_id_table32(*(u8 *)args)] |= 0x80;
    return 0;
}

/* Draws one digit of the on-screen countdown: picture pic (a digit or sign, from a fixed table of picture places) at
   column col (its x from a fixed table of columns), 24 pixels from the top, full white. The countdown's drawing
   (ScriptOp_DrawTickTimer) calls it for each digit, every frame the countdown shows.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Hud_DrawTimerDigit(s8 col, s8 pic) {
    PicRects t;
    SpriteQuad q;

    t = D_006E3610;
    q.x = D_006E35F0[col];
    q.y = 0x18;
    q.w = t.r[pic].w;
    q.h = t.r[pic].h;
    q.color = -1;
    q.u0 = t.r[pic].u;
    q.v0 = t.r[pic].v;
    q.u1 = q.u0 + q.w;
    q.v1 = q.v0 + q.h;
    Sprite2D_DrawTexRectScreen(&q);
}

/* Room script op 0xC2, an if: passes when room object args[0] (a moving piece of the room, such as a door or a lift;
   a fixed table turns the script's number into the object) exists, is in state args[1] and is not moving. Which
   states an object has (shut, open, ...) is not known yet. When the test fails it skips to the matching else or endif
   and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_condition_mapped_resource_type(u32 *args) {
    s32 i = (s8)args[0];
    s8 a = args[1];
    s8 k;

    gScript.ifDepth[CUR]++;
    k = D_003967B0[i][3];
    if (k < 0) {
        Script_SkipFalseIf();
        return 2;
    }
    if (a != gRoomObjects[k].state || (gRoomObjects[k].flags & 2)) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Room script op 0x56: resets every spot you can check (kind 5 zone) with id args[0], switching it off: checking it
   gives nothing any more. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_ResetExamine(u32 *args) {
    s32 id = args[0];
    Zone *z;

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                Zone_ResetKind5(z);
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Room script op 0x6A: sets each of the four players' "placed" mark to 0xFF. That mark is 0 while a player waits to
   be put on a start point (the spot where a player appears in a room) and 1 once put there; the room start moves only
   players at 0, so after this op nobody is moved to a start point. Returns 0 (the script goes on).
   How the games differ: File 2's copy (func_0066E940) changes only players whose mark is not 0, so a player still
   waiting for a start point keeps waiting.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_ClearSceneSlots(u32 *args) {
    u32 i;

    for (i = 0; i < 4; i++) {
        gWorldState.players[i].placed = 0xFF;
    }
    return 0;
}
