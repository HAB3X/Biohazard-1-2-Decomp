/* FILE 2 ONLY | engine > not sorted yet > helpers_own1_f2.c */
/* File 2's own copies of helpers that File 1 also has (their bytes differ), and the helpers only File 2 has: the
   scenario's named values, the start of in-game drawing, the ending movies' sounds, the record log, and the end of a
   game: its score, what it adds to the system save (the save file's records and unlocks), and the checks that unlock
   COLLECTION entries. Scenario 1 to 5 are the five main scenarios; the system save keeps two results blocks (0: games
   from the results screen, 1: games from the offline screens).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "world_state.h"
#include "model.h"
#include "object.h"
#include "syssave.h"
#include "game.h"
#include "recordlog.h"
#include "partner_ai_talking.h"
#include "engine_decls.h"
#include "engine_movies_decls.h"
#include "engine_starting_up_decls.h"
#include "shared_decls.h"
#include "collection_f2.h"
#include "sce.h"
#include "game_setup.h"
#include "neptune_shark.h"
#include "partner_ai_file2.h"
#include "engine_not_sorted_yet_f2_decls.h"
#include "boot_info.h"

typedef struct {
    s16 a, b, c, d;
} Angles4;

/* A name and its value; by stage, a list of them (f2_D_00359CD0, -1 ends). */
typedef struct {
    char *name;
    u8 value;
} NameValue;

typedef struct {
    s32 stage;
    NameValue *list;
} StageNames;

extern StageNames f2_D_00359CD0[];
char D_0035F820[] = "demo\\s062600a.adx";
char D_0035F840[] = "%ss062500%s.adx";
extern u8 gSuspendedGame[];
char *strcpy(char *d, const char *s);
s32 sprintf(char *s, const char *fmt, ...);
void prepare_stream_channel_afs_start(s32 a, s32 b, char *name, s32 c);

s32 register_unique_render_callback_up(s32 *);
extern s32 draw_message_screen[];
void play_movie_sound(s32 n);

void func_00344AE0(void);
void Ingame_StartDrawingF2(void);
void MsgScreen_StartDrawing(void);
void Ending_Start(s32 arg0);


/* Looks up a message movie's file number by its name for the current scenario (the table f2_D_00359CD0 holds, per
   scenario, a list of movie names and their file numbers in the movie archive) and returns it; -1 when the scenario
   has no list or the name is not in it. The name says "stage", but each list is a scenario's. Runs when File 2 plays
   a message scene's movies (Movie_PlayMessageMoviesF2).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 get_stage_list_value(char *name) {
    char buf[256];
    StageNames *s;
    NameValue *e;

    /* Find the current scenario's list (a negative scenario ends the table). */
    for (s = f2_D_00359CD0, e = NULL; s->stage >= 0; s++) {
        if (s->stage == gOptionsScenario[0]) {
            e = s->list;
            break;
        }
    }
    if (e == NULL) {
        return -1;
    }
    /* Find the name in it. */
    for (; e->name != NULL; e++) {
        strcpy(buf, e->name);
        if (strcmp(buf, name) == 0) {
            return e->value;
        }
    }
    return -1;
}

/* Runs func_1D30E0, an empty function in File 2's main program (File 2's copy of Ingame_RunEmptyHook; func_1D30E0 is
   the short name of func_001D30E0 in stubs_f2.c). It does nothing. Runs every frame of play, from
   Ingame_RenderFrameF2.
   Games: File 2 only.
   Versions: Japanese. */
void func_00344AE0(void) {
    func_1D30E0();
}

/* Starts drawing a game in File 2: clears the frame's drawing jobs and the shadow list, takes the screen-sized block
   of graphics memory the in-game pictures (drop shadows and the like) use (Movie_SetFullScreenVram), hands each frame
   to Ingame_RenderFrameF2, and resets the message list and the camera. No code we have calls it by name yet; by its
   steps it runs as play starts.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Ingame_StartDrawingF2(void) {
    clear_frame_callbacks();
    clear_shadow_queue();
    Movie_SetFullScreenVram();
    register_unique_render_callback_up(Ingame_RenderFrameF2);
    start_message_queue();
    Camera_SetDefaults();
}

/* Starts drawing the message screen in File 2: clears the frame's drawing jobs and the shadow list, takes the
   in-game pictures' block of graphics memory (as Ingame_StartDrawingF2), hands each frame to draw_message_screen,
   and resets the message list; the camera is left as it is. No code we have calls it by name yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MsgScreen_StartDrawing(void) {
    clear_frame_callbacks();
    clear_shadow_queue();
    Movie_SetFullScreenVram();
    register_unique_render_callback_up(draw_message_screen);
    start_message_queue();
}

/* Works out the up-down and left-right angles from character a to character b (65,536, 0x10000, is one full turn)
   and writes them to ang. Does nothing unless both are in the game. No code we have calls it by name yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void get_angles_between_actors(DrawObjFull *a, DrawObjFull *b, s16 *ang) {
    Angles4 out;

    if (a != NULL && b != NULL && a->active != 0 && b->active != 0) {
        Geom_PitchAndHeadingTo((s16 *)&out, a->pos, b->pos);
        *(Angles4 *)ang = out;
    }
}

/* An object queued with the position it was queued at. */
typedef struct {
    void *obj;
    f32 pos[3];
} QueuedObj;

extern QueuedObj D_00541470[0x10];

/* Adds a character (obj) to the list of drop shadows drawn this frame (16 at most), with the light's place at that
   moment (D_003134D0, the place of the light the shadows fall from). Returns 1 when it was added; 0 when shadows are
   off (the switch D_003137B2), during the first two steps of game state 4 (not identified yet), or when the list is
   full. Runs every frame for each character the lights code picks for a shadow (choose_actor_auxiliary_geometry);
   you see its shadow on the floor.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 queue_drop_shadow(void *obj) {
    /* Shadows are off. */
    if (D_003137B2[0] != 0) {
        return 0;
    }
    if (gGame.state == 4) {
        if (gGame.step == 0 || gGame.step == 1) {
            return 0;
        }
    }
    /* Work out which way the shadow's faces point, then add it with the light's place. */
    compute_shadow_normals(obj);
    if ((u32)D_0024B000 < 0x10) {
        D_00541470[D_0024B000].obj = obj;
        D_00541470[D_0024B000].pos[0] = D_003134D0[0];
        D_00541470[D_0024B000].pos[1] = D_003134D0[1];
        D_00541470[D_0024B000].pos[2] = D_003134D0[2];
        D_0024B000++;
        return 1;
    }
    return 0;
}

