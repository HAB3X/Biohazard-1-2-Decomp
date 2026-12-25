/* BOTH GAMES | game > enemies > thanatos > thanatos.c */
/* Thanatos Tyrant (enemy type 43, the huge tyrant that hunts the players): helpers both games share, and its steps
   after a hit (action 3).

   Its actions, by the number in act[0] (File 1; step_tables_f1.c): 0 set up, 1 roam, 2 attack, 3 hurt, 4 slide to a
   spot another machine sent, 5 wait, 6 chase, 7 go for its target, 8 head for the next room, 9 come into a room,
   10 hidden. Its hurt steps, by act[1]: 0 and 5 Thanatos_Flinch, 1 and 2 Thanatos_ReactToHit, 3
   Thanatos_FlinchMotion10, 4 Thanatos_StaggerAndHold.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"
#include "script.h"
#include "vu0.h"
#include "thanatos.h"
#include "caterpillar.h"
#include "game_enemies_thanatos_decls.h"

/* The parts of an actor that the cell counter touches. */
typedef struct {
    u8 pad0[0x16C];
    u8 tracksCell;  /* 0x16C: the actor's wallFlags (actor_fields.h): 1 when it touched a wall this frame */
    u8 pad16D[VER(0xD54, 0xD6C) - 0x16D];
    s16 cellFrames; /* 0xD54 */
} CellCounterView;

/* A number that moves towards a limit: value (0x1B4, the third number of the collision sphere, sphere[2], in
   actor_fields.h), its step each time, its limit, whether it is moving (active) and a short count before each step. */
typedef struct {
    u8 pad0[0x1B4];
    f32 value;
    u8 pad1[VER(0xC68, 0xC84) - 0x1B8];
    f32 step;
    u8 pad2[VER(0xC78, 0xC94) - VER(0xC6C, 0xC88)];
    f32 limit;
    u8 pad3[4];
    s8 active;
    s8 count;
} RampView;


s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Thanatos_ChooseNext(Thing *t);

/* A wait of the actor's. */
typedef struct {
    u8 pad[VER(0xD52, 0xD6A)];
    s16 timer; /* 0xD52 */
} ThanatosTimerView;

/* Counts how many frames in a row Thanatos has been pushing against a wall without leaving one square of the floor,
   8 by 8 game units: so how long it has been stuck. The count goes back to 0 on a frame it touches no wall, or when
   it moves into another square. The answer is the count, kept below 32768 (the top bit of the 16-bit count is cut
   off).
   Runs every frame, first thing in Thanatos_Update (which does not use the answer; the count stays in the enemy, at
   cellFrames).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s16 count_frames_in_same_cell(Thing *t) {
    CellCounterView *c = (CellCounterView *)t;
    s32 x, prevX, z, prevZ;

    /* touched no wall this frame: start again */
    if (c->tracksCell == 0) {
        return c->cellFrames = 0;
    }
    /* its place now and last frame, as whole game units; dropping the last three bits (& ~7) gives the square */
    x = (s32)t->pos[0];
    prevX = (s32)t->prevPos[0];
    z = (s32)t->pos[2];
    prevZ = (s32)t->prevPos[2];
    if ((x & ~7) != (prevX & ~7)) {
        return c->cellFrames = 0;
    }
    if ((z & ~7) != (prevZ & ~7)) {
        return c->cellFrames = 0;
    }
    /* still in the same square and against a wall: one frame more */
    c->cellFrames++;
    return c->cellFrames & 0x7FFF;
}

