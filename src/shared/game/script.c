// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* GAME.BIN: the room script (r%03d.evb): its header is 0x20 offsets, made pointers when it is
   loaded; entries 0x10-0x17 are tables of offsets ending with 0. */

#include "common.h"
#include "options.h"
#include "script.h"
#include "game.h"
#include "gamedecl.h"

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

/* Every room's ... set from the difficulty's table. */
typedef struct {
    u8 unk0[8];
    u16 unk8;
    u8 unkA[0x20 - 0xA];
} DiffEntry;

typedef struct {
    u8 unk0[0x2F00];
    u16 unk2F00[0x80][0x18];
} RoomTbl;

/* The interpreter: runs thread t until an instruction yields (0x0A, 0x0D) or it sleeps. Each
   instruction is a word: the opcode in the low 24 bits, log2 of its length in words above. */
typedef s32 (*ScriptOp)(u32 *args);

/* Without a script: the interpreter runs an empty one. */
extern u8 D_0023AD18[];

extern SceneData D_0048AC10;
extern u8 D_0048A010[0x800];
extern DiffEntry D_006E36D0[];
extern RoomTbl D_00470090;
extern s32 D_004709B0[];        /* the script's variables */
extern s32 D_00472D00[];        /* bit flags */
extern s32 D_00472D10[];        /* a value per flag */
extern ScriptOp D_006E3870[];

/* 1 when the instruction opens an if-block (the opcodes in D_006E3640, ending with -1). */
extern s32 D_006E3640[];

/* Threads 1-3 and 5 start on the built-in idle scripts. */
extern u32 D_006E34F0[];

extern u8 D_0048AEA5[];

void initialize_128_room_shared_counter_rows_to_selected_policy_halfword_candidate(void);
void Script_LoadSceneTables(u32 *script);
void func_006CCEE0(s8 t);
void EvFlag_PutAsOurs(s32 id, s32 arg);
void PlayerFlag_Put(s32 id, s32 arg, s32 arg2);

void clear_active_byte_in_sixteen_interaction_records(void);

void clear_auxiliary_work_bits_for_type_b_collision_proxies_in_state_one(void);
void apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(s32 mode, s32 n);
void *memcpy(void *d, const void *s, u32 n);

/* Starts the room script: resets the threads' waits and queues, turns the header's offsets (and
   those of the tables 0x10-0x17) into pointers, and points threads 0 and 4 at their routines. */

/* likely: Script_SetUpRoom (high; resets the script threads and relocates the room script; not applied: src/shared/main calls it) */
void func_0065A370(void) {
    s32 i;
    s32 j;
    u32 *buf;
    u32 *t;

    D_0048BE70.wait[0] = 0;
    D_0048BE70.entry[0] = 0;
    D_00306590.unk28 = 1;
    D_0048BE70.entry[4] = 4;
    D_0048BE70.wait[4] = 0;
    for (i = 0; i < 3; i++) {
        D_0048BE70.unk90[i][0] = 0;
        D_0048BE70.unk90[i][1] = 0;
    }
    D_0048BE70.unkC8 = 0;
    D_0048BE70.unkCC = 0;
    D_0048BE70.unkD0 = 0;
    D_0048BE70.unkD4 = 0;
    for (i = 7; i >= 0; i--) {
        D_0048BE70.unkA8[i] = -1;
        D_0048BE70.unkD8[i] = i;
    }
    buf = (u32 *)D_00306590.script;
    for (i = 0; i < 0x20; i++) {
        if (buf[i] != 0) {
            buf[i] += (u32)buf;
        }
    }
    buf = (u32 *)D_00306590.script;
    for (i = 0x10; i < 0x18; i++) {
        t = (u32 *)buf[i];
        if (t != NULL) {
            for (j = 0; t[j] != 0; j++) {
                t[j] += (u32)buf;
            }
        }
    }
    D_0048BE70.pc[0] = (u32 *)buf[D_0048BE70.entry[0]];
    D_0048BE70.pc[4] = (u32 *)buf[D_0048BE70.entry[4]];
    D_0048BE70.base[0] = (u32 **)buf;
    D_0048BE70.base[4] = (u32 **)buf;
    initialize_128_room_shared_counter_rows_to_selected_policy_halfword_candidate();
    Script_LoadSceneTables(buf);
}

/* The room without a script: threads 0 and 4 run the empty one. */

