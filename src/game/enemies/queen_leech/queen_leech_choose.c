// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > queen leech > queen_leech_choose.c */
/* Queen leech (type 19): starting a motion (QueenLeech_StartMotion) and choosing its next step (QueenLeech_ChooseNext,
   QueenLeech_PickRandomAction). */
/* Queen leech (type 19). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "queen_leech.h"
#include "character.h"
#include "gamma_hunter_f1.h"
#include "enemy_targeting_f1.h"
#include "game_enemies_queen_leech_decls.h"
#include "enums/act_queen_leech.h"

typedef struct {
    f32 speed;
    u8 unk4[8];
} ActorSpeed;

extern s16 gQueenLeechLoop;          /* (a shared loop counter) */
extern void *gQueenLeechTarget;
extern Vec4f **D_006F4CCC[];
extern ActorSpeed gEnemySpeeds[];
extern u8 gQueenLeechRandom;           /* the row of D_006FB920 last picked */

void start_motion_on_unmarked_tracks(Thing *t, s16 motion,
                                                                                         u32 blend, f32 start);
void QueenLeech_ChooseStep(Thing *t);

/* NOT USED BY FILE 2: its own is in game/enemies/queen_leech/queen_leech_helpers_f2.c. */
/* Starts a motion with a blend of the given length from a frame (a motion that is playing already plays on) and
   turns its tracks on.
   File 1 only. */
/* match: the empty loop is the original's. */
void QueenLeech_StartMotion(Thing *t, s32 motion, u32 blend, f32 start) {
    for (gQueenLeechLoop = 0; gQueenLeechLoop < t->anims->per; gQueenLeechLoop++) {
    }
    start_motion_on_unmarked_tracks(t, motion, blend, start);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Picks the nearest player as its target and its next step (QueenLeech_ChooseStep), and sets its shadow and
   collision sphere. Mode 1 also moves its motion on by one frame.
   Both games. */
void QueenLeech_ChooseNext(Thing *t, s32 mode) {
    u8 r;

    FIELD(t, u8, VER(0xCF5, 0xD0D)) = 0;
    r = QueenLeech_FindNearestPlayer(t);
    switch (r) {
    case 0:
        t->targetIndex = r;
        break;
    case 0xFF:
        t->targetIndex = 0;
        break;
    }
    t->target = &((Character *)gPlayers)[t->targetIndex];
    gQueenLeechTarget = t->target;
    QueenLeech_ChooseStep(t);
    t->parts[33] |= 1;
    t->shadowDef = D_0023AFF8[0];
    t->hitShape = VER(D_0023B000, D_24A000)[0];
    t->postureQuat = **D_006F4CCC[0];
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    if ((u8)mode == 1) {
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
    }
}

/* Starts one of 16 actions at random from the table, unless it is not ours to run. For the second kind it is always
   action 2, step 0.
   Both games. */
void QueenLeech_PickRandomAction(Thing *t) {
    if (QueenLeech_YieldToRoomOwner(t) == 0) {
        gQueenLeechRandom = random_number(1) & 0xF;
        t->act[0] = D_006FB920[gQueenLeechRandom][0];
        t->act[1] = D_006FB920[gQueenLeechRandom][1];
        t->act[2] = 0xFF;
        t->act[3] = 0;
        FIELD(t, u8, VER(0xCF5, 0xD0D)) = 1;
        if (t->unk4 == 1) {
            t->act[0] = QUEEN_LEECH_ACT_RUN_ATTACK_ACTION;
            t->act[1] = 0;
        }
    }
}

/* Sets the 16 joint oscillators to their starting angle and frame-rate-scaled speed, with paired start delays.
   Both games. */
void QueenLeech_InitTailSwing(Enemy *t) {
    u8 rate = gFrameStep;
    s8 delay = 2;
    s16 i;
    s16 scale = rate;

    for (i = 0; i < 16; i++) {
        JointSwing *j = &gQueenLeechSwings[i];

        j->phase = 0;
        j->bone = D_006FB960[i];
        j->angles.v[0] = 0;
        j->angles.v[1] = 0;
        j->angles.v[2] = 0x666;
        j->speed.v[2] = 0x18A;
        j->speed.v[2] *= scale;
        j->acceleration.v[2] = 0;
        j->acceleration.v[2] *= scale;
    }
    for (i = 0; i < 16; i += 2) {
        JointSwing *j = &gQueenLeechSwings[i];

        j[0].delay = delay / rate;
        j[1].delay = delay / rate;
        delay += 12;
    }
}

/* Steps one joint oscillator through its initial delay, outward swing, deceleration, reversal, and return.
   Both games. */
void QueenLeech_StepJointSwing(Enemy *t, u8 index) {
    switch (gQueenLeechSwings[index].phase) {
    case 0:
        if (--gQueenLeechSwings[index].delay > 0) {
            break;
        }
        gQueenLeechSwings[index].phase = 1;
        /* fall through */
    case 1:
        gQueenLeechSwings[index].angles.v[2] += gQueenLeechSwings[index].speed.v[2];
        if (gQueenLeechSwings[index].angles.v[2] > 0x71C) {
            gQueenLeechSwings[index].phase++;
            gQueenLeechSwings[index].acceleration.v[2] = -20;
            gQueenLeechSwings[index].acceleration.v[2] *= gFrameStep;
        }
        break;
    case 2:
        gQueenLeechSwings[index].angles.v[2] += gQueenLeechSwings[index].speed.v[2];
        gQueenLeechSwings[index].speed.v[2] += gQueenLeechSwings[index].acceleration.v[2];
        if (gQueenLeechSwings[index].angles.v[2] > 0x18E2) {
            gQueenLeechSwings[index].phase++;
            gQueenLeechSwings[index].speed.v[2] = -gQueenLeechSwings[index].speed.v[2];
            gQueenLeechSwings[index].acceleration.v[2] = -gQueenLeechSwings[index].acceleration.v[2];
            gQueenLeechSwings[index].acceleration.v[2] = 0;
        }
        break;
    case 3:
        gQueenLeechSwings[index].angles.v[2] += gQueenLeechSwings[index].speed.v[2];
        gQueenLeechSwings[index].speed.v[2] += gQueenLeechSwings[index].acceleration.v[2];
        if (gQueenLeechSwings[index].angles.v[2] < 0x9F4) {
            gQueenLeechSwings[index].phase++;
        }
        break;
    case 4:
        gQueenLeechSwings[index].angles.v[2] += gQueenLeechSwings[index].speed.v[2];
        if (gQueenLeechSwings[index].angles.v[2] < 0x666) {
            gQueenLeechSwings[index].phase = 1;
            gQueenLeechSwings[index].speed.v[2] = 0x18A;
            gQueenLeechSwings[index].speed.v[2] *= gFrameStep;
        }
        break;
    case 5:
        if (--gQueenLeechSwings[index].delay <= 0) {
            gQueenLeechSwings[index].phase = 1;
        }
        break;
    }
}
