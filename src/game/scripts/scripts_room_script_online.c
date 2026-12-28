/* BOTH GAMES | game > scripts > scripts_room_script_online.c */
/* GAME.BIN: the room script run once for each character. Thread 1 runs once for every one of the first three
   characters in play, as that character (so its own instructions act for each), and what each run did to the event
   flags is merged; the op table gScriptOpHandlersPerPlayer says which instructions to skip for someone else. The ops
   here keep two sets of 512 story flags for each of the three characters (the world state's flag banks 0 to 2 are
   the first set of each, banks 3 to 5 the second set; a run "as the room itself" reads the first character's and
   writes all three), and arm and disarm zones for the room each runs in. Offline, these runs stand in for the other
   players' machines: your computer-run partners get their own room script runs.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "script_args.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "enums/script_op.h"
#include "object.h"
#include "zone.h"
#include "sgl.h"
#include "gamedecl.h"
#include "game_flow_flags_and_messages_decls.h"
#include "game_scripts_decls.h"
#include "game_setup.h"
#include "room_model_turn.h"
#include "world_state.h"

typedef s32 (*ScriptOp)(u32 *args);

typedef struct {
    ScriptOp fn;
    u8 notOthers;       /* 0x04: skipped while running as another player */
    u8 notGuests;       /* 0x05: skipped for players 2 and up */
    u8 notMine;         /* 0x06: skipped while running as ourselves (gScriptOwner 2) */
    u8 unk7;
} NetOp;

/* (SINGLE.BIN) per room: its script's routine table */
typedef struct {
    u32 **tbl;
    u8 unk4[0xA4 - 4];
} RoomScriptRef;

extern NetOp gScriptOpHandlersPerPlayer[];
extern s32 gScriptRoom;          /* their id */
extern s32 gScriptOwner;          /* 0: the room or a character in it, 1: a player elsewhere, 2: ourselves */
extern u32 gEventFlags[0x10];
extern u32 gGlobalFlags[0x10];

extern u32 D_0048ACD0[0x10];
extern RoomScriptRef D_0084E344[];

void *memcpy(void *dst, const void *src, u32 n);
void Script_RunForAllPlayers(s32 t);
s32 query_second_context_selected_script(u32 n);
void Partner_SetGoal(DrawObjFull *obj, u16 v);    /* SINGLE.BIN */
s32 script_op_1ab_deactivate_selected_single(u32 *args);
Zone * Zone_FindDoorSub(u8 id, u8 sub);

/* Answers 1 when a script thread has no frames left to wait (wait is 0). Used only by
   interpret_context_filtered_room_script.
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the original builds the
   "nothing left to wait" test as a value before branching on it.
   Games: Both games.
   Versions: Japanese. */
static inline s32 WaitIsOver(s32 wait) {
    return !(wait != 0);
}

/* Runs room script thread t (a thread: one of the script's parts that run side by side) until it waits or ends this
   frame. Before each instruction it looks up the op in gScriptOpHandlersPerPlayer and skips it when it is not for
   the player the script runs as: not for players 2 and up, not for another player (gScriptOwner 1), or not for
   ourselves (gScriptOwner 2). A skipped if counts as failed. The loop-back op (0x0A) and the next-routine op end
   the thread's turn for this frame. Nothing runs while gOptions.unk28 is 0 (the room script is not set up). Each op
   is a command of the room script; its function comes from that table.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void interpret_context_filtered_room_script(s32 t) {
    u32 insn;
    s32 r;
    s32 skip;
    NetOp *e;
    u32 *pc;
    u32 **next;
    s32 *wait;

    gScript.cur = t;
    if (gOptions.unk28 == 0) {
        return;
    }
    gScript.ifDepth[(u8)t] = 0;
    next = &gScript.pc[(u8)t];
    wait = &gScript.wait[(u8)t];
    for (;;) {
        pc = *next;
        insn = *pc;
        if (!WaitIsOver(*wait)) {
            gScript.wait[(u8)t]--;
            return;
        }
        e = &gScriptOpHandlersPerPlayer[SCRIPT_OPCODE(insn)];
        r = 0;
        skip = 0;
        if (e->notGuests != 0 && gScriptPlayerNo > 1) {
            skip = 1;
        } else if (gScriptOwner == 1 && e->notOthers != 0) {
            skip = 1;
        } else if (gScriptOwner == 2 && e->notMine != 0) {
            skip = 1;
        } else {
            r = e->fn(pc + 1);
        }
        if (skip != 0 && Script_IsIfInstruction(insn) != 0) {
            gScript.ifDepth[(u8)gScript.cur]++;
            Script_SkipFalseIf();
            r = 2;
        }
        if (r == 2) {
            insn = **next;
        } else {
            if (SCRIPT_OPCODE(insn) == SCR_OP_LOOP_BACK_AND_YIELD) {
                return;
            }
            if (SCRIPT_OPCODE(insn) == SCR_OP_NEXT_ROUTINE_AND_YIELD) {
                return;
            }
        }
        if (r == 0) {
            *next += SCRIPT_LEN(insn);
        }
    }
}

/* Runs room script thread t (Script_RunThread calls it). Thread 1 runs once for each of the first three characters
   in play, as that character: from its room, and with the event and game-wide flags as they were before the first run.
   Afterwards the flags that any of the runs set or cleared are merged into one result. Threads 4, 5 and the others run
   once, for the room. Offline this is how your computer-run partners' scripts run too (Script_RunThread calls it every
   frame offline).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Script_RunForAllPlayers(s32 t) {
    s32 p;
    s32 i;
    s32 q;
    s32 k;
    DrawObjFull *o;

    switch ((u8)t) {
    /* match: t is set to itself so that cases 4 and 5 keep a test of their own; without it, 2 instructions fewer. As
       one switch with the run in its cases, the three tests come in another order (4 differ). */
    case 4:
        t = (s32)t;
        goto one;
    case 5:
        t = (s32)t;
        goto one;
    case 1:
        goto all;
    }
