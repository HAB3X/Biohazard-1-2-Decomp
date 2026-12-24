/* FILE 1 ONLY | game > enemies > tentacle tip > init_f1.c */
/* Room setup and scaled root-motion translation for the File 1 severed tentacle tip (type 55). */

#include "tentacle_tip.h"
#include "enums/act_tentacle_tip.h"

/* Identity helper that keeps t->pos[1] and t->pos[2] as the left add.s operand like g_mutant_f1.c.
   File 1 only. */
static inline f32 TentacleTip_F32Val(f32 v) {
    return v;
}

/* Sets up the tentacle tip's matrix, collision spheres, scale, visibility, and starting action (hidden in action 5 or
   active in action 1).
   File 1 only. */
void TentacleTip_Init(Thing *t) {
    f32 s;

    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->castsShadow = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->shadowDef = D_0023ABF8[0];
    t->hitShape = D_0023ABFC[0];
    t->postureQuat = *D_0023AC00[0];
    *(ThingVec4 *)t->sphere = t->postureQuat;
    *(ThingVec4 *)t->prevSphere = *(ThingVec4 *)t->sphere;
    t->enemyFlags |= 0x40;
    t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 5;
    t->lookBone = 4;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    t->unkC40 = 1.0f;
    t->color[2] = 0xFF;
    t->color[1] = 0xFF;
    t->color[0] = 0xFF;
    s = Enemy_GetScale(t);
    t->scale[2] = s;
    t->scale[1] = s;
    t->scale[0] = s;
    if (t->unkC2B != 0) {
        t->act[0] = 5;
        t->act[1] = t->unkC2B - 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        if (t->act[1] == 8) {
            TentacleTip_SetStepTimers(t);
            t->tellOthers = 1; /* (online) tell the other players' machines */
        }
    } else if (gEnemySets[t->set].unk45 & 1) {
        t->act[0] = 5;
        t->act[1] = 8;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        TentacleTip_SetStepTimers(t);
        t->tellOthers = 1; /* (online) tell the other players' machines */
    } else {
        t->act[0] = TENTACLE_TIP_ACT_RUN_MOVE_ACTION;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        TentacleTip_SetStepTimers(t);
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
    TentacleTip_StartBaseMotion(t);
}

/* Rotates and scales the current animation frame's root displacement for attacks, climbs, or normal movement and adds
   it to t->pos.
   File 1 only. */
void TentacleTip_ApplyRootMotion(Thing *t) {
    f32 py;
    f32 pz;
    f32 rotMat[16];
    f32 scaleMat[16];

    flmatInit(rotMat);
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)rotMat);
    if (t->act[0] == TENTACLE_TIP_ACT_RUN_ATTACK_ACTION && t->act[1] == 0) {
        f32 z = t->unkC40;
        f32 y = z;

        if (gOptionsScenario[0] == 0x1C && gOptionsRoom[0] == 0x21) {
            y *= 0.5f;
        }
        flmatMakeScale(scaleMat, 1.0f, y, z);
        flmatMul33(rotMat, scaleMat, rotMat);
    } else if (t->act[0] == 5 && (t->act[1] == 3 || t->act[1] == 5)) {
        flmatMakeScale(scaleMat, 1.0f, 0.5f, 2.0f);
        flmatMul33(rotMat, scaleMat, rotMat);
    } else if (!(t->moveFlags & 8)) {
        flmatMakeScale(scaleMat, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33(rotMat, scaleMat, rotMat);
    }
    t->moveFlags &= ~8;
    flvecApplyMat33(t->vel, t->rootMove, rotMat);
    t->vel[0] *= t->moveScale;
    t->vel[1] *= t->moveScale;
    t->vel[2] *= t->moveScale;
    t->pos[0] += t->vel[0];
    py = TentacleTip_F32Val(t->pos[1]);
    t->pos[1] = py + t->vel[1];
    pz = TentacleTip_F32Val(t->pos[2]);
    t->pos[2] = pz + t->vel[2];
}
