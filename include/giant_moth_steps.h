/* BOTH GAMES | include > giant_moth_steps.h */
#ifndef GIANT_MOTH_STEPS_H
#define GIANT_MOTH_STEPS_H

/* The giant moth actions and the steps they dispatch. */
#include "enemy_step.h"

/* Actions. */
void Moth_Init(Enemy *t);
void Moth_Move(Enemy *t);
void Moth_Attack(Enemy *t);
void Moth_Hurt(Enemy *t);
void Moth_Gone(Enemy *t);

/* Movement. */
void Moth_Idle(Enemy *t);
void Moth_LeaveWall(Enemy *t);
void Moth_FlyAndPerch(Thing *t);
void Moth_SwoopAcrossPit(Thing *t);
void Moth_GlideToSentPose(Enemy *t);

/* After a hit. */
void Moth_HurtOnWall(Enemy *t);
void Moth_KnockedOffWall(Enemy *t);
void Moth_KnockedOffWallFast(Enemy *t);
void Moth_HurtInAir(Enemy *t);
void Moth_HurtInAir2(Enemy *t);
void Moth_HurtInAir3(Enemy *t);
void Moth_DieInAir(Thing *t);
void Moth_DieOnWall(Enemy *t);

#endif