/* likely: Script_SetUpEmpty (high; points threads 0 and 4 at the empty script; not applied: src/shared/main calls it) */
void func_0065A2B0(void) {
    s32 i;

    D_0048BE70.wait[0] = 0;
    D_0048BE70.wait[4] = 0;
    D_0048BE70.pc[0] = (u32 *)D_0023AD18;
    D_0048BE70.pc[4] = (u32 *)D_0023AD18;
    for (i = 0; i < 3; i++) {
        D_0048BE70.unk90[i][0] = 0;
        D_0048BE70.unk90[i][1] = 0;
    }
    D_0048BE70.unkC8 = 0;
    D_00306590.unk28 = 1;
    D_0048BE70.unkCC = 0;
    D_0048BE70.unkD0 = 0;
    D_0048BE70.unkD4 = 0;
    for (i = 7; i >= 0; i--) {
        D_0048BE70.unkA8[i] = -1;
        D_0048BE70.unkD8[i] = i;
    }
}

/* Copies the lists the script header's entries 8-11 and 14-15 point at into the scene's tables. */
#ifdef NON_MATCHING /* first draft; 46 instructions differ (original: 61) */
void Script_LoadSceneTables(u32 *script) {
    s32 k;
    s32 j;
    u16 *p;
    u16 v;

    for (k = 8; k < 0xC; k++) {
        p = (u16 *)script[k];
        if (k >= 0xA) {
            D_0048AC10.emType[k - 0xA] = p[0];
            D_0048AC10.unkDA4[k - 0xA] = p[1];
            p += 2;
        }
        for (j = 0; (v = *p) != 0xFF; j++) {
            p++;
            D_0048AC10.lists[k - 8][j] = v;
        }
    }
    for (k = 0xE; k < 0x10; k++) {
        p = (u16 *)script[k];
        for (j = 0; (v = *p) != 0xFFFF; j++) {
            p++;
            D_0048AC10.lists2[k - 0xE][j] = v;
        }
    }
    memset(D_0048A010, 0xFF, sizeof(D_0048A010));
}
#endif

/* Fills every room's 0x18 entries from the difficulty's table. */
void initialize_128_room_shared_counter_rows_to_selected_policy_halfword_candidate(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 0x80; i++) {
        for (j = 0x17; j >= 0; j--) {
            D_00470090.unk2F00[i][j] = D_006E36D0[D_0048C01A[0]].unk8;
        }
    }
}

/* Sets the script variable that entry i of the script's variable map (its header word 0x8004)
   names. */
void set_remapped_model_slot_style_word_candidate(u8 i, s32 v) {
    D_004709B0[(*(u8 **)(D_00306590.script + 0x8004))[i]] = v;
}

/* Clears flag n and its value. */
void unbind_model_slot_and_clear_external_pose_pointer(u8 n) {
    D_00472D00[n >> 5] &= ~(1 << (n & 0x1F));
    D_00472D10[n] = 0;
}

void Script_RunThread(s8 t) {
    u32 insn;
    u32 op;
    s32 r;

    op = is_idle();
    if (op == 1) {
        func_006CCEE0(t);
        return;
    }
    D_0048BE70.cur = t;
    if (D_00306590.unk28 == 0) {
        return;
    }
    D_0048BE70.unk78[(u8)t] = 0;
    for (;;) {
        insn = *D_0048BE70.pc[(u8)t];
        if (!((D_0048BE70.wait[(u8)t] != 0) ^ 1)) {
            D_0048BE70.wait[(u8)t]--;
            return;
        }
        op = insn & 0xFFFFFF;
        r = D_006E3870[op](D_0048BE70.pc[(u8)t] + 1);
        if (r == 2) {
            insn = *D_0048BE70.pc[(u8)t];
        } else if (op == 0xA) {
            return;
        } else if (op == 0xD) {
            return;
        }
        if (r == 0) {
            D_0048BE70.pc[(u8)t] += 1 << ((insn & 0xFF000000) >> 24);
        }
    }
}

/* Runs routine 0 of the room script on thread 0. */
void Script_RunRoomStart(void) {
    D_0048BE70.entry[0] = 0;
    D_0048BE70.pc[0] = ((u32 **)D_00306590.script)[D_0048BE70.entry[0]];
    Script_RunThread(0);
}

/* Runs routine 1 of the room script on thread 0. */
void Script_RunRoomRoutine1(void) {
    D_0048BE70.entry[0] = 1;
    D_0048BE70.pc[0] = ((u32 **)D_00306590.script)[D_0048BE70.entry[0]];
    Script_RunThread(0);
}

/* Counts down the script's eight delayed flags and sets each when its time is up (bit 15: a player
   flag, else an event flag). */
