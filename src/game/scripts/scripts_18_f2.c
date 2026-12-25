/* FILE 2 ONLY | game > scripts > scripts_18_f2.c */
/* GAME.BIN (File 2): a few room script pieces: Thanatos's steps (waiting while another machine runs it, sliding back
   to its post), an enemy step that notes its target, one per-player script instruction, and a room job that lifts a
   model.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "enemy.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "job.h"
#include "enemy_f2_steps.h"
#include "game_scripts_f2_decls.h"

extern u8 gFrameStep;
void Enemy_StartMotionForSet(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void Thanatos_SetMotion(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);

/* Gives back v unchanged. Enemy_StepReturnToPost and the other "slide back to a saved place" steps divide by it.
   match: (kept this way to rebuild the original exactly) passing the number through this small step makes the
   compiler read the number it divides by first, as the original does.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s16 Identity_S16(s16 v) {
    return v;
}

/* Parked drafts: each behaves like the original function but does not rebuild its bytes yet. */
/* One 0x1100 byte player record (only its address is used here). */
typedef struct {
    u8 pad[0x1100];
} PlayerRec;

extern PlayerRec gPlayers[];
void func_7EA9E0(ActorF2 *a, s32 b);
void func_7DA650(ActorF2 *a, s32 b);
extern void (*D_0074DAA0[])(ActorF2 *);
void Enemy_RecoverFromHit(ActorF2 *t);

void Task_LiftRoomModelWithSound(void);
extern u16 gForcedCameraTime[];
extern u8 gRoomCameraUse[];     /* per camera, 0x198 bytes apart */

/* Asks whether this machine runs the enemy (Enemy_IsRunHere). Online, each enemy is run by one player's game and the
   others copy it; when another player's game runs this one, it waits instead (action 5) for one of four waits from a
   small fixed table and the answer is 0; else 1. The waits are in 60ths of a second: they are divided by gFrameStep
   (2 in normal play) and then count down by 1 each frame at 30 a second. Thanatos's pick steps ask it first
   (Thanatos_PickAttack, Thanatos_PickCalmAction, Thanatos_ChooseNext): while it answers 0 you see Thanatos stand
   and wait for the other game's word.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4B20(ActorF2 *a) {
    if ((u8)Enemy_IsRunHere(a) == 0) {
        a->act[0] = 5;
        a->act[1] = 0;
        a->act[2] = 0;
        a->act[3] = 0;
        a->timer1 = D_24A2F8[random_number(1) & 3];
        a->timer1 = a->timer1 / gFrameStep;
        return 0;
    }
    return 1;
}

/* Slides an enemy back to its saved place over 20 frames (two thirds of a second): it moves and turns a twentieth of
   the way each frame while one of two walk motions plays (motion 4 or 3, picked by a choice the enemy keeps; what
   that choice stands for is not known yet), then stands exactly on the saved place and heading and takes up the
   action and timers it saved. It is step 11 of Thanatos's step list and step 7 of the room script Thanatos's step
   list (Thanatos_UpdateScripted), run every frame while the enemy returns: you see him glide back to his post.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StepReturnToPost(ActorF2 *a) {
    s16 n;

    a->moveFlags = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkCD4 = 20;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / Identity_S16(a->unkCD4);
        if (a->unkCE2 != 0) {
            if (a->def != 0) {
                Enemy_StartMotionForSet(a, 4, 0, 0.0f, 10.0f);
            } else {
                Thanatos_SetMotion(a, 4, 0, 0.0f, 10.0f);
            }
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        } else {
            if (a->def != 0) {
                Enemy_StartMotionForSet(a, 3, 0, 0.0f, 10.0f);
            } else {
                Thanatos_SetMotion(a, 3, 0, 0.0f, 10.0f);
            }
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Vec3_Add(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->timer0 = a->unkCDE;
            a->timer1 = a->unkCE0;
        }
        break;
    }
}

/* Room script instruction 0x1A7 (423), found only in File 2's per-player table (used in single play): when the
   player the script names is in the game and is a computer-controlled partner, clears two of the partner's values
   (one to 0, one to -1) and runs two resets on it (func_7EA9E0 and func_7DA650, not turned into C yet). What these
   reset in the partner is not known yet. Answers 0 (go on).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D9760(s32 *id) {
    ActorF2 *a = (ActorF2 *)&gPlayers[*id];

    if (a->active == 0 || a->unkBB4 == 0) {
        return 0;
    }
    a->unk10C8 = 0;
    a->unk10C4 = -1;
    func_7EA9E0(a, 0);
    func_7DA650(a, 0);
    return 0;
}

/* A step of the room script's Thanatos (step 6 of its step list, Thanatos_UpdateScripted) run every frame: it notes
   who Thanatos is after in a shared place the sub-steps read, and the target's position in Thanatos's own record,
   then runs this frame's sub-step from a second step list. With no target it recovers instead (Enemy_RecoverFromHit).
   Games: File 2 only.
   Versions: Japanese. */
void func_006DC4F0(ActorF2 *t) {
    Thing *tg = (Thing *)t->target;

    D_24B298 = tg;
    if (tg == NULL) {
        Enemy_RecoverFromHit(t);
        return;
    }
    /* match: (kept this way to rebuild the original exactly) the target is read back from the shared place, not
       reused, as the original does. */
    *(Vec3 *)t->unkC60 = *(Vec3 *)(*(Thing **)&D_24B298)->pos;
    D_0074DAA0[t->act[1]](t);
}

/* A room job (job 23 of File 2's scenario jobs) that lifts one of the room's models: it starts the lift task
   (Task_LiftRoomModelWithSound) on the room script's model 3 (the task's byte 6 holds the model's slot, as in the
   other model tasks), and when room camera args[2] is the one in use, ends that camera's forced time. It ends the
   same frame. You see that piece of the room rise, with a sound.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_StartRoomModelLift(Job *j) {
    u8 *task;
    u32 cur;
    s32 n;

    switch (j->step) {
    case 0:
        if ((task = create_callback_task(j, Task_LiftRoomModelWithSound)) != NULL) {
            task[6] = resolve_resource_byte_id_table32(3);
        }
        n = j->args[2];
        cur = gRoomCamerasCurrent[0];
        if (cur == n) {
            gForcedCameraTime[0] = 0;
            gRoomCameraUse[cur * 0x198] = 0;
        }
        Job_Clear(j);
        break;
    }
}
