// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > scripts > scripts_room_script_load.c */
/* The room script (r%03d.evb): loading it (its header is 0x20 offsets, made addresses when it loads; entries 0x10 to
   0x17 are tables of offsets ending with 0), the interpreter that runs its threads each frame, its if/else skips and
   delayed flags.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "script.h"
#include "enums/script_op.h"
#include "game.h"
#include "gamedecl.h"
#include "script_node_angle.h"
#include "collection_f2.h"
#include "room_model_turn.h"

/* The interpreter: runs thread t until an instruction yields (0x0A, 0x0D) or it sleeps. Each
   instruction is a word: the opcode in the low 24 bits, log2 of its length in words above. */
typedef s32 (*ScriptOp)(u32 *args);

/* Without a script: the interpreter runs an empty one. */
extern u8 D_0023AD18[];

extern u8 D_0048A010[0x800];
extern ScriptOp gScriptOpHandlers[];

/* 1 when the instruction opens an if-block (the opcodes in gScriptIfOpcodes, ending with -1). */
extern s32 gScriptIfOpcodes[];

/* Threads 1-3 and 5 start on the built-in idle scripts. */
extern u32 gScriptBuiltInRoutine[];

void initialize_128_room_shared_counter_rows(void);
void Script_LoadSceneTables(u32 *script);
void Script_RunForAllPlayers(s8 t);
void EvFlag_PutAsOurs(s32 id, s32 arg);

void Room_ClearTextureAnimations(void);

void Zones_ClearKind11Bits(void);

