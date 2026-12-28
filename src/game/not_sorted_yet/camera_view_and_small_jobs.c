/* BOTH GAMES | game > not sorted yet > camera_view_and_small_jobs.c */
/* The camera's angle of view and its stop, effect 0x5C turned to a yaw with its burst or its pairs, the cursor of a
   yes/no choice, and small room jobs (an event flag when the queen leech dies, a command to a model-0x6A character,
   an effect's last step).
   Effect numbers are rows of the game's effect table, each a picture or particle set; most have no name yet, and
   which picture each is has not been checked in the game.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "sliding_model.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "vu0.h"
#include "actor_step.h"
#include "job.h"
#include "actor_motion_step.h"
#include "batch_gameplay_step.h"
#include "game_effects_pool_decls.h"
#include "game_player_commands_decls.h"
#include "crow_actions.h"
#include "game_setup.h"
#include "room_model_turn.h"
#include "game_scripts_f2_decls.h"
#include "camera_view_and_small_jobs_decls.h"
#include "enums/scenario.h"

#define OUR_ACTOR (&gPlayers[gGame.playerNo])

/* Two event flags. */
typedef struct {
    u16 flag[2];
} FlagPair;

extern DrawObjFull *gNpcList;
extern s16 gForcedCameraTime[];
extern struct {
    u8 used;
    u8 unk1[0x197];
} gRoomCameraUse[];
extern FlagPair D_0023A7B4;
extern s32 gJobHooks[];
void Effect_SpawnBurstForward();
void Mtx_RotAngles(s16 rx, s16 ry, s16 rz, Mat44 *m);

typedef struct Obj250L Obj250L;

void Effect_ReleaseParts(Obj250L *p);

/* In The Hive (SCENARIO_THE_HIVE), room 33 (0x21) only: sets the story flag that goes with queen leech number i (0
   or 1; kind 19, 0x13, is the queen leech's enemy type) and tells the other players online that our player set it
   (EvFlag_PutAsOurs). The two flag numbers are kept in the program's data (D_0023A7B4). QueenLeech_PlayDeath calls it
   when the queen leech dies.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Hive_SetRoomFlag(s32 kind, s32 i) {
    FlagPair ids = D_0023A7B4;

    if (kind == 0x13 && gOptions.scenario == SCENARIO_THE_HIVE && gOptions.room == 0x21 && (i == 0 || i == 1)) {
        EvFlag_PutAsOurs(ids.flag[i], 1);
    }
}

// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
/* An effect's last step: lets go of its parts (the pieces it is drawn from; Effect_ReleaseParts) and gives its place
   in the effect pool (the game's fixed store of effects, reused) back (Effect_Free). It is the fourth entry (step 3)
   of the model-tint effects' list of steps (D_006D5680), and Effect_UpdateModelWork calls it too.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_room_gated_effect_resources(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}

/* A room job that gives the first active computer-run person with person number 106 (0x6A) its command 1
   (Npc_QueueCommandSelector), then ends. Which person that is and what command 1 makes it do are not worked out yet.
   It is kind 10 of the job table D_006D5CD0 (the jobs of Outbreak and Hellfire, which room script commands start).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Job_StartKind6AAndFree(void *job) {
    DrawObjFull *p;

    for (p = gNpcList; p != NULL; p = p->next) {
        if (p->active != 0 && p->npcModel == 0x6A) {
            Npc_QueueCommandSelector(p, 1);
            break;
        }
    }
    Job_Clear(job);
}

#ifdef VERSION_F1_PAL
/* SLES_515.89: the widths of the choice cursor on its two words, per language. */
extern s8 gChoiceCursorWidths[][2];
#endif

/* NOT USED BY FILE 2: its own is in game/rooms/script_job_hooks_f2.c. */
/* Draws the cursor box of a two-way choice on the screen: when the first of the job draw hooks (the "draw me" mark
   a job sets; gJobHooks[0]) is set, the left box (at x 392, y 408 on the screen; 0x188, 0x198) if its job's choice
   (the job's number at byte 0xC) is 0, else the right box (x 464, y 408), then clears the mark. Prompt_StartChoice
   hangs it on the draw hooks; it runs each frame while a yes/no choice is up, so the player sees which answer is
   picked.
   Name: worked out from what it does.
   How the games differ: File 2's copy is in game/rooms/script_job_hooks_f2.c.
   Games: File 1 only.
   Versions: Japanese. */