/* Starts the sound of ending movie n (0 to 8) on music stream 0 and its subtitles. Movie 8 has its own file
   (demo\s062600a.adx); the others are s062500 plus a letter (a for 0, b for 1 ...), in the folder D_0035F850 names.
   After ending 9 was chosen (D_0024B044) it always plays movie 8's sound. Runs as an ending starts (Ending_Start).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void play_movie_sound(s32 n) {
    char letter[8];
    char name[256];
    char *path;

    if (D_0024B044 != 0) {
        n = 8;
    }
    if (n == 8) {
        strcpy(name, D_0035F820);
        path = name;
    } else {
        letter[0] = n + 'a';
        letter[1] = 0;
        sprintf(name, D_0035F840, D_0035F850, letter);
        path = name;
    }
    prepare_stream_channel_afs_start(0, 0, path, 0);
    start_timed_text(n);
}

/* Plays ending movie n (0: the default one, with no sound of its own) and starts its sound first; you see the
   scenario's ending. Keeps whether ending 9 was chosen (the switch D_0024B044) for play_movie_sound. Runs when the
   ending scene's music starts (start_scene_music).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Ending_Start(s32 arg0) {
    if (arg0 == 9) {
        D_0024B044 = 1;
    } else {
        D_0024B044 = 0;
    }
    if (arg0 != 0) {
        play_movie_sound(arg0 - 1);
    }
    play_ending_movie(arg0);
}

/* Answers 1 when scenario n is one of the bonus scenarios: Showdown 1, 2 or 3 (21, 22, 23) or Elimination 3, 1 or 2
   (27, 29, 30; include/enums/scenario.h), else 0. The select screens, the loading screen's text and the players'
   set-up ask it, because those scenarios are played differently from the story ones.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Scenario_IsSpecial(s32 n) {
    return n == 0x15 ? 1 : n == 0x16 ? 1 : n == 0x17 ? 1 : n == 0x1B ? 1 : n == 0x1D ? 1 : n == 0x1E;
}

s32 does_object_match_char_id(DrawObjFull *o, u16 id);

/* Copies the game's record log (the list of things that happened, for the results screen) into the saved list
   (D_00866EC0, up to 2 KB) and counts them in D_0024B544. File 2's changes to File 1's Records_CopyLog: a player's
   record of kind 12 (0xC) is kept only once, and of the records of kind 13 (0xD, or, when there are none, kind 38,
   0x26) that are at level 2 only the last is kept, at the end of the list. What those kinds record is not known yet.
   Runs at the end of a game, when its results go into the system save (Results_AddToSystemSave).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Records_CopyLogF2(void) {
    RecordNode *n;
    RecordNode *last26;
    RecordNode *lastD;
    SavedRecord *s = D_00866EC0;
    s32 i;
    u8 found26;
    u8 foundD;
    u8 again;
    u8 seen[4];

    memset(s, 0, 0x800);
    D_0024B544 = 0;
    found26 = 0;
    foundD = 0;
    seen[0] = seen[1] = seen[2] = seen[3] = 0;
    /* Only when the log has entries (0x80 free slots: empty). */
    if (gRecordFreeCount != 0x80) {
        n = gRecordFirst;
        while (n != NULL) {
            /* Entry 0x26 at level 2: only remember the last one. */
            if (n->id == 0x26 && n->used == 2) {
                last26 = n;
                n = n->next;
                found26 = 1;
                continue;
            }
            /* Entry 0xC: find whose it is and skip it when that player has one already. */
            if (n->id == 0xC) {
                again = 0;
                for (i = 0; i < 4; i++) {
                    if (gPlayers[i].active != 0 && does_object_match_char_id(&gPlayers[i], n->unk12)) {
                        if (seen[i] != 0) {
                            again = 1;
                        } else {
                            seen[i] = 1;
                        }
                        break;
                    }
                }
                if (again) {
                    n = n->next;
                    continue;
                }
            }
            /* Entry 0xD at level 2: only remember the last one. */
            if (n->id == 0xD && n->used == 2) {
                lastD = n;
                n = n->next;
                foundD = 1;
                continue;
            }
            /* Any other entry: copy it. */
            SaveRecordNode(s, n);
            s++;
            n = n->next;
            D_0024B544++;
        }
        /* Last, add the remembered 0xD entry, or else the 0x26 entry. */
        if (foundD) {
            SaveRecordNode(s, lastD);
            D_0024B544++;
        } else if (found26) {
            SaveRecordNode(s, last26);
            D_0024B544++;
        }
    }
}

/* Answers 1 when character o is the one id names, else 0. id holds two numbers: its last three hex digits are a
   person's model number (0: none), its first hex digit the player character's number, which counts only when the
   model number is 0 and the character has no person model. Records_CopyLogF2 uses it to find whose record it is.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 does_object_match_char_id(DrawObjFull *o, u16 id) {
    u8 kind = (id & 0xF000) >> 12;
    s32 n = id & 0xFFF;
    u16 held;

    if (n == 0) {
        if (o->npcModel == 0 && o->character == kind) {
            return 1;
        }
    } else if ((held = o->npcModel) != 0 && held == n) {
        return 1;
    }
    return 0;
}

/* Clears the suspended game (the saved game in progress, gSuspendedGame, 30 KB, 0x7800 bytes). No code we have calls
   it by name yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void SuspendedGame_Clear(void) {
    memset(gSuspendedGame, 0, 0x7800);
}

/* The finished game's records (record_log.c clears them), as File 2's scores and results read them. */
typedef struct {
    s32 unk0;           /* 0x00 */
    u32 total;          /* 0x04: the score (Score_CalcScenarioF2 or Score_CalcTotalF2) */
    u32 unk8[4];        /* 0x08 */
    u32 slotTally[8];   /* 0x18: a tally per slot */
    u16 unk38[6];       /* 0x38 */
    u8 unk44;
    u8 unk45;
    u8 cleared;         /* 0x46: the scenario was cleared */
    u8 unk47;
    s32 found[2];       /* 0x48: a bit per item kind found */
    u32 points;         /* 0x50: the points scored (D_003896A0) */
    u8 itemKinds;       /* 0x54: kinds of item in the scenario (D_003896A4) */
    u8 newBestScore;    /* 0x55: set for a new best score */
    u8 newBestTime;     /* 0x56: set for a new best time */
    u8 unk57;
    u16 unk58;          /* 0x58: bits for what the game unlocked (0x10: stage 5) */
} ScoreRecords;

extern ScoreRecords gScoreRecords;

/* The record these entries are kept in, as far as they set it. */
typedef struct {
    u8 unk0[0x8];
    u8 unk8[0x23 - 0x8];
    u8 unk23;               /* 0x023 */
    u8 unk24;
    u8 unk25;               /* 0x025 */
    u8 unk26[0xA28 - 0x26];
    u32 cleared0;           /* 0xA28: player[0].cleared[0], a bit per scenario cleared */
    u8 unkA2C[0x138C - 0xA2C];
    u32 cleared1;           /* 0x138C: player[1].cleared[0] */
    u8 unk1390[0x13A8 - 0x1390];
    u32 fresh[5][5];        /* 0x13A8: by kind, a bit per entry got and not yet shown */
    u32 got[5][5];          /* 0x140C: by kind, a bit per entry got */
} EntryRecord;

void unlock_collection_entry(EntryRecord *r);

#pragma push
#pragma optimization_level 4
/* Adds a finished game to the system save's results block: block 0 from the results after a game, block 1 from the
   offline screens. It adds the time played, the tallies, the virus percent, the games played and cleared at the
   difficulty, the best time and score, the files and items found, and opens scenario 5 once scenarios 1 to 4 are
   cleared. The score goes in gScoreRecords.total. For block 0 in an online game (get_session_mode_byte() answers 1) it
   also tells the session about the players, copies the record log and unlocks the COLLECTION entry for a clear. Values
   are capped (9999 for counts, others near their limits) so they never run over. Runs once as a results screen opens
   after a game (ResultScreen_Init, the offline ResultsScreen_Init, init_single_text_screen); what you see is the
   records and unlocks on the records screens later.

   Steps: the session's players, the score, the block's totals, games by character, files and items, the scenario's
   games played, then for a clear: games cleared, the scenario's unlock, scenario 5, the best time and clears by
   character; last the best score, the record log and the unlocks.
   Name: worked out from what it does.

   match: built at optimisation level 4, as the original was, so the program comes out the same.

   Games: File 2 only.
   Versions: Japanese. */
void Results_AddToSystemSave(u8 block) {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)  /* match: this order sets the registers. */
    s32 i;
    DrawObjFull *p;
#else
    DrawObjFull *p;
    s32 i;