void Script_UpdateDelayedFlags(s32 arg) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_0048BE70.unkA8[i] > 0) {
            D_0048BE70.unkA8[i]--;
            if (D_0048BE70.unkA8[i] == 0) {
                if (D_0048BE70.unkB8[i] & 0x8000) {
                    PlayerFlag_Put(D_0048BE70.unkB8[i] & 0x7FFF, 1, 0);
                } else {
                    EvFlag_PutAsOurs(D_0048BE70.unkB8[i] & 0x7FFF, 1);
                }
            }
        }
    }
}

/* Each frame: the delayed flags, thread 0, clear_active_byte_in_sixteen_interaction_records, thread 1, then the zones of kind 11.
   After 2.5 hours (540000 frames) the game is over. */
void Script_Update(s32 arg) {
    if (D_0048BF60.unk18 >= 540000) {
        arg = 1;
        if (D_0048BF60.unkA7 == 0) {
            publish_forced_selected_actor_terminal_state_with_optional_partial_state_restore(1);
            return;
        }
    }
    Script_UpdateDelayedFlags(arg);
    Script_RunThread(0);
    clear_active_byte_in_sixteen_interaction_records();
    Script_RunThread(1);
    clear_auxiliary_work_bits_for_type_b_collision_proxies_in_state_one();
}

/* Skips n instructions. */
u32 *Script_SkipInstructions(u32 *pc, u32 n) {
    u32 i;

    for (i = 0; i < n; i++) {
        pc += SCRIPT_LEN(*pc);
    }
    return pc;
}

/* Whether insn opens an if-block (its opcode is in D_006E3640's list, ended by -1). */
s32 Script_IsIfInstruction(u32 insn) {
    s32 i;
    s32 v;

    for (i = 0; (v = D_006E3640[i]) != -1; i++) {
        if ((insn & 0xFFFFFF) == v) {
            return 1;
        }
    }
    return 0;
}

/* A false if: skips to the matching else (0xE4, run what follows) or endif (0xE5). */
void Script_SkipFalseIf(void) {
    s32 depth;
    u32 insn;
    u32 op;

    depth = D_0048BE70.unk78[(u8)D_0048BE70.cur];
    for (;;) {
        insn = *D_0048BE70.pc[(u8)D_0048BE70.cur];
        D_0048BE70.pc[(u8)D_0048BE70.cur] += SCRIPT_LEN(insn);
        insn = *D_0048BE70.pc[(u8)D_0048BE70.cur];
        D_0048BE70.unk78[(u8)D_0048BE70.cur] += Script_IsIfInstruction(insn);
        op = insn & 0xFFFFFF;
        if (op == 0xE4) {
            if (depth == D_0048BE70.unk78[(u8)D_0048BE70.cur]) {
                D_0048BE70.pc[(u8)D_0048BE70.cur] += SCRIPT_LEN(*D_0048BE70.pc[(u8)D_0048BE70.cur]);
                return;
            }
        }
        if (op == 0xE5) {
            if (depth == D_0048BE70.unk78[(u8)D_0048BE70.cur]) {
                D_0048BE70.unk78[(u8)D_0048BE70.cur]--;
                D_0048BE70.pc[(u8)D_0048BE70.cur] += SCRIPT_LEN(*D_0048BE70.pc[(u8)D_0048BE70.cur]);
                return;
            }
            D_0048BE70.unk78[(u8)D_0048BE70.cur]--;
        }
        if (op == 0xA) {
            D_0048BE70.unk78[(u8)D_0048BE70.cur] = 0;
            return;
        }
        if (op == 0xD) {
            D_0048BE70.unk78[(u8)D_0048BE70.cur] = 0;
            return;
        }
    }
}

/* At an else: skips to the matching endif. */
void Script_SkipElse(void) {
    s32 depth;
    u32 insn;
    u32 op;

    depth = D_0048BE70.unk78[(u8)D_0048BE70.cur];
    for (;;) {
        insn = *D_0048BE70.pc[(u8)D_0048BE70.cur];
        D_0048BE70.pc[(u8)D_0048BE70.cur] += SCRIPT_LEN(insn);
        insn = *D_0048BE70.pc[(u8)D_0048BE70.cur];
        D_0048BE70.unk78[(u8)D_0048BE70.cur] += Script_IsIfInstruction(insn);
        op = insn & 0xFFFFFF;
        if (op == 0xE5) {
            if (depth == D_0048BE70.unk78[(u8)D_0048BE70.cur]) {
                D_0048BE70.unk78[(u8)D_0048BE70.cur]--;
                D_0048BE70.pc[(u8)D_0048BE70.cur] += SCRIPT_LEN(*D_0048BE70.pc[(u8)D_0048BE70.cur]);
                return;
            }
            D_0048BE70.unk78[(u8)D_0048BE70.cur]--;
        }
        if (op == 0xA) {
            D_0048BE70.unk78[(u8)D_0048BE70.cur] = 0;
            return;
        }
        if (op == 0xD) {
            D_0048BE70.unk78[(u8)D_0048BE70.cur] = 0;
            return;
        }
    }
}

