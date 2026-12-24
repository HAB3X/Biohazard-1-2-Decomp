/* BOTH GAMES | include > start_zone_interaction.h */
#ifndef START_ZONE_INTERACTION_H
#define START_ZONE_INTERACTION_H

#include "object.h"
#include "room.h"
#include "vu0.h"
#include "zone_interaction.h"

/* Where a character stands from a zone, by the zone's kind. */
extern Vec3 gZoneKind2Offsets[2];       /* by motion group */
extern Vec3 gZoneKind13Offset;
extern Vec3 gZoneKind14Offset;
extern Vec3 gZoneKind26Offsets[4];      /* kinds 26 and 27: two rows by motion group for each */
extern Vec3 gZoneKind31Offset;
extern Vec3 gZoneKind34Offset;
extern Vec3 gDoorStandOffsets[];               /* kind 33: by the zone's matrix number */
extern Vec3 gZoneFacingForward;         /* straight ahead, before it is turned */

void install_job(u8 slot, u8 kind, void (*fn)(Job *j), u8 player);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
s32 is_session_offline(void);
#ifdef VERSION_F2
s32 Script_CheckCharacterCondition(DrawObjFull *o, CheckRec *rec);
#endif

#endif