#endif
    GameState *g = &gGame;
    SystemSave *save = &gSystemSave;
    ScoreRecords *rec = &gScoreRecords;
    u16 stage;
    s32 k;
    s32 any;
    s32 all;
    s32 bit;
    s32 j;
    StageRecords *r;

    gScoreRecords.newBestScore = 0;
    gScoreRecords.newBestTime = 0;
    gScoreRecords.unk58 = 0;
    stage = D_00308076[0];
    /* Block 0 online: tell the session each player's state (two of the player's values, unkBB4 and unkB98, not
       identified yet). */
    if (block == 0 && get_session_mode_byte() == 1) {
        for (i = 0; i < gCharacterCount; i++) {
            p = &gPlayers[i];
            MatchPlayer_SetStateByCode(can_show_player(p) & 0xFF, p->unkBB4, (s8)p->unkB98);
        }
    }
    /* The score: block 0 uses the scenario score, block 1 the total score. */
    if (block == 0) {
        rec->total = Score_CalcScenarioF2(stage);
        if (get_session_mode_byte() == 1) {
            clamp_time_value(rec->total);
        }
    } else {
        rec->total = Score_CalcTotalF2(stage);
    }
    /* Add the time played, the first tally and the eight slot tallies. The caps: 1,080,043,256 (0x405F76F8; counted
       in frames at 30 a second that is about 10,000 hours) and 999,999,900 (0x3B9AC99C). */
    save->player[block].time += g->unkC8;
    save->player[block].time = AT_MOST(save->player[block].time, 0x405F76F8);
    save->player[block].unk4 += rec->unk0;
    save->player[block].unk4 = AT_MOST(save->player[block].unk4, 0x3B9AC99C);
    for (i = 0; i < 8; i++) {
        save->player[block].unk908[i] += rec->slotTally[i];
        save->player[block].unk908[i] = AT_MOST(save->player[block].unk908[i], 0x405F76F8);
    }
    /* Add the four other tallies and the virus percent. */
    for (i = 0; i < 4; i++) {
        save->player[block].unk92C[i] += rec->unk8[i];
        save->player[block].unk92C[i] = AT_MOST(save->player[block].unk92C[i], 99999999);
    }
    save->player[block].virusPercentSum += (s32)Player_GetVirusPercent();
    save->player[block].virusPercentSum = AT_MOST(save->player[block].virusPercentSum, 999999999);
    /* Add the six counts, each capped at 9999. */
    save->player[block].unk93C[0] += rec->unk38[0];
    save->player[block].unk93C[0] = FROM_0_TO(save->player[block].unk93C[0], 9999);
    save->player[block].unk93C[1] += rec->unk38[1];
    save->player[block].unk93C[1] = FROM_0_TO(save->player[block].unk93C[1], 9999);
    save->player[block].unk93C[2] += rec->unk38[2];
    save->player[block].unk93C[2] = FROM_0_TO(save->player[block].unk93C[2], 9999);
    save->player[block].unk93C[3] += rec->unk38[3];
    save->player[block].unk93C[3] = FROM_0_TO(save->player[block].unk93C[3], 9999);
    save->player[block].unk93C[4] += rec->unk38[4];
    save->player[block].unk93C[4] = FROM_0_TO(save->player[block].unk93C[4], 9999);
    save->player[block].unk93C[5] += rec->unk38[5];
    save->player[block].unk93C[5] = FROM_0_TO(save->player[block].unk93C[5], 9999);
    /* One more game for the player's character (slot 8 for a player with unkBB4 set). */
    if (gPlayers[gGame.playerNo].unkBB4 != 0) {
        save->player[block].gamesAs[8]++;
        save->player[block].gamesAs[8] = FROM_0_TO(save->player[block].gamesAs[8], 9999);
    } else {
        save->player[block].gamesAs[gPlayers[gGame.playerNo].unkB98]++;
        save->player[block].gamesAs[gPlayers[gGame.playerNo].unkB98] =
            FROM_0_TO(save->player[block].gamesAs[gPlayers[gGame.playerNo].unkB98], 9999);
    }
    /* Mark every file (document) the player read. */
    for (i = 0; i < gWorldState.fileCount; i++) {
        u16 id = gWorldState.files[i];

        save->facts[id / 32] |= 1 << (id % 32);
    }
    /* Mark the items found and add the score to both score totals. */
    save->itemBits[stage][0] |= rec->found[0];
    save->itemBits[stage][1] |= rec->found[1];
    save->itemCount[stage] = gScoreRecords.itemKinds;
    save->unk4 += rec->total;
    save->unk4 = AT_MOST(save->unk4, 999999999);
    save->unk0 += rec->total;
    save->unk0 = AT_MOST(save->unk0, 999999999);
    /* One more game played at this difficulty. */
    r = &save->player[block].stage[stage];
    r->plays[gGame.difficulty % 4]++;
    r->plays[gGame.difficulty % 4] = FROM_0_TO(r->plays[gGame.difficulty % 4], 9999);
    if (block == 0 && get_session_mode_byte() == 1) {
        set_session_time_clamped(0);
    }
    /* A clear: */
    if (rec->cleared != 0) {
        /* One more clear, and mark the scenario cleared in both blocks. */
        r->clears[gGame.difficulty % 4]++;
        r->clears[gGame.difficulty % 4] = FROM_0_TO(r->clears[gGame.difficulty % 4], 9999);
        j = stage;
        bit = 1 << (j & 0x1F);
        save->player[1].cleared[j >> 5] |= bit;
        save->player[0].cleared[j >> 5] |= bit;
        /* Clearing scenario 6 to 11 unlocks its COLLECTION entry (list 4). */
        if (j >= 6 && j < 12) {
            bit = 0x20 << (j - 6);
            save->fresh[4][0] |= bit;
            save->got[4][0] |= bit;
        }
        /* Scenario 5 opens once scenarios 1 to 4 each have a clear in either block. */
        if (!(save->player[1].cleared[0] & 0x20) || !(save->player[0].cleared[0] & 0x20)) {
            all = 1;
            for (j = 1; j < 5; j++) {
                any = 0;
                for (k = 0; k < 4; k++) {
                    any |= save->player[1].stage[j].clears[k] | save->player[0].stage[j].clears[k];
                }
                if (any == 0) {
                    all = 0;
                    j = 5;
                }
            }
            if (all != 0) {
                save->player[1].cleared[0] |= 0x20;
                save->player[0].cleared[0] |= 0x20;
                rec->unk58 |= 0x10;
            }
        }
        /* Two more counts kept for a clear. */
        if (rec->unk44 == 0) {
            r->unk80[gGame.difficulty % 4]++;
        }
        r->unk80[gGame.difficulty % 4] = FROM_0_TO(r->unk80[gGame.difficulty % 4], 9999);
        if (rec->unk45 == 0) {
            r->unk88[gGame.difficulty % 4]++;
        }
        r->unk88[gGame.difficulty % 4] = FROM_0_TO(r->unk88[gGame.difficulty % 4], 9999);
        /* A faster clear (or the first) is the new best time. */
        if (r->bestTime[gGame.difficulty % 4] != 0) {
            if (g->playFrames < r->bestTime[gGame.difficulty % 4]) {
                r->bestTime[gGame.difficulty % 4] = g->playFrames;
                r->bestTime[gGame.difficulty % 4] = AT_MOST(r->bestTime[gGame.difficulty % 4], 0x405F76F8);
                rec->newBestTime = 1;
            }
        } else {
            r->bestTime[gGame.difficulty % 4] = g->playFrames;
            r->bestTime[gGame.difficulty % 4] = AT_MOST(r->bestTime[gGame.difficulty % 4], 0x405F76F8);
            rec->newBestTime = 1;
        }
        if (block == 0 && get_session_mode_byte() == 1) {
            set_session_time_clamped(g->playFrames);
        }
        /* One more clear: in unk70 when the player's unkBB4 is set (not identified yet; gamesAs keeps such players
           apart too), else for the player's character (clearsAs, by character number unkB98). */
        if (gPlayers[gGame.playerNo].unkBB4 != 0) {
            r->unk70[gGame.difficulty % 4]++;
            r->unk70[gGame.difficulty % 4] = FROM_0_TO(r->unk70[gGame.difficulty % 4], 9999);
        } else {
            r->clearsAs[gPlayers[gGame.playerNo].unkB98][gGame.difficulty % 4]++;
            r->clearsAs[gPlayers[gGame.playerNo].unkB98][gGame.difficulty % 4] =
                FROM_0_TO(r->clearsAs[gPlayers[gGame.playerNo].unkB98][gGame.difficulty % 4], 9999);
        }
    } else {
        /* Not cleared: the two clear counts are marked as missed. */
        rec->unk44 = rec->unk45 = 1;
    }
    /* A higher score is the new best score. */
    if (r->bestScore[gGame.difficulty % 4] < rec->total) {
        r->bestScore[gGame.difficulty % 4] = rec->total;
        rec->newBestScore = 1;
    }
    if (block == 0 && get_session_mode_byte() == 1) {
        Records_CopyLogF2();
    }
    /* Check every unlock's conditions. */
    Unlocks_CheckAll(save);
    if (block == 0 && get_session_mode_byte() == 1 && rec->cleared != 0) {
        unlock_collection_entry((EntryRecord *)save);
    }
}
#pragma pop