/* Starts threads 1-3 on the built-in idle script and thread 5 on the empty one. */
void Script_StartIdleThreads(void) {
    D_0048BE70.wait[1] = 0;
    D_0048BE70.wait[2] = 0;
    D_0048BE70.pc[1] = D_006E34F0;
    D_0048BE70.pc[5] = (u32 *)D_0023AD18;
    D_00306590.unk29 = 1;
    D_0048BE70.pc[2] = D_006E34F0;
    D_0048BE70.pc[3] = D_006E34F0;
    D_0048BE70.wait[3] = 0;
    D_0048BE70.wait[5] = 0;
}

/* Script flag n on. */
void set_scene_auxiliary_work_bit_by_signed_index_candidate(s32 n) {
    D_00719628[n / 32] |= 1 << (n % 32);
}

/* Script flag n off. */
void clear_scene_auxiliary_work_bit_by_signed_index_candidate(s32 n) {
    D_00719628[n / 32] &= ~(1 << (n % 32));
}

/* Sets or clears (bit 15) the script flag of each of the 8 words of row n of the room messages'
   table (0xFFFF: none). Mode 2 does nothing. */
#ifdef NON_MATCHING /* 7 of 38 differ: the original tests mode 2 before 1 and adds the row offset to message + base */
void apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(s32 mode, s32 n) {
    u16 *p;
    s32 i;
    s32 v;
    s32 id;

    switch (mode) {
    case 2:
        return;
    case 1:
    default:
        break;
    }
    p = ((u16 (*)[8])((u8 *)D_00306590.message + *(u16 *)D_00306590.message))[n];
    for (i = 0; i < 8; i++, p++) {
        v = *p;
        if (v != 0xFFFF) {
            id = v & 0x7FFF;
            if (v & 0x8000) {
                set_or_clear_auxiliary_spk_bit_from_boolean_argument_candidate(id, 1);
            } else {
                set_or_clear_auxiliary_spk_bit_from_boolean_argument_candidate(id, 0);
            }
        }
    }
}
#endif

/* Script flag n on or off. */
void set_or_clear_auxiliary_spk_bit_from_boolean_argument_candidate(s32 n, s32 on) {
    if (on) {
        set_scene_auxiliary_work_bit_by_signed_index_candidate(n);
    } else {
        clear_scene_auxiliary_work_bit_by_signed_index_candidate(n);
    }
}

/* The scene variant: byte (current room) of entry D_0048AEA5 of the script's table 0x18 (offsets
   ending with -1); -1 when there's none. */

/* likely: Script_GetSceneVariant (high; the scene variant from script table 0x18; not applied: src/shared/main calls it) */
s32 lookup_scene_auxiliary_resource_index_from_rdt_scenario_row_and_room_candidate(void) {
    u8 i;
    u8 *script = D_00306590.script;
    s32 n;
    s32 *table = ((s32 **)script)[0x18];

    if (table == NULL) {
        return -1;
    }
    for (n = 0; table[n] != -1; n++) {
    }
    i = D_0048AEA5[0];
    if (n < i) {
        return -1;
    }
    return (script + table[i])[D_00306590.unk1C];
}

/* Takes the room script (size bytes) into the script buffer at 0x8000, turns its 16 routine
   offsets into pointers and, online, starts threads 1 and 5 on routines 8 and 12. */
void Script_Load(void *src, u32 size) {
    u32 **tbl;
    s32 i;

    D_00306590.unk29 = 1;
    memcpy(D_00306590.script + 0x8000, src, size);
    tbl = (u32 **)(D_00306590.script + 0x8000);
    for (i = 0; i < 0x10; i++) {
        if (tbl[i] != NULL) {
            *(u32 *)&tbl[i] += (u32)tbl;
        }
    }
    if (is_idle() != 1) {
        D_0048BE70.wait[1] = 0;
        D_0048BE70.entry[1] = 8;
        D_0048BE70.pc[1] = tbl[8];
        D_0048BE70.entry[5] = 0xC;
        D_0048BE70.base[1] = tbl;
        D_0048BE70.wait[5] = 0;
        D_0048BE70.pc[5] = tbl[0xC];
        D_0048BE70.base[5] = tbl;
    }
}
