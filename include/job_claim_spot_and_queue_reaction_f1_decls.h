/* FILE 1 ONLY | include > job_claim_spot_and_queue_reaction_f1_decls.h */
#ifndef JOB_CLAIM_SPOT_AND_QUEUE_REACTION_F1_DECLS_H
#define JOB_CLAIM_SPOT_AND_QUEUE_REACTION_F1_DECLS_H

#include "common.h"
#include "thing.h"

/* A spot in the room, as far as the way to face and the room's part it is at. */
typedef struct {
    u8 pad0[0x48];
    s32 yaw;            /* 0x48 */
    u8 pad4C[0x78 - 0x4C];
    s32 part;           /* 0x78 */
} PoseSpot;

#define OUR_ACTOR (&gPlayers[gGame.playerNo])
extern u8 D_0070E2A0[];     /* the sound Mark plays instead */
extern DrawObjFull gPlayers[];
extern f32 D_006D7828[];    /* where to stand, from the part */
#endif
