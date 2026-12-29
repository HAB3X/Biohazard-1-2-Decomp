/* FILE 1 ONLY | include > route_control_request_f1_decls.h */
#ifndef ROUTE_CONTROL_REQUEST_F1_DECLS_H
#define ROUTE_CONTROL_REQUEST_F1_DECLS_H

#include "common.h"

void Char_SendUpdate(DrawObjFull *o, u8 kind);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_TouchZones(DrawObjFull *o, u8 what, s32 kind);

#endif
