/* BOTH GAMES | game > enemies > thanatos > thanatos_turn_head.c */
/* Thanatos Tyrant (enemy type 43, 0x2B): turning its head toward its target (Thanatos_TurnHeadToTarget).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "vu0.h"
#include "g_mutant_actions.h"
#include "game_enemies_thanatos_decls.h"
#include "game_enemies_thanatos_file_types.h"
#include "enums/act_thanatos.h"

extern void *gThanatosTarget;


/* The block table of a model slot (Slot1468.blockTable): a bone's world matrix per entry. */
typedef struct {
    u8 pad0[0x820];
    f32 *block[0x80];
} ThanatosModelView;

/* Its head's turn (0xCD8 / 0xCF0: pitch, yaw, roll). */
typedef struct {
    u8 pad0[VER(0xCD8, 0xCF0)];
    s16 head[3];
} ThanatosHeadView;

void Model_SetBoneAngles(Actor *t, s32 bone, s16 *ang);

/* Turns Thanatos's head towards its target's head, so you see it watch the player. Its head is bone 18 (0x12) of
   its skeleton (a bone is one moving part of the model); the angles are taken from its bone 22 to the target's bone 11.
   The head turns by at most 0x200 a frame (about 3 degrees; 0x10000 is a full turn) on each axis.
   It looks straight ahead when it has no target, its interest in the target is under 250 (0xFA), it is setting up or
   hurt (action 0 or 3), or it plays one of the motions of the list `mode` picks (mode 0: D_00707B48, read through the
   motion table D_00707E90; else D_00707B58 through D_00709500).
   Sideways it turns at most 0x2800 (about 56 degrees) each way, and looks ahead when the target is more than 0x4000
   (a quarter turn) off; up at most 0x1800 (about 34 degrees) and down 0x1400 (about 28 degrees).
   Before the angles are taken, the heights of the two bones' places are swapped, so the up-and-down angle comes out
   the other way round; why is not known yet.
   Runs every frame, from Thanatos_Update.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_TurnHeadToTarget(Thing *t, u8 mode) {
    s16 ang[3];
    ThanatosHeadView *h = (ThanatosHeadView *)t;
    s32 id;
    s16 m;
    f32 *ours;
    f32 *theirs;
    f32 y;

    gThanatosTarget = t->target;
    if (gThanatosTarget == NULL) {
        ang[2] = 0;
        ang[1] = 0;
        ang[0] = 0;
    } else if (t->interest[0][t->targetIndex] < 0xFA) {
        ang[2] = 0;
        ang[1] = 0;
        ang[0] = 0;
    } else if (t->act[0] == 0 || t->act[0] == THANATOS_ACT_HURT) {
        ang[2] = 0;
        ang[1] = 0;
        ang[0] = 0;
    } else {
        for (gSharedLoopCounter = 0;; gSharedLoopCounter++) {
            if (mode == 0) {
                if ((id = D_00707B48[gSharedLoopCounter]) == 0xFFFF) {
                    break;
                }
                m = D_00707E90[id].motion;
            } else {
                if ((id = D_00707B58[gSharedLoopCounter]) == 0xFFFF) {
                    break;
                }
                m = D_00709500[id].motion;
            }
            if (m == t->motionTracks[0].motion) {
                ang[2] = 0;
                ang[1] = 0;
                ang[0] = 0;
                goto turn;
            }
        }
        ours = ((ThanatosModelView *)t->model)->block[22];
        theirs = ((ThanatosModelView *)((Thing *)gThanatosTarget)->model)->block[11];
        y = ours[13];
        ours[13] = theirs[13];
        theirs[13] = y;
        Geom_PitchAndHeadingTo(ang, &ours[12], &theirs[12]);
        ang[1] -= t->rot[1];
        if ((u16)ang[1] < 0x8000) {
            if ((u16)ang[1] > 0x4000) {
                ang[1] = 0;
            } else if ((u16)ang[1] > 0x2800) {
                ang[1] = 0x2800;
            }
        } else if ((u16)ang[1] < 0xC000) {
            ang[1] = 0;
        } else if ((u16)ang[1] < 0xD800) {
            ang[1] = -0x2800;
        }
        if ((u16)ang[0] < 0x8000) {
            if ((u16)ang[0] > 0x1800) {
                ang[0] = 0x1800;
            }
        } else if ((u16)ang[0] < 0xEC00) {
            ang[0] = -0x1400;
        }
    }
turn:
    if (h->head[1] < ang[1]) {
        h->head[1] += 0x200;
        if (h->head[1] >= ang[1]) {
            h->head[1] = ang[1];
        }
    }
    if (h->head[1] > ang[1]) {
        h->head[1] -= 0x200;
        if (h->head[1] <= ang[1]) {
            h->head[1] = ang[1];
        }
    }
    if (h->head[0] < ang[0]) {
        h->head[0] += 0x200;
        if (h->head[0] >= ang[0]) {
            h->head[0] = ang[0];
        }
    }
    if (h->head[0] > ang[0]) {
        h->head[0] -= 0x200;
        if (h->head[0] <= ang[0]) {
            h->head[0] = ang[0];
        }
    }
    h->head[2] = 0;
    Model_SetBoneAngles(&t->actor, 0x12, h->head);
}
