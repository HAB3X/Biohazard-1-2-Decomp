/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/bones.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gMtxIdentity flPS2INITMATRIX
#define Bone_InitTreeRoot flGetHierarchySI

#include "mh2/common.h"
#include "mh2/model.h"
#include "mh2/motion.h"
#include "mh2/anim_curve.h"
#include "mh2/engine_math.h"
#include "mh2/mem_util.h"

#pragma optimization_level 4

extern u8 *gAnimData;
s32 Bone_SetPartAnim(EmBone *b, s32 h, s32 id);
s32 Bone_PosePart(f32 t, EmBone *b, s32 id);
s32 Bone_BlendPart(f32 wa, f32 wb, EmBone *a, EmBone *b, s32 id);
extern MtxSlot gMtxSlots[];
extern u8 gMtxIdentity[];

s32 Anim_EvalPose(AnimHeader *hdr, f32 *base, f32 *pose, s16 *keys, f32 t);
s32 Anim_EvalPoseMatrix(AnimHeader *hdr, f32 *base, f32 *pose, f32 *m, s16 *keys, f32 t);

void Anim_SetData(s32 handle);

void *Skeleton_CopyData(u8 *skel);

void *AnimSet_CopyToHandle(u8 *set);

s32 Model_FreeBlock(void *block);

s32 Mem_FreeRet1(void *block);

s32 Bone_GetAnimMove(f32 *out, EmBone *bone, f32 fromTime, f32 toTime);

s32 Bone_BlendPart(f32 weightA, f32 weightB, EmBone *treeA, EmBone *treeB, s32 id);

s32 Bone_BlendTree(EmBone *nodeA, EmBone *nodeB, f32 weightA, f32 weightB, s32 id);

void Bone_UpdateWorld(EmBone *bone, f32 *parentMtx);

void Bone_StoreMatrices(EmBone *bone);

void Bone_StoreMatricesTo(MtxSlot *table, EmBone *bone);

void Mem_Copy64ByQwords(void *src, void *dst, s32 n);

void MtxSlot_LoadList(s16 *list, MtxSlot *table);

extern s32 gBonePartAnim;

s32 Bone_SetPartAnim(EmBone *tree, s32 motion, s32 id);

s32 Bone_SetAnimTree(EmBone *bone, s32 *boneAnims, s32 id);

EmBone *Bone_FindPart(EmBone *bone, s32 id);

f32 Motion_GetLength(s32 motion);

s32 Anim_GetLoopTime(s32 motion, f32 *out);

s32 Anim_EvalPoseMatrix(AnimHeader *boneAnim, f32 *base, f32 *pose, f32 *mtx, s16 *keyHints, f32 time);

s32 Bone_PosePart(f32 time, EmBone *tree, s32 id);

s32 Bone_PoseTree(f32 time, EmBone *bone, s32 id);

void Bone_UpdateWorldScaledRoot(EmBone *bone, f32 *parentMtx);

void Bone_UpdateWorldScaled(EmBone *bone, f32 *parentMtx, f32 scaleX, f32 scaleY, f32 scaleZ);

void Bone_UpdateWorldScaledUpToRoot(EmBone *bone, f32 *parentMtx, u8 maxId);

void Bone_UpdateWorldScaledUpTo(EmBone *bone, f32 *parentMtx, u8 maxId, f32 scaleX, f32 scaleY, f32 scaleZ);


/* Bone_InitTree with the rest pose of mode 0. */
// src: MH2 0x002EFDD0
// src: MH1 0x00174800
void Bone_InitTreeRoot(EmBone *bones, s32 skelHandle) {
    Bone_InitTree(bones, skelHandle, 0, 0);
}

s32 Bone_InitTree(EmBone *bones, s32 skelHandle, s32 unused, s32 mode);

void Bone_LinkTree(EmBone *bones, EmBone *bone, EmBone *parent);

void Bone_InitRestPoseUnit(EmBone *bone);

s32 Bone_InitRestPose(EmBone *bone, f32 scaleX, f32 scaleY, f32 scaleZ, f32 *parentMtx);

void Bone_InitRestPoseAltUnit(EmBone *bone);

s32 Bone_InitRestPoseAlt(EmBone *bone, f32 scaleX, f32 scaleY, f32 scaleZ, f32 *parentMtx);

s32 Mtx_FromTransform(f32 *mtx, f32 *transform);

s32 Bone_PoseMatrixScaled(f32 *mtx, f32 *pose, f32 scaleX, f32 scaleY, f32 scaleZ);

s32 Bone_PoseMatrix(f32 *mtx, f32 *pose, f32 scaleX, f32 scaleY, f32 scaleZ);

s32 Bone_ReadDef(EmBone *bone, SkelHeader *skel, s32 boneIdx);

s32 Anim_EvalPose(AnimHeader *boneAnim, f32 *base, f32 *pose, s16 *keyHints, f32 time);

extern s32 gBonePartAnim;