/* Moves a number of Thanatos's step by step towards its limit, and stops there. The number is the third number of
   its collision sphere (sphere[2], the byte offset 0x1B4 in the enemy), so it moves the ball that players bump
   against. While active is on, each time the short count runs out (it is set back to 1, so every frame) the number
   gains step (step may be below 0); once it reaches or passes the limit it is set to the limit and active goes off.
    Thanatos's strikes (Thanatos_StrikeStep, Thanatos_StrikeStepF2) set it going, so its reach grows with the blow.
   Called by Thanatos_UpdateScripted (still in machine code, in both games), the update of a Thanatos a room script
   drives.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_StepRampValue(Thing *t) {
    RampView *r = (RampView *)t;

    if (r->active != 0) {
        if (--r->count <= 0) {
            r->count = 1;
            r->value += r->step;
            if (r->step > 0.0f) {
                if (r->value >= r->limit) {
                    r->active = 0;
                    r->value = r->limit;
                }
            } else if (r->value <= r->limit) {
                r->active = 0;
                r->value = r->limit;
            }
        }
    }
}

/* Tells whether Thanatos's blow can land now: whether the animation it plays (its first layer: an enemy can play
   several animations at once, blended, and the first is the main one) is one of its four attack motions and inside
   the frames where the blow lands:
     motion 0x12C: frames 30 to 44 (1 to 1.5 seconds in, at 30 a second)
     motion 0xCB:  frames 16 to 32 (about half a second to a second in)
     motion 0x12D: frames 158 to 168 (about 5.3 to 5.6 seconds in)
     motion 0x139: frames 16 to 36 (about half a second to 1.2 seconds in)
   Which swing each motion is has not been checked. Out: 1 when the blow can land, 0 when not.
   Runs every frame of an attack, from Thanatos_StrikeStep, Thanatos_StrikeStepF2 and Thanatos_TurnAndWatchTarget;
   you see the player hit only inside these frames.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Thanatos_IsInStrikeFrames(Thing *t) {
    switch ((u16)t->layers[0].motion) {
    case 0x12C:
        if (t->layers[0].frame >= 30.0f && t->layers[0].frame <= 44.0f) {
            return 1;
        }
        break;
    case 0xCB:
        if (t->layers[0].frame >= 16.0f && t->layers[0].frame <= 32.0f) {
            return 1;
        }
        break;
    case 0x12D:
        if (t->layers[0].frame >= 158.0f && t->layers[0].frame <= 168.0f) {
            return 1;
        }
        break;
    case 0x139:
        if (t->layers[0].frame >= 16.0f && t->layers[0].frame <= 36.0f) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Action 3, hurt: runs the hurt step Thanatos is in (the table jtbl_00707B20: a flinch, a bigger reaction or a
   stagger). It also marks its enemy set as hurt (the 0x10 mark of the set's unk45 number) and keeps who hit it
   (partner) in D_0023BFF0, where the hurt steps and Thanatos_TakeHit find it.
   Runs every frame while Thanatos is in action 3, from its action table; you see it reel from a hit.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_Hurt(Thing *t) {
    gEnemySets[t->set].unk45 |= 0x10;
    D_0023BFF0 = t->partner;
    jtbl_00707B20[t->act[1]](t);
}

/* Hurt steps 0 and 5: Thanatos flinches. It plays the flinch motion for the way the blow came from (hitWhere, set
   when the hit landed), from the table D_0023B2D8, then chooses what to do next.
   It differs from Thanatos_ReactToHit only in that table: Thanatos_ReactToHit takes its motions from D_0023B2E0.
   Runs every frame while Thanatos is in hurt step 0 or 5 (from Thanatos_Hurt); you see it flinch.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_Flinch(Thing *t) {
     switch (t->act[2]) {
    /* Piece 0: first run the shared answer to a hit (Enemy_RunHitReaction: who hit it, the hit's effect), then run
       on into piece 0xFF. */
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    /* Piece 0xFF (255): start the reaction. Thanatos_TakeHit and Thanatos's step pickers start a step at this piece,
       skipping the shared answer; a step started here tells the other machines (event 0x3E). */
    case 0xFF:
        /* Hit while it played the motion in D_00707EBE past frame 40 (one of its turning motions; which one has not
           been checked): it is turned half round (0x8000 is a half turn) and the turn kept in its bone 1 (the bone at
           0x824 of its model, whose turn is reset to none) is cleared, and it uses the motion for that side from
           D_0023B2E8 instead. */
        if (D_00707EBE[0] == (u16)t->layers[0].motion && !(t->layers[0].frame < 40.0f)) {
            t->rot[1] += (s16)0x8000;
            flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
            Thanatos_SetMotion(t, D_0023B2E8[t->hitWhere], 0, 0.0f, 10.0f);
        } else {
            Thanatos_SetMotion(t, D_0023B2D8[t->hitWhere], 0, 0.0f, 10.0f);
        }
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        break;
    /* Piece 1: play the flinch. When the animation's frame carries event mark 0x40 (a mark set in the animation
       itself, where the reaction may end), choose what to do next; with the 0x20 enemy mark on, also tell the other
       machines (event 0x58). */
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            if (t->enemyFlags & 0x20) {
                t->tellOthers = 0x58;
            }
            Thanatos_ChooseNext(t);
        }
        break;
    }
}