void draw_choice_cursor(void) {
    u8 *e = (u8 *)gJobHooks[1];
#ifdef VERSION_F1_PAL
    s16 width;
#endif

    if (e != NULL && gJobHooks[0] != 0) {
#ifdef VERSION_F1_PAL
        /* SLES_515.89: each language has its own widths for the two words, as in File 2. */
        if (FIELD(e, s16, 0xC) == 0) {
            width = gChoiceCursorWidths[gOptions.language][0];
            Prompt_DrawBox(0x188, 0x198, width, 1, 0xC0C00000);
        } else {
            width = gChoiceCursorWidths[gOptions.language][1];
            Prompt_DrawBox(0x1D0, 0x198, width, 1, 0xC0C00000);
        }
#else
        if (FIELD(e, s16, 0xC) == 0) {
            Prompt_DrawBox(0x188, 0x198, 2, 1, 0xC0C00000);
        } else {
            Prompt_DrawBox(0x1D0, 0x198, 3, 1, 0xC0C00000);
        }
#endif
        gJobHooks[0] = 0;
    }
}

/* Stops room camera n when it is the one in use: the time it was set to stay on screen (gForcedCameraTime) goes to
   0 and it is marked free, so the normal room camera comes back. Then our player's reaction goes back to 0 ("none"),
   so the player can move again. Job_OfferClaimedChoice calls it when a choice ends.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Camera_StopAndCancelInteraction(u8 n) {
    if (gRoomCamerasCurrent[0] == n) {
        gForcedCameraTime[0] = 0;
        gRoomCameraUse[gRoomCamerasCurrent[0]].used = 0;
    }
    Actor_QueueReaction(OUR_ACTOR, 0);
}

/* Answers the camera's full angle of view for zoom x (0 counts as 1): how wide the picture is, as an angle, like the
   angle between the lines from your eye to the left and right edges of a window; zooming in makes it smaller. The
   sum: a fixed number kept in the program's data (D_00239EA4) over the zoom distance (D_00239EA0
   times x) gives half the angle (the arc tangent turns that ratio into an angle); doubled, then turned into the
   camera's angle units by D_00239EA8. MsgCam_UpdateCut calls it every frame of a cutscene camera.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
f32 Camera_FovFromZoom(f32 x) {
    f32 a;
    if (x == 0.0f) {
        x = 1.0f;
    }
    a = 2.0f * flArcTan(D_00239EA4 / (D_00239EA0 * x));
    return a * D_00239EA8;
}

/* Starts effect 0x5C at pos, turned to yaw (0x10000 a full turn), and a burst of five effects 0x19 the same way.
   Job_SpawnEffectListThenSound (File 1, a room job that starts a list of effects) and a File 2 routine not yet turned
   into C (Job_SpawnEffectListThenSound) call it; which pictures the player sees has not been checked in the game.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Effect_SpawnTurned5CAndBurst(f32 *pos, s32 yaw) {
    Mat44 m;

    flmatInit((f32 *)&m);
    Mtx_RotAngles(0, yaw, 0, &m);
    Effect_SpawnStandard(&m, pos, D_006DE4DC[0], 0x5C, 0, 0x1A193);
    Effect_SpawnBurstForward(pos, yaw, 5);
}

#ifndef VERSION_F2

/* Starts effect 0x5C at pos, turned to yaw (0x10000 a full turn) and at half size, and three pairs of effects 0x3C
   and 0x3D at three fixed points around it (kept in the program's data, D_006D7D70) turned the same way, then plays
   sound sfx of sound bank 2 unless sfx is -1 (no sound).
   When it runs: from a room job's effects (spawn_job_effects); which pictures the player sees has not been checked
   in the game.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Eff_SpawnTurned5cPairs(void *pos, s32 yaw, s32 sfx) {
    Vec3 world;
    Mat44 m;
    ThreeOffsetVecs offsets = D_006D7D70;
    Obj250L *e;
    s32 i;

    flmatInit((f32 *)&m);
    Mtx_SetAngles(0, (s16)yaw, 0, &m);
    e = Effect_Spawn(
        &m, pos, D_006DE4DC[0], 0x5C, 0, 0x1A193, Effect_UpdateSimple);
    if (e != NULL) {
        e->unk23E = 0x100;
        e->scale = 0.5f;
    }
    for (i = 0; i < 3; i++) {
        flvecApplyMat33(&world.x, &offsets.v[i].x, (f32 *)&m);
        Vec3_Add(&world.x, pos, &world.x);
        Effect_SpawnStandard(&m, &world.x, -1, 0x3C, 1, 0x1A193);
        Effect_SpawnStandard(&m, &world.x, -1, 0x3D, 1, 0x1A193);
    }
    if (sfx != -1) {
        request_bank2_sound_remapped(pos, sfx);
    }
}
#endif