one:
    gScriptOwner = 0;
    gScriptRoom = 0;
    gScriptPlayerNo = 0;
    interpret_context_filtered_room_script(t);
    return;
all:
    /* gEventFlags and gGlobalFlags are flag banks 6 and 7 of the world state. */
    memcpy(gScriptRunFlags.event, gEventFlags, sizeof(gScriptRunFlags.event));
    memcpy(gScriptRunFlags.global, gGlobalFlags, sizeof(gScriptRunFlags.global));
    for (p = 0; p < 3; p++) {
        gGame.playerNo = p;
        o = &gPlayers[p];
        if (o->active == 0) {
            continue;
        }
        if (o->room == gOptions.room) {
            gScriptOwner = 0;
        } else {
            gScriptOwner = 1;
        }
        gScriptRoom = o->room;
        gScriptPlayerNo = o->kind + 1;
        memcpy(gEventFlags, gScriptRunFlags.event, sizeof(gScriptRunFlags.event));
        memcpy(gGlobalFlags, gScriptRunFlags.global, sizeof(gScriptRunFlags.global));
        interpret_context_filtered_room_script(gPlayerScriptThreads[o->kind][0]);
        for (i = 0; i < 16; i++) {
            gScriptRunSet[p].event[i] = gWorldState.flagBanks[6][i] & ~gScriptRunFlags.event[i];
            gScriptRunSet[p].global[i] = gWorldState.flagBanks[7][i] & ~gScriptRunFlags.global[i];
            gScriptRunCleared[p].event[i] = gScriptRunFlags.event[i] & ~gWorldState.flagBanks[6][i];
            gScriptRunCleared[p].global[i] = gScriptRunFlags.global[i] & ~gWorldState.flagBanks[7][i];
        }
    }
    for (p = 0; p < 3; p++) {
        for (i = 0; i < 16; i++) {
            gScriptRunFlags.event[i] |= gScriptRunSet[p].event[i];
            gScriptRunFlags.global[i] |= gScriptRunSet[p].global[i];
            gScriptRunFlags.event[i] &= ~gScriptRunCleared[p].event[i];
            gScriptRunFlags.global[i] &= ~gScriptRunCleared[p].global[i];
        }
    }
    memcpy(gEventFlags, gScriptRunFlags.event, sizeof(gScriptRunFlags.event));
    memcpy(gGlobalFlags, gScriptRunFlags.global, sizeof(gScriptRunFlags.global));
    gGame.playerNo = 0;
}

