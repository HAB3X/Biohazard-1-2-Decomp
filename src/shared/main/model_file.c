/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/model_file.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define ModelFile_Header GetFileHeadAMO
#define ModelChunk_Check SearchDirectoryAMO
#define ModelChunk_Get GetSubDataAMO
#define ModelFile_GetMat plAMOGetMaterialHead
#define ModelFile_GetPart plAMOGetModelHead
#define ModelFile_GetPartMats plAMOGetMaterialList
#define ModelFile_GetTex plAMOGetTextureHead

#include "mh2/common.h"
#include "mh2/model.h"
#include "mh2/heap.h"

ModelChunk *ModelFile_Header(u8 *file);
s32 ModelChunk_Check(ModelChunk *parent, s32 type);
ModelChunk *ModelChunk_Get(ModelChunk *parent, s32 type, s32 idx);


/* The list in MODEL_CHUNK_MTX_LIST of part partIdx of modelFile (a mesh part) into out: the
 * count, then the entries as s16. 0, or -1. */
// src: MH2 0x002F6770
s32 ModelFile_GetPartList(s16 *out, u8 *modelFile, s32 partIdx) {
    ModelChunk *part;
    ModelChunk *listChunk;
    s32 *entry;
    s32 i;
    s32 entryCount;

    part = ModelFile_GetPart(modelFile, partIdx);
    if (part->type != MODEL_PART_MESH) {
        return -1;
    }
    listChunk = ModelChunk_Get(part, MODEL_CHUNK_MTX_LIST, 0);
    if (listChunk == NULL) {
        return -1;
    }
    entryCount = listChunk->count;
    entry = MODEL_CHUNK_DATA(listChunk);
    out[0] = entryCount;
    for (i = 0; i < entryCount; i++) {
        out[i + 1] = entry[0];
        entry = &entry[1];
    }
    return 0;
}

s32 ModelFile_GetDrawStates(DrawStates *states, u8 *modelFile, s32 partIdx);

s32 ModelFile_PartCount(u8 *modelFile);


/* Part partIdx of modelFile, or NULL. The bound test lets partIdx equal the count. */
// src: MH2 0x002F6A30
// src: MH1 0x001908C0
ModelChunk *ModelFile_GetPart(u8 *modelFile, u32 partIdx) {
    ModelChunk *root = ModelFile_Header(modelFile);
    ModelChunk *chunk;

    if (ModelChunk_Check(root, MODEL_CHUNK_PARTS) != 0) {
        return NULL;
    }
    chunk = ModelChunk_Get(root, MODEL_CHUNK_PARTS, 0);
    if (chunk == NULL) {
        return NULL;
    }
    if (chunk->count < partIdx) {
        return NULL;
    }
    chunk = ModelChunk_Get(chunk, MODEL_CHUNK_ANY, partIdx);
    if (chunk == NULL) {
        return NULL;
    }
    return chunk;
}

s32 ModelFile_MatCount(u8 *modelFile);


/* Material matIdx's chunk in modelFile, or NULL (as ModelFile_GetPart). */
// src: MH2 0x002F6B50
// src: MH1 0x001909E0
ModelChunk *ModelFile_GetMat(u8 *modelFile, u32 matIdx) {
    ModelChunk *root = ModelFile_Header(modelFile);
    ModelChunk *chunk;

    if (ModelChunk_Check(root, MODEL_CHUNK_MATERIALS) != 0) {
        return NULL;
    }
    chunk = ModelChunk_Get(root, MODEL_CHUNK_MATERIALS, 0);
    if (chunk == NULL) {
        return NULL;
    }
    if (chunk->count < matIdx) {
        return NULL;
    }
    chunk = ModelChunk_Get(chunk, MODEL_CHUNK_ANY, matIdx);
    if (chunk == NULL) {
        return NULL;
    }
    return chunk;
}

ModelFileMat *ModelFile_GetMatData(u8 *modelFile, u32 matIdx);

s32 ModelFile_ReadMat(s32 modelFile, s32 matIdx, ModelMat *outMat);


/* Texture texIdx's chunk in modelFile, or NULL (as ModelFile_GetPart). */
// src: MH2 0x002F6D30
// src: MH1 0x00190BC0
ModelChunk *ModelFile_GetTex(u8 *modelFile, u32 texIdx) {
    ModelChunk *root = ModelFile_Header(modelFile);
    ModelChunk *chunk;

    if (ModelChunk_Check(root, MODEL_CHUNK_TEXTURES) != 0) {
        return NULL;
    }
    chunk = ModelChunk_Get(root, MODEL_CHUNK_TEXTURES, 0);
    if (chunk == NULL) {
        return NULL;
    }
    if (chunk->count < texIdx) {
        return NULL;
    }
    chunk = ModelChunk_Get(chunk, MODEL_CHUNK_ANY, texIdx);
    if (chunk == NULL) {
        return NULL;
    }
    return chunk;
}

