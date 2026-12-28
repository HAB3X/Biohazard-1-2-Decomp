/* FILE 2 ONLY | include > configure_scene_actor_f2.h */
#ifndef CONFIGURE_SCENE_ACTOR_F2_H
#define CONFIGURE_SCENE_ACTOR_F2_H

#include "common.h"
#include "object.h"
#include "message.h"

extern Character gPlayers[];

void *memcpy(void *, const void *, u32);
void *memset(void *, s32, u32);
void CharModel_ClearSlot(s32 slot, DrawObjFull *obj);

void configure_scene_actor(Character *o, MsgSet *set, s8 form);

#endif