/* Answers whether story flag n of the first set is on for the character the script is running as (gScriptPlayerNo;
   0 the room itself): for the room, the first character's (gWorldState.flags, bank 0); otherwise that character's
   own bank (0 to 2, D_0048ABD0 by character number).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
static s32 query_first_context_selected_script_flag(u32 n) {
    s32 p = gScriptPlayerNo;

    if (p == 0) {
        return (1 << (n & 0x1F)) & gWorldState.flags[n >> 5];
    }
    return (1 << (n & 0x1F)) & D_0048ABD0[p][n >> 5];
}

/* Room script op 0xE3, an if: passes when story flag args[0] of the first set (see the file top) of the player the
   script is running as
   (gScriptPlayerNo; 0 the room itself) is on (args[1] 1) or off (args[1] 0). When the test fails it skips to the
   matching else or endif and answers 2; when it passes it answers 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_e3_condition_first_context(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (query_first_context_selected_script_flag(n) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (query_first_context_selected_script_flag(n) != 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0xED, an if: with args[1] 1 it passes when story flag args[0] of the first set is on and the same
   flag of the second set (see the file top) off, for the player the script is running as (gScriptPlayerNo; 0 the
   room itself); with args[1] 0 it passes when that is not so. When the test fails it skips to the matching else or
   endif and answers 2; when it passes it answers 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_ed_condition_first_flag(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (query_first_context_selected_script_flag(n) != 0) {
            if (query_second_context_selected_script(n) != 0) {
                Script_SkipFalseIf();
                return 2;
            }
        } else {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (query_first_context_selected_script_flag(n) != 0 && query_second_context_selected_script(n) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0xEF, an if: passes when story flag args[0] of the second set (see the file top) of the player the
   script is running as
   (gScriptPlayerNo; 0 the room itself) is on (args[1] 1) or off (args[1] 0). When the test fails it skips to the
   matching else or endif and answers 2; when it passes it answers 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_ef_condition_second_context(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (query_second_context_selected_script(n) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (query_second_context_selected_script(n) != 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Answers whether story flag n of the second set is on for the character the script is running as (gScriptPlayerNo;
   0 the room itself): for the room, the first character's (bank 3); otherwise that character's own bank (3 to 5,
   D_0048AC90 by character number).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 query_second_context_selected_script(u32 n) {
    s32 p = gScriptPlayerNo;
    u32 *w;

    if (p == 0) {
        w = &D_0048ACD0[n >> 5];
        return *w & (1 << (n & 0x1F));
    }
    w = &D_0048AC90[p][n >> 5];
    return *w & (1 << (n & 0x1F));
}

/* Turns story flag n of the first set on for the character the script is running as (gScriptPlayerNo; 0 the room
   itself). For the room it sets it for all three characters (banks 0, 1 and 2; D_0048AC50 is bank 1), so the room's
   event counts for everyone.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_first_script_flag_in_selected(u32 n) {
    s32 p = gScriptPlayerNo;

    if (p == 0) {
        gWorldState.flags[n >> 5] |= 1 << (n & 0x1F);
        D_0048AC50[n >> 5] |= 1 << (n & 0x1F);
        gWorldState.flagBanks[2][n >> 5] |= 1 << (n & 0x1F);
    } else {
        D_0048ABD0[p][n >> 5] |= 1 << (n & 0x1F);
    }
}

/* Turns story flag n of the second set on, as set_first_script_flag_in_selected does for the first: for the room in
   all three characters' banks (3, 4 and 5; D_0048AD10 and D_0048AD50 are banks 4 and 5).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_second_script_flag_in_selected(u32 n) {
    s32 p = gScriptPlayerNo;

    if (p == 0) {
        gWorldState.flagBanks[3][n >> 5] |= 1 << (n & 0x1F);
        D_0048AD10[n >> 5] |= 1 << (n & 0x1F);
        D_0048AD50[n >> 5] |= 1 << (n & 0x1F);
    } else {
        D_0048AC90[p][n >> 5] |= 1 << (n & 0x1F);
    }
}

/* Turns story flag n of the first set off (for the room, in all three characters' banks), the opposite of
   set_first_script_flag_in_selected.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void clear_first_script_flag_in_selected(u32 n) {
    s32 p = gScriptPlayerNo;
    u32 mask;

    if (p == 0) {
        mask = ~(1 << (n & 0x1F));
        gWorldState.flags[n >> 5] &= mask;
        D_0048AC50[n >> 5] &= mask;
        gWorldState.flagBanks[2][n >> 5] &= mask;
    } else {
        D_0048ABD0[p][n >> 5] &= ~(1 << (n & 0x1F));
    }
}

/* Turns story flag n of the second set off (for the room, in all three characters' banks), the opposite of
   set_second_script_flag_in_selected.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void clear_second_script_flag_in_selected(u32 n) {
    s32 p = gScriptPlayerNo;
    u32 mask;

    if (p == 0) {
        mask = ~(1 << (n & 0x1F));
        gWorldState.flagBanks[3][n >> 5] &= mask;
        D_0048AD10[n >> 5] &= mask;
        D_0048AD50[n >> 5] &= mask;
    } else {
        D_0048AC90[p][n >> 5] &= ~(1 << (n & 0x1F));
    }
}
#ifdef VERSION_F2_PAL
/* script_op_route_global: room script command, route global.
   The PAL build reads the list into locals through a stepping copy of its pointer.
   Games: File 2 only.
   Versions: The PAL release only. */
s32 script_op_route_global(u32 *args) {
    u32 *q = args;
    u32 a0 = *q++;
    u32 a1 = *q++;
    u8 a2 = *q++;

    s32 kind = a0;
    s32 n = a1;
    s32 on = a2;

    switch (kind) {
    case 0:
        EvFlag_PutAsOurs(n, on);
        break;
    case 1:
        if ((u8)on == 0) {
            clear_first_script_flag_in_selected(n);
        } else {
            set_first_script_flag_in_selected(n);
        }
        break;
    case 2:
        EvFlag_PutAsScenario(n, on);
        break;
    }
    return 0;
}
#else

/* Room script op 0x0B in the per-player run: turns flag args[1] on (args[2] 1) or off (0). args[0] picks which: 0
   our event flag (EvFlag_PutAsOurs), 1 the story flag of the first set (see the file top) of the player the script
   runs as, 2 a scenario flag
   (EvFlag_PutAsScenario). Answers 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
s32 script_op_route_global(u32 *args) {
    s32 kind = args[0];
    s32 n = args[1];
    s32 on = (u8)args[2];

    switch (kind) {
    case 0:
        EvFlag_PutAsOurs(n, on);
        break;
    case 1:
        if ((u8)on == 0) {
            clear_first_script_flag_in_selected(n);
        } else {
            set_first_script_flag_in_selected(n);
        }
        break;
    case 2:
        EvFlag_PutAsScenario(n, on);
        break;
    }
    return 0;
}
#endif
#ifdef VERSION_F2_PAL
/* script_op_route_second_context: room script command, route second context.
   The PAL build reads the list into locals through a stepping copy of its pointer.
   Games: File 2 only.
   Versions: The PAL release only. */
