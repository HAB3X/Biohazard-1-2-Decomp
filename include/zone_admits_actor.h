/* BOTH GAMES | include > zone_admits_actor.h */
#ifndef ZONE_ADMITS_ACTOR_H
#define ZONE_ADMITS_ACTOR_H

#include "common.h"
#include "object.h"
#include "zone.h"

/* A zone of kind 1, as far as whom it is for. */
typedef struct {
    u8 unk0[0x31];
    u8 forWhom;         /* 0x31: Zone.forWhom */
    u8 unk32[0x6C - 0x32];
    s32 mode;           /* 0x6C: 6: switched off */
    u8 unk70[0x7C - 0x70];
    s32 who;            /* 0x7C: a ZONE_FOR_ value */
    s32 whoId;          /* 0x80: which character, player or enemy type */
} AudienceZone;

/* Whom it takes. A player is taken only on the console that player plays on. */
#define ZONE_FOR_ALL 0
#define ZONE_FOR_PLAYER 1               /* a player's character */
#define ZONE_FOR_PLAYER_CHARACTER 2     /* a player playing character whoId */
#define ZONE_FOR_PLAYER_NUMBER 3        /* player number whoId */
#define ZONE_FOR_PARTNER 4              /* an offline partner */
#define ZONE_FOR_PARTNER_CHARACTER 5    /* an offline partner who is character whoId */
#define ZONE_FOR_PARTNER_NUMBER 6       /* offline partner number whoId */
#define ZONE_FOR_ENEMIES 7
#define ZONE_FOR_ENEMY_TYPE 8           /* an enemy of type whoId */
#define ZONE_FOR_CHARACTER 9            /* (File 2) character whoId, whoever plays it */

s32 is_locally_controlled_actor(DrawObjFull *o);
s32 is_secondary_actor_in_mode_zero(DrawObjFull *o);

s32 Zone_AdmitsActor(Zone *zone, DrawObjFull *o);

#endif