/* Answers 0 only when the game was cleared, scenario 5 is chosen and results block 1 has exactly one clear of it (this
   first clear); else 1. No code we have calls it by name yet, so what the answer changes in the game is not known.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_0034FD70(void) {
    s32 i;
    s32 sum;

    if (D_00389696[0] == 0) {
        return 1;
    }
    if (D_00308076[0] != 5) {
        return 1;
    }
    for (sum = 0, i = 0; i < 4; i++) {
        sum += gSystemSave.player[1].stage[D_00308076[0]].clears[i];
    }
    return sum != 1;
}

extern u32 D_003896A0[];            /* (inside gScoreRecords) the points scored */
f32 flFraction(f32 x);
f32 Score_GetTimeFactorF2(u8 mode, u8 k);

u32 Char_IsOutOfGame(DrawObjFull *p, s32 a);
s32 func_001B0420(void);

/* Works out the game's total score (File 2's version of Score_CalcTotal) for scenario k: points plus 10 per file read,
   plus 500 for a clear (100 in scenario 3 once the scenario's event switch 0x80000 is on, in D_00389698), plus 10 per
   point of the player's points in scenarios 6 to 8; then times the difficulty's factor, the group's factor (by how
   many partners are out), the clear counts' factor, the time factor, the rate, and last the extra factor D_002492C0
   when func_001B0420 answers yes (the options' setting at byte 0xB). The rate is D_00249154 when switch 1 of the game's
   settings word gGame.unkC6 is on, doubled when its switch 8 is on, and 0 for scenario 0. What those switches are is
   not known yet. Rounds to the nearest whole number. Runs at the end of a game, for the offline results
   (Results_AddToSystemSave, block 1).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Score_CalcTotalF2(u8 k) {
    ScoreRecords *rec = &gScoreRecords;
    f32 bonus;
    f32 share;
    f32 group;
    f32 time;
    f32 scale;
    f32 points;
    f32 facts;
    f32 rate;
    f32 extra;
    u8 down;
    u8 flags;
    s32 id;
    f32 total;
    f32 last;
    s32 score;

    points = D_003896A0[0];
    facts = 10.0f * D_00490109[0];
    scale = f2_D_0035B6C0[gGame.difficulty % 4];
    extra = 0.0f;
    flags = 0;
    /* A clear (D_00389696 is gScoreRecords.cleared): the clear bonus. */
    if (D_00389696[0] != 0) {
        extra = 500.0f;
        id = k;
        if (id == 3 && (D_00389698[0] & 0x80000)) {
            extra = 100.0f;
        }
        /* The group factor: scenarios 6 to 11 use row 5; else by the partner mode (D_00308075), one more row for each
           partner who is out of the game. */
        if ((id == 9) | (id == 10) | (id == 11) | (id == 7) | (id == 6) | (id == 8)) {
            down = 5;
        } else {
            switch (D_00308075[0]) {
            case 0:
                down = 5;
                break;
            case 1:
                down = 3;
                if (Char_IsOutOfGame(D_0047CE30, 0) != 0) {
                    down++;
                }
                break;
            case 2:
                down = 0;
                if (Char_IsOutOfGame(D_0047CE30, 0) != 0) {
                    down++;
                }
                if (Char_IsOutOfGame(D_0047DF30, 0) != 0) {
                    down++;
                }
                break;
            default:
                down = 6;
                break;
            }
        }
        /* The clear counts' factor row (f2_D_0035B6A0) from the two clear bits. */
        if (rec->unk44 == 0) {
            flags |= 1;
        }
        if (rec->unk45 == 0) {
            flags |= 2;
        }
    } else {
        down = 6;
    }
    group = f2_D_0035B6E0[down];
    share = f2_D_0035B6A0[flags];
    time = Score_GetTimeFactorF2(1, k);
    /* The rate: D_00249154 with bit 0x1, doubled with bit 0x8, nothing in scenario 0. */
    rate = (gGame.unkC6 & 1) ? D_00249154 : 1.0f;
    if (gGame.unkC6 & 8) {
        rate *= 2.0f;
    }
    if (k == 0) {
        rate *= 0.0f;
    }
    /* Scenarios 6 to 8 add 10 per point. */
    if ((u32)(k - 6) <= 1 || k == 8) {
        bonus = 10.0f * (f32)(u32)gWorldState.points[gGame.playerNo];
    } else {
        bonus = 0.0f;
    }
    /* One more factor (D_002492C0) when func_001B0420 answers yes. */
    last = func_001B0420() != 0 ? D_002492C0 : 1.0f;
    total = last * (rate * (share * (time * (scale * (group * (bonus + (extra + (points + facts))))))));
    score = total;
    /* Round to the nearest whole number. */
    if (!(flFraction(total) < 0.5f)) {
        score++;
    }
#ifdef VERSION_F2_PAL
    score = FROM_0_TO(score, 99999999);
#endif
    return score;
}

/* Works out the game's scenario score (File 2's version of Score_CalcScenario) for scenario k: points plus 10 per file
   read, plus 500 for a clear (100 in scenario 3 once the scenario's event switch 0x80000 is on), plus 10 per point in
   scenarios 6 to 8; then times the difficulty's factor, the time factor, the clear counts' factor and the rate
   (D_002492C0 when switch 1 of the game's settings word gGame.unkC6 is on, doubled when its switch 8 is on; what they
   are is not known yet), and D_00308095 tenths when that value is set (not identified yet). Rounds to the nearest
   whole number. Runs at the end of a game, for the results after it (Results_AddToSystemSave, block 0).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Score_CalcScenarioF2(u8 k) {
    ScoreRecords *rec = &gScoreRecords;
    f32 facts;
    f32 extra;
    f32 scale;
    f32 points;
    u8 flags;
    f32 time;
    f32 share;
    f32 rate;
    f32 bonus;
    f32 tenths;
    f32 total;
    s32 score;

    points = D_003896A0[0];
    facts = 10.0f * D_00490109[0];
    scale = f2_D_0035B6D0[gGame.difficulty % 4];
    extra = 0.0f;
    flags = 0;
    /* A clear: the clear bonus and the two clear bits. */
    if (D_00389696[0] != 0) {
        extra = 500.0f;
        if (k == 3 && (D_00389698[0] & 0x80000)) {
            extra = 100.0f;
        }
        if (rec->unk44 == 0) {
            flags |= 1;
        }
        if (rec->unk45 == 0) {
            flags |= 2;
        }
    }
    /* The time factor and the rate. */
    time = Score_GetTimeFactorF2(0, k);
    rate = (gGame.unkC6 & 1) ? D_002492C0 : 1.0f;
    share = f2_D_0035B6B0[flags];
    if (gGame.unkC6 & 8) {
        rate *= 2.0f;
    }
    /* Scenarios 6 to 8 add 10 per point. */
    if ((u32)(k - 6) <= 1 || k == 8) {
        bonus = 10.0f * (f32)(u32)gWorldState.points[gGame.playerNo];
    } else {
        bonus = 0.0f;
    }
    /* D_00308095 tenths when set, else 1. */
    tenths = D_00308095[0] != 0 ? (f32)(u32)D_00308095[0] / 10.0f : 1.0f;
    total = tenths * (rate * (share * (time * (scale * (bonus + (extra + (points + facts)))))));
    score = total;
    /* Round to the nearest whole number. */
    if (!(flFraction(total) < 0.5f)) {
        score++;
    }
#ifdef VERSION_F2_PAL
    score = FROM_0_TO(score, 99999999);
#endif
    return score;
}

