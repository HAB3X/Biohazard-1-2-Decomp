/* BOTH GAMES | game > enemies > scissortail > scissortail_dispatch.c */
/* Scissortail (type 36).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "talkcond.h"
#include "effect.h"
#include "zone.h"
#include "options.h"
#include "task.h"
#include "enemy.h"
#include "camera.h"
#include "collection_f2.h"
#include "enemy_update.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_scissortail_decls.h"
#include "regis_licker.h"
#include "motionm.h"
#include "enums/act_scissortail.h"

void Scissortail_CheckRoom12Gate(Thing *t);
void Scissortail_StartMotion(Thing *t, s32 motion);
void Scissortail_StartIdle(Thing *t);
void Scissortail_ReactToTarget(Thing *t);
void Scissortail_PlayMotion6(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 a);
void Scissortail_ChooseAfterReaction(Thing *t);

void Enemy_ForgetTargets(Thing *t);

s32 Scissortail_FindTarget(Thing *t);
s32 Scissortail_ClingToWall(Thing *t);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);
void Quat_AlignToAxis(f32 *q, f32 *v, s8 mode);

/* The direction an actor leans on its support. */
typedef struct {
    u8 pad0[VER(0xD00, 0xD18)];
    f32 lean[3];
} LeanView;

void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
s32 Grid_ShortenSegment(const f32 *from,
                                                                                           const f32 *to, f32 *hit,
                                                                                           f32 *normal, s32 mask, s32 b,
                                                                                           s32 *kind);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

/* Action 1 (moving about): runs every frame the scissortail is not attacking, hurt, down or coming back, and runs its
   step (act[1]) from its table of move steps (D_006DE5E0). Unless it is hiding (unkC37 set) it first updates how much
   each player interests it (0x19, 25, is passed on to the interest code; what it is not known yet), in steps 4 to 8
   picks a target holding at least 250 interest, and checks the gate of room 0x12 (Scissortail_CheckRoom12Gate). On a
   step's first frame it is drawn at full colour.
   Runs every frame it is in action 1 in File 1.
   File 1: Steps: the 20 in D_006DE5E0 (step_tables_f1.c, numbered there).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_RunMoveAction(Thing *t) {
    if (t->unkC37 == 0) {
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x19);
        if (t->act[1] >= 4 && t->act[1] < 9) {
            Enemy_PickTarget(t, 0xFA);
        }
        Scissortail_CheckRoom12Gate(t);
    }
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_006DE5E0[t->act[1]](t);
}

/* One of the scissortail's idle steps: you see it play its motion 7 once, then it starts another idle step; someone
   with at least 250 interest makes it react to them first. Pieces 10 and 11 first play its getting-ready motion (6).
   Runs every frame it is in action 1 (Scissortail_RunMoveAction), step 1 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_PlayMotion7ThenIdle(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 7);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Scissortail_StartIdle(t);
        } else if (Enemy_PickTarget(t, 0xFA) != 0) {
            Scissortail_ReactToTarget(t);
        }
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}

/* Action 2 (attacking): runs every frame the scissortail attacks, and runs its attack step (act[1]) from its table of
   attack steps (jtbl_006DE630, step_tables_f1.c). On a step's first frame (piece 0) it is drawn at full colour.
   Where it sits: action 2 in File 1, and row 2 of D_0071F660 (its table of actions) in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Scissortail_RunAttackAction(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DE630[t->act[1]](t);
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* Action 2 (attacking), step 0: the scissortail slashes at its target. You see its attack (motion 0x12) and hear its
   cry (sound 0x17 of its bank); its attack may touch someone while the motion plays. Then it reacts to its target
   again (Scissortail_ReactToTarget). Without a target nothing happens.
   Where it sits: action 2 (Scissortail_RunAttackAction), step 0 in File 1, and row 2 of D_0071F660, step 0 in File 2.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in player_36_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_AttackTarget(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++; /* on to the next piece */
            t->parts[33] &= 0xFE; /* the byte at 0x115 (contactFlags): mark 1 off, so its attack may touch someone */
            Scissortail_StartMotion(t, 0x12);
            Sound_StartFromBank(t, 0x17, 1); /* its cry */
            break;
        case 1:
            if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
                Scissortail_ReactToTarget(t);
            }
            break;
        }
    }
}