s32 script_op_route_second_context(u32 *args) {
    u32 *q = args;
    u32 a0 = *q++;
    u32 a1 = *q++;
    u32 a2 = *q++;

    s32 shared = a0;
    u32 n = a1;
    s32 on = a2;

    if (shared == 0) {
        if (on == 0) {
            gGlobalFlags[n >> 5] &= ~(1 << (n & 0x1F));
        } else {
            gGlobalFlags[n >> 5] |= 1 << (n & 0x1F);
        }
    } else if (on == 0) {
        clear_second_script_flag_in_selected(n);
    } else {
        set_second_script_flag_in_selected(n);
    }
    return 0;
}
#else

/* Room script op 0x0C in the per-player run: turns flag args[1] on (args[2] not 0) or off. args[0] 0: the game-wide
   flags (gGlobalFlags); otherwise the story flag of the second set (see the file top) of the player the script runs
   as. Answers 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
s32 script_op_route_second_context(u32 *args) {
    s32 shared = args[0];
    u32 n = args[1];
    s32 on = args[2];

    if (shared == 0) {
        if (on == 0) {
            gGlobalFlags[n >> 5] &= ~(1 << (n & 0x1F));
        } else {
            gGlobalFlags[n >> 5] |= 1 << (n & 0x1F);
        }
    } else if (on == 0) {
        clear_second_script_flag_in_selected(n);
    } else {
        set_second_script_flag_in_selected(n);
    }
    return 0;
}
#endif

/* Room script op 0x1A1: gives a partner (a computer-run player) the behaviour profile args[2] (Partner_SetProfile):
   the partner in player slot args[1] (args[0] 0), or every partner playing character args[1] (any other args[0]).
   Answers 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_1a1_set_single_actor_weight(u32 *args) {
    s32 who = args[1];
    s32 mode = args[2];
    DrawObjFull *p;
    u32 i;

    if (args[0] == 0) {
        p = &gPlayers[who];
        if (p->active != 0 && p->isNpc != 0) {
            Partner_SetProfile(p, mode);
        }
    } else {
        for (p = gPlayers, i = 0; i < gCharacterCount; i++, p++) {
            if (p->active != 0 && p->isNpc != 0 && p->character == who) {
                Partner_SetProfile(p, (u32)mode);
            }
        }
    }
    return 0;
}

/* Room script op 0x1A4: stops (args[1] 1) or restarts (args[1] 0) the brain of the computer-run partner in player
   slot args[0]: while stopped (its byte unkFF1 is 1) it thinks of nothing and you see it stand still, so a scene can
   move it. Other values change nothing. Nothing happens when that slot holds no partner. Answers 0 (the script goes
   on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_1a4_set_active_single_actor(u32 *args) {
    s32 v = args[1];
    DrawObjFull *p = &gPlayers[args[0]];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    switch (v) {
    case 0:
        p->unkFF1 = 0;
        break;
    case 1:
        p->unkFF1 = 1;
        break;
    }
    return 0;
}

/* Room script op 0x1A5: with args[0] 1, every computer-run partner keeps running to the end of the way it follows
   (unk1034 1); with anything else it slows to a walk within 400 game units of the end, as normal (unk1034 0).
   Answers 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_1a5_set_eight_active_single(u32 *args) {
    s32 i;
    s32 v = args[0];
    DrawObjFull *p;

    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active != 0 && p->isNpc != 0) {
            if (v != 1) {
                p->unk1034 = 0;
            } else {
                p->unk1034 = 1;
            }
        }
    }
    return 0;
}

/* Where op 0x1A6 keeps its two values: File 2 keeps them one word further on. */
#ifdef VERSION_F2
#define SINGLE_ACTOR_KIND unk10A0
#define SINGLE_ACTOR_ARG f2_unk_10C8
#else
#define SINGLE_ACTOR_KIND unk109C
#define SINGLE_ACTOR_ARG unk10A0
#endif
#ifdef VERSION_F2_PAL
/* The PAL build reads the list into locals through a stepping copy of its pointer.
   Games: File 2 only.
   Versions: The PAL release only. */
s32 script_op_1a6_set_single_actor(u32 *args) {
    u32 *q = args;
    u32 a0 = *q++;
    u32 a1 = *q++;
    u32 a2 = *q++;

    s32 a = a1;
    s32 k = a2;
    DrawObjFull *p = &gPlayers[a0];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    p->SINGLE_ACTOR_ARG = a;
    switch (k) {
    default:
        p->SINGLE_ACTOR_KIND = -1;
        break;
    case 0:
        p->SINGLE_ACTOR_KIND = 4;
        break;
    case 1:
        p->SINGLE_ACTOR_KIND = 2;
        break;
    case 2:
        p->SINGLE_ACTOR_KIND = 0;
        break;
    case 3:
        p->SINGLE_ACTOR_KIND = 1;
        break;
    }
    Partner_SetGoal(p, 0);
    Partner_SetAction(p, 0);
    return 0;
}
#else

