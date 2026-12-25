/* BOTH GAMES | game > enemies > licker > licker_reach_for_target.c */
/* Licker (type 0): action 2, the step in which it reaches for its target (Licker_ReachForTargetStep).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "vu0.h"
#include "alpha_hunter_actions.h"
#include "game_enemies_licker_decls.h"

#ifdef VERSION_F2
#define Licker_ChangeAction \
    Licker_StartActionSavingOld
#endif

/* The members of an actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0x115];
    u8 unk115;
    u8 pad116[VER(0xBA1, 0xBB9) - 0x116];
    u8 animSet;
    u8 padBA2[VER(0xC40, 0xC5C) - VER(0xBA2, 0xBBA)];
    f32 scale;
} ScaledView;

/* The members of an actor's model that object.h does not name yet: two bone matrices inside it. */
typedef struct {
    u8 pad0[0x82C];
    u8 *unk82C;
    u8 pad830[0x890 - 0x830];
    Mat44 *unk890;
} ReachModelBones;

void Sound_StartFromBank(DrawObjFull *o, s32 a, s32 b);
void Licker_LeaveRestingPoseStep(DrawObjFull *t);
void Licker_ChangeAction(DrawObjFull *t, s32 a, s32 b);

void Licker_StartReach(DrawObjFull *o, void *ptr);
/* Action 2, step 1. Reaches for its target: starts a motion chosen by the distance to the target, stretches one
   bone of its model by the scale it works out, and goes back to action 1 when the motion ends.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_ReachForTargetStep(DrawObjFull *o) {
    ScaledView *v = (ScaledView *)o;
    DrawObjFull *target = (DrawObjFull *)o->unk24;

    if (target == NULL) {
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Licker_StartReach(
            o, ((ReachModelBones *)target->model)->unk82C + 0x30);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        v->unk115 &= 0xFE;
        Sound_StartFromBank(o, 6, 1);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, gEnemySpeedsColumn2[v->animSet][0]) > 0) {
            Licker_ChangeAction(o, 1, VER(0xD, 0xA));
            o->act[2] = 2;
        }
        if (v->scale != 1.0f) {
            flmatScaleFactor33(((ReachModelBones *)o->model)->unk890 + 1, 1.0f, 1.0f, v->scale);
        }
        break;
    case 2:
        if (Licker_TickBlendedMotion(o, gEnemySpeedsColumn2[v->animSet][0]) > 0) {
            v->unk115 |= 1;
            Licker_ChangeAction(o, 1, VER(0xD, 0xA));
            o->act[2] = 2;
        }
        if (v->scale != 1.0f) {
            flmatScaleFactor33(((ReachModelBones *)o->model)->unk890 + 1, 1.0f, 1.0f, v->scale);
        }
        break;
    case 12:
    case 13:
        Licker_LeaveRestingPoseStep(o);
        break;
    }
}