/* Action 3 (hurt): runs every frame after a hit, and runs its hurt step (act[1]) from its table of hurt steps
   (jtbl_006DE640). Its enemy set is marked hurt (mark 0x10 of the set's dead byte); on a step's first frame it is
   drawn at full colour.
   Runs every frame it is in action 3 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_RunHurtAction(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DE640[t->act[1]](t);
}

/* Action 3 (hurt), step 0: after a light hit. You see the scissortail flinch: one of its flinch motions (0x1C, 0x1D
   and so on, by the variant in act[3]). When it ends, Scissortail_ChooseAfterReaction sends it on: down when it has no
   health, else into hiding or back at its target.
   Runs every frame it is in action 3 (Scissortail_RunHurtAction), step 0 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, t->act[3] + 0x1C);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Scissortail_ChooseAfterReaction(t);
        }
        break;
    }
}

/* Action 4 (down): runs every frame the scissortail is down, and runs its down step (act[1]) from its table of down
   steps (jtbl_006DE660). On a step's first frame it is drawn at full colour and its posture (the byte at 0xBA3) goes
   back to 0: on the floor.
   Runs every frame it is in action 4 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_RunDownAction(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->posture = 0;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DE660[t->act[1]](t);
}

/* Action 5 (coming back): runs every frame while the scissortail waits out of sight or comes back into play, and runs
   its step (act[1]) from its table of coming-back steps (jtbl_006DE680). Walls do not stop it, nothing can hit it,
   and players' aim and partners skip it (enemy flags 0x301; 0x100 is not known yet). On a step's first frame its
   colour goes back to full.
   Runs every frame it is in action 5 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_RunReturnAction(Thing *t) {
    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x301; /* players' aim (1) and partners (0x200) skip it; 0x100 not known yet */
    if (t->act[2] == 0) {
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DE680[t->act[1]](t);
}

/* Action 5 (coming back), step 0: the scissortail waits to pounce (motion 0x29) until it has a target and a wall ahead
   to cling to (Scissortail_ClingToWall). Then you see it leap onto the wall (motion 10, 0xA); it is no longer hidden
   (hidden step 0 in its own byte and its set's row, D_0071A05A, read by place: rows are 0x60 bytes), and it crawls its
   route on the wall (action 1, step 2, in its walking motion 8, posture 1: on a wall, lined up by its tilt at 0xD18
   from the wall's out direction at 0xD00). Online, message 7 and message 0x32 (its hidden step) tell the others.
   Runs every frame it is in action 5 (Scissortail_RunReturnAction), step 0 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_WaitToPounce(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->visible = 1; /* drawn */
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 0x29);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Scissortail_FindTarget(t) &&
            (s8)Scissortail_ClingToWall(t)) {
            t->act[2]++; /* on to the next piece */
            Enemy_ForgetTargets(t);
            t->tellOthers = 7;
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        Scissortail_StartMotion(t, 0xA);
        t->unkC2B = 0;
        D_0071A05A[t->set * 0x60] = 0;
        Enemy_SendChangedMessage(t, 0x32);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            Scissortail_SetAction(t, 1, 2);
            t->act[2] = 1;
            Scissortail_StartMotion(t, 8);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            t->posture = 1;
            Quat_AlignToAxis(
                (f32 *)((u8 *)t + ENM(0xD18)), (f32 *)((u8 *)t + ENM(0xD00)), (s8)t->posture);
            memset(t->rootMove, 0, 0xC);
        }
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
        break;
    }
}

