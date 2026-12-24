/* BOTH GAMES | include > zombie_decls.h */
#ifndef ZOMBIE_DECLS_H
#define ZOMBIE_DECLS_H

#include "common.h"
#include "thing.h"

extern void (*gZombieActions[])(Thing *t); /* File 2's actions */
extern KnockDef D_007267B8[2];

void Zombie_SendEventOnceF2();

void func_00688440(Thing *t, s32 a);

#endif