/* Hurt steps 1 and 2: Thanatos reacts to a harder hit. The same as Thanatos_Flinch, piece for piece, but its
   motion for the side it was hit from (hitWhere) comes from the table D_0023B2E0, not D_0023B2D8.
   Runs every frame while Thanatos is in hurt step 1 or 2 (from Thanatos_Hurt); you see it reel back.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_ReactToHit(Thing *t) {
    switch (t->act[2]) {
    /* Piece 0: the shared answer to a hit, then on into piece 0xFF (as in Thanatos_Flinch). */
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    /* Piece 0xFF: start the reaction (as in Thanatos_Flinch); a step started here tells the others (event 0x3E). */
    case 0xFF:
        if (D_00707EBE[0] == (u16)t->layers[0].motion && !(t->layers[0].frame < 40.0f)) {
            t->rot[1] += (s16)0x8000;
            flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
            Thanatos_SetMotion(t, D_0023B2E8[t->hitWhere], 0, 0.0f, 10.0f);
        } else {
            Thanatos_SetMotion(t, D_0023B2E0[t->hitWhere], 0, 0.0f, 10.0f);
        }
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        break;
    /* Piece 1: play it; at the animation's 0x40 event mark choose what to do next (as in Thanatos_Flinch). */
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            if (t->enemyFlags & 0x20) {
                t->tellOthers = 0x58;
            }
            Thanatos_ChooseNext(t);
        }
        break;
    }
}

/* Every five seconds, turns Thanatos's first four model parts back on (its model is drawn in parts, and each part
   can be shown or hidden), or only the first three once event flag 0x77 or 0x78 is set: the story has then taken
   away the fourth part.
   Runs every frame, from Thanatos_Update.
   The event flags sit in gWorldState.flags from word 0x60, 32 flags to a word, so word 0x63's 0x800000 mark is
   event flag 0x77 (3 times 32, plus 23) and its 0x1000000 mark is flag 0x78.
   Code note: the code reads them as gWorldState.flags[0x63]; written as gEventFlags[3] the rebuilt program would be
   two instructions shorter than the original. The game plays the same.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_ShowModelParts(Thing *t) {
    ThanatosTimerView *v = (ThanatosTimerView *)t;
    s16 i;

    if (--v->timer <= 0) {
        v->timer = 0x12C / gFrameStep; /* 300 sixtieths: 5 seconds */
        for (i = 0; i < 4; i++) {
            t->parts[i] = 1;
        }
        if (gWorldState.flags[0x63] & 0x800000) {
            t->parts[3] = 0;
        }
        if (gWorldState.flags[0x63] & 0x1000000) {
            t->parts[3] = 0;
        }
    }
}

