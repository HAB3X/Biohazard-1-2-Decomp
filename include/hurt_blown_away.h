/* BOTH GAMES | include > hurt_blown_away.h */
#ifndef HURT_BLOWN_AWAY_H
#define HURT_BLOWN_AWAY_H

#include "common.h"
#include "object.h"
#include "options.h"

/* How a character flies when it is knocked off its feet. */
typedef struct {
    f32 lead;           /* 0x00: frames of the motion before it leaves the ground */
    f32 distance;       /* 0x04 */
    f32 gravity;        /* 0x08 */
    f32 brake;          /* 0x0C: what it loses a frame of its speed along the ground */
    f32 slideFrames;    /* 0x10: after it lands */
} FlightDef;            /* 0x14 */

extern FlightDef gFlightDefs[];
extern Vec3 gStruckDirection;
extern Vec3 gBlownDirection;

/* A number of frames, or a speed a frame, at the frame rate in use. */
#define FRAMES(n) (gOptions.halfRate ? (n) / 2.0f : (n))
#define FRAME_STEPS (gOptions.halfRate ? 1 : 2)

s32 Char_TakeMotionChange(DrawObjFull *o);
void request_class0_actor_sound(DrawObjFull *o, s32 kind);
void request_random_actor_sound_variant(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
s32 Char_ProbeAhead(DrawObjFull *o, s32 mask, s32 b, f32 dist);
s32 Char_LookUpMotionVariantEntry(DrawObjFull *o, s32 x);
u16 select_hit_response_motion(DrawObjFull *o, u8 back);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
f32 Coll_GetFloorHeight(const f32 *pos, u8 *kind, s32 want);
void Effect_Spawn41AtActor(DrawObjFull *o);
void Char_KnockDown(DrawObjFull *o);

#endif
