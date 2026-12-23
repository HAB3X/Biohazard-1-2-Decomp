/* BOTH GAMES | include > game_player_decls.h */
#ifndef GAME_PLAYER_DECLS_H
#define GAME_PLAYER_DECLS_H

#include "common.h"
#include "effect.h"
#include "npc.h"

s32 Room_ActorIsOurs(s32 type, s32 id);
u16 Char_GetNetId(DrawObjFull *o);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void Npcs_Draw(void);
void *Char_Get(u8 type, u8 n);
extern u32 D_0023ACC0; /* how long it keeps looking at someone: the random part */
extern u32 D_0023ACC4; /* and the fixed part */
extern f32 D_00477EE8[3]; /* a point in the room (mode 2 looks 170 above it) */
extern u16 D_00389692[];
extern u8 D_003065A8[];
/* The character's expression (its face's motion table, by kind or NPC model). */
extern u8 D_0023ABA0[8]; /* per character kind */
extern u8 D_0023ABA8[8]; /* (the zombie forms) */
extern u8 D_006DB4FF[]; /* per NPC model (from 1) */
extern u8 D_006DB500[];
extern u8 D_006DB5E0[];
extern void *D_006DB880[];
extern s16 D_006DB6C0[][4]; /* per face: its eyes, -1 ended */
extern u16 D_006DB730[][2];
extern f32 D_006DB740[][3];
extern f32 D_006DB780[];
extern f32 D_006DB790[][3];
extern f32 D_006DB7C0[];
extern f32 D_006DB7D0[][6];
extern f32 D_006DB850[][2];
extern f32 D_0023ABB0[2];
extern s8 D_0023ABE8[8]; /* Cindy's: the four bones the pairs hang from, then the four */
extern s8 D_0023ABF0[8]; /* (her zombie form) */
extern f32 D_006DB8A0[2][3]; /* where the pairs hang, from the bones */
extern f32 D_00239E98; /* how far the first of a pair hangs */
extern f32 D_00239E9C; /* and the second */
extern void *D_006DB890[]; /* the faces' other links (by the same number) */
extern u8 gGameTimeS[];
extern u32 D_006E6C90[]; /* per character: its virus per second */
extern f32 D_006E6BF0[]; /* (NPC models, by unkBBE & 7) its rate */
extern u8 D_006FB3E0[][4]; /* per hit kind: its damage set, health set and stagger chance */
extern u16 D_006F9BE0[][4][8]; /* damage sets: by difficulty, eight to pick from */
/* the second set (adjust_virus_gauge_with_gates) */
extern u16 D_006FA7E0[][4][8];
extern f32 D_006E76E0[4]; /* the heights of the four ways to pick up */
extern Vec3 D_006DEC28; /* the ground samples: ahead */
extern Vec3 D_006DEC38; /* ahead to the left */
extern Vec3 D_006DEC48; /* ahead to the right */
extern Vec3 D_006DEC58; /* up */
extern f32 D_00239D84; /* (two-handed in motion 0x80) its turn */
extern f32 D_00239D88;
extern f32 D_00239D8C;
extern f32 D_00239D90; /* and place */
extern f32 D_00239D94;
extern f32 D_00239D98;
extern u8 D_003AEF54[]; /* the camera cut this frame */
extern u16 D_006DEC10[5][2]; /* (motion 0x16) the stick's sectors against the heading */
extern u16 D_006DEBF0[5][2]; /* (the others) */
extern u8 D_0023BF14; /* the action before the step */
extern u8 D_0023BF10; /* its sub-step */
extern s16 D_0023AE70[];
extern s16 D_006E7210[][13]; /* (action 0x80) by condition */
extern s16 D_006E76C0[]; /* (0xBA0 & 0x80) by the action's kind */
extern s16 D_006E7280[][8]; /* 0x8000 | n: per character */
extern s16 D_006E7630[][8];
extern u16 D_006E7C10[][3]; /* the walk motions (by condition), per kind 0-2 */
void Virus_SendThresholdMessages(DrawObjFull *o, u32 from, u32 to);
s8 Item_UseOnCharacter(s32 slot, DrawObjFull *o);   /* (picking_up_items.c declares its own, with a u8 slot) */
s32 adjust_virus_gauge_with_gates(DrawObjFull *o, u16 amount, s8 mode);
s32 Char_IsStandingStep(DrawObjFull *o);
void select_actor_numeric_locomotion_substate_from_target_delta_candidate(DrawObjFull *o);
void clear_actor_ba0_bit_80000(DrawObjFull *o);
void clear_nonnull_class_zero_actor_d28_word(DrawObjFull *o);
Npc *Npc_FindByModel(s32 id);
#ifdef VERSION_F2
s32 pickup_confirmation_ui_service(DrawObjFull *o);
#else
s32 pickup_confirmation_ui_service(DrawObjFull *o, s32 a);
#endif
void Player_StartOwnMotion(DrawObjFull *o, s32 motion, u16 layer, f32 start, f32 blend);
u8 Char_IsFloorKind1Ahead(DrawObjFull *o, f32 *out);
void Char_StartWalkMotion(DrawObjFull *o, u8 n);
void Char_StepWalkTrack(DrawObjFull *o);
void Player_ResetProgress(DrawObjFull *obj);
extern s8 D_003B9490[][0x824]; /* what each enemy holds */
void Actor_KeepMotion(Thing *t, s32 motion);
void Player_Step(DrawObjFull *o);
void Char_ReadHeadTurn();
extern u8 D_006D57D0[];
extern f32 D_006E78FC[];
extern u8 D_006D5A20[];
extern u8 D_006D5A30[];
extern f32 D_006E6C30[];
s32 admit_related_actor_and_update_shared_distance_bound_candidate(DrawObjFull *o, DrawObjFull *other, f32 *bound,
s32 mode);
void Char_StepScriptedMotionAtStep23(DrawObjFull *o);
extern s32 D_0023BF1C;
extern s32 D_0023BF18;
extern s32 D_0023BE0C;
extern u8 D_00489810[];
extern u8 *D_003065F8[];
extern u8 D_006D5928[];
extern u8 D_006D5930[];
extern u8 D_006D5938[];
extern u8 D_006D5940[];
u8 roll_periodic_reduction(DrawObjFull *o);
void instantiate_table_driven_render_effect_or_delayed_effect_spawner(s32 id, s32 on, f32 *pos, s16 *rot);
extern u8 D_006D5958[];
extern u8 D_006D5968[];
extern u8 D_006D5998[];
extern u8 D_006D59A0[];
#ifdef VERSION_F2
extern u8 D_007179A0[]; /* f2_func_0055D6D0's motion */
extern u8 D_007179C0[]; /* func_0055DD90's motion */
#endif
extern u8 D_006D59A8[];
extern u8 D_006D59B0[];
extern u16 D_006E77B0[][4];
extern u8 D_0048BE24[][0x10];
extern u8 D_0048BE28[][0x10];
extern u16 D_0048BE2C[][8];
void Claim_RequestOrRelease(s32 i, s32 take, s16 value);
void Effect_StepFollowing(Obj250L *e);
extern f32 D_00712280[];
extern s8 D_0023AE78[];
extern u8 D_0023AE80[];
extern s16 D_006E6ED0[];
extern f32 D_006E6D10[];
/* The condition from the health percentage (D_006E6EE0: the two thresholds) and the status. */
extern f32 D_006E6EE0[];
extern u8 D_004948D0[];
/* Puts item slot in an NPC's hand. */
extern u8 D_003967D2[][0x3C];
extern u8 D_003967F8[][0x3C];
extern s32 D_0023BE10; /* start points */
void Char_PickEndAction(DrawObjFull *p, s32 a);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void Player_UpdateStatusEffects(DrawObjFull *p);
void Player_StepHeldStill(DrawObjFull *p);
s32 Char_StepNetPush(DrawObjFull *p);
void Char_UpdateColourFade(DrawObjFull *p);
void init_matrix_and_start_requested_motion(u8 *t);
extern u8 D_006D5960[];
extern u8 D_006D5988[];
extern u8 D_0023AC60[];
extern u16 D_0023A7F8;
extern u8 D_006D5980[];
void func_00558440(DrawObjFull *o);
u8 classify_rotated_side_offset_forward_probe_surface_bits_candidate(DrawObjFull *o, s16 angle);
void Actor_CountDownMoveDistance(Thing *t, s32 step);
extern f32 D_0023BE50;
extern f32 D_0023BE54;
extern f32 D_006D5890[][3];
extern f32 D_00239DB4;
extern f32 D_00239DB8;
extern f32 D_006D58F0[][6];
void initialize_actor_animation_channel_in_selected_node_bank_candidate(
f32 start, DrawObjFull *o, void *set, s32 motion, s32 layer, s32 d);
extern s8 D_0023BF44;
extern u8 D_0048CD00[];
void configure_actor_motion_with_node_layout_admission_candidate(f32 blend, DrawObjFull *o, s8 mode);
/* The animation speed factor (1, or 0.5 when the actor's flag is set) and the blend length factor (1 or 2). */
f32 Char_MotionSpeedFactor(DrawObjFull *o);
f32 Char_BlendTimeFactor(DrawObjFull *o);
void choose_actor_gauge_flag(DrawObjFull *o);
s8 Item_Combine(u8 a, u8 b);
void Player_StartVibration(DrawObjFull *o, s32 a);
void play_footstep_sound(DrawObjFull *o, s8 kind);
void flCalcTransSI(FlBone *b, f32 *parent);
void set_status_bit_or_start_poison(DrawObjFull *o, s32 a);
s16 Item_GetCombineKind(u8 first, u8 second);
s32 flSetMotionEx(FlBone *anim, s32 id, u16 layer);
void flMemcpy(void *dst, const void *src, s32 n);
s32 clear_motion_links_over_node_tree(FlBone *bones);

#endif