/* Gets a newly loaded room script ready to run, when a room loads (the main program calls it; no C caller has it by
   name). The player sees nothing yet; the room's events can start from here. Steps:
   1. resets the threads (scripts that run side by side): their waits, the three pairs at 0x90 (not known yet), the
      script's numbers and the eight delayed flags; and lets the room script run (gOptions.unk28 1; nothing runs
      while it is 0);
   2. the script file starts with a list of 32 places in the file, written as distances from its start; it turns
      each into the real place in memory, and the same for the lists that entries 16 to 23 hold;
   3. points threads 0 and 4 at their first routines (routines 0 and 4);
   4. resets the 128 rows of shared room counters (initialize_128_room_shared_counter_rows);
   5. copies the enemy tables out of the script (Script_LoadSceneTables).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Script_LoadRoomScript(void) {
    s32 i;
    s32 j;
    u32 *buf;
    u32 *t;

    gScript.wait[0] = 0;
    gScript.entry[0] = 0;
    gOptions.unk28 = 1;
    gScript.entry[4] = 4;
    gScript.wait[4] = 0;
    for (i = 0; i < 3; i++) {
        gScript.unk90[i][0] = 0;
        gScript.unk90[i][1] = 0;
    }
    gScript.unkC8 = 0;
    gScript.unkCC = 0;
    gScript.unkD0 = 0;
    gScript.unkD4 = 0;
    for (i = 7; i >= 0; i--) {
        gScript.unkA8[i] = -1;
        gScript.unkD8[i] = i;
    }
    buf = (u32 *)gOptions.script;
    for (i = 0; i < 32; i++) {
        if (buf[i] != 0) {
            buf[i] += (u32)buf;
        }
    }
    buf = (u32 *)gOptions.script;
    for (i = 16; i < 24; i++) {
        t = (u32 *)buf[i];
        if (t != NULL) {
            for (j = 0; t[j] != 0; j++) {
                t[j] += (u32)buf;
            }
        }
    }
    gScript.pc[0] = (u32 *)buf[gScript.entry[0]];
    gScript.pc[4] = (u32 *)buf[gScript.entry[4]];
    gScript.base[0] = (u32 **)buf;
    gScript.base[4] = (u32 **)buf;
    initialize_128_room_shared_counter_rows();
    Script_LoadSceneTables(buf);
}

/* Sets up a room that has no script, when such a room loads (the main program calls it; no C caller has it by
   name): threads 0 and 4 run the empty script, the waits, the three pairs at 0x90, the script's numbers and the
   eight delayed flags are reset, and the room script is allowed to run (gOptions.unk28 1). Nothing happens on
   screen.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Script_ResetRunner(void) {
    s32 i;

    gScript.wait[0] = 0;
    gScript.wait[4] = 0;
    gScript.pc[0] = (u32 *)D_0023AD18;
    gScript.pc[4] = (u32 *)D_0023AD18;
    for (i = 0; i < 3; i++) {
        gScript.unk90[i][0] = 0;
        gScript.unk90[i][1] = 0;
    }
    gScript.unkC8 = 0;
    gOptions.unk28 = 1;
    gScript.unkCC = 0;
    gScript.unkD0 = 0;
    gScript.unkD4 = 0;
    for (i = 7; i >= 0; i--) {
        gScript.unkA8[i] = -1;
        gScript.unkD8[i] = i;
    }
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_f2.c. */
/* Copies the scenario's enemy tables out of the room script when it loads (Script_LoadRoomScript calls it). Entries
   8 to 11 of the script's header list, for every room, the area it belongs to (entries 10 and 11 start with their
   enemy group's type and second number); entries 14 and 15 list each group's enemy model by area. They go in the
   world state's area, type and model tables, which pick the enemies each room gets. Last it marks every NPC model
   the scenario loads as none (D_0048A010, 2048 bytes set to 0xFF).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Script_LoadSceneTables(u32 *script) {
    u16 *p;
    s32 j;
    s32 k;

    for (k = 8; k < 12; k++) {
        p = (u16 *)script[k];
        if (k >= 0xA) {
            s32 m = k - 0xA;
            gWorldState.type[m] = p[0];
            gWorldState.sub[m] = p[1];
            p += 2;
        }
        {
            s32 i = k - 8;
            for (j = 0; *p != 0xFF; j++) {
                gWorldState.area[i][j] = *p;
                p++;
            }
        }
    }
    for (k = 14; k <= 15; k++) {
        u16 *q = (u16 *)script[k];
        s32 i = k - 0xE;

        for (j = 0; *q != 0xFFFF; j++) {
            gWorldState.model[i][j] = *q;
            q++;
        }
    }
    memset(D_0048A010, 0xFF, sizeof(D_0048A010));
}

/* Runs script thread t for this frame: the function for each instruction (from gScriptOpHandlers) runs, and the
   thread steps on until it reaches an instruction that ends its turn for this frame (loop back, or next routine) or
   it is waiting (its wait counts down by 1 a frame, 30 a second). Nothing runs while gOptions.unk28 is 0 (the room
   script is not set up). Offline it hands the thread to Script_RunForAllPlayers instead. Script_Update runs threads
   0 and 1 every frame; the room start and routine 1 run it once.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Script_RunThread(s8 t) {
    u32 insn;
    u32 op;
    s32 r;

    op = is_session_offline();
    if (op == 1) {
        Script_RunForAllPlayers(t);
        return;
    }
    gScript.cur = t;
    if (gOptions.unk28 == 0) {
        return;
    }
    gScript.ifDepth[(u8)t] = 0;
    for (;;) {
        insn = *gScript.pc[(u8)t];
        if (!((gScript.wait[(u8)t] != 0) ^ 1)) {
            gScript.wait[(u8)t]--;
            return;
        }
        op = SCRIPT_OPCODE(insn);
        r = gScriptOpHandlers[op](gScript.pc[(u8)t] + 1);
        if (r == 2) {
            insn = *gScript.pc[(u8)t];
        } else if (op == SCR_OP_LOOP_BACK_AND_YIELD) {
            return;
        } else if (op == SCR_OP_NEXT_ROUTINE_AND_YIELD) {
            return;
        }
        if (r == 0) {
            gScript.pc[(u8)t] += SCRIPT_LEN(insn);
        }
    }
}

/* Runs routine 0 of the room script (its start-up) on thread 0. GamePhase_ScenarioIntro calls it when a scenario
   starts.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Script_RunRoomStart(void) {
    gScript.entry[0] = 0;
    gScript.pc[0] = ((u32 **)gOptions.script)[gScript.entry[0]];
    Script_RunThread(0);
}

/* Runs routine 1 of the room script on thread 0, once, when the scenario's files have loaded
   (Scenario_LoadAllResources).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Script_RunRoomRoutine1(void) {
    gScript.entry[0] = 1;
    gScript.pc[0] = ((u32 **)gOptions.script)[gScript.entry[0]];
    Script_RunThread(0);
}

/* Every frame of play (Script_Update): counts down the script's eight delayed flags (flags the script sets after a
   wait; in frames, 30 a second) and sets each when its time is up. A flag number with the value 0x8000 added is a
   player flag (of player 0), else an event flag; the rest of the number is the flag.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Script_UpdateDelayedFlags(s32 arg) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (gScript.unkA8[i] > 0) {
            gScript.unkA8[i]--;
            if (gScript.unkA8[i] == 0) {
                if (gScript.unkB8[i] & 0x8000) {
                    PlayerFlag_Put(gScript.unkB8[i] & 0x7FFF, 1, 0);
                } else {
                    EvFlag_PutAsOurs(gScript.unkB8[i] & 0x7FFF, 1);
                }
            }
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/scripts/script_update_f2.c. */
/* Every frame of play (Game_UpdateFrame): the delayed flags, thread 0, the room's texture animations, thread 1, then
   clears the marks of the kind-11 zones (zones that set or clear a room mark when you walk in). After 540,000
   frames of play (5 hours at 30 a second) our player dies and the game is over.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Script_Update(s32 arg) {
    if (gGame.playFrames >= 540000) {
        arg = 1;
        if (gGame.ownCharOut == 0) {
            Player_ForceDead(1);
            return;
        }
    }
    Script_UpdateDelayedFlags(arg);
    Script_RunThread(0);
    Room_ClearTextureAnimations();
    Script_RunThread(1);
    Zones_ClearKind11Bits();
}

/* Answers the place in the script n instructions after place pc (pc: the place a thread has reached). The skip op
   (Scr_Skip) uses it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 *Script_SkipInstructions(u32 *pc, u32 n) {
    u32 i;

    for (i = 0; i < n; i++) {
        pc += SCRIPT_LEN(*pc);
    }
    return pc;
}

/* Answers 1 when instruction insn opens an if-block (its command number, the opcode, is in gScriptIfOpcodes, a list
   that ends with -1). The if-skips use it to count the ifs inside an if.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_IsIfInstruction(u32 insn) {
    s32 i;
    s32 v;

    for (i = 0; (v = gScriptIfOpcodes[i]) != -1; i++) {
        if (SCRIPT_OPCODE(insn) == v) {
            return 1;
        }
    }
    return 0;
}

/* When an if-instruction is false: skips forward to its matching else (0xE4; what follows it runs) or endif (0xE5),
   counting the ifs inside it. It also stops at an instruction that ends the thread's turn for the frame (loop back
   or next routine). Every if op calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Script_SkipFalseIf(void) {
    s32 depth;
    u32 insn;
    u32 op;

    depth = gScript.ifDepth[(u8)gScript.cur];
    for (;;) {
        insn = *gScript.pc[(u8)gScript.cur];
        gScript.pc[(u8)gScript.cur] += SCRIPT_LEN(insn);
        insn = *gScript.pc[(u8)gScript.cur];
        gScript.ifDepth[(u8)gScript.cur] += Script_IsIfInstruction(insn);
        op = SCRIPT_OPCODE(insn);
        if (op == SCR_OP_ELSE) {
            if (depth == gScript.ifDepth[(u8)gScript.cur]) {
                gScript.pc[(u8)gScript.cur] += SCRIPT_LEN(*gScript.pc[(u8)gScript.cur]);
                return;
            }
        }
        if (op == SCR_OP_END_IF) {
            if (depth == gScript.ifDepth[(u8)gScript.cur]) {
                gScript.ifDepth[(u8)gScript.cur]--;
                gScript.pc[(u8)gScript.cur] += SCRIPT_LEN(*gScript.pc[(u8)gScript.cur]);
                return;
            }
            gScript.ifDepth[(u8)gScript.cur]--;
        }
        if (op == SCR_OP_LOOP_BACK_AND_YIELD) {
            gScript.ifDepth[(u8)gScript.cur] = 0;
            return;
        }
        if (op == SCR_OP_NEXT_ROUTINE_AND_YIELD) {
            gScript.ifDepth[(u8)gScript.cur] = 0;
            return;
        }
    }
}

/* At an else that is reached from a true if: skips forward to the matching endif (Scr_Else calls it). Like
   Script_SkipFalseIf, it also stops at an instruction that ends the thread's turn for the frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Script_SkipElse(void) {
    s32 depth;
    u32 insn;
    u32 op;

    depth = gScript.ifDepth[(u8)gScript.cur];
    for (;;) {
        insn = *gScript.pc[(u8)gScript.cur];
        gScript.pc[(u8)gScript.cur] += SCRIPT_LEN(insn);
        insn = *gScript.pc[(u8)gScript.cur];
        gScript.ifDepth[(u8)gScript.cur] += Script_IsIfInstruction(insn);
        op = SCRIPT_OPCODE(insn);
        if (op == SCR_OP_END_IF) {
            if (depth == gScript.ifDepth[(u8)gScript.cur]) {
                gScript.ifDepth[(u8)gScript.cur]--;
                gScript.pc[(u8)gScript.cur] += SCRIPT_LEN(*gScript.pc[(u8)gScript.cur]);
                return;
            }
            gScript.ifDepth[(u8)gScript.cur]--;
        }
        if (op == SCR_OP_LOOP_BACK_AND_YIELD) {
            gScript.ifDepth[(u8)gScript.cur] = 0;
            return;
        }
        if (op == SCR_OP_NEXT_ROUTINE_AND_YIELD) {
            gScript.ifDepth[(u8)gScript.cur] = 0;
            return;
        }
    }
}

/* Starts threads 1 to 3 on the built-in idle script (a script in the program that only waits) and thread 5 on the
   empty one when a room reloads (Room_ReloadResources). It also sets gOptions.unk29 to 1 (no code we have reads it
   yet).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Script_StartIdleThreads(void) {
    gScript.wait[1] = 0;
    gScript.wait[2] = 0;
    gScript.pc[1] = gScriptBuiltInRoutine;
    gScript.pc[5] = (u32 *)D_0023AD18;
    gOptions.unk29 = 1;
    gScript.pc[2] = gScriptBuiltInRoutine;
    gScript.pc[3] = gScriptBuiltInRoutine;
    gScript.wait[3] = 0;
    gScript.wait[5] = 0;
}

/* Copies the room script (size bytes) into the script's memory, 0x8000 bytes in, and turns the places of its 16
   routines (written as distances from its start) into real places in memory; online it also starts threads 1 and 5
   on routines 8 and 12. It sets gOptions.unk29 to 1 first (no code we have reads it yet). The main program calls it
   when a room's script file has loaded (no C caller has it by name).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Script_Load(void *src, u32 size) {
    u32 **tbl;
    s32 i;

    gOptions.unk29 = 1;
    memcpy(gOptions.script + 0x8000, src, size);
    tbl = (u32 **)(gOptions.script + 0x8000);
    for (i = 0; i < 16; i++) {
        if (tbl[i] != NULL) {
            *(u32 *)&tbl[i] += (u32)tbl;
        }
    }
    if (is_session_offline() != 1) {
        gScript.wait[1] = 0;
        gScript.entry[1] = 8;
        gScript.pc[1] = tbl[8];
        gScript.entry[5] = 0xC;
        gScript.base[1] = tbl;
        gScript.wait[5] = 0;
        gScript.pc[5] = tbl[0xC];
        gScript.base[5] = tbl;
    }
}

/* Every frame Thanatos runs under the room script (Thanatos_UpdateScripted calls it), plays its two knock-back
   jolts: when a hit starts one (Knockback_StartRandomPair), a bone of its body snaps back and then eases to rest.
   Each of the two slots steps: wait its count (1 a frame, 30 a second), then turn its bone on two axes to start
   angles (File 1: -4500 and 2300 bone-angle units, from D_0023B3E0 and D_0023B3E2), then ease back to 0 over 10
   sixtieths of a second (D_0023B3E4; gFrameStep turns it into frames), putting the angles on the bone each frame.
   When the first slot is idle it stops there, so the second slot plays only while the first one does.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Scr_StepNodeAnglePair(DrawObjFull *actor) {
    NodeAngleActor *a = (NodeAngleActor *)actor;
    s8 i;

    for (i = 0; i < 2; i++) {
        switch (a->slots[i].step) {
        case 0:
            return;
        case 1:
            if (--a->slots[i].timer == 0) {
                a->slots[i].step++;
            }
            break;
        case 2:
            a->slots[i].step++;
            a->slots[i].rx = D_0023B3E0;
            a->slots[i].ry = D_0023B3E2;
            a->slots[i].vx = -(a->slots[i].rx / D_0023B3E4);
            a->slots[i].vy = -(a->slots[i].ry / D_0023B3E4);
            a->slots[i].vx *= (s16)gFrameStep;
            a->slots[i].vy *= (s16)gFrameStep;
            a->slots[i].timer = D_0023B3E4 / gFrameStep;
            break;
        case 3:
            a->slots[i].rx += a->slots[i].vx;
            a->slots[i].ry += a->slots[i].vy;
            if (--a->slots[i].timer <= 0) {
                a->slots[i].step = 0;
                a->slots[i].rx = 0;
                a->slots[i].ry = 0;
            }
            break;
        }
        Model_SetBoneAngles(&actor->actor, a->slots[i].bone, &a->slots[i].rx);
    }
}