/* Answers how many of every 100 games the player cleared (results block player), over all 16 scenarios and 4
   difficulties; 0 when no game was played. The records screen shows it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 Records_GetClearRate(u8 player) {
    s32 plays;
    s8 rate;
    s32 clears;
    s32 i;
    s32 j;

    rate = 0;
    clears = 0;
    plays = 0;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            plays += gSystemSave.player[player].stage[i].plays[j];
            clears += gSystemSave.player[player].stage[i].clears[j];
        }
    }
    if (plays != 0) {
        rate = clears * 100 / plays;
    }
    return rate;
}

/* Counts the games the player (results block) played over all scenarios and difficulties. get_shot_tally_percents
   uses it for the records screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline u32 CountPlaysS16(u8 player) {
    u32 plays = 0;
    s16 i;
    s16 j;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            plays += gSystemSave.player[player].stage[i].plays[j];
        }
    }
    return plays;
}

/* Turns the player's eight slot tallies (the records' tallies added each game, unk908; what they count is not proven:
   the name's "shot" is a guess) into percentages for the records screen: the second to the eighth get each slot's
   share, the first gets what is left of 100. All stay 0 when no game was played. Runs when the play summary page of
   the records screen is filled (fill_play_summary_menu).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void get_shot_tally_percents(u8 player, u8 *out) {
    u32 total;
    s16 rest;
    s16 i;
    SystemSave *save = &gSystemSave;

    memset(out, 0, 8);
    if (CountPlaysS16(player) != 0) {
        total = 0;
        for (i = 0; i < 8; i++) {
            total += save->player[player].unk908[i];
        }
        rest = 100;
        if (total != 0) {
            for (i = 1; i < 8; i++) {
                out[i] = save->player[player].unk908[i] * 100 / total;
                rest -= out[i];
            }
            rest = PERCENT(rest);
        }
        out[0] = rest;
    }
}

/* Turns the player's games by character (nine counts: the eight characters, and games by a player whose unkBB4 is
   set, not identified yet) into percentages for the records screen. What rounding leaves of 100 is added to the
   largest. Runs when the play summary page of the records screen is filled (fill_play_summary_menu).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Records_GetCharacterPercents(u8 player, u8 *out) {
    s32 total = 0;
    s32 i;
    SystemSave *save = &gSystemSave;
    u8 rest;
    u8 k;

    for (i = 0; i < 9; i++) {
        total += save->player[player].gamesAs[i];
    }
    memset(out, 0, 9);
    if (total != 0) {
        rest = 100;
        for (i = 0; i < 9; i++) {
            u8 *p = &out[i];

            *p = save->player[player].gamesAs[i] * 100 / total;
            *p = PERCENT(*p);
            rest -= *p;
        }
        /* @bug: meant to find the largest share, it keeps the last one larger than its neighbour
           before it. */
        /* Give the rounding's rest to one share. */
        for (k = 0, i = 0; i < 8; i++) {
            if (out[i] < out[i + 1]) {
                k = i + 1;
            }
        }
        out[k] += rest;
    }
}

/* Turns the player's four other tallies (unk92C: four counts added each game; what they count is not known yet) into
   percentages for the records screen: the first three get their share and the fourth what is left of 100. Runs when
   the player records page is filled (fill_player_records_menu).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Save_GetTallyPercents(u8 player, u8 *out) {
    u32 total = 0;
    s32 i;
    SystemSave *save = &gSystemSave;
    u8 rest;

    for (i = 0; i < 4; i++) {
        total += save->player[player].unk92C[i];
    }
    memset(out, 0, 4);
    if (total != 0) {
        rest = 100;
        for (i = 0; i < 3; i++) {
            u8 *p = &out[i];

            *p = save->player[player].unk92C[i] * 100 / total;
            *p = PERCENT(*p);
            rest -= *p;
        }
        out[3] = rest;
    }
}

/* Counts the games the player (results block) played over all scenarios and difficulties. The same count as
   CountPlaysS16, with other loop counters; Records_GetAverageVirusPercent uses it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline u32 CountPlays(u8 player) {
    u32 plays = 0;
    s32 i;
    s32 j;
    SystemSave *save = &gSystemSave;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            plays += save->player[player].stage[i].plays[j];
        }
    }
    return plays;
}

/* Answers the player's average virus percent per game (at most 100) for the records screen; 0 when no game was played.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 Records_GetAverageVirusPercent(u8 player) {
    u32 plays = CountPlays(player);
    u8 r = 0;

    if (plays != 0) {
        r = gSystemSave.player[player].virusPercentSum / plays;
        r = PERCENT(r);
    }
    return r;
}

f32 f2_D_0035B700[8] = { 1.0f, 1.5f, 1.70000005f, 1.79999995f, 2.0f, 2.20000005f, 2.5f, 0.0f };
f32 f2_D_0035B720[8] = { 1.0f, 2.5f, 2.79999995f, 3.0f, 3.5f, 4.5f, 6.0f, 0.0f };

/* Answers the score's time factor for scenario k: the faster the game, the bigger the factor. Each difficulty has rows
   of six band times per scenario, in frames (30 a second). For a clear the band starts at 1 and goes up by one for each
   band time the game's play time stays under; no clear: band 0. The band is kept in D_003896A7 (the time band
   reached) and picks the factor. mode 1 is the total score's table, 0 the scenario score's (a second table when files
   come from the hard disk). Some of the scenario's event switches (D_00389698: 0x800 in scenario 2, 0x80000 in 3,
   0x400000 or 0x800000 in 5; not identified yet) pick other rows. Runs as the score is worked out at the end of a game.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
f32 Score_GetTimeFactorF2(u8 mode, u8 k) {
    s32 *p;

    D_003896A7[0] = 0;
    /* Only for a clear: pick the difficulty's table. */
    if (D_00389696[0] != 0) {
        D_003896A7[0]++;
        if (mode == 1) {
            p = f2_D_0035BD00[gGame.difficulty % 4];
        } else if (gFilesFromHddOption[0] != 0) {
            p = D_0035C8A0[gGame.difficulty % 4];
        } else {
            p = D_0035C2D0[gGame.difficulty % 4];
        }
        /* Pick the scenario's row (another row after some events). */
        switch (k) {
        case 2:
            if (D_00389698[0] & 0x800) {
                p += 0x48;
            } else {
                p += k * 6;
            }
            break;
        case 3:
            if (D_00389698[0] & 0x80000) {
                p += 0x4E;
            } else {
                p += k * 6;
            }
            break;
        case 5:
            if ((D_00389698[0] & 0x400000) || (D_00389698[0] & 0x800000)) {
                p += 0x54;
            } else {
                p += k * 6;
            }
            break;
        default:
            p += k * 6;
            break;
        }
        /* Count the band times the game stayed under. */
        while (gGame.playFrames < *p) {
            p++;
            D_003896A7[0]++;
        }
    }
    return mode == 1 ? f2_D_0035B700[D_003896A7[0]] : f2_D_0035B720[D_003896A7[0]];
}


