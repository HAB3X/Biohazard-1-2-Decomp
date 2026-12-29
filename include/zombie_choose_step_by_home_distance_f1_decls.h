/* FILE 1 ONLY | include > zombie_choose_step_by_home_distance_f1_decls.h */
#ifndef ZOMBIE_CHOOSE_STEP_BY_HOME_DISTANCE_F1_DECLS_H
#define ZOMBIE_CHOOSE_STEP_BY_HOME_DISTANCE_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 pad0[ENM_VER(0xBA0, 0xBB8)];
    u8 nextStep;
} ZombieHomeStepView;

#endif
