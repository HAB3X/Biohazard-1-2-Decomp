/* BOTH GAMES | include > enemy_motion_change_decls.h */
#ifndef ENEMY_MOTION_CHANGE_DECLS_H
#define ENEMY_MOTION_CHANGE_DECLS_H

#include "common.h"

#ifdef VERSION_F2
void start_motion_on_all_tracks_set_two(Thing *t, s32 motion, f32 start, f32 blend);
#endif

#ifdef VERSION_F2
void Zombie_FireVariantShotAtFrame(s32 frame, Thing *t, f32 speed);
#endif

#endif