/* The unlock files (D_0035A080, id 999 ends them). */
typedef struct {
    u16 id;
    u8 unk2[0xA];
} UnlockFile;               /* 0xC */
UnlockFile D_0035A080[94] = {
    { 0x0000, { 0x03, 0x03, 0x00, 0x03, 0x04, 0x00, 0xCD, 0xCC, 0x8C, 0x3F } },
    { 0x0001, { 0x04, 0x04, 0x00, 0x01, 0x02, 0x00, 0x3D, 0x0A, 0x97, 0x3F } },
    { 0x0002, { 0x00, 0x02, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0003, { 0x00, 0x03, 0x00, 0x04, 0x03, 0x00, 0x66, 0x66, 0xA6, 0x3F } },
    { 0x0004, { 0x00, 0x05, 0x00, 0x04, 0x02, 0x00, 0x66, 0x66, 0xA6, 0x3F } },
    { 0x0005, { 0x00, 0x03, 0x00, 0x03, 0x03, 0x00, 0x66, 0x66, 0x86, 0x3F } },
    { 0x0007, { 0x00, 0x04, 0x00, 0x04, 0x03, 0x00, 0xCD, 0xCC, 0x8C, 0x3F } },
    { 0x0009, { 0x01, 0x05, 0x00, 0x03, 0x01, 0x00, 0xF6, 0x28, 0x9C, 0x3F } },
    { 0x000A, { 0x03, 0x02, 0x00, 0x03, 0x03, 0x00, 0xEC, 0x51, 0x78, 0x3F } },
    { 0x000B, { 0x00, 0x03, 0x00, 0x04, 0x03, 0x00, 0x85, 0xEB, 0x51, 0x3F } },
    { 0x000C, { 0x03, 0x03, 0x01, 0x04, 0x03, 0x00, 0x66, 0x66, 0x66, 0x3F } },
    { 0x0010, { 0x02, 0x03, 0x00, 0x01, 0x02, 0x00, 0x3D, 0x0A, 0x97, 0x3F } },
    { 0x0011, { 0x01, 0x03, 0x00, 0x04, 0x04, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0012, { 0x03, 0x02, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0013, { 0x02, 0x03, 0x01, 0x03, 0x03, 0x00, 0xE1, 0x7A, 0x54, 0x3F } },
    { 0x0015, { 0x02, 0x04, 0x00, 0x02, 0x02, 0x00, 0x1F, 0x85, 0x6B, 0x3F } },
    { 0x0016, { 0x01, 0x04, 0x01, 0x04, 0x02, 0x00, 0xC3, 0xF5, 0x68, 0x3F } },
    { 0x0018, { 0x03, 0x03, 0x00, 0x03, 0x04, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0019, { 0x04, 0x03, 0x00, 0x03, 0x03, 0x00, 0x33, 0x33, 0x73, 0x3F } },
    { 0x001A, { 0x01, 0x03, 0x00, 0x03, 0x03, 0x00, 0xAE, 0x47, 0x61, 0x3F } },
    { 0x001B, { 0x01, 0x04, 0x00, 0x02, 0x04, 0x00, 0xCD, 0xCC, 0x8C, 0x3F } },
    { 0x001C, { 0x00, 0x02, 0x00, 0x04, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x001D, { 0x01, 0x05, 0x01, 0x04, 0x02, 0x00, 0x48, 0xE1, 0x7A, 0x3F } },
    { 0x001F, { 0x04, 0x03, 0x00, 0x02, 0x03, 0x00, 0x29, 0x5C, 0x8F, 0x3F } },
    { 0x0020, { 0x02, 0x04, 0x00, 0x03, 0x04, 0x00, 0x3D, 0x0A, 0x97, 0x3F } },
    { 0x0022, { 0x02, 0x02, 0x00, 0x04, 0x04, 0x00, 0xEC, 0x51, 0x78, 0x3F } },
    { 0x0024, { 0x04, 0x03, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0026, { 0x03, 0x03, 0x00, 0x02, 0x02, 0x00, 0x1F, 0x85, 0x6B, 0x3F } },
    { 0x0027, { 0x03, 0x06, 0x00, 0x02, 0x03, 0x00, 0x9A, 0x99, 0x59, 0x3F } },
    { 0x0028, { 0x03, 0x04, 0x00, 0x02, 0x01, 0x00, 0x8F, 0xC2, 0x75, 0x3F } },
    { 0x0029, { 0x03, 0x03, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x002A, { 0x03, 0x01, 0x00, 0x02, 0x03, 0x00, 0x52, 0xB8, 0x5E, 0x3F } },
    { 0x002B, { 0x03, 0x03, 0x00, 0x01, 0x02, 0x00, 0xA4, 0x70, 0x7D, 0x3F } },
    { 0x002C, { 0x03, 0x04, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x002E, { 0x02, 0x02, 0x00, 0x03, 0x02, 0x00, 0x7B, 0x14, 0x6E, 0x3F } },
    { 0x002F, { 0x03, 0x03, 0x00, 0x03, 0x03, 0x00, 0x52, 0xB8, 0x5E, 0x3F } },
    { 0x0030, { 0x01, 0x05, 0x00, 0x04, 0x03, 0x00, 0xD7, 0xA3, 0xB0, 0x3F } },
    { 0x0031, { 0x00, 0x02, 0x00, 0x02, 0x03, 0x00, 0x85, 0xEB, 0x91, 0x3F } },
    { 0x0032, { 0x04, 0x03, 0x00, 0x03, 0x03, 0x00, 0xC3, 0xF5, 0x88, 0x3F } },
    { 0x0034, { 0x05, 0x03, 0x00, 0x02, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0035, { 0x06, 0x03, 0x01, 0x06, 0x03, 0x00, 0x85, 0xEB, 0x51, 0x3F } },
    { 0x0036, { 0x05, 0x02, 0x00, 0x02, 0x03, 0x00, 0x48, 0xE1, 0x7A, 0x3F } },
    { 0x0037, { 0x07, 0x02, 0x00, 0x03, 0x03, 0x00, 0x8F, 0xC2, 0x75, 0x3F } },
    { 0x0038, { 0x05, 0x04, 0x00, 0x02, 0x03, 0x00, 0xD7, 0xA3, 0x90, 0x3F } },
    { 0x003A, { 0x07, 0x03, 0x00, 0x01, 0x02, 0x00, 0xEC, 0x51, 0x78, 0x3F } },
    { 0x003B, { 0x05, 0x03, 0x00, 0x03, 0x03, 0x00, 0x0A, 0xD7, 0x63, 0x3F } },
    { 0x003E, { 0x00, 0x04, 0x00, 0x01, 0x02, 0x00, 0x29, 0x5C, 0x8F, 0x3F } },
    { 0x003F, { 0x00, 0x05, 0x00, 0x03, 0x01, 0x00, 0xE1, 0x7A, 0x94, 0x3F } },
    { 0x0040, { 0x01, 0x02, 0x00, 0x05, 0x03, 0x00, 0x8F, 0xC2, 0x75, 0x3F } },
    { 0x0041, { 0x01, 0x03, 0x00, 0x04, 0x04, 0x00, 0xEC, 0x51, 0x78, 0x3F } },
    { 0x0049, { 0x03, 0x04, 0x00, 0x03, 0x03, 0x00, 0x1F, 0x85, 0x6B, 0x3F } },
    { 0x0050, { 0x03, 0x03, 0x00, 0x04, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0051, { 0x02, 0x03, 0x01, 0x04, 0x03, 0x00, 0xEC, 0x51, 0x78, 0x3F } },
    { 0x0052, { 0x03, 0x03, 0x01, 0x02, 0x02, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0053, { 0x03, 0x03, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0056, { 0x07, 0x05, 0x00, 0x04, 0x03, 0x00, 0xE1, 0x7A, 0x54, 0x3F } },
    { 0x005A, { 0x06, 0x04, 0x00, 0x06, 0x02, 0x00, 0xD7, 0xA3, 0x70, 0x3F } },
    { 0x0064, { 0x00, 0x03, 0x00, 0x03, 0x03, 0x00, 0x5C, 0x8F, 0x82, 0x3F } },
    { 0x0065, { 0x03, 0x02, 0x00, 0x02, 0x04, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0066, { 0x01, 0x05, 0x00, 0x03, 0x02, 0x00, 0x48, 0xE1, 0x9A, 0x3F } },
    { 0x0067, { 0x03, 0x03, 0x00, 0x02, 0x03, 0x00, 0x66, 0x66, 0x86, 0x3F } },
    { 0x0068, { 0x01, 0x04, 0x00, 0x03, 0x02, 0x00, 0xEC, 0x51, 0x98, 0x3F } },
    { 0x0069, { 0x04, 0x02, 0x00, 0x02, 0x03, 0x00, 0x33, 0x33, 0x93, 0x3F } },
    { 0x006A, { 0x03, 0x02, 0x00, 0x03, 0x01, 0x00, 0x3D, 0x0A, 0x57, 0x3F } },
    { 0x0070, { 0x00, 0x05, 0x00, 0x02, 0x03, 0x00, 0x3D, 0x0A, 0x97, 0x3F } },
    { 0x0071, { 0x00, 0x04, 0x00, 0x03, 0x02, 0x00, 0x48, 0xE1, 0x9A, 0x3F } },
    { 0x0073, { 0x02, 0x03, 0x01, 0x04, 0x03, 0x00, 0x1F, 0x85, 0x8B, 0x3F } },
    { 0x0077, { 0x03, 0x04, 0x00, 0x01, 0x02, 0x00, 0x7B, 0x14, 0x8E, 0x3F } },
    { 0x0078, { 0x03, 0x03, 0x00, 0x02, 0x04, 0x00, 0x8F, 0xC2, 0x75, 0x3F } },
    { 0x0079, { 0x03, 0x05, 0x00, 0x04, 0x01, 0x00, 0x29, 0x5C, 0x8F, 0x3F } },
    { 0x007A, { 0x04, 0x04, 0x00, 0x03, 0x03, 0x00, 0xEC, 0x51, 0x78, 0x3F } },
    { 0x007B, { 0x01, 0x03, 0x00, 0x02, 0x03, 0x00, 0x52, 0xB8, 0x5E, 0x3F } },
    { 0x007C, { 0x02, 0x03, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x007D, { 0x04, 0x04, 0x00, 0x03, 0x03, 0x00, 0x1F, 0x85, 0x8B, 0x3F } },
    { 0x007E, { 0x02, 0x02, 0x00, 0x02, 0x04, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x007F, { 0x07, 0x04, 0x00, 0x04, 0x02, 0x00, 0xD7, 0xA3, 0x90, 0x3F } },
    { 0x0080, { 0x05, 0x02, 0x00, 0x02, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0081, { 0x06, 0x03, 0x00, 0x06, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0082, { 0x03, 0x02, 0x00, 0x02, 0x02, 0x00, 0xAE, 0x47, 0x61, 0x3F } },
    { 0x0084, { 0x03, 0x03, 0x00, 0x04, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0086, { 0x03, 0x04, 0x00, 0x01, 0x04, 0x00, 0xD7, 0xA3, 0x90, 0x3F } },
    { 0x0088, { 0x07, 0x02, 0x00, 0x02, 0x03, 0x00, 0xEC, 0x51, 0x78, 0x3F } },
    { 0x008A, { 0x05, 0x04, 0x00, 0x06, 0x03, 0x00, 0x3D, 0x0A, 0x57, 0x3F } },
    { 0x008C, { 0x03, 0x04, 0x01, 0x04, 0x04, 0x00, 0xC3, 0xF5, 0x68, 0x3F } },
    { 0x0096, { 0x00, 0x02, 0x00, 0x03, 0x03, 0x00, 0xD7, 0xA3, 0x70, 0x3F } },
    { 0x006B, { 0x00, 0x00, 0x01, 0x06, 0x00, 0x00, 0x00, 0x00, 0xC0, 0x3F } },
    { 0x006C, { 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0xCD, 0xCC, 0x4C, 0x3F } },
    { 0x006D, { 0x02, 0x06, 0x00, 0x06, 0x04, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x006E, { 0x01, 0x06, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xC0, 0x3F } },
    { 0x006F, { 0x04, 0x06, 0x01, 0x00, 0x00, 0x00, 0xC3, 0xF5, 0xA8, 0x3F } },
    { 0x0074, { 0x05, 0x00, 0x00, 0x06, 0x04, 0x00, 0xCD, 0xCC, 0xAC, 0x3F } },
    { 0x0075, { 0x06, 0x06, 0x01, 0x00, 0x02, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0076, { 0x07, 0x06, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x40, 0x3F } },
    { 0x03E7, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
};

/* A scenario's records from its clears on (0x90 bytes, so the last row runs into the next scenario's), as the unlock
   conditions read them: the four clear counts (one per difficulty), then rows of four counts from clearsAs on (eight
   characters, then unk70 and on). */
typedef union {
    u16 v[0x48];
    struct {
        u16 unk0[0x14];
        u16 entry[13][4];   /* 0x28: clearsAs[8][4], then unk70 and on */
    } e;
} StageCounts;

/* A player's results block from its first scenario's clears on, as the unlock conditions read it. */
typedef struct {
    StageCounts stage[16];
    u8 unk900[0x964 - 0x900];
} PlayerCounts;

/* The system save as the unlock conditions read it (SystemSave's File 2 layout). */
typedef struct {
    u8 unk0[8];
    u8 flags[0x20];         /* 0x0008: bytes of flag bits (unk8 and unk10's bytes) */
    u32 facts[10];          /* 0x0028: a bit per description */
    u32 itemBits[20][2];    /* 0x0050: per scenario, a bit per item found */
    PlayerCounts player0;   /* 0x00F0: player[0]'s scenario records from the clears on */
    StageCounts player1[16];    /* 0x0A54: player[1]'s */
    u8 unk1354[0x13A8 - 0x1354];
    u32 fresh[8][5];        /* 0x13A8: per list, a bit per entry unlocked and not yet shown (8 is not proven) */
} UnlockSave;

#define REC(at, member) (save->player1[at].member | save->player0.stage[at].member)

#ifdef VERSION_F2_PAL
#define MY_CHARACTER gPlayers[gGame.playerNo].unkB98
#else
#define MY_CHARACTER (*(u8 *)(u32)&gPlayers[gGame.playerNo].unkB98)
#endif

/* Checks every COLLECTION unlock and marks the ones now earned; you then find them new in the COLLECTION. Each entry
   of each unlock list (the table D_0035DA40) starts with a number that says how its conditions count (0: every
   condition must hold, else any one), then its conditions, one 4-byte number each: the condition's kind, then two
   values a and b (0xFF ends the list); a last number (the end number) follows. A newly earned entry gets its "new,
   not yet shown" mark, and the on/off switch the end number names is turned on in the record D_0038AE28 (what that
   record is used for is not known yet). Results_AddToSystemSave runs it after each game.

   Kinds: 0 always; 1 save flag bit b of byte a; 2 at least a of scenarios 1 to 5 cleared; 3 item b of scenario a found;
   4 scenario a cleared; 5 every file in file list a read; 6 item b found this game in scenario a (the scenario picked,
   gBootInfo.file); 7 scenario a cleared at every difficulty; 8 every character cleared scenarios 1 to 5; 9 character a
   cleared scenario b; 10 scenario a cleared at difficulty b; 11 all 260 files read; 12 the 20 files of group a read; 13
   scenarios 1 to 5 each cleared at difficulty a; 14 character a cleared at least b of scenarios 1 to 5; 15 scenario a
   cleared at the first three difficulties; 16 character a cleared this game; 17 scenario a cleared this game; 18
   character a cleared scenario b this game.
   Name: worked out from what it does.

   Code note: which values are locals, their order (the lists first, m between mode and list), one byte counter n for
   every count, and the player's character read through `(u32)` are all needed for the program to come out the same
   as the original (docs/MATCHING_HABITS.md).

   Games: File 2 only.
   Versions: Japanese. */
void Unlocks_CheckAll(SystemSave *sys) {
    UnlockSave *save = (UnlockSave *)sys;
    u32 ***lists;
    u32 **entries;
    u32 *p;
    s32 mode;
    s32 m;              /* the scenario in kinds 8 and 13 */
    u8 list;
    u8 i;
    u8 all;
    u8 ok;
    u8 kind;
    u8 b;
    s32 j;              /* a scenario, an entry or a group of twenty: the outer or the entries' counter */
    s32 k;              /* a difficulty, or a place in a group of twenty */
    u8 n;               /* a count (kinds 2 and 14), or the or of the counts looked at (the others) */
    u8 a;
    s32 bit;
    u16 *q;
    u32 w;

    lists = D_0035DA40;
    /* Each unlock list, then each entry in it. */
    for (list = 0; (entries = lists[list]) != NULL; list++) {
        for (i = 0; (p = entries[i]) != NULL; i++) {
            /* The mode word: all conditions (0) or any one. */
            mode = *p++;
            if (mode == 0) {
                all = 1;
            } else {
                all = 0;
            }
            w = *p;
            kind = w;
            a = w >> 8;
            b = w >> 16;
            /* Test each condition in turn. */
            while (kind != 0xFF) {
                ok = 0;
                switch (kind) {
                case 0:
                    ok = 1;
                    break;
                case 1:
                    if (save->flags[a] & (1 << b)) {
                        ok = 1;
                    }
                    break;
                case 2:
                    n = 0;
                    for (j = 1; j <= 5; j++) {
                        for (k = 0; k < 4; k++) {
                            if ((save->player0.stage[j].v[k] | save->player1[j].v[k]) != 0) {
                                n++;
                                break;
                            }
                        }
                    }
                    if (n >= a) {
                        ok = 1;
                    }
                    break;
                case 3:
                    if (save->itemBits[a][b >> 5] & (1 << (b & 0x1F))) {
                        ok = 1;
                    }
                    break;
                case 4:
                    n = 0;
                    for (k = 0; k < 4; k++) {
                        n |= REC(a, v[k]);
                    }
                    if (n) {
                        ok = 1;
                    }
                    break;
                case 5:
                    q = D_0035DAE0[a];
                    ok = 1;
                    for (; (bit = *q) != 0xFFFF; q++) {
                        if (!(save->facts[bit >> 5] & (1 << (bit & 0x1F)))) {
                            ok = 0;
                            break;
                        }
                    }
                    break;
                case 6:
                    if (gBootInfo.file == a && (gScoreRecords.found[b >> 5] & (1 << (b & 0x1F)))) {
                        ok = 1;
                    }
                    break;
                case 7:
                    ok = 1;
                    for (k = 0; k < 4; k++) {
                        n = 0;
                        for (j = 0; j < 9; j++) {
                            n |= REC(a, e.entry[j][k]);
                        }
                        if (n == 0) {
                            ok = 0;
                            break;
                        }
                    }
                    break;
                case 8:
                    ok = 1;
                    for (j = 0; j < 8; j++) {
                        for (m = 1; m <= 5; m++) {
                            n = 0;
                            for (k = 0; k < 4; k++) {
                                n |= REC(m, e.entry[j][k]);
                            }
                            if (n == 0) {
                                ok = 0;
                                break;
                            }
                        }
                    }
                    break;
                case 9:
                    n = 0;
                    for (k = 0; k < 4; k++) {
                        n |= REC(b, e.entry[a][k]);
                    }
                    if (n) {
                        ok = 1;
                    }
                    break;
                case 10:
                    n = 0;
                    for (j = 0; j < 9; j++) {
                        n |= REC(a, e.entry[j][b]);
                    }
                    if (n) {
                        ok = 1;
                    }
                    break;
                case 11:
                    ok = 1;
                    for (j = 0; j <= 12; j++) {
                        for (k = 1; k <= 20; k++) {
                            bit = k + j * 20 - 1;
                            if (!(save->facts[bit >> 5] & (1 << (bit & 0x1F)))) {
                                ok = 0;
                                break;
                            }
                        }
                    }
                    break;
                case 12:
                    ok = 1;
                    for (k = 1; k <= 20; k++) {
                        bit = k + a * 20 - 1;
                        if (!(save->facts[bit >> 5] & (1 << (bit & 0x1F)))) {
                            ok = 0;
                            break;
                        }
                    }
                    break;
                case 13:
                    ok = 1;
                    for (m = 1; m <= 5; m++) {
                        n = 0;
                        for (j = 0; j < 9; j++) {
                            n |= REC(m, e.entry[j][a]);
                        }
                        if (n == 0) {
                            ok = 0;
                            break;
                        }
                    }
                    break;
                case 14:
                    n = 0;
                    for (j = 1; j <= 5; j++) {
                        for (k = 0; k < 4; k++) {
                            if ((save->player0.stage[j].e.entry[a][k] | save->player1[j].e.entry[a][k]) != 0) {
                                n++;
                                break;
                            }
                        }
                    }
                    if (n >= b) {
                        ok = 1;
                    }
                    break;
                case 15:
                    ok = 1;
                    for (k = 0; k < 3; k++) {
                        n = 0;
                        for (j = 0; j < 9; j++) {
                            n |= REC(a, e.entry[j][k]);
                        }
                        if (n == 0) {
                            ok = 0;
                            break;
                        }
                    }
                    break;
                case 16:
                    if (a == MY_CHARACTER && gScoreRecords.cleared != 0) {
                        ok = 1;
                    }
                    break;
                case 17:
                    if (gBootInfo.file == a && gScoreRecords.cleared != 0) {
                        ok = 1;
                    }
                    break;
                case 18:
                    if (a == MY_CHARACTER && gBootInfo.file == b &&
                        gScoreRecords.cleared != 0) {
                        ok = 1;
                    }
                    break;
                }
                /* Fold the answer in: all must hold, or any one. */
                if (mode == 0) {
                    all &= ok;
                } else {
                    all |= ok;
                }
                p++;
                w = *p;
                kind = w;
                a = w >> 8;
                b = w >> 16;
            }
            /* Earned: mark it fresh the first time and set the end word's bit in D_0038AE28. */
            if (all) {
                if (!(save->fresh[list][i >> 5] & (1 << (i & 0x1F)))) {
                    save->fresh[list][i >> 5] |= 1 << (i & 0x1F);
                    D_0038AE28[0] |= 1 << a;
                }
            }
        }
    }
}
#undef REC

extern u8 D_002493F8[];             /* per kind, its number of entries */

/* Unlocks the COLLECTION entry that this game earned online; you find it new in the COLLECTION. A GAME.BIN function
   not identified yet (func_7D4ED0) gives the entry's list and number; nothing happens when there is none. It marks the
   entry got and, the first time, new, and turns on the switch its end number names in the record D_0038AE28. List 1
   (items) entries also turn on a save switch or open their unlock files (the table D_0035A080); list 4 entries open
   the extra settings and scenarios 6 to 11. Runs at the end of an online game that was cleared
   (Results_AddToSystemSave).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void unlock_collection_entry(EntryRecord *r) {
    u8 arg;
    s8 kind;
    s8 num;
    s32 m;
    s32 c;
    u32 *p;
    u32 *w2;
    EntryRecord *e;
    u32 w;
    u8 op;
    u32 bit;
    s32 idx;
    s32 off;
    u32 *q;
    u32 i;
    s32 n;
    u8 k;
    u8 file;
    UnlockFile *u;

    /* Which entry this game earned; none, or out of range, does nothing. */
    func_7D4ED0(&kind, &num);
    if (kind == -1 || num == -1) {
        return;
    }
    c = kind;
    m = num;
    if (c >= 5) {
        return;
    }
    if (m >= D_002493F8[c]) {
        return;
    }
    p = D_0035DA40[c][m];
    p++;
    w = *p;
    op = w & 0xFF;
    arg = (u8)(w >> 8);
    /* Walk to the end word of the entry's conditions (it names the bit to set). */
    while (op != 0xFF) {
        p++;
        w = *p;
        op = w & 0xFF;
        arg = (u8)(w >> 8);
    }
    /* Code note: the three partial sums are separate integers (index first), as the original adds them */
    /* Mark it got and, the first time, fresh. */
    off = c * 0x14;
    idx = (m >> 5) * 4;
    q = (u32 *)(off + (s32)r);
    e = (EntryRecord *)(idx + (s32)q);
    w2 = e->got[0];
    bit = 1 << (m & 0x1F);
    if (!(*w2 & bit)) {
        e->fresh[0][0] |= bit;
        *w2 |= bit;
        D_0038AE28[0] |= (u16)(1 << arg);
    }
    switch (c) {
    case 1:
        /* List 1: entries below 0x16 set one save flag bit; the others open up to five unlock files each. */
        if (m < 0x16) {
            r->unk8[D_0035DB00[m][0]] |= (u8)(1 << D_0035DB01[m][0]);
        } else {
            n = m - 0x16;
            for (i = 0; i < 5; i++) {
                file = D_0035DB30[n][i];
                if (file != 0xFF) {
                    for (u = D_0035A080, k = 0; u->id != 999; k++, u++) {
                        if (u->id == (u16)file) {
                            break;
                        }
                    }
                    if (u->id != 999) {
                        gSystemSave.unk10[k >> 5] |= 1 << (k % 32);
                    }
                }
            }
        }
        break;
    case 4:
        /* List 4: entries 0 to 4 set save flag bits; 5 to 10 open scenarios 6 to 11 in both results blocks. */
        switch (m) {
        case 0:
            r->unk25 |= 2;
            break;
        case 1:
            r->unk25 |= 3;
            break;
        case 2:
            r->unk23 |= 4;
            break;
        case 3:
            r->unk23 |= 1;
            break;
        case 4:
            r->unk23 |= 8;
            break;
        case 5:
            r->cleared1 |= 0x40;
            r->cleared0 |= 0x40;
            break;
        case 6:
            r->cleared1 |= 0x80;
            r->cleared0 |= 0x80;
            break;
        case 7:
            r->cleared1 |= 0x100;
            r->cleared0 |= 0x100;
            break;
        case 8:
            r->cleared1 |= 0x200;
            r->cleared0 |= 0x200;
            break;
        case 9:
            r->cleared1 |= 0x400;
            r->cleared0 |= 0x400;
            break;
        case 10:
            r->cleared1 |= 0x800;
            r->cleared0 |= 0x800;
            break;
        }
        break;
    }
}
