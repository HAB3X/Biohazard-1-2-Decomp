/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/model_draw.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gDmaQueue flPs2VIF1Control
#define Mem_GetAddr flPS2GetSystemBuffAdrs
#define Mem_Free flPS2ReleaseSystemMemory
#define Mem_Copy flMemcpy
#define DmaTag_End flPS2DmaAddEndTag
#define Model_ReadHeader flPS2GetMLCLAY
#define Model_Setup flPS2CreateClay

#include "mh2/common.h"
#include "mh2/syswork.h"
#include "mh2/model.h"
#include "mh2/texture.h"
#include "mh2/hw_regs.h"
#include "mh2/gs_setup.h"
#include "mh2/gs_tex_regs.h"
#include "mh2/packet_tim2.h"
#include "mh2/vu1_packets.h"

#pragma optimization_level 4

void Mem_Free(void *handle);
void *Mem_GetAddr(void *handle);
void *Mem_Alloc(u32 size, s32 flag);
void Mem_Fill(void *dst, u8 c, s32 n);

void Mem_Copy(void *dst, void *src, u32 n);

extern ModelEntry gModelPool[];

extern ModelMat gRsMaterials[];
extern s32 gRenderFlags2;
extern DmaQueue gDmaQueue;

s32 Model_Create(MeshDesc *hdr, u32 flags);

void Model_CollectTextures(ModelEntry *e, s32 unused);

extern s32 gModelCount;


/*
 * Sets up model entry from its mesh hdr: picks the VU1 program, sizes and allocates its
 * data, builds the VIF and part packets and collects the textures. Returns 1, or 0 when no
 * program fits. Counts the models (gModelCount).
 */
// src: MH2 0x002E88E0
// src: MH1 0x0016B060
s32 Model_Setup(ModelEntry *entry, MeshDesc *hdr) {
    Vu1_SelectProgram(entry, hdr);
    if (entry->prog != -1) {
        Model_SetupEntry(hdr, entry, 0);
        Model_BuildVifPackets(hdr, entry);
        Model_CollectTextures(entry, 0);
        Model_BuildPartPackets(entry, entry->partCount, entry->progInfo->pktKind, entry->pktOfs + (s32)Mem_GetAddr(entry->data), entry->mat);
    } else {
        return 0;
    }
    gModelCount++;
    return 1;
}


/*
 * Rebuilds the mesh hdr from model entry's copy of the file (Model_Create): its 36-byte
 * header, with strips and verts pointed into the copy (the strips at +0x30, the vertices
 * after them, 16-aligned).
 */
// src: MH2 0x002E89A0
// src: MH1 0x0016B110
void Model_ReadHeader(ModelEntry *entry, MeshDesc *hdr) {
    MeshDesc *base;
    u8 *data;

    data = Mem_GetAddr(entry->file);
    base = (MeshDesc *)data;
    data += 48;
    Mem_Copy(hdr, base, 36);
    hdr->strips = (u16 *)data;
    data += (base->stripsSize + 15) & ~0xF;
    hdr->verts = data;
}

extern s32 gModelPktSteps[];
extern Vu1VtxLayout gVu1ProgLayouts[];

void Model_SetupEntry(MeshDesc *hdr, ModelEntry *entry, s32 unused);

typedef struct GifInfo {
    u32 prim;
    u32 regs;
    u32 nreg;
} GifInfo;

extern GifInfo gVu1GifInfos[];

#define GIF_TAG(nloop, prim, nreg) ((u64)(nloop) | ((u64)1 << 15) | ((u64)1 << 46) | ((u64)(prim) << 47) | ((u64)(nreg) << 60))

extern f32 gDispTexScaleV;
extern f32 gDispTexScaleU;

void Model_BuildVifPackets(MeshDesc *mesh, ModelEntry *entry);

f32 Gs_AlphaFromByte(u32 byteVal, s32 mode);


/* The DMA packets of the n parts mat[] of model e (Model_BuildPartPacket, a step of gModelPktSteps[prog]
 * bytes each) from dst, closed by an END tag. */
// src: MH2 0x002EA030
void Model_BuildPartPackets(ModelEntry *entry, s32 n, s32 prog, s32 dst, u8 *mat) {
    s32 i;
    s32 step;
    s32 *parts;
    u8 *base;

    step = gModelPktSteps[prog];
    base = entry->dataAddr;
    parts = (s32 *)(base + entry->chainTblOfs);
    for (i = 0; i < n; i++) {
        Model_BuildPartPacket(base + parts[mat[i]], (u32 *)dst, prog, mat[i]);
        dst += step;
    }
    DmaTag_End((u128 *)dst, 1, 1, 0);
    ((u32 *)dst)[2] = 0;
    ((u32 *)dst)[3] = 0;
    ((u32 *)dst)[4] = 0;
    ((u32 *)dst)[5] = 0;
    ((u32 *)dst)[6] = 0;
    ((u32 *)dst)[7] = 0;
}

void Gs_SetTexRegs2(u32 tex, u64 *texa, u64 *tex1, u64 *tex0, u64 *clamp, u64 *mip1, u64 *mip2,
                   u32 tex2, u64 *tex1b, u64 *tex0b, u64 *clampb, u64 *mip1b, u64 *mip2b);

extern u32 D_0020E134;

void Model_BuildPartPacket(u8 *part, u32 *dst, s32 prog, s32 mat);

void Gs_SetTexRegs2(u32 tex, u64 *texa, u64 *tex1, u64 *tex0, u64 *clamp, u64 *mip1, u64 *mip2,
                   u32 tex2, u64 *tex1b, u64 *tex0b, u64 *clampb, u64 *mip1b, u64 *mip2b);

void Model_SetTexRegs(s32 n, s32 prog, u8 *pkt, s32 *tex);

extern u32 gRenderFlags;

void Gs_SetTexRegs(u32 tex, u64 *texa, u64 *tex1Reg, u64 *tex0Reg, u64 *clamp, u64 *miptbp1Reg, u64 *miptbp2Reg);

void Gs_SetTexRegs2(u32 tex, u64 *texa, u64 *tex1Reg, u64 *tex0Reg, u64 *clamp, u64 *miptbp1Reg, u64 *miptbp2Reg,
                   u32 tex2, u64 *tex1Reg2, u64 *tex0Reg2, u64 *clamp2, u64 *miptbp1Reg2, u64 *miptbp2Reg2);


/* The textures of e: partTex[i] = the texture of part i's material, tex[] the distinct ones. */
// src: MH2 0x002EAC30
void Model_CollectTextures(ModelEntry *entry, s32 unused) {
    s32 i;
    s32 j;
    ModelMat *material;

    entry->texCount = 0;
    for (i = 0; i < entry->partCount; i++) {
        material = &gRsMaterials[entry->mat[i]];
        entry->partTex[i] = 0;
        if (material->tex != 0) {
            entry->partTex[i] = material->tex;
            for (j = 0; j < entry->texCount; j++) {
                if (entry->tex[j] == material->tex) {
                    goto next;
                }
            }
            entry->tex[entry->texCount++] = material->tex;
        }
    next:;
    }
}

void Model_RelocateAll(void);

void Model_Relocate(ModelEntry *entry);

void Mem_Compact(void);
void Mem_CopyQwords(void *src, void *dst, u32 qwc);

s32 Model_Draw(u32 handle, s32 flags);

s32 Model_FreeHandle(u32 handle);

extern s32 gModelPktSteps[8];
extern Vu1VtxLayout gVu1ProgLayouts[12];
extern GifInfo gVu1GifInfos[2];
