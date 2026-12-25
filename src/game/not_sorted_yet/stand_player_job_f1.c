/* FILE 1 ONLY | game > not sorted yet > stand_player_job_f1.c */
/* File 1's room job that holds our player at a spot for a moment, then sets a flag.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "job.h"

/* Where a scripted player is made to stand. */
typedef struct {
    f32 pos[3];
    s16 heading;
    u8 unkE[2];
} PosePoint;

/* The job's frames left. */
typedef struct {
    u8 unk0[0xC];
    s16 timer;          /* 0x0C */
} PoseJob;

#include "game.h"
#include "crow_actions.h"
#include "actor_motion_step.h"
#include "game_setup.h"
#include "partner_ai.h"
#include "stand_player_job_f1_decls.h"

void Job_Clear(Job *job);

/* Event job: stands this machine's player at a table point (the job's third argument) with reaction 22, waits (half
   as long in room 19), then sets the event flag named by the second argument and ends. The wait is 60 frames (2
   seconds at 30 a second), or 30 in room 0x13. It is row 2 of D_006D65A0, the job table of Below Freezing Point
   (scenario 35); it runs every frame while the job lives.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_StandPlayerThenSetFlag(Job *job) {
    PoseJob *wait = (PoseJob *)job;
    DrawObjFull *o;
    PosePoint *at;

    switch (job->step) {
    case 0:
        at = &D_006D6660[job->args[2]];
        o = &gPlayers[gGame.playerNo];
        o->standPos[0] = at->pos[0];
        o->standPos[1] = at->pos[1];
        o->standPos[2] = at->pos[2];
        o->standHeading = at->heading;
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0x16);
        o->reactionPending = 2;
        if (gOptionsRoom[0] == 0x13) {
            wait->timer = 0x1E;
        } else {
            wait->timer = 0x3C;
        }
        job->step++;
        job->unk3 = 2;
    case 1:
        if (--wait->timer >= 0) {
            break;
        }
    case 2:
        EvFlag_PutAsOurs(job->args[1], 1);
        Job_Clear(job);
        break;
    }
}