/* Room script op 0x1A6: makes the partner in player slot args[0] want one thing above all while it carries item
   args[1]. A partner picks what to do by eight wishes, each with a weight (fighting is wish 3); args[2] picks the
   wish that gets the top weight (0 is wish 4, 1 is 2, 2 is 0, 3 is 1, anything else none). When it no longer
   carries the item, the rule ends. Then it picks its goal and action afresh. Answers 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 keeps the wish and the item 4 bytes further into the character.
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
s32 script_op_1a6_set_single_actor(u32 *args) {
    s32 a = args[1];
    s32 k = args[2];
    DrawObjFull *p = &gPlayers[args[0]];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    p->SINGLE_ACTOR_ARG = a;
    switch (k) {
    default:
        p->SINGLE_ACTOR_KIND = -1;
        break;
    case 0:
        p->SINGLE_ACTOR_KIND = 4;
        break;
    case 1:
        p->SINGLE_ACTOR_KIND = 2;
        break;
    case 2:
        p->SINGLE_ACTOR_KIND = 0;
        break;
    case 3:
        p->SINGLE_ACTOR_KIND = 1;
        break;
    }
    Partner_SetGoal(p, 0);
    Partner_SetAction(p, 0);
    return 0;
}
#endif
#undef SINGLE_ACTOR_KIND
#undef SINGLE_ACTOR_ARG

/* Room script op 0x1A7: ends the rule op 0x1A6 gave the partner in slot args[0] (no item, no wish), so it chooses
   by its normal wishes again; then it picks its goal and action afresh. Answers 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_1a7_clear_single_actor(u32 *args) {
    DrawObjFull *p = &gPlayers[args[0]];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    p->unk10A0 = 0;
    p->unk109C = -1;
    Partner_SetGoal(p, 0);
    Partner_SetAction(p, 0);
    return 0;
}

/* Room script op 0x1A8: sets how hard the rooms are on every computer-run partner while you cannot see it: args[0]
   0, 1 or 2 (any other value 0; kept in unk10A8) picks whether it loses 20, 40 or 60 health at each step of the
   damage it takes off screen (apply_room_transition_effects in going_to_other_rooms.c). Answers 0 (the script goes
   on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_1a8_set_eight_active_single(u32 *args) {
    s32 i;
    s32 v = args[0];
    DrawObjFull *p;

    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active != 0 && p->isNpc != 0) {
            switch (v) {
            default:
                p->unk10A8 = 0;
                break;
            case 1:
                p->unk10A8 = 1;
                break;
            case 2:
                p->unk10A8 = 2;
                break;
            }
        }
    }
    return 0;
}

/* Room script op 0x1A9: the partner in slot args[0] leaves play, as when a scene takes it away: its status gets the
   values 0x20, 0x40, 0x80, 0x100 and 0x400 (0x80: in no state to act; 0x20 stops its brain; the rest not known
   yet), it drops what it holds and is taken out (not active, not drawn). Answers 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_1a9_deactivate_single_actor(u32 *args) {
    DrawObjFull *p = &gPlayers[args[0]];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    p->status |= 0x5E0;
    Char_DropHeldItems(p, 0); /* drop what it holds */
    p->active = 0;
    p->visible = 0; /* not drawn */
    return 0;
}

/* File 2 calls its own copies of the two room-node helpers. */
#ifdef VERSION_F2
void func_7D7050(f32 *out, s32 id, s32 place);
s32 func_7D6FE0(f32 r, f32 *pos, f32 *to);
#define copy_single_room_node_xyz func_7D7050
#define Dist_AtLeast func_7D6FE0
#endif
/* Room script op 0x1AA, an if: passes when the partner in slot args[0] is in room args[1] at wait place args[2] and
   within 30 game units of that place. When the test fails it skips to the matching else or endif and answers 2; when
   it passes it answers 0.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 uses its own copies of the two room-node helpers (func_7D7050, func_7D6FE0).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_1aa_condition_single_actor(u32 *args) {
    s32 id = args[1];
    s32 place = args[2];
    DrawObjFull *p = &gPlayers[args[0]];
    s32 r = 2;
    f32 pos[4];

    if (p->active == 0 || p->isNpc == 0) {
        Script_SkipFalseIf();
        return 2;
    }
    if (p->room == id && p->waitPlace == place) {
        copy_single_room_node_xyz(pos, p->room, p->waitPlace);
        if (Dist_AtLeast(30.0f, p->pos, pos) == 0) {
            r = 0;
        }
    }
    if (r != 0) {
        Script_SkipFalseIf();
    }
    return r;
}

/* Answers whether flag n of the list of flags a is on (not 0) or off (0); flags are kept 32 to a number. Used by
   script_op_1ab_deactivate_selected_single.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline s32 BitTest(u32 *a, u32 n) {
    u32 w = a[n >> 5];

    return w & (1 << (n & 0x1F));
}

/* Room script op 0x1AB: when the player the script runs as (gGame.playerNo, which Script_RunForAllPlayers sets to
   each character in turn) is a computer-run partner and flag args[1] is on (args[2] 1) or off (args[2] 0), that
   partner drops what it holds and leaves play. args[0] 0 reads the shared event flags; any other value that
   player's story flag of the first set. Answers 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_1ab_deactivate_selected_single(u32 *args) {
    s32 which = SCR_NEXT(args, 0);
    u32 n = SCR_NEXT(args, 1);
    s32 v = SCR_NEXT(args, 2);
    DrawObjFull *p = &gPlayers[gGame.playerNo];
    s32 hit = 0;

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    if (which == 0) {
        if (v != 0 && BitTest(gEventFlags, n)) {
            hit = 1;
        } else if (v == 0 && !BitTest(gEventFlags, n)) {
            hit = 1;
        }
    } else {
        if (v != 0 && query_first_context_selected_script_flag(n) != 0) {
            hit = 1;
        } else if (v == 0 && query_first_context_selected_script_flag(n) == 0) {
            hit = 1;
        }
    }
    if (hit != 0) {
        Char_DropHeldItems(p, 0); /* drop what it holds */
        p->active = 0;
        p->visible = 0; /* not drawn */
    }
    return 0;
}
#ifdef VERSION_F2_PAL
/* The PAL build reads the list into locals through a stepping copy of its pointer.
   Games: File 2 only.
   Versions: The PAL release only. */