/* Online: starts Thanatos's slide to the place another machine sent. Enemy_StartSlideToSavedPose runs row 43 of the
   table gEnemySlideStarts (enemy_handlers_f1.c and enemy_handlers_f2.c). A Thanatos with a def entry (the variant a
   room script drives; def picks its variant of the enemy type) goes to action 7 (going for its target); any other to
   action 4 in File 1 (sliding to the sent spot) or action 0xB (11) in File 2 (going back to its post).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_StartAction4Or7(Thing *t) {
    if (t->def != 0) {
        t->act[0] = 7;
    } else {
        t->act[0] = VER(4, 0xB);
    }
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}

typedef struct {
    u8 pad0[0x10];
    s16 holdTimer;                      /* 0x10: hold countdown in motion 0x19 */
    u8 pad12[VER(0xC2A, 0xC47) - 0x12];
    u8 diffParam;                       /* 0xC2A: difficulty timer scale selector */
    u8 padC2B[VER(0xC36, 0xC54) - VER(0xC2B, 0xC48)];
    s8 netEvent;                        /* 0xC36: network event code */
} ThanatosStaggerView;

typedef struct {
    u8 pad0[0x824];
    u8 *bone1;                          /* 0x824: skeleton bone 1 */
} ThanatosBone1Model;

/* Hurt step 4: Thanatos staggers after a heavy blow. It plays motions 0xC and then 0x13 (the stagger), holds motion
   0x19 for a wait set by the difficulty, then plays 0x18 (getting back up) and chooses what to do next. Nothing can
   hit it during the whole step.
   Runs every frame while Thanatos is in hurt step 4 (from Thanatos_Hurt); you see it stagger, hold still, then
   recover.
   In: t, Thanatos. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (action 3, step 4: stagger and hold)
void Thanatos_StaggerAndHold(Thing *t) {
    ThanatosStaggerView *v = (ThanatosStaggerView *)t;

    t->unk32 = 0xFF; /* noHitTimer (the byte at 0x32): 0xFF, nothing can hit it */
    switch (t->act[2]) {
    /* Piece 0: the shared answer to a hit, then on into piece 0xFF (as in Thanatos_Flinch). */
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    /* Piece 0xFF: start the stagger; Thanatos_TakeHit starts this step here when a hit staggers it. Hit while turning
       (the motion in D_00707EBE) past frame 40: turned half round
       first and its bone 1's turn cleared, as in Thanatos_Flinch. A step started here tells the others (event 0x3E,
       netEvent being the same byte as tellOthers). */
    case 0xFF:
        if (D_00707EBE[0] == (u16)t->layers[0].motion) {
            if (!(t->layers[0].frame < 40.0f)) {
                t->rot[1] = t->rot[1] - 0x8000;
                flmatInit33((f32 *)(((ThanatosBone1Model *)t->model)->bone1 + 0x40));
            }
        }
        Thanatos_SetMotion(t, 0xC, 0, 0.0f, 10.0f);
        Actor_ClearTrackRestartMarks(&t->actor);
        if (t->act[2] == 0xFF) {
            v->netEvent = 0x3E;
        }
        t->act[2] = 1;
        break;
    /* Piece 1: when motion 0xC ends, start motion 0x13. */
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            t->act[2]++; /* on to the next piece */
            Thanatos_SetMotion(t, 0x13, 0, 0.0f, 10.0f);
        }
        break;
    /* Piece 2: when motion 0x13 ends, roll the hold's length (frames at 30 a second, from the difficulty and its
       diffParam number, by Enemy_RollWaitByDifficulty) and start the hold, motion 0x19. */
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            t->act[2]++; /* on to the next piece */
            v->holdTimer = Enemy_RollWaitByDifficulty(
                t, v->diffParam);
            Thanatos_SetMotion(t, 0x19, 0, 0.0f, 10.0f);
        }
        break;
    /* Piece 3: hold; when the wait runs out, get back up (motion 0x18). */
    case 3:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--v->holdTimer <= 0) {
            t->act[2]++; /* on to the next piece */
            Thanatos_SetMotion(t, 0x18, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(&t->actor);
        }
        break;
    /* Piece 4: at the animation's 0x40 event mark (where the getting up may end), choose what to do next. */
    case 4:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            Thanatos_ChooseNext(t);
        }
        break;
    }
}