/* Sets the timers an enemy starts its action and step with, then picks the step's variant (act[3]: which of its
   animations it uses). All rolls are in 60ths of a second, divided by gFrameStep:
   - moving about: step 0 a random wait (Enemy_RandomWaitFrames); steps 2, 4, 6, 10, 11 and 17 2 to 5 seconds (0x78 to
     0x12B); steps 3, 5, 7 and 8 1 to 2 seconds (0x3C to 0x77); step 9 half a second to a second (0x1E to 0x3B); step
     18 5 to 10 seconds (0x12C to 0x257);
   - attacking, steps 1 and 2: up to 1.5 seconds (0 to 0x59);
   - down, steps 0 and 3: a wait by the difficulty (Enemy_RollWaitByDifficulty, from its row unkC2A), or -1 (no end)
     when dead; coming back, step 6: by the difficulty.
   Called by Scissortail_Init, Scissortail_ReactToTarget, Scissortail_SetAction and 2 others.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 2:
        case 4:
        case 6:
        case 10:
        case 11:
            t->timer1 = (random_number(1) % 0xB4 + 0x78) / gFrameStep;
            break;
        case 3:
        case 5:
        case 7:
        case 8:
            t->timer1 = (random_number(1) % 0x3C + 0x3C) / gFrameStep;
            break;
        case 9:
            t->timer1 = (random_number(1) % 0x1E + 0x1E) / gFrameStep;
            break;
        case 17:
            t->timer1 = (random_number(1) % 0xB4 + 0x78) / gFrameStep;
            break;
        case 18:
            t->timer1 = (random_number(1) % 0x12C + 0x12C) / gFrameStep;
            break;
        }
        break;
    case SCISSORTAIL_ACT_RUN_ATTACK_ACTION:
        if (t->act[1] == 1 || t->act[1] == 2) {
            t->timer1 = (random_number(1) % 0x5A) / gFrameStep;
        }
        break;
    case 4:
        if (t->act[1] == 0 || t->act[1] == 3) {
            if (t->hp > 0) {
                t->timer1 = Enemy_RollWaitByDifficulty(
                    t, t->unkC2A);
            } else {
                t->timer1 = -1;
            }
        }
        break;
    case 5:
        if (t->act[1] == 6) {
            t->timer1 = Enemy_RollWaitByDifficulty(
                t, t->unkC2A);
        }
        break;
    }
    Scissortail_PickVariant(t);
}

/* Keeps the scissortail stuck to the surface it crawls on, so you see it hug the wall or floor. It tests a straight
   line from where it is into the surface (along its lean: the surface's out direction; 100 game units sideways, only
   1 up or down). When the line meets a surface it may climb (marks 1 and 0x100000 of the surface met), it is put one
   unit off the point met, and that becomes its last-frame place too.
   Called by Scissortail_FollowSurfaceEdge and Scissortail_StepSurfaceTurn.
   Name: worked out from what it does (an early name, still in lower case).
   Games: Both games.
   Versions: Japanese. */
void snap_actor_to_support(DrawObjFull *o) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    LeanView *v = (LeanView *)o;
    f32 end[3];

    end[0] = o->pos[0] - 100.0f * v->lean[0];
    end[1] = o->pos[1] - v->lean[1];
    end[2] = o->pos[2] - 100.0f * v->lean[2];
    if (Grid_ShortenSegment(
            o->pos, end, hit, normal, -1, 0, &kind) != 0) {
        if ((kind & 1) && (kind & 0x100000)) {
            Vec3_Add(o->pos, hit, v->lean);
            *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        }
    }
}

/* Starts action 1, step 19 (0x13): the glide online to the place another player's console sent
   (Scissortail_GlideToSentPose), without saving where it starts. The "13" in its name is 0x13 written without its 0x:
   the step is 19.
   Held in row 36 of gEnemySlideStarts (the table of each enemy type's slide starters), which
   Enemy_StartSlideToSavedPose runs when such a message comes.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_StartAction1Step13(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x13);
}

/* Plays the scissortail's sounds as its animations pass set frames, so you hear its steps, claws and cries in time with
   what it does. Enemy_RunMotionEvents calls it every frame an animation plays. For each animation number (the cases
   below) it lists the animation frames (first number) at which a sound (second number) plays; the third, 2, is how
   many sounds to pick from (Enemy_PlaySoundAtFrame). Which sound each number is has not been worked out yet.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x65:
        Enemy_PlaySoundAtFrame(0x46, t, 8, 2, speed);
        break;
    case 0x8C:
    case 0x96:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x50, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7A, t, 0, 2, speed);
        break;
    case 0x8D:
    case 0x97:
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        break;
    case 0x8E:
    case 0x8F:
    case 0x90:
    case 0x91:
    case 0x92:
    case 0x93:
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x66, t, 0, 2, speed);
        break;
    case 0x94:
    case 0x95:
    case 0x9E:
    case 0x9F:
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x50, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x84, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x98, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xAA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xBA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xCE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xDA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xFC, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x118, t, 0, 2, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x1E, t, 0x10, 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0x48, t, 0x10, 0, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(4, t, 0xA, 0, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(4, t, 4, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x62, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0xA0, t, 8, 2, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(0, t, 0xE, 0, speed);
        break;
    case 0x160:
        Enemy_PlaySoundAtFrame(4, t, 2, 0, speed);
        break;
    case 0x163:
        Enemy_PlaySoundAtFrame(0x14, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0xA4, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 0xC, 0, speed);
        break;
    }
}