s32 script_op_1a0_select_single_resource(u32 *args) {
    u32 *q = args;
    u32 a0;
    u32 a1;
    u32 a2;

    a0 = args[0];
    a1 = args[1];
    q++;
    q++;
    a2 = q[0];

    select_single_resource_variant(a0, a1, a2);
    return 0;
}
#else

/* Room script op 0x1A0: changes the partners' map of a room. The offline script (r%03d.sgl, which tells computer-run
   partners how the rooms join) has an entry for room args[0], layout args[1]; this sets that entry's choice to
   args[2] (0 to 3; 4 and up does nothing), and then every partner picks its goal and action afresh, so they use the
   changed room (select_single_resource_variant). Answers 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
s32 script_op_1a0_select_single_resource(u32 *args) {
    select_single_resource_variant(args[0], args[1], args[2]);
    return 0;
}
#endif

/* Room script op 0x50 in the per-player run: changes the key of a door: sets the item that opens it (args[1]; -2
   none) on the room's door zones (a zone: an invisible area that does something when touched) of kind 0 with id
   args[0], or kind 2 with ids args[0] and args[2]. Kind 0 doors also lose their link to the other side (it no longer
   follows). Only the run as the room's own player (gScriptOwner 0) touches the live zones; every run updates the copy
   of the switches kept for the room it runs in (gPartnerRooms[gScriptRoom]), but only those switched on. Answers 0
   (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 ScriptOp_SetZoneValue(u32 *args) {
    s32 v;
    s32 id;
    s32 id2;
    Zone *z;
    SglSwitch *e;
    s32 i;

    id = SCR_NEXT(args, 0);
    v = SCR_NEXT(args, 1);
    id2 = SCR_NEXT(args, 2);

    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 0) {
                if (z->u.id == id) {
                    z->unk6C = v;
                    z->unk72 = 0;
                }
                z = z->next;
            } else if (z->kind == 2) {
                if (z->u.id == id && FIELD(z, s32, 0x50) == id2) {
                    z->unk6C = v;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->on != 0) {
            if (e->kind == 0 && e->id == id) {
                e->val = v;
            }
            if (e->kind == 2 && e->id == id && e->id2 == id2) {
                e->val = v;
            }
        }
    }
    return 0;
}

/* Room script op 0xF3: sets how hard the door with id args[0] is to pick: the row of lock-pick limits it uses
   (args[1]; kept at 0x66 of the door zone). A kind 2 door has two halves, and both get it. Only in the run as the
   room's own player. Answers 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_f3_set_scene_half_66(u32 *args) {
    s32 id = args[0];
    s32 v = (u16)args[1];
    Zone *z;

    if (gScriptOwner == 0) {
        z = Zone_FindDoorSub(id, 0);
        if (z == NULL) {
            return 0;
        }
        if (z->kind == 0) {
            FIELD(z, s16, 0x66) = v;
        } else if (z->kind == 2) {
            v = FIELD(z, s16, 0x66) = v;
            z = Zone_FindDoorSub(id, 1);
            FIELD(z, s16, 0x66) = v;
        }
    }
    return 0;
}

/* Room script op 0xF0: the opposite of op 0xF1: turns off mark args[0] of the room it runs in, in the partners' map
   (the ways a partner may take test these marks), and in the run as the room's own player also room switch
   args[0] (Render_ClearUpperMaskBit: switches 28 to 31 of the room word D_003938E8; what each shows has not been
   checked). Answers 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_f0_clear_room_mask_byte(u32 *args) {
    s32 n = args[0];

    if (gScriptOwner == 0) {
        Render_ClearUpperMaskBit(n);
    }
    gPartnerRooms[gScriptRoom].ids[n] = 0;
    return 0;
}

/* Room script op 0xF1: turns on mark args[0] of the room it runs in, in the partners' map
   (gPartnerRooms[gScriptRoom].ids; the ways a partner may take test these marks), and in the run as the room's own
   player also room switch args[0] (Render_SetUpperMaskBit, as op 0xF0). Answers 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_f1_set_room_mask_byte(u32 *args) {
    s32 n = args[0];

    if (gScriptOwner == 0) {
        Render_SetUpperMaskBit(n);
    }
    gPartnerRooms[gScriptRoom].ids[n] = 1;
    return 0;
}

/* Room script op 0xF6: turns on the kind 13 zones (shutters and locks you force or pick open) with id args[0] and
   gives them args[1] (kept at 0x62 of the zone; what it changes is not known yet). Only in the run as the room's own
   player. Answers 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_f6_activate_category_d_scene(u32 *args) {
    s32 id;
    s16 v;
    Zone *z;

    id = args[0];
    v = args[1];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 13) {
                if (z->unk44 == id) {
                    z->on = 1;
                    FIELD(z, s16, 0x62) = v;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    return 0;
}

/* Room script op 0x104 in the per-player run: turns on the zones of kind args[0] with id args[1] (and second id
   args[2] for kinds 2 and 3; each kind keeps its id in its own place) and the matching switches. Only the run as the
   room's own player (gScriptOwner 0) touches the live zones; every run updates the copy of the switches kept for the
   room it runs in (gPartnerRooms[gScriptRoom]). Answers 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 ScrOnline_ArmZones(u32 *args) {
    s32 kind;
    s32 id;
    s32 id2;
    Zone *z;
    SglSwitch *e;
    s32 i;

    kind = SCR_NEXT(args, 0);
    id = SCR_NEXT(args, 1);
    id2 = SCR_NEXT(args, 2);
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (kind != z->kind) {
                z = z->next;
            } else {
                switch (z->kind) {
                case 0:
                    if (z->u.id == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 1:
                    if (z->u.id == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 2:
                    if (z->kind == 2) {
                        if (z->u.id == id && FIELD(z, s32, 0x50) == id2) {
                            z->on = 1;
                        }
                        z = z->next;
                        break;
                    }
                    z = z->next;
                    break;
                case 3:
                    if (z->u.id == id && (z->unk44 & 1) == id2) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 4:
                    if (z->unk44 == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 6:
                    if (FIELD(z, s32, 0x54) == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 7:
                    if (FIELD(z, s32, 0x70) == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 11:
                    if (z->u.id == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 13:
                    if (z->unk44 == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                default:
                    z = z->next;
                    break;
                }
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == kind && e->id == id && (e->kind != 2 || e->id2 == id2) &&
            (e->kind != 3 || (e->id2 & 1) == id2)) {
            e->on = 1;
        }
    }
    return 0;
}

/* Room script op 0x105 in the per-player run: turns off the zones op 0x104 turns on; you then set nothing off by
   stepping there. (The original tests a kind 2 zone's kind a second time; the test is always true, so its run-on
   into the kind 3 test is never reached.) Only the run as the room's own
   player (gScriptOwner 0) touches the live zones; every run updates the copy of the switches kept for the room it
   runs in (gPartnerRooms[gScriptRoom]). Answers 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 ScrOnline_DisarmZones(u32 *args) {
    s32 kind;
    s32 id;
    s32 id2;
    Zone *z;
    SglSwitch *e;
    s32 i;

    kind = SCR_NEXT(args, 0);
    id = SCR_NEXT(args, 1);
    id2 = SCR_NEXT(args, 2);
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (kind != z->kind) {
                z = z->next;
            } else {
                switch (z->kind) {
                case 0:
                    if (z->u.id == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 1:
                    if (z->u.id == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 2:     /* the original tests the kind again here; the test is always true, so the run-on into
                               case 3 below is never reached */
                    if (z->kind == 2) {
                        if (z->u.id == id && FIELD(z, s32, 0x50) == id2) {
                            z->on = 0;
                        }
                        z = z->next;
                        break;
                    }
                    z = z->next;
                case 3:
                    if (z->u.id == id && (z->unk44 & 1) == id2) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 4:
                    if (z->unk44 == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 6:
                    if (FIELD(z, s32, 0x54) == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 7:
                    if (FIELD(z, s32, 0x70) == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 11:
                    if (z->u.id == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 13:
                    if (z->unk44 == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                default:
                    z = z->next;
                    break;
                }
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == kind && e->id == id && (e->kind != 2 || e->id2 == id2) &&
            (e->kind != 3 || (e->id2 & 1) == id2)) {
            e->on = 0;
        }
    }
    return 0;
}

/* Room script op 0x53 in the per-player run: turns off the flag zones (kind 3) of sub-kind (type within the kind) 0
   or 2 and the item zones (kind 4) whose number kept at 0x64 is 0 (what it marks is not known yet), all with id
   args[0], and the matching switches. You then set nothing off by stepping there. Only the run as the room's own player
   (gScriptOwner 0) touches the live zones; every run updates the copy of the switches kept for the room it runs in
   (gPartnerRooms[gScriptRoom]). Answers 0 (the script goes on).
   Games: Both games.
   Versions: Japanese. */
s32 func_006CDD80(u32 *args) {
    s32 id;
    Zone *z;
    SglSwitch *e;
    s32 i;

    id = args[0];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 0 || z->unk44 == 2)) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else if (z->kind == 4 && FIELD(z, s32, 0x64) == 0) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == 3 && e->id == id && (e->id2 == 0 || e->id2 == 2)) {
            e->on = 0;
        }
    }
    return 0;
}

