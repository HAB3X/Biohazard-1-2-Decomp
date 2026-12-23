/* BOTH GAMES | include > game_enemies_type_58_decls.h */
#ifndef GAME_ENEMIES_TYPE_58_DECLS_H
#define GAME_ENEMIES_TYPE_58_DECLS_H

#include "common.h"
#include "thing.h"

extern u8 D_006E0751[];

extern u8 D_00470930[];
extern void (*D_006FE370[])(Thing *);   /* its actions */
extern void (*D_006FE390[])(Thing *);   /* whole, by variant */
extern void (*D_006FE3A0[])(Thing *);   /* hit, by variant */
extern void (*jtbl_006FE3B0[])(Thing *t);
extern void (*jtbl_006FE3C0[])(Thing *t);
extern Vec3 D_006FE4A8;
void Light_SpawnWhiteAt(f32 *pos);
extern void (*D_006FE380[])(Thing *t);
extern void *D_006FE498[];
extern void *D_0023B1A0[2];
extern Vec3 D_006FE4B8;
extern Vec3 D_006FE4C8;

#endif
