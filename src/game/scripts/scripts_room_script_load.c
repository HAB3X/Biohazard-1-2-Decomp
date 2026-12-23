// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > scripts > scripts_room_script_load.c */
/* GAME.BIN: the room script (r%03d.evb): its header is 0x20 offsets, made pointers when it is
   loaded; entries 0x10-0x17 are tables of offsets ending with 0. */

#include "common.h"
#include "options.h"
#include "script.h"
#include "enums/script_op.h"
#include "game.h"
#include "gamedecl.h"
#include "script_node_angle.h"
#include "collection_f2.h"
#include "room_model_turn.h"

/* The scene's tables from the script: header entries 8-11 (lists ending with 0xFF; 10 and 11 start
   with an enemy type each) and 14-15 (lists ending with 0xFFFF). */
typedef struct {
    u8 unk0[0x9A0];
    u16 lists[4][0x80];     /* 0x9A0 */
    u16 emType[2];          /* 0xDA0 */
    u16 unkDA4[2];          /* 0xDA4 */
    u8 unkDA8[8];
    u16 lists2[2][0x80];    /* 0xDB0 */
    u8 unkFB0[0x1254 - 0xFB0];
} SceneData;

/* The interpreter: runs thread t until an instruction yields (0x0A, 0x0D) or it sleeps. Each
   instruction is a word: the opcode in the low 24 bits, log2 of its length in words above. */
typedef s32 (*ScriptOp)(u32 *args);

/* Without a script: the interpreter runs an empty one. */
extern u8 D_0023AD18[];

extern SceneData D_0048AC10;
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

/* Starts the room script: resets the threads' waits and queues, turns the header's offsets (and
   those of the tables 0x10-0x17) into pointers, and points threads 0 and 4 at their routines. */

/* likely: Script_SetUpRoom (high; resets the script threads and relocates the room script; not applied: the main
   executable calls it)
   File 1 only. */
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

/* The room without a script: threads 0 and 4 run the empty one. */

/* likely: Script_SetUpEmpty (high; points threads 0 and 4 at the empty script; not applied: the main executable
   calls it)
   File 1 only. */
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

/* Copies the lists the script header's entries 8-11 and 14-15 point at into the scene's tables.
   File 1 only. */
void Script_LoadSceneTables(u32 *script) {
    u16 *p;
    s32 j;
    s32 k;

    for (k = 8; k < 12; k++) {
        p = (u16 *)script[k];
        if (k >= 0xA) {
            s32 m = k - 0xA;
            D_0048AC10.emType[m] = p[0];
            D_0048AC10.unkDA4[m] = p[1];
            p += 2;
        }
        {
            s32 i = k - 8;
            for (j = 0; *p != 0xFF; j++) {
                D_0048AC10.lists[i][j] = *p;
                p++;
            }
        }
    }
    for (k = 14; k <= 15; k++) {
        u16 *q = (u16 *)script[k];
        s32 i = k - 0xE;

        for (j = 0; *q != 0xFFFF; j++) {
            D_0048AC10.lists2[i][j] = *q;
            q++;
        }
    }
    memset(D_0048A010, 0xFF, sizeof(D_0048A010));
}

/* Runs script thread t until an op makes it wait or stop: each op is looked up in gScriptOpHandlers and the program
   counter steps over it unless the op moved it. Offline it hands the thread to Script_RunForAllPlayers instead.
   Both games. */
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

/* Runs routine 0 of the room script on thread 0.
   Both games. */
void Script_RunRoomStart(void) {
    gScript.entry[0] = 0;
    gScript.pc[0] = ((u32 **)gOptions.script)[gScript.entry[0]];
    Script_RunThread(0);
}

/* Runs routine 1 of the room script on thread 0.
   Both games. */
void Script_RunRoomRoutine1(void) {
    gScript.entry[0] = 1;
    gScript.pc[0] = ((u32 **)gOptions.script)[gScript.entry[0]];
    Script_RunThread(0);
}

/* Counts down the script's eight delayed flags and sets each when its time is up (bit 15: a player
   flag, else an event flag).
   Both games. */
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

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Each frame: the delayed flags, thread 0, Room_ClearTextureAnimations, thread 1, then the zones of kind 11.
   After 2.5 hours (540000 frames) the game is over.
   File 1 only. */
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

/* Skips n instructions.
   Both games. */
u32 *Script_SkipInstructions(u32 *pc, u32 n) {
    u32 i;

    for (i = 0; i < n; i++) {
        pc += SCRIPT_LEN(*pc);
    }
    return pc;
}

/* Whether insn opens an if-block (its opcode is in the list gScriptIfOpcodes, ended by -1).
   Both games. */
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

/* A false if: skips to the matching else (0xE4, run what follows) or endif (0xE5).
   Both games. */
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

/* At an else: skips to the matching endif.
   Both games. */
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

/* Starts threads 1-3 on the built-in idle script and thread 5 on the empty one.
   Both games. */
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

/* Takes the room script (size bytes) into the script buffer at 0x8000, turns its 16 routine
   offsets into pointers and, online, starts threads 1 and 5 on routines 8 and 12.
   Both games. */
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

/* Scr_StepNodeAnglePair: room script command step node angle pair.
   Steps up to two scripted bone-angle interpolation slots at 0xCD8/0xCF0 and applies them to model matrices.
   Both games. */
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