/* Room script op 0x52 in the per-player run: turns on the zones op 0x53 turns off; a sub-kind 2 zone also takes
   args[1] as its number kept at 0x58 (what that number does is not known yet). Only the run as the room's own player
   (gScriptOwner 0) touches the live zones; every run updates the copy of the switches kept for the room it runs in
   (gPartnerRooms[gScriptRoom]). Answers 0 (the script goes on).
   Games: Both games.
   Versions: Japanese. */
s32 func_006CDC00(u32 *args) {
    s32 id;
    Zone *z;
    u16 v;
    SglSwitch *e;
    s32 i;

    id = args[0];
    v = args[1];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 0 || z->unk44 == 2)) {
                if (z->u.id == id) {
                    z->on = 1;
                    if (z->unk44 == 2) {
                        FIELD(z, u16, 0x58) = v;
                    }
                }
                z = z->next;
            } else if (z->kind == 4 && FIELD(z, s32, 0x64) == 0) {
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == 3 && e->id == id && (e->id2 == 0 || e->id2 == 2)) {
            e->on = 1;
        }
    }
    return 0;
}

/* Room script op 0x58 in the per-player run: as op 0x52 for flag zones (kind 3) of sub-kinds 1 and 3 (a sub-kind 3
   zone takes args[1] as its number kept at 0x58) and item zones (kind 4) whose number kept at 0x64 is 1. Only the run
   as the room's own player (gScriptOwner 0) touches the live zones; every run updates the copy of the switches kept for
   the room it runs in (gPartnerRooms[gScriptRoom]). Answers 0 (the script goes on).
   Games: Both games.
   Versions: Japanese. */
