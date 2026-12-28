/* FILE 1 ONLY | game > scripts > thanatos_scripted_jump_at_target_f1.c */
/* Thanatos's scripted jump at its target in File 1. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "zone.h"
#include "gamedecl.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "script.h"
#include "message.h"
#include "job.h"
#include "thanatos_scripted_jump_at_target_f1_decls.h"


/* A scripted Thanatos's leap onto its target: it crouches (motion 5) unless already standing in motion 4, jumps up
   and forward with motion 0x11 (rising at 150, falling by 5 a frame), hangs over its target for a time that grows
   with the distance, comes down on it with sound 0x33, then lands with motion 0x12, a dust effect (0x81) and a camera
   shake, and ends the action (Enemy_RecoverFromHit) when the landing motion ends. Sub-step 3 (act[3]) may move it
   over its
   target's spot once more after a random wait.
   File 2 keeps its goal at 0xC60 and its speed at 0xD74, and its camera call takes one more value.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_ScriptedJumpAtTarget(Thing *t) {
    JumpAtView *v = (JumpAtView *)t;
    Mat44 m;
    Vec3 dir;
    Vec3 fwd;
    s16 ang[4];

    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x41;
        /* fall through */
    case 0:
        t->act[3] = 0;
        t->unk_D50 = 0x2D0 / gFrameStep;
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            t->act[2] = 2;
            if (D_0070956A[0] != (u16)t->layers[0].motion) {
                Enemy_StartMotionForSet(t, 0x11, 0, 0.0f, 10.0f);
            }
            fwd.x = 0.0f;
            fwd.z = 15.0f;
            fwd.y = 0.0f;
            Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&dir, &fwd, &m);
            *(Vec3 *)v->vel = dir;
            v->vel[1] = 150.0f;
            v->accel[0] = 0.0f;
            v->accel[1] = -5.0f;
            v->accel[2] = 0.0f;
            break;
        }
        t->act[2] = 1;
        Enemy_StartMotionForSet(t, 5, 0, 0.0f, 5.0f);
        t->parts[33] |= 1;
        return;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[2]++;
            Enemy_StartMotionForSet(t, 0x11, 0, 0.0f, 10.0f);
            fwd.x = 0.0f;
            fwd.z = 15.0f;
            fwd.y = 0.0f;
            Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&dir, &fwd, &m);
            *(Vec3 *)v->vel = dir;
            v->vel[1] = 150.0f;
            v->accel[0] = 0.0f;
            v->accel[1] = -5.0f;
            v->accel[2] = 0.0f;
        }
        return;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (!(t->layers[0].frame < 36.0f)) {
            t->act[2]++;
            t->noHitTimer = 0xFF;
            t->castsShadow = 0;
        }
        break;
    case 3:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->noHitTimer = 0xFF;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        t->pos[0] += v->vel[0];
        v->vel[0] += v->accel[0];
        t->pos[2] += v->vel[2];
        v->vel[2] += v->accel[2];
        if (v->vel[1] < 0.0f) {
            t->act[2]++;
        }
        break;
    case 4:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->noHitTimer = 0xFF;
        t->act[2]++;
        D_0023C020 = v->goal.x - t->pos[0];
        D_0023C01C = v->goal.z - t->pos[2];
        D_0023C018 = Math_SafeSqrt(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);
        t->timer0 = D_0023C018 / 500.0f;
        t->timer0 = t->timer0 * 4;
        t->timer0 = t->timer0 / gFrameStep;
        break;
    case 5:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->noHitTimer = 0xFF;
        if (--t->timer0 <= 0) {
            t->act[2]++;
            t->castsShadow = 1;
            Enemy_PlayVariedSoundAtFrame(t->layers[0].frame, t, 0x33, 1, 1.0f);
            if (t->act[3] < 2) {
                t->act[3] = 0x63;
                v->goal = *(Vec3 *)gScriptedThanatosTarget->pos;
                t->pos[0] = v->goal.x;
                t->pos[2] = v->goal.z;
            }
        }
        Geom_PitchAndHeadingTo(ang, t->pos, gScriptedThanatosTarget->pos);
        t->rot[1] = ang[1];
        break;
    case 6:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->noHitTimer = 0xFF;
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        if (t->pos[1] < t->floorY) {
            t->act[2]++;
            t->pos[1] = t->floorY;
            Enemy_StartMotionForSet(t, 0x12, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks((Actor *)t);
            flmatInit(&m);
            Effect_SpawnWithCounter(0x81, &m, t->pos, 0);
#ifdef VERSION_F2
            func_00595390(2.0f, 0, 0, 30 / gFrameStep, 0); /* File 2's camera call takes one more value */
#else
            Camera_AskForKind5View(2.0f, 0, 0, 30 / gFrameStep);
#endif
        }
        break;
    case 7:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            Enemy_RecoverFromHit(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (D_0070951C[0] != (u16)t->layers[0].motion && D_00709522[0] != (u16)t->layers[0].motion) {
            t->act[3]++;
            t->timer3 = random_number(1) & 0x7F;
            t->timer3 = t->timer3 + 0x3F;
            t->timer3 = t->timer3 & 0x7F;
        }
        break;
    case 1:
        if (--t->timer3 <= 0 && t->act[2] >= 4) {
            t->act[3]++;
            v->goal = *(Vec3 *)gScriptedThanatosTarget->pos;
            t->pos[0] = v->goal.x;
            t->pos[2] = v->goal.z;
        }
        break;
    }
}
