/* FILE 2 ONLY | include > alpha_hunter_door_f2.h */
#ifndef ALPHA_HUNTER_DOOR_F2_H
#define ALPHA_HUNTER_DOOR_F2_H

#include "common.h"
#include "object.h"
#include "thing.h"

/* By enemy set: the door or place it comes in by. */
typedef struct {
    u8 v;
    u8 unk1[0x5F];
} EntryPlaceRow;

extern EntryPlaceRow D_0071A054[];
extern Vec3 gHunterDoorWaitOffset;     /* from the door's spot to where the hunter waits */
extern Vec3 gHunterDoorStep;     /* a frame's step while it comes through */

void Char_StartDoorOrPose(u8 a, s32 b, DrawObjFull *player);
/* match: called with one more argument than it takes, so without its parameters here. */
s32 Char_FindPosePlace();
s32 read_zone_link_endpoint(u8 id, u8 *kind, u8 *room, u8 *bit);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Actor_RotateVector(Thing *t, f32 *v, f32 *out);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
s32 Switch_GetStatus(s32 id);
void Switch_SetUpFromZone(s32 unused, u8 n);
void Actor_StartDoorModelProgram(void *actor, u8 model);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void AlphaHunter_ChangeMotionNoBlendF2(DrawObjFull *o, s32 motion);
void AlphaHunter_ChangeMotionF2(Thing *t, s32 motion);
void AlphaHunter_StartIdleOrRoam(Thing *t);

void AlphaHunter_AppearAtStoredPlace();
void AlphaHunter_EntranceStep2F2();

#endif