s32 func_006CDFF0(u32 *args) {
    s32 id;
    Zone *z;
    u16 v;
    SglSwitch *e;
    s32 i;

    id = args[0];
    v = args[1];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 1 || z->unk44 == 3)) {
                if (z->u.id == id) {
                    z->on = 1;
                    if (z->unk44 == 3) {
                        FIELD(z, u16, 0x58) = v;
                    }
                }
                z = z->next;
            } else if (z->kind == 4 && FIELD(z, s32, 0x64) == 1) {
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == 3 && e->id == id && (e->id2 == 1 || e->id2 == 3)) {
            e->on = 1;
        }
    }
    return 0;
}

/* Starts script thread t at routine 8 of room room's script, and thread 5 at routine 12 (0xC), with no wait, so that
   room's events run for a character. It also sets gOptions.unk29 to 1 (no code we have reads it yet). The three
   functions below call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Script_StartRoomThread(s32 t, s32 room) {
    u32 **tbl;

    gOptions.unk29 = 1;
    tbl = D_0084E344[room].tbl;
    gScript.entry[t] = 8;
    gScript.wait[t] = 0;
    gScript.pc[t] = tbl[8];
    gScript.base[t] = tbl;
    gScript.entry[5] = 0xC;
    gScript.wait[5] = 0;
    gScript.pc[5] = tbl[0xC];
    gScript.base[5] = tbl;
}

/* Starts each of the first three characters' script thread on the script of the room it is in. The offline mode's
   code calls it when it sets up the rooms from the offline script (SINGLE.BIN, func_00825E30, with mode 0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Script_StartPlayerThreads(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gPlayers[i].active != 0) {
            Script_StartRoomThread(*(s32 *)gPlayerScriptThreads[i], gPlayers[i].room);
        }
    }
}

/* For one of the first three characters: starts its script thread on the script of its room. A partner going into
   another room (Partner_EnterOrLeaveRoom, Partner_TakeWayToRoom) calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Script_StartPartnerThread(DrawObjFull *o) {
    if (o->kind < 3) {
        Script_StartRoomThread(*(s32 *)gPlayerScriptThreads[o->kind], o->room);
    }
}

/* Starts the first character's script thread on room's script and runs it at once as our own player (gScriptOwner 2,
   player 1). The offline mode's code calls it when it sets up the rooms from the offline script (SINGLE.BIN,
   func_00825E30).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Script_RunOwnRoomThread(s32 room) {
    Script_StartRoomThread(*(s32 *)gPlayerScriptThreads[0], room);
    gScriptOwner = 2;
    gScriptRoom = room;
    gScriptPlayerNo = 1;
    interpret_context_filtered_room_script(gPlayerScriptThreads[0][0]);
}

/* The thread a script runs in, by the kind of character. */
u8 gPlayerScriptThreads[3][4] = { { 1, 0, 0, 0 }, { 2, 0, 0, 0 }, { 3, 0, 0, 0 } };
