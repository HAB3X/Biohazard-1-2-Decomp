/* BOTH GAMES | include > lights_decls.h */
#ifndef LIGHTS_DECLS_H
#define LIGHTS_DECLS_H

#include "common.h"

extern Vec3 D_006EC0C8; /* the direction lights point at angle 0 */
extern u8 Character_DrawBlobShadow[]; /* (SUBMAIN.BIN) the blob shadow's draw callback */
extern f32 D_00239CE0;
/* Which two lights were chosen, as one half-word. */
typedef struct {
    s16 both;
} ChosenLights;

extern s16 D_0023AE8C; /* -1, -1 */
void Vec3_Sub(); /* SUBMAIN.BIN */
s32 queue_drop_shadow(void *obj);
u8 *Light_AllocRecord(void);

/* A light preset: colours, position and reach. */
typedef struct {
    f32 color[4];
    f32 unk10[4];
    f32 pos[3];
    f32 range;
    f32 reach;
} LightDef;

extern LightDef D_006EC170; /* File 1's orange light preset */
extern LightDef D_0072DA00; /* File 2's orange light preset */
void func_005A7D30(DrawObjFull *o);

#endif
