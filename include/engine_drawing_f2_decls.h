/* BOTH GAMES | include > engine_drawing_f2_decls.h */
#ifndef ENGINE_DRAWING_F2_DECLS_H
#define ENGINE_DRAWING_F2_DECLS_H

#include "common.h"
#include "model.h"
#include "options.h"
#include "room.h"
#include "object.h"
#include "character.h"
#include "npc.h"
#include "enemy.h"
#include "crowd_draw.h"

void Effect_Draw(void *arg);
/* the matrix first, as ingame.c declares these (vu0.h has it last; the same registers) */
extern f32 D_00249150; /* pi / 4: one unit is an eighth of a turn */
extern f32 kAngleToRadians; /* a turn of 0x10000 in radians */

/* File 2's frame drawing (Ingame_RenderFrameF2, Actor_DrawByKindF2) */
extern Character gPlayers[8];
extern Npc *gNpcList;
extern Enemy *gEnemyList;
extern s8 D_0048BF88[];
extern u8 *D_360104[];              /* [0]: 16 objects of 0x11A0 bytes */
extern u32 gSortedPartArea;
extern s32 gSortedPartCount;
extern u8 gGlowPass;
extern MotionEntry D_003559A0[];
extern MotionEntry D_00355A40[];
extern MotionEntry *D_00356850[];
extern MotionEntry *D_0034F680[];
void begin_render_pass_once(void);
void Lights_SetMode(s32 mode);
s32 Render_GetState(u8 cmd);
#include "capcom/render_state.h" /* flSetRenderState */
void select_top_two_eligible_lights(f32 *p, s32 group);
void draw_actor_node_axes(DrawObjFull *obj);
void Model_DrawParts(void *obj, u8 *shown, MotionEntry *anim, void (*extra)(void *, s32), u32 color);
void draw_room_parts(void *obj);
void draw_own_model_object(void *obj);
void draw_object_shadow(void *obj);
void draw_enemy_shadow(void *obj);
void Shadow_DrawQueued(void);
void set_model_render_defaults(void);
void Scene_DrawPlayersAndShadows(void);
void draw_character_and_held_item(void *obj);
void Npcs_Draw(void);
void Enemies_DrawAll(void);
void f2_func_00564CA0(void);
void Shot_DrawAll(void);
void Actor_DrawSecondaryList(void);
void Effect_QueueBothListsF2(void);
void draw_brightness_overlay(void);
void func_00344AE0(void);
void Actor_DrawByKindF2(void *obj);
void RoomItem_DrawF2(void *obj);
extern u8 gMaterials[][0x4C];
s32 flExecuteClay(u32 n, s32 unused);
void reset_texture_matrix(void);
void func_0068FD80(void *obj);
void publish_base_lighting_block(void);
void f2_func_0065B660(void *obj);
void Char_SetPartOpacity();

#endif
