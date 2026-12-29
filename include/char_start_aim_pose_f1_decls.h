/* FILE 1 ONLY | include > char_start_aim_pose_f1_decls.h */
#ifndef CHAR_START_AIM_POSE_F1_DECLS_H
#define CHAR_START_AIM_POSE_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 pad0[5];
    u8 group;
    u8 pad6[0x44 - 6];
} WeaponGroupRec;

typedef struct {
    u8 setByte;
    u8 unk1;
    u16 unk2;
    u16 motion1;
    u16 motion0;
} MotRefRaw;


extern WeaponGroupRec gWeapons[];
extern s16 D_006F17B0[][16];
extern s16 D_006F1950[];
extern s16 D_006F1962[];
extern u16 D_006F2250[][4];
extern MotRefRaw D_006F2780[];
u16 random_number(s32 n);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void *Char_GetMotionSet(DrawObjFull *o, s8 set);
void Actor_StartTrackOfBank(f32 start, DrawObjFull *o, void *motions, s32 id, s32 track, s32 bank);
void Actor_BlendTracks(DrawObjFull *o, u16 layer, f32 w, f32 inv);
#endif
