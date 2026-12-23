/* BOTH GAMES | include > shoulder_partner.h */
#ifndef SHOULDER_PARTNER_H
#define SHOULDER_PARTNER_H

#include "motion_ref.h"
#include "object.h"

/* In the status of both characters of a pair. */
#define STATUS_PAIRED VER(0x80000, 0x8000000)

#ifdef VERSION_F2
/* File 2 keeps it in the character instead of the partner. */
#define PARTNER_STEP(o, partner) ((o)->timer2)
/* Who it is, for the log: File 2 adds the NPC model. */
#define LOG_WHO(o) ((u16)(((o)->character & 0xF) << 12 | ((o)->npcModel & 0xFFF)))
#else
#define LOG_WHO(o) ((o)->character)
#define PARTNER_STEP(o, partner) ((partner)->act[3])
#endif

extern MotRef gShoulderCarrierMotions[];     /* the motions of the one who carries */
extern MotRef gShoulderPartnerMotions[];     /* and of the partner */
/* Which of them start it, by whether the partner is down; File 1's carrier also goes by the partner's motion group. */
#ifdef VERSION_F2
extern u16 gShoulderCarrierFirst[2];
extern u16 gShoulderPartnerFirst[2];
#define OWN_FIRST_MOTION(partner, down) gShoulderCarrierFirst[down]
#define PARTNER_FIRST_MOTION(down) gShoulderPartnerFirst[down]
#else
extern u16 gShoulderCarrierFirst[][2];
extern u16 gShoulderPartnerFirst[];
#define OWN_FIRST_MOTION(partner, down) gShoulderCarrierFirst[(u8)(partner)->motionGroup][down]
#define PARTNER_FIRST_MOTION(down) gShoulderPartnerFirst[down]
#endif
extern Vec3 gShoulderOffset;         /* where the two stand from each other */

s16 Geom_HeadingTo(const f32 *a, const f32 *b);
DrawObjFull *Char_GetLinked(DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
void compose_related_actor_pair_node0d_pose_correction_from_timer_candidate(DrawObjFull *o);

#endif
