/* BOTH GAMES | include > engine_models_and_animation_decls.h */
#ifndef ENGINE_MODELS_AND_ANIMATION_DECLS_H
#define ENGINE_MODELS_AND_ANIMATION_DECLS_H

#include "common.h"
#include "actor.h"
#include "model.h"
#include "motion.h"

s32 Anim_PoseLayer(FlBone *root, u16 id, f32 frame);
void assign_enemy_motion_banks(s32 unused, u8 type, u8 variant);
s32 build_bone_list_maya(FlBone **bones, s32 skel);
s32 build_model_from_raw_sections(Slot1468 *m, s32 mode, void *model, void *motion, s16 *tex);
s32 clear_motion_links_over_node_tree(FlBone *n);
void clear_one_room_sound_work_record(void *p);
s32 copy_sound_source_position(void *obj, f32 *pos);
void decode_motion_file_20_groups(u16 *file, MotionSet *set, s32 size, u8 mode);
void decode_motion_file_8_groups(u16 *file, MotionSet *set, s32 size, s32 stride, s32 base);
s32 enemy_motion_is_cached(u16 anim);
s32 flBlendMotionEx(FlBone *dst, FlBone *src, u16 id, f32 a, f32 b);
void flCalcTransSI(FlBone *b, f32 *parent);
s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, FlBone *b);
s32 flCreateInitMotionSetHandle(u32 *hdr);
FlBone * flFindGroupRoot(FlBone *n, u16 id);
s32 flGetFcurveValue(MotionTrack *t, f32 *bind, f32 *cur, f32 frame, u16 *state);
s32 flGetMatrixWithoutScale(f32 *m, f32 *v);
void flPS2ClayRetouchMaterialTag(void);
s32 flReleaseClayHandle(u32 handle);
s32 flReleaseInitMotionSetHandle(s32 handle);
s32 flReleaseMotionSetHandle(s32 handle);
s32 flSetMotionEx(FlBone *root, s32 motion, u16 id);
void flSetSkinTrans(FlBone *b);
void Npc_ModelLoadHook(void);
void Camera_GetScrollUV(f32 x, f32 y, f32 *v, f32 *outA, f32 *outB);
s32 get_skeleton_bone_count(s32 h);
void init_model_caches(GameWork *w);
s32 init_room_sound_records_and_cue(void);
void load_demo_bg_motion(s32 a, s32 b);
void load_demo_motions(s32 scenario, s32 scene);
void load_enemy_type_sounds(u8 *types);
void Msg_LoadSceneEffects(void);
void load_held_item_model(u8 held, u8 model);
s32 load_model_by_file_name(u32 arg, s32 id, Slot1468 *m, u32 flags);
void Model_LoadSkeletonByKey(s32 id, Slot1468 *m, void *motion);
void load_model_picture_sets(u8 *data);
void load_room_effects(u8 room, u8 a, u8 b);
void load_room_npc_models(void);
void load_room_object_model(u8 room);
void load_room_object_textures(u16 room);
void load_room_objects(u8 room, u8 a, u8 b);
void load_room_texture_list(u8 room, u8 a, u8 b);
void load_scenario_effects(void);
void load_scenario_motion_table(u8 scenario);
void load_slot_character_model(u8 slot, u8 model, u8 kind, u8 held);
void load_slot_small_model(u8 *t, u8 slot, u16 id);
void modelcache_bulk_clear_by_flags(s32 mode, s32 group);
s32 plAHIGetModelNum(void *p);
void * plAMOGetMaterialData(void *p, u32 n);
s32 plAMOGetMaterialListNum(void *p, u32 n);
s32 plAMOGetMaterialNum(void *p);
s32 plAMOGetModelAttribute(u32 *out, void *p, u32 n);
s32 plAMOGetModelNum(void *p);
void * plAMOGetTextureData(void *p, u32 n);
void plFCVSetBaseAddress(u32 base);
f32 plGetFcurveStartTime(MotionTrack *t);
f32 plGetFcurveTime(MotionTrack *t);
void reconcile_enemy_asset_caches(void);
void release_all_enemy_motion_slots(void);
void release_unused_npc_models(void);
void room_collision_load_adapter(u8 room, u8 a, u8 b);
s32 sample_whole_node_tree_tail_adapter(FlBone *b, f32 frame);
s32 scenario_model_shares_part_group(Slot1468 *m);
s32 scenario_model_shares_part_group_twin(Slot1468 *m);
void service_active_room_sounds(void);
void set_clay_texture(u32 handle, s32 material, s32 tex);
void set_model_load_render_state(void);
void texset_bulk_clear_by_flags(s32 mode, s32 group);
extern char D_00238490[];
extern char D_00238400[];
extern char D_00238430[];
extern char D_00238460[];
extern char D_00238350[]; /* "data\\rom\\motion\\player\\pc_000.bin" */
void release_motion_family0(void);
extern char D_00238380[]; /* "data\\rom\\motion\\player\\pc_%03d.bin" */
extern char D_002383B0[]; /* "data\\rom\\motion\\player\\pl%02d_pc_%03d.bin" */
extern MotionSet gCharacterMotionSets[8];
extern char D_002383E0[]; /* "data\\rom\\motion\\rn%02d_tbl.bin" */
void SoundBank_ClearSlot(s32 a);
extern Mat44 D_00474DC0[];
void QueenLeech_AttachAtBone();

#endif