s32 *ModelFile_GetTexData(u8 *modelFile, u32 texIdx);

s32 ModelFile_PartMatCount(u8 *modelFile, u32 partIdx);


/* The words of MODEL_CHUNK_PART_MATS of part partIdx of modelFile into outMatIds; 1, or 0. */
// src: MH2 0x002F6E70
// src: MH1 0x00190D00
s32 ModelFile_GetPartMats(u8 *modelFile, u32 partIdx, s32 *outMatIds) {
    ModelChunk *part;
    ModelChunk *matsChunk;
    u32 i;
    u32 matCount;
    s32 *matIds;

    part = ModelFile_GetPart(modelFile, partIdx);
    if (part == NULL) {
        return 0;
    }
    matsChunk = ModelChunk_Get(part, MODEL_CHUNK_PART_MATS, 0);
    if (matsChunk == NULL) {
        return 0;
    }
    matCount = matsChunk->count;
    matIds = MODEL_CHUNK_DATA(matsChunk);
    for (i = 0; i < matCount; i++) {
        outMatIds[i] = *matIds++;
    }
    return 1;
}

ModelChunk *ModelFile_Header(u8 *file);


/* 0 when parent has a child chunk of the type, else -1. */
// src: MH2 0x002F6FA0
// src: MH1 0x00190E30
s32 ModelChunk_Check(ModelChunk *parent, s32 type) {
    u32 childIdx = 0;
    u32 childCount = parent->count;

    for (parent = MODEL_CHUNK_FIRST(parent); childIdx < childCount; childIdx++) {
        if (parent->type == type) {
            return 0;
        }
        parent = MODEL_CHUNK_NEXT(parent);
    }
    return -1;
}


/* Parent's idx-th child chunk of the type, or its idx-th child of any type for
 * MODEL_CHUNK_ANY; NULL when there is none. */
// src: MH2 0x002F7000
// src: MH1 0x00190E90
ModelChunk *ModelChunk_Get(ModelChunk *parent, s32 type, s32 idx) {
    s32 childIdx;
    s32 childCount;

    if (type != MODEL_CHUNK_ANY) {
        childCount = parent->count;
        childIdx = 0;
        for (parent = MODEL_CHUNK_FIRST(parent); childIdx < childCount; childIdx++) {
            if (parent->type == type) {
                if (idx == 0) {
                    return parent;
                }
                idx--;
            }
            parent = MODEL_CHUNK_NEXT(parent);
        }
    } else if ((u32)idx < parent->count) {
        parent = MODEL_CHUNK_FIRST(parent);
        for (childIdx = 0; childIdx < idx; childIdx++) {
            parent = MODEL_CHUNK_NEXT(parent);
        }
        return parent;
    }
    return NULL;
}

s32 ModelPart_StripGroupCount(ModelChunk *part);

s32 ModelPart_StripGroupKind(ModelChunk *part, s32 groupIdx);

s32 ModelPart_GroupStripCount(ModelChunk *part, s32 groupIdx);

s32 ModelPart_StripCount(ModelChunk *part);

s32 ModelPart_VertCount(ModelChunk *part);

s32 ModelPart_StripMat(ModelChunk *part, s32 groupIdx, s32 stripIdx);

#define gSysAllocHook (*(void *(**)(s32 size))0x2491E0)

s32 ModelPart_StripMat(ModelChunk *part, s32 groupIdx, s32 stripIdx);

s32 ModelPart_StripLength(ModelChunk *part, s32 groupIdx, s32 stripIdx);

s32 ModelPart_StripFlag(ModelChunk *part, s32 groupIdx, s32 stripIdx);

s32 ModelPart_StripIndex(ModelChunk *part, s32 groupIdx, s32 stripIdx, s32 wordIdx);

ModelVec3 *ModelPart_VertPos(ModelChunk *part, s32 vertIdx);

ModelVec3 *ModelPart_VertNormal(ModelChunk *part, s32 vertIdx);

ModelVec2 *ModelPart_VertUv(ModelChunk *part, s32 vertIdx);

ModelVec4 *ModelPart_VertColor(ModelChunk *part, s32 vertIdx);

s32 ModelPart_VertWeightCount(ModelChunk *part, s32 vertIdx);

ModelWeight *ModelPart_VertWeight(ModelChunk *part, s32 vertIdx, s32 weightIdx);

s32 ModelFile_LoadMesh(MeshDesc *mesh, u8 *modelFile, u32 partIdx);

s32 Mesh_Build(MeshDesc *mesh, ModelChunk *part);

s32 ModelPart_StripMatsVary(ModelChunk *part);

s32 Mesh_BuildRigid(MeshDesc *mesh, ModelChunk *part);

s32 Mesh_BuildSkinned(MeshDesc *mesh, ModelChunk *part);
