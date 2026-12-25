// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > models and animation > mesh_packets.c */
/* How a 3D model gets from its file to the screen. Capcom calls a model ready to draw a "clay". A clay is set up once:
   a VU1 program is picked for it (VU1: the PS2's second maths processor, which turns the model's points into screen
   points and lights them; see docs/GLOSSARY.md), its memory is sized, its packets are built and its textures (pictures)
   are collected. A packet is a ready-made list of commands and data that DMA (the chip that copies memory while the
   main processor goes on) sends to VU1 and the GS (the graphics chip). Each frame flExecuteClay queues the clay's
   packets. A mesh is the model's shape: strips of triangles (each new point makes a triangle with the two before it),
   each strip with its material (the surface: colour and texture). When the engine moves memory, the packets' links are
   repaired (flPS2ClayRetouchMaterialTag). Monster Hunter 2's model_draw.c is the same file; several functions are
   ported from that decomp (mh2-decomp, CC0), as their src: lines say.
   Games: Both games.
   Versions: Japanese. */
#include "system.h"
#include "ps2mem.h"

#include "capcom/model_2.h"
#include "gamedecl.h"
#include "engine_memory_decls.h"
#include "engine_pictures_and_textures_decls.h"
#include "mesh_packets_decls.h"

#pragma optimization_level 4

/* Bits of a vertex layout: what each vertex in the packets has. */
#define VTX_POSITION 0x1
#define VTX_NORMAL 0x2
#define VTX_COLOUR 0x4
#define VTX_UV 0x8
#define VTX_BONES 0x10
#define VTX_WEIGHTS 0x20

#define CLAY_MAX 640                /* clays in gClays */
#define CLAY_MATERIALS_MAX 0x20     /* materials one clay can use */
#define MESH_COPY_HEADER 0x30       /* where the strips start in a clay's copy of its mesh */
#define ALIGN16(n) (((n) + 0xF) & ~0xF)

#define DMA_TAG_ID 0x70000000
#define DMA_TAG_QWC 0xFFFF
#define DMA_CNT 0x10000000
#define DMA_NEXT 0x20000000
#define DMA_RET 0x60000000
#define DMA_TRANSFER_MAX 0x100000   /* bytes one DMA tag can send */

/* GS registers (the addresses in A+D writes). */
#define GS_TEX0_1 0x06
#define GS_TEX0_2 0x07
#define GS_CLAMP_1 0x08
#define GS_CLAMP_2 0x09
#define GS_TEX1_1 0x14
#define GS_TEX1_2 0x15
#define GS_MIPTBP1_1 0x34
#define GS_MIPTBP1_2 0x35
#define GS_MIPTBP2_1 0x36
#define GS_MIPTBP2_2 0x37
#define GS_TEXA 0x3B

/* Kinds of material block (Vu1ProgInfo.pktKind), by what the VU1 program needs. */
enum {
    MAT_TEXTURE_COLOURS,    /* texture, colour and ambient colour */
    MAT_COLOURS,            /* no texture */
    MAT_TEXTURE_SHINE,      /* texture, colours and a highlight */
    MAT_TEXTURE,            /* texture only */
    MAT_NOTHING,            /* neither */
    MAT_TWO_TEXTURES        /* two textures and a colour */
};

/* A texture's registers in a material block. */
typedef struct {
    GsReg texa;
    GsReg tex1;
    GsReg tex0;
    GsReg clamp;
    GsReg mip1;
    GsReg mip2;
} TexRegs;

/* The second texture's, which shares the first's TEXA. */
typedef struct {
    GsReg tex1;
    GsReg tex0;
    GsReg clamp;
    GsReg mip1;
    GsReg mip2;
} TexRegs2;

/* The start of every material block; the colours follow. */
typedef struct {
    u128 dmaTag;
    u128 unpack;
    u128 zero;
    u64 gifTag;
    u32 gifRegs;
    u32 pad;
    TexRegs tex;        /* 0x40 */
    union {             /* 0xA0 */
        TexRegs2 tex2;  /* MAT_TWO_TEXTURES */
        f32 colours[6][4];
    } more;
} MaterialBlock;

#define TEX_REGS(r) &(r).texa, &(r).tex1, &(r).tex0, &(r).clamp, &(r).mip1, &(r).mip2
#define TEX_REGS2(r) &(r).tex1, &(r).tex0, &(r).clamp, &(r).mip1, &(r).mip2

extern ModelEntry *gClays;
extern u32 flSystemRenderOperation;
extern s32 flTextureStage[2];
extern s32 gModelPktSteps[];            /* bytes of each kind of material block */
extern ModelMat gRsMaterials[];

s32 flLogOut(const char *fmt, ...);
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);
f32 flPS2HalfColorSub(u32 c, s32 unit);
void flPS2SetMaterialData_sub_mult(s32 tex, GsReg *texa, GsReg *tex1, GsReg *tex0, GsReg *clamp, GsReg *mip1,
                                   GsReg *mip2, s32 tex2, GsReg *tex1b, GsReg *tex0b, GsReg *clampb, GsReg *mip1b,
                                   GsReg *mip2b);
void flPS2SetMaterialData_sub(s32 tex, GsReg *texa, GsReg *tex1, GsReg *tex0, GsReg *clamp, GsReg *mip1, GsReg *mip2);
void flPS2ClayRetouchMaterialTag(void);
void flPS2ClayRetouchMaterialTag_sub(ModelEntry *entry);
s32 flReleaseClayHandle(u32 n);
/* match: static, and defined above flExecuteClay: only then does the compiler order the last branch of
   flExecuteClay as the original does (it keeps the buffer in the callee's delay slot). */
static void Model_CollectTextures(ModelEntry *entry, s32 unused);

/* Starts a material block: nothing for the first two quadwords, then a GIF tag for n register writes. */
#define AD_HEADER(p, n)                                                                             \
    {                                                                                               \
        (p)->zero = U128_ZERO;                                                                      \
        (p)->gifTag = (n) | 0x8000 | ((u64)0x10000000 << 32);                                       \
        (p)->gifRegs = 0xE;                                                                         \
        (p)->pad = 0;                                                                               \
    }

/* A register write of 0. */
#define AD_ZERO(r, reg)                                                                             \
    {                                                                                               \
        (r).data = 0;                                                                               \
        (r).addr = (reg);                                                                           \
    }

/* A material's colour, its alpha in the GS's scale (128 is opaque). */
#define COLOURS(q, rgb, alpha)                                                                      \
    {                                                                                               \
        (q)[0] = (rgb)[0];                                                                          \
        (q)[1] = (rgb)[1];                                                                          \
        (q)[2] = (rgb)[2];                                                                          \
        (q)[3] = 128.0f * (alpha);                                                                  \
    }

#define COLOURS4(q, v)                                                                              \
    {                                                                                               \
        (q)[0] = (v)[0];                                                                            \
        (q)[1] = (v)[1];                                                                            \
        (q)[2] = (v)[2];                                                                            \
        (q)[3] = (v)[3];                                                                            \
    }

/* Hands back the number it is given. flCreateClayHandle passes each size it copies through it.
   Name: worked out from what it does.
   Code note: it changes nothing in what the game does; passing a size through it makes the rebuilt code read the
   size at the same moment the original does.
   Games: Both games.
   Versions: Japanese. */
static inline u32 U32Val(u32 v) {
    return v;
}

/* flCreateClayHandle: fl stands for Capcom's low-level library.
   Makes a clay from a mesh and returns its number (from 1), or 0 when its packets could not be built. Unless flags has
   MODEL_NO_COPY it keeps a copy of the mesh, so the packets can be built again later (when the drawing settings
   change). It does not check that a clay is free: with all CLAY_MAX clays in use it runs on past the end of the list.
   Runs when a model loads (load_model_parts), once for each part.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
s32 flCreateClayHandle(MeshDesc *mesh, u32 flags) {
    u32 i;
    ModelEntry *entry;
    u8 *copy;

    /* Find the first free clay. */
    for (i = 0; i < CLAY_MAX; i++) {
        if (gClays[i].desc == 0) {
            break;
        }
    }
    entry = &gClays[i];
    flMemset(entry, 0, sizeof(ModelEntry));
    entry->desc = mesh->flags;
    entry->ver_desc = mesh->format;
    entry->flag = flags;
    entry->radius = 0;
    entry->matrix_use_flag = 0;
    /* Keep a copy of the mesh: its header, its strips and its points. */
    if (!(flags & MODEL_NO_COPY)) {
        entry->mlclay_data_size = MESH_COPY_HEADER;
        entry->mlclay_data_size += ALIGN16(mesh->stripsSize);
        entry->mlclay_data_size += ALIGN16(mesh->vertsSize);
        entry->mlclay_handle = (void *)flPS2GetSystemMemoryHandle(entry->mlclay_data_size, 3);
        copy = (u8 *)flPS2GetSystemBuffAdrs((s32)entry->mlclay_handle);
        flMemcpy((s8 *)copy, (s8 *)mesh, sizeof(MeshDesc));
        copy += MESH_COPY_HEADER;
        flMemcpy((s8 *)copy, (s8 *)mesh->strips, U32Val(mesh->stripsSize));
        copy += ALIGN16(mesh->stripsSize);
        flMemcpy((s8 *)copy, (s8 *)mesh->verts, U32Val(mesh->vertsSize));
    }
    entry->render_state = flSystemRenderState;
    /* Build it; give the clay back when that fails. */
    if (flPS2CreateClay(entry, mesh) == 0) {
        flReleaseClayHandle(i + 1);
        return 0;
    }
    return i + 1;
}

// src: MH2 0x002E88E0
// src: MH1 0x0016B060
/* flPS2CreateClay: flPS2 stands for Capcom's PS2 hardware code.
   Sets a clay up from its mesh: picks its VU1 program, works out and takes its memory, builds its packets and collects
   its textures. Returns 1, or 0 when no VU1 program fits the mesh. Counts the clays in flClayNum.
   Runs when a model loads (flCreateClayHandle), and when a kept mesh is built again for new drawing settings
   (flExecuteClay).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 flPS2CreateClay(ModelEntry *entry, MeshDesc *hdr) {
    Vu1_SelectProgram(entry, hdr);
    if (entry->micro_code_no != -1) {
        flPS2GetClaySize(hdr, entry, 0);
        flPS2ConvClayData(hdr, entry);
        Model_CollectTextures(entry, 0);
        Model_BuildPartPackets(entry, entry->material_list_num, entry->shader_ptr->pktKind,
                               entry->send_data_offset + flPS2GetSystemBuffAdrs((s32)entry->model_handle),
                               entry->material_list);
    } else {
        return 0;
    }
    flClayNum++;
    return 1;
}

// src: MH2 0x002E89A0
// src: MH1 0x0016B110
/* Rebuilds a mesh's description from the clay's kept copy: its 36-byte header, with the strips (0x30 bytes in) and the
   points (after the strips, on a 16-byte line) pointed into the copy.
   Called by flExecuteClay when it builds a clay again because the drawing settings changed.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void flPS2GetMLCLAY(ModelEntry *entry, MeshDesc *hdr) {
    MeshDesc *base;
    u8 *data;

    data = (u8 *)flPS2GetSystemBuffAdrs((s32)entry->mlclay_handle);
    base = (MeshDesc *)data;
    data += 48;
    flMemcpy(hdr, base, 36);
    hdr->strips = (u16 *)data;
    data += (base->stripsSize + 15) & ~0xF;
    hdr->verts = data;
}

// src: MH2 0x002E8A10
/* flPS2GetClaySize: flPS2 stands for Capcom's PS2 hardware code.
   Works out how much packet memory a clay needs, and takes it. It walks the mesh's strips the way flPS2ConvClayData
   will write them: a new block for each material; a new batch (a group of points sent together) whenever the bone set
   (the bones a group of points follows) changes or VU1's buffer (vp->bufSize, the room in the graphics maths unit's
   memory) is full; a new DMA piece (DMA: the hardware copy that sends the packets) before 1 MB. It also counts the
   points, triangles and materials, and lists the materials used. The numbers 0x30, 0x20 and 0x10 in its steps are
   bytes of commands written around the points (48, 32 and 16), as flPS2ConvClayData writes them.
   Called by flPS2CreateClay, when a model loads.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
void flPS2GetClaySize(MeshDesc *mesh, ModelEntry *g, s32 unused) {
    s8 used[CLAY_MATERIALS_MAX];
    s32 i;
    s32 total;
    s32 chunk;
    Vu1ProgInfo *vp;
    u16 len;
    s32 cur;
    s32 vsize;
    s32 limit;
    s32 lastIdx;
    s32 idx;
    s32 n;
    u32 flags;
    s32 lastType;
    s32 type;
    s32 count;
    u16 *p;
    s32 size;

    total = 0;
    vp = g->shader_ptr;
    chunk = 0;
    flMemset(used, 0, sizeof(used));
    p = mesh->strips;
    count = mesh->count;
    lastIdx = -1;
    idx = 0;
    lastType = lastIdx;
    type = 0;
    cur = 0;
    n = 0;
    g->all_vert_num = 0;
    g->all_poly_num = 0;
    g->all_material_num = 0;
    limit = vp->bufSize + 0x20;
    /* Each strip: its length, then (when the mesh has them) its material and bone set. */
    for (i = 0; i < count; i++) {
        len = *p & MESH_STRIP_LEN;
        g->all_vert_num += len;
        g->all_poly_num += len - 2;
        flags = mesh->flags;
        p++;
        if (flags & MESH_STRIP_MAT) {
            idx = *p;
            p++;
        }
        if (flags & MESH_STRIP_SKIN) {
            type = *p;
            p++;
        }
        if (flags & MESH_INDEXED) {
            p += len;
        }
        /* A new material: close the batch and start a new block. */
        if (lastIdx != idx) {
            if (n != 0) {
                chunk += cur;
                n = 0;
                total += chunk;
            }
            used[idx] = 1;
            lastIdx = idx;
            lastType = type;
            chunk = 0x30;
            cur = 0x20;
            g->all_material_num++;
        } else if (lastType != type) {
            /* The same material, a new bone set: close the batch and start another. */
            if (n != 0) {
                chunk += cur;
                if ((u32)(chunk + limit) >= DMA_TRANSFER_MAX) {
                    total += chunk;
                    chunk = 0x10;
                }
                n = 0;
            }
            lastType = type;
            chunk += 0x20;
            cur = 0x20;
        }
        /* Add each point; a full VU1 buffer closes the batch. */
        if (len > 0) {
            vsize = gVu1ProgLayouts[vp->layout][0];
            do {
                if ((u32)(cur + vsize) >= (u32)vp->bufSize) {
                    chunk += cur;
                    if ((u32)(chunk + limit) >= DMA_TRANSFER_MAX) {
                        total += chunk;
                        chunk = 0x10;
                    }
                    chunk += 0x20;
                    cur = 0x20;
                    n = 0;
                }
                len--;
                n++;
                cur += vsize;
            } while (len != 0);
        }
    }
    chunk += cur;
    total += chunk;
    /* The total, then the list of materials used. */
    g->model_size = total;
    g->material_list_num = 0;
    for (i = 0; i < CLAY_MATERIALS_MAX; i++) {
        if (used[i] != 0) {
            g->material_list[g->material_list_num++] = i;
        }
    }
    /* The memory's layout: the batches, each material's start, the material blocks; then take it. */
    g->vertex_tag_size = ALIGN16(g->material_list_num * 4);
    g->send_data_size = ALIGN16(g->material_list_num * gModelPktSteps[vp->pktKind]);
    g->send_data_size += 0x20;
    g->vertex_tag_offset = ALIGN16(g->model_size);
    g->send_data_offset = g->vertex_tag_offset + ALIGN16(g->vertex_tag_size);
    size = ALIGN16(total);
    size += ALIGN16(g->vertex_tag_size);
    size += ALIGN16(g->send_data_size);
    g->model_handle = (void *)flPS2GetSystemMemoryHandle(size, 3);
    g->model_data_adrs = (u8 *)flPS2GetSystemBuffAdrs((s32)g->model_handle);
}

/* Monster Hunter 2's Model_BuildVifPackets (mh2-decomp src/sub_main/model_draw.c, CC0; the same function, by the same
   debug string) on this game's names (big-noc).
   Code note: the local names are declared, and set up at the start, in the order the original's code needs. */
/* A GIF tag for nloop vertices: EOP, PRE, the program's PRIM and NREG registers per vertex. */
#define GIF_TAG(nloop, prim, nreg)                                                                                    \
    ((u64)(nloop) | ((u64)1 << 15) | ((u64)1 << 46) | ((u64)(prim) << 47) | ((u64)(nreg) << 60))
/* Builds a clay's packets from its mesh: for each material, a chain of batches that DMA sends to VU1. Each batch is a
   header, then up to vp->bufSize bytes of points, then the command that starts the VU1 program on them. Each point is
   written the way the clay's VU1 program wants it (bits says which parts): its place (the first two points of a strip
   are marked so no triangle is drawn to them), its normal (the way its surface faces; the sign flips each point because
   strip triangles alternate), its colour, its texture place, and its bones and weights for a body that bends.

   Steps: for each strip, close the batch and start a new block on a new material, or a new batch on a new bone set;
   then for each point, close the batch when VU1's buffer is full, and write the point by the mesh's format number
   (mesh->format: 37 points with colours, 53 points with texture places, 309 points with bones and weights). Last,
   close the final batch and link each material's pieces.
   Runs when a model loads (flPS2CreateClay).
   Called by flPS2CreateClay, when a model loads.
   Name: from Monster Hunter 2's decomp.

   Games: Both games.
   Versions: Japanese. */
void flPS2ConvClayData(MeshDesc *mesh, ModelEntry *entry) {
    s32 j;
    u32 base;
    u32 unpackPos;
    s32 cnt;
    s32 lastA;
    s32 curA;
    s32 lastB;
    s32 curB;
    u32 step;
    u32 vtxBytes;
    s32 count;
    u32 raw;
    s32 *offs;
    u32 prim;
    u32 regs;
    u32 nreg;
    Vu1ProgInfo *info = entry->shader_ptr;
    s32 bits = gVu1ProgLayouts[info->layout][1];
    s32 boneIdx[4] = {0};
    s32 boneWt[4] = {0};
    u32 starts[32];
    s32 toggle;
    u32 limit;
    s32 i;
    s32 k;
    u32 out;
    u32 tag;
    u16 *stream;
    u32 *walk;
    u32 *w;
    f32 *weightOut;
    u32 *lastQw;
    MeshVtxCol *colVtx;
    MeshVtxTex *texVtx;
    MeshVtxSkin *skinVtx;

    /* No material has a chain yet. Then the drawing command's settings for this VU1 program. */
    for (i = 0; i < 32; i++) {
        starts[i] = 0;
    }
    prim = gVu1GifInfos[info->gifInfo][0];
    regs = gVu1GifInfos[info->gifInfo][1];
    nreg = gVu1GifInfos[info->gifInfo][2];
    if ((entry->render_state & 0x18000) == 0x8000) {
        prim |= 0x20;
    }
    base = (u32)flPS2GetSystemBuffAdrs((s32)entry->model_handle);
    out = base;
    stream = mesh->strips;
    count = mesh->count;
    limit = info->bufSize + 32;
    lastA = -1;
    curA = 0;
    lastB = lastA;
    curB = 0;
    cnt = 0;
    offs = (s32 *)(base + entry->vertex_tag_offset);
    /* Each strip: its length, then its material and bone set. */
    for (i = 0; i < count; i++) {
        raw = *stream;
        toggle = 0;
        stream++;
        if (mesh->flags & MESH_STRIP_MAT) {
            curA = *stream;
            stream++;
        }
        if (mesh->flags & MESH_STRIP_SKIN) {
            curB = *stream;
            stream++;
        }
        /* A new material: close the batch, end the chain (linking it after the material's earlier pieces), and start
           the new material's block. */
        if (lastA != curA) {
            if (cnt != 0) {
                unpackPos = (u32)flPS2VIF1CodeAddUnpackr((u128 *)unpackPos, step >> 4, 0);
                switch (lastB) {
                case 0:
                    ((u32 *)unpackPos)[0] = 1;
                    break;
                case 1:
                    ((u32 *)unpackPos)[0] = 2;
                    break;
                }
                ((u32 *)unpackPos)[1] = ((nreg << 4) * (cnt + 2) >> 4) + 1;
                ((u64 *)unpackPos)[1] = 0;
                ((u64 *)unpackPos)[2] = GIF_TAG(cnt, prim, nreg);
                ((u32 *)unpackPos)[6] = regs;
                ((u32 *)unpackPos)[7] = 0;
                out = (u32)flPS2VIF1CodeAddMscnt((u128 *)out);
                if (tag == starts[lastA]) {
                    flPS2DmaAddRetTag((u128 *)tag, ((out - tag) >> 4) - 1, 0, 0);
                    offs[lastA] = tag - base;
                } else {
                    walk = (u32 *)starts[lastA];
                    do {
                        switch (walk[0] & DMA_TAG_ID) {
                        case DMA_CNT:
                        case DMA_NEXT:
                            walk = (u32 *)((u8 *)walk + ((walk[0] & 0xFFFF) + 1) * 16);
                            break;
                        case DMA_RET:
                            flPS2DmaAddNextTag((u128 *)walk, walk[0] & 0xFFFF, (u128 *)tag, 0, 0);
                            walk = NULL;
                            break;
                        }
                    } while (walk != NULL);
                    flPS2DmaAddRetTag((u128 *)tag, ((out - tag) >> 4) - 1, 0, 0);
                }
                cnt = 0;
            }
            tag = out;
            lastA = curA;
            lastB = curB;
            if (starts[curA] == 0) {
                starts[curA] = out;
            }
            unpackPos = out + 16;
            out += 64;
            step = 32;
        } else if (lastB != curB) {
            /* A new bone set: close the batch and start another (a new DMA piece before 1 MB). */
            if (cnt != 0) {
                w = (u32 *)flPS2VIF1CodeAddUnpackr((u128 *)unpackPos, step >> 4, 0);
                switch (lastB) {
                case 0:
                    w[0] = 1;
                    break;
                case 1:
                    w[0] = 2;
                    break;
                }
                w[1] = ((nreg << 4) * (cnt + 2) >> 4) + 1;
                ((u64 *)w)[1] = 0;
                ((u64 *)w)[2] = GIF_TAG(cnt, prim, nreg);
                w[6] = regs;
                w[7] = 0;
                out = (u32)flPS2VIF1CodeAddMscnt((u128 *)out);
                if (out - tag + limit >= 0x100000) {
                    flPS2DmaAddCntTag((u128 *)tag, ((out - tag) >> 4) - 1, 0, 0);
                    tag = out;
                    out += 16;
                }
                cnt = 0;
            }
            unpackPos = out;
            out += 48;
            lastB = curB;
            step = 32;
        }
        /* Each point of the strip; a full VU1 buffer closes the batch first. */
        for (j = 0; j < (raw & MESH_STRIP_LEN); j++) {
            vtxBytes = gVu1ProgLayouts[info->layout][0];
            if (step + vtxBytes >= (u32)info->bufSize) {
                w = (u32 *)flPS2VIF1CodeAddUnpackr((u128 *)unpackPos, step >> 4, 0);
                switch (lastB) {
                case 0:
                    w[0] = 1;
                    break;
                case 1:
                    w[0] = 2;
                    break;
                }
                w[1] = ((nreg << 4) * (cnt + 2) >> 4) + 1;
                ((u64 *)w)[1] = 0;
                ((u64 *)w)[2] = GIF_TAG(cnt, prim, nreg);
                w[6] = regs;
                w[7] = 0;
                out = (u32)flPS2VIF1CodeAddMscnt((u128 *)out);
                if (out - tag + limit >= 0x100000) {
                    flPS2DmaAddCntTag((u128 *)tag, ((out - tag) >> 4) - 1, 0, 0);
                    tag = out;
                    out += 16;
                }
                unpackPos = out;
                step = 32;
                out += 48;
                cnt = 0;
            }
            step += vtxBytes;
            cnt++;
            /* Write the point in the program's layout, by the mesh's format. */
            switch (mesh->format) {
            case 37:
                if (mesh->flags & MESH_INDEXED) {
                    colVtx = &((MeshVtxCol *)mesh->verts)[*stream];
                    stream++;
                } else {
                    colVtx++;
                }
                if (bits & VTX_POSITION) {
                    ((f32 *)out)[0] = colVtx->pos[0];
                    ((f32 *)out)[1] = colVtx->pos[1];
                    ((f32 *)out)[2] = colVtx->pos[2];
                    if (j < 2) {
                        ((u32 *)out)[3] = 32768;
                    } else {
                        ((u32 *)out)[3] = 0;
                    }
                    out += 16;
                }
                if (bits & VTX_NORMAL) {
                    ((f32 *)out)[0] = colVtx->nrm[0];
                    ((f32 *)out)[1] = colVtx->nrm[1];
                    ((f32 *)out)[2] = colVtx->nrm[2];
                    if (toggle == 0) {
                        ((f32 *)out)[3] = 1.0f;
                    } else {
                        ((f32 *)out)[3] = -1.0f;
                    }
                    out += 16;
                }
                if (bits & VTX_COLOUR) {
                    if (!(entry->render_state & 0xF00)) {
                        ((f32 *)out)[0] = (colVtx->col >> 16) & 0xFF;
                        ((f32 *)out)[1] = (colVtx->col >> 8) & 0xFF;
                        ((f32 *)out)[2] = colVtx->col & 0xFF;
                    } else {
                        ((f32 *)out)[0] = flPS2HalfColorSub((colVtx->col >> 16) & 0xFF, 1);
                        ((f32 *)out)[1] = flPS2HalfColorSub((colVtx->col >> 8) & 0xFF, 1);
                        ((f32 *)out)[2] = flPS2HalfColorSub(colVtx->col & 0xFF, 1);
                    }
                    ((f32 *)out)[3] = flPS2HalfColorSub((colVtx->col >> 24) & 0xFF, 0);
                    out += 16;
                }
                break;
            case 53:
                if (mesh->flags & MESH_INDEXED) {
                    texVtx = &((MeshVtxTex *)mesh->verts)[*stream];
                    stream++;
                } else {
                    texVtx++;
                }
                if (bits & VTX_POSITION) {
                    ((f32 *)out)[0] = texVtx->pos[0];
                    ((f32 *)out)[1] = texVtx->pos[1];
                    ((f32 *)out)[2] = texVtx->pos[2];
                    if (j < 2) {
                        ((u32 *)out)[3] = 32768;
                    } else {
                        ((u32 *)out)[3] = 0;
                    }
                    out += 16;
                }
                if (bits & VTX_NORMAL) {
                    ((f32 *)out)[0] = texVtx->nrm[0];
                    ((f32 *)out)[1] = texVtx->nrm[1];
                    ((f32 *)out)[2] = texVtx->nrm[2];
                    if (toggle == 0) {
                        ((f32 *)out)[3] = 1.0f;
                    } else {
                        ((f32 *)out)[3] = -1.0f;
                    }
                    out += 16;
                }
                if (bits & VTX_COLOUR) {
                    if (!(entry->render_state & 0xF00)) {
                        ((f32 *)out)[0] = flPS2HalfColorSub((texVtx->col >> 16) & 0xFF, 0);
                        ((f32 *)out)[1] = flPS2HalfColorSub((texVtx->col >> 8) & 0xFF, 0);
                        ((f32 *)out)[2] = flPS2HalfColorSub(texVtx->col & 0xFF, 0);
                    } else {
                        ((f32 *)out)[0] = flPS2HalfColorSub((texVtx->col >> 16) & 0xFF, 1);
                        ((f32 *)out)[1] = flPS2HalfColorSub((texVtx->col >> 8) & 0xFF, 1);
                        ((f32 *)out)[2] = flPS2HalfColorSub(texVtx->col & 0xFF, 1);
                    }
                    ((f32 *)out)[3] = flPS2HalfColorSub((texVtx->col >> 24) & 0xFF, 0);
                    out += 16;
                }
                if (bits & VTX_UV) {
                    lastQw = (u32 *)out;
                    ((f32 *)out)[0] = texVtx->uv[0];
                    ((f32 *)out)[1] = texVtx->uv[1];
                    ((f32 *)out)[2] = 1.0f;
                    ((u32 *)out)[3] = 0;
                    out += 16;
                    if (entry->flag & MODEL_SCALE_UV) {
                        ((f32 *)lastQw)[0] = ((f32 *)lastQw)[0] * flPS2FrameTexScaleX;
                        ((f32 *)lastQw)[1] = ((f32 *)lastQw)[1] * flPS2FrameTexScaleY;
                    }
                }
                break;
            case 309:
                if (mesh->flags & MESH_INDEXED) {
                    skinVtx = &((MeshVtxSkin *)mesh->verts)[*stream];
                    stream++;
                } else {
                    skinVtx++;
                }
                if (bits & VTX_POSITION) {
                    ((f32 *)out)[0] = skinVtx->pos[0];
                    ((f32 *)out)[1] = skinVtx->pos[1];
                    ((f32 *)out)[2] = skinVtx->pos[2];
                    if (j < 2) {
                        ((u32 *)out)[3] = 32768;
                    } else {
                        ((u32 *)out)[3] = 0;
                    }
                    out += 16;
                }
                if (bits & VTX_NORMAL) {
                    ((f32 *)out)[0] = skinVtx->nrm[0];
                    ((f32 *)out)[1] = skinVtx->nrm[1];
                    ((f32 *)out)[2] = skinVtx->nrm[2];
                    if (toggle == 0) {
                        ((f32 *)out)[3] = 1.0f;
                    } else {
                        ((f32 *)out)[3] = -1.0f;
                    }
                    out += 16;
                }
                if (bits & VTX_COLOUR) {
                    if (!(entry->render_state & 0xF00)) {
                        ((f32 *)out)[0] = flPS2HalfColorSub((skinVtx->col >> 16) & 0xFF, 0);
                        ((f32 *)out)[1] = flPS2HalfColorSub((skinVtx->col >> 8) & 0xFF, 0);
                        ((f32 *)out)[2] = flPS2HalfColorSub(skinVtx->col & 0xFF, 0);
                    } else {
                        ((f32 *)out)[0] = flPS2HalfColorSub((skinVtx->col >> 16) & 0xFF, 1);
                        ((f32 *)out)[1] = flPS2HalfColorSub((skinVtx->col >> 8) & 0xFF, 1);
                        ((f32 *)out)[2] = flPS2HalfColorSub(skinVtx->col & 0xFF, 1);
                    }
                    ((f32 *)out)[3] = flPS2HalfColorSub((skinVtx->col >> 24) & 0xFF, 0);
                    out += 16;
                }
                if (bits & VTX_UV) {
                    lastQw = (u32 *)out;
                    ((f32 *)out)[0] = skinVtx->uv[0];
                    ((f32 *)out)[1] = skinVtx->uv[1];
                    ((f32 *)out)[2] = 1.0f;
                    ((u32 *)out)[3] = 0;
                    out += 16;
                    if (entry->flag & MODEL_SCALE_UV) {
                        ((f32 *)lastQw)[0] = ((f32 *)lastQw)[0] * flPS2FrameTexScaleX;
                        ((f32 *)lastQw)[1] = ((f32 *)lastQw)[1] * flPS2FrameTexScaleY;
                    }
                }
                if ((bits & VTX_BONES) && (bits & VTX_WEIGHTS)) {
                    lastQw = (u32 *)out;
                    weightOut = (f32 *)(out + 16);
                    out += 32;
                    boneIdx[0] = (skinVtx->bones >> 24) & 0xFF;
                    boneIdx[1] = (skinVtx->bones >> 16) & 0xFF;
                    boneIdx[2] = (skinVtx->bones >> 8) & 0xFF;
                    boneIdx[3] = skinVtx->bones & 0xFF;
                    boneWt[0] = (skinVtx->weights >> 24) & 0xFF;
                    boneWt[1] = (skinVtx->weights >> 16) & 0xFF;
                    boneWt[2] = (skinVtx->weights >> 8) & 0xFF;
                    boneWt[3] = skinVtx->weights & 0xFF;
                    *(u128 *)lastQw = 0;
                    *(u128 *)weightOut = 0;
                    switch (lastB) {
                    case 0:
                        lastQw[0] = (u32)&(info->bones)->base[boneIdx[0]];
                        entry->matrix_use_flag |= 1 << boneIdx[0];
                        lastQw[1] = (u32)&(info->bones)->base[(info->bones)->off] + boneIdx[0] * (info->bones)->size;
                        weightOut[0] = 100.0f;
                        break;
                    case 1:
                        for (k = 0; k < 4; k++) {
                            lastQw[k] = (u32)&(info->bones)->base[boneIdx[k]];
                            entry->matrix_use_flag |= 1 << boneIdx[k];
                            weightOut[k] = boneWt[k] / 255.0f;
                        }
                        break;
                    }
                }
                break;
            }
            /* The next point's normal takes the other sign. */
            toggle ^= 1;
        }
    }
    /* After the last strip: close the final batch and link the last material's chain. */
    if (cnt != 0) {
        w = (u32 *)flPS2VIF1CodeAddUnpackr((u128 *)unpackPos, step >> 4, 0);
        switch (lastB) {
        case 0:
            w[0] = 1;
            break;
        case 1:
            w[0] = 2;
            break;
        }
        w[1] = ((nreg << 4) * (cnt + 2) >> 4) + 1;
        ((u64 *)w)[1] = 0;
        ((u64 *)w)[2] = GIF_TAG(cnt, prim, nreg);
        w[6] = regs;
        w[7] = 0;
        out = (u32)flPS2VIF1CodeAddMscnt((u128 *)out);
    }
    if (tag == starts[lastA]) {
        flPS2DmaAddRetTag((u128 *)tag, ((out - tag) >> 4) - 1, 0, 0);
        offs[lastA] = tag - base;
    } else {
        walk = (u32 *)starts[lastA];
        do {
            switch (walk[0] & DMA_TAG_ID) {
            case DMA_CNT:
            case DMA_NEXT:
                walk = (u32 *)((u8 *)walk + ((walk[0] & 0xFFFF) + 1) * 16);
                break;
            case DMA_RET:
                flPS2DmaAddNextTag((u128 *)walk, walk[0] & 0xFFFF, (u128 *)tag, 0, 0);
                walk = NULL;
                break;
            }
        } while (walk != NULL);
        flPS2DmaAddRetTag((u128 *)tag, ((out - tag) >> 4) - 1, 0, 0);
    }
    /* Check the size matches flPS2GetClaySize's. */
    if (entry->model_size != out - base) {
        flLogOut(gMeshSizeMismatchMsg, base, out, entry->model_size);
    }
}

// src: MH1 0x0016C690
/* Turns one colour byte (0 to 255) into the number the VU1 programs want. unit 0: the GS's scale, where 128 is full
   (255 gives 128, others half, and never 0 unless it was 0). Any other unit: a fraction from 0 to 1.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
f32 flPS2HalfColorSub(u32 c, s32 unit) {
    f32 f = 0.0f;

    if (unit == 0) {
        if (c == 0xFF) {
            f = 128.0f;
        } else if (c != 0) {
            c >>= 1;
            if (c == 0) {
                c = 1;
            }
            f = c;
        }
    } else {
        f = c / 255.0f;
        if (f > 1.0f) {
            f = 1.0f;
        }
        if (f < 0.0f) {
            f = 0.0f;
        }
    }
    return f;
}

// src: MH2 0x002EA030
/* Writes the material blocks of a clay's n materials (mat lists them) one after another from dst, each
   gModelPktSteps[prog] bytes, and closes the list with an end mark (a DMA tag that tells the hardware the list is
   over). Each block calls its material's chain of batches.
   Runs when a clay is set up (flPS2CreateClay), and every frame a clay with no ready-made blocks is drawn
   (flExecuteClay).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
void Model_BuildPartPackets(ModelEntry *entry, s32 n, s32 prog, s32 dst, u8 *mat) {
    s32 i;
    s32 step;
    s32 *parts;
    u8 *base;

    step = gModelPktSteps[prog];
    base = entry->model_data_adrs;
    parts = (s32 *)(base + entry->vertex_tag_offset);
    for (i = 0; i < n; i++) {
        flPS2SetMaterialData(base + parts[mat[i]], (u32 *)dst, prog, mat[i]);
        dst += step;
    }
    flPS2DmaAddEndTag((u128 *)dst, 1, 1, 0);
    ((u32 *)dst)[2] = 0;
    ((u32 *)dst)[3] = 0;
    ((u32 *)dst)[4] = 0;
    ((u32 *)dst)[5] = 0;
    ((u32 *)dst)[6] = 0;
    ((u32 *)dst)[7] = 0;
}

// src: MH2 0x002EA130
/* flPS2SetMaterialData: flPS2 stands for Capcom's PS2 hardware code.
   Writes one material's block: a DMA call (a mark that sends the material's chain of batches, chain, and comes back),
   after the material's texture settings and colours as its VU1 program kind (kind: which drawing program on the
   graphics maths unit draws it) needs them, ending with the command that starts the program. kind picks the layout:
   texture and colours, colours only, texture with shine, texture only, nothing, or two textures.
   Called by Model_BuildPartPackets, once for each material.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
void flPS2SetMaterialData(u8 *chain, u32 *dst, s32 kind, s32 mat) {
    ModelMat *m = &gRsMaterials[mat];
    MaterialBlock *p;
    s32 shift;
    s32 exact;

    switch (kind) {
    case MAT_TEXTURE_COLOURS:
        /* Texture, colour and ambient colour (the light that reaches every side). */
        p = (MaterialBlock *)dst;
        flPS2DmaAddCallTag(&p->dmaTag, 0xC, (u32)chain, 0, 0);
        flPS2VIF1CodeAddUnpackr(&p->unpack, 0xA, 0);
        AD_HEADER(p, 6);
        flPS2SetMaterialData_sub(m->tex, TEX_REGS(p->tex));
        COLOURS(p->more.colours[0], m->rgb, m->alpha);
        COLOURS4(p->more.colours[1], m->ambient);
        flPS2VIF1CodeAddMscnt((u128 *)p->more.colours[2]);
        break;
    case MAT_COLOURS:
        /* No texture: the texture settings are written as zeros. */
        p = (MaterialBlock *)dst;
        flPS2DmaAddCallTag(&p->dmaTag, 0xC, (u32)chain, 0, 0);
        flPS2VIF1CodeAddUnpackr(&p->unpack, 0xA, 0);
        AD_HEADER(p, 6);
        AD_ZERO(p->tex.texa, GS_TEXA);
        AD_ZERO(p->tex.tex1, GS_TEX1_1);
        AD_ZERO(p->tex.tex0, GS_TEX0_1);
        AD_ZERO(p->tex.clamp, GS_CLAMP_1);
        AD_ZERO(p->tex.mip1, GS_MIPTBP1_1);
        AD_ZERO(p->tex.mip2, GS_MIPTBP2_1);
        COLOURS(p->more.colours[0], m->rgb, m->alpha);
        COLOURS4(p->more.colours[1], m->ambient);
        flPS2VIF1CodeAddMscnt((u128 *)p->more.colours[2]);
        break;
    case MAT_TEXTURE_SHINE:
        /* Texture with shine: the texture's settings, then three colours (its own, the light every side gets, the
           shine's), then two numbers from the material's size number (m->size): for a power of two from 1 to 256 the
           power (1 to 8, shift) and exact 1; any other size gives size - 1 and exact 0. */
        p = (MaterialBlock *)dst;
        flPS2DmaAddCallTag(&p->dmaTag, 0xE, (u32)chain, 0, 0);
        flPS2VIF1CodeAddUnpackr(&p->unpack, 0xC, 0);
        AD_HEADER(p, 6);
        flPS2SetMaterialData_sub(m->tex, TEX_REGS(p->tex));
        COLOURS(p->more.colours[0], m->rgb, m->alpha);
        COLOURS4(p->more.colours[1], m->ambient);
        COLOURS4(p->more.colours[2], m->specular);
        switch (m->size) {
        case 0:
        case 1:
        case 2:
            exact = shift = 1;
            break;
        case 4:
            shift = 2;
            exact = 1;
            break;
        case 8:
            shift = 3;
            exact = 1;
            break;
        case 0x10:
            shift = 4;
            exact = 1;
            break;
        case 0x20:
            shift = 5;
            exact = 1;
            break;
        case 0x40:
            shift = 6;
            exact = 1;
            break;
        case 0x80:
            shift = 7;
            exact = 1;
            break;
        case 0x100:
            shift = 8;
            exact = 1;
            break;
        default:
            shift = m->size - 1;
            exact = 0;
            break;
        }
        ((s32 *)p->more.colours[3])[0] = shift;
        ((s32 *)p->more.colours[3])[1] = exact;
        ((s32 *)p->more.colours[3])[2] = 0;
        ((s32 *)p->more.colours[3])[3] = 0;
        flPS2VIF1CodeAddMscnt((u128 *)p->more.colours[4]);
        break;
    case MAT_TEXTURE:
        /* Texture only: its settings, then the command that starts the program. */
        p = (MaterialBlock *)dst;
        flPS2DmaAddCallTag(&p->dmaTag, 0xA, (u32)chain, 0, 0);
        flPS2VIF1CodeAddUnpackr(&p->unpack, 8, 0);
        AD_HEADER(p, 6);
        flPS2SetMaterialData_sub(m->tex, TEX_REGS(p->tex));
        flPS2VIF1CodeAddMscnt((u128 *)p->more.colours[0]);
        break;
    case MAT_NOTHING:
        /* Nothing: the texture settings written as zeros, and no colour. */
        p = (MaterialBlock *)dst;
        flPS2DmaAddCallTag(&p->dmaTag, 0xB, (u32)chain, 0, 0);
        flPS2VIF1CodeAddUnpackr(&p->unpack, 9, 0);
        AD_HEADER(p, 6);
        AD_ZERO(p->tex.texa, GS_TEXA);
        AD_ZERO(p->tex.tex1, GS_TEX1_1);
        AD_ZERO(p->tex.tex0, GS_TEX0_1);
        AD_ZERO(p->tex.clamp, GS_CLAMP_1);
        AD_ZERO(p->tex.mip1, GS_MIPTBP1_1);
        AD_ZERO(p->tex.mip2, GS_MIPTBP2_1);
        *(u128 *)p->more.colours[0] = U128_ZERO;
        flPS2VIF1CodeAddMscnt((u128 *)p->more.colours[1]);
        break;
    case MAT_TWO_TEXTURES:
        /* Two textures: both textures' settings (the second from the second texture stage), then the colour. */
        p = (MaterialBlock *)dst;
        flPS2DmaAddCallTag(&p->dmaTag, 0x10, (u32)chain, 0, 0);
        flPS2VIF1CodeAddUnpackr(&p->unpack, 0xE, 0);
        AD_HEADER(p, 0xB);
        flPS2SetMaterialData_sub_mult(m->tex, TEX_REGS(p->tex), flTextureStage[1], TEX_REGS2(p->more.tex2));
        COLOURS(p->more.colours[5], m->rgb, m->alpha);
        flPS2VIF1CodeAddMscnt((u128 *)p->more.colours[6]);
        break;
    }
}

// src: MH1 0x0016CEC0
/* Writes the texture settings of count textures into the material blocks at pkt, one texture to a block, after the
   textures have moved in graphics memory. Kinds with no texture are left alone.
   Runs while a clay is drawn (flExecuteClay), on a frame when its textures were loaded again.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void flPS2RetouchMaterialTexData(s32 count, u32 kind, u32 pkt, s32 *tex) {
    s32 size = gModelPktSteps[kind];
    s32 i;

    switch (kind) {
    case MAT_TEXTURE_COLOURS:
        for (i = 0; i < count; i++) {
            flPS2SetMaterialData_sub(*tex, TEX_REGS(((MaterialBlock *)pkt)->tex));
            pkt += size;
            tex++;
        }
        return;
    case MAT_COLOURS:
        break;
    case MAT_TEXTURE_SHINE:
        for (i = 0; i < count; i++) {
            flPS2SetMaterialData_sub(*tex, TEX_REGS(((MaterialBlock *)pkt)->tex));
            pkt += size;
            tex++;
        }
        break;
    case MAT_TEXTURE:
        for (i = 0; i < count; i++) {
            flPS2SetMaterialData_sub(*tex, TEX_REGS(((MaterialBlock *)pkt)->tex));
            pkt += size;
            tex++;
        }
        break;
    case MAT_NOTHING:
        break;
    case MAT_TWO_TEXTURES:
        for (i = 0; i < count; i++) {
            flPS2SetMaterialData_sub_mult(*tex, TEX_REGS(((MaterialBlock *)pkt)->tex), flTextureStage[1],
                                          TEX_REGS2(((MaterialBlock *)pkt)->more.tex2));
            pkt += size;
            tex++;
        }
        break;
    }
}

// src: MH1 0x0016D0A0
/* flPS2SetMaterialData_sub: fills in the picture settings of one surface of a 3D model.

   What it is for. A model's surface (a "material") is drawn with a picture (a "texture") stretched over it. Before
   the surface is drawn, the graphics chip (the "GS") must be told which picture to use and how. That is six
   settings; each is a pair: the value (data) and the number of the chip's setting it goes to (addr). This writes
   the six pairs into the surface's ready-made block of drawing commands, so drawing it later costs nothing extra.
   When the game runs it: when a model's surfaces are set up, once for each surface with one picture.
   In: tex, the picture (0: the surface has none); then the six places to write to. The six settings: texa, how
   see-through the picture's dots are; tex1, how it is smoothed; tex0, where the picture is in video memory and its
   size; clamp, whether it repeats or stops at its edges; mip1 and mip2, where its smaller copies for far-away
   drawing are.
   Out: nothing; the six pairs are written.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: Both games.
   Versions: Japanese. */
void flPS2SetMaterialData_sub(s32 tex, GsReg *texa, GsReg *tex1, GsReg *tex0, GsReg *clamp, GsReg *mip1, GsReg *mip2) {
    /* With a picture: work out the six values from it and label each with its setting's number. The "_1" in the
       names is the first of the chip's two sets of settings. Without one: the same labels with every value 0. */
    if (tex != 0) {
        Gs_BuildTexRegisters(tex, &texa->data, &tex1->data, &tex0->data, &clamp->data, &mip1->data, &mip2->data,
                                flSystemRenderOperation);
        texa->addr = GS_TEXA;
        tex1->addr = GS_TEX1_1;
        tex0->addr = GS_TEX0_1;
        clamp->addr = GS_CLAMP_1;
        mip1->addr = GS_MIPTBP1_1;
        mip2->addr = GS_MIPTBP2_1;
    } else {
        texa->data = 0;
        texa->addr = GS_TEXA;
        tex1->data = 0;
        tex1->addr = GS_TEX1_1;
        tex0->data = 0;
        tex0->addr = GS_TEX0_1;
        clamp->data = 0;
        clamp->addr = GS_CLAMP_1;
        mip1->data = 0;
        mip1->addr = GS_MIPTBP1_1;
        mip2->data = 0;
        mip2->addr = GS_MIPTBP2_1;
    }
}

// src: MH1 0x0016D190
/* flPS2SetMaterialData_sub_mult: the same as flPS2SetMaterialData_sub, above, for a surface with two pictures.

   Some surfaces are drawn with two pictures, one over the other (say, a wall and the dirt on it). The graphics chip
   keeps two sets of picture settings; the first picture's go to set 1 and the second's to set 2.
   When the game runs it: when a model's surfaces are set up, once for each surface with two pictures.
   In: tex and its six places (as in flPS2SetMaterialData_sub); then tex2, the second picture, and its five places
   (names ending in b). The see-through setting, texa, has one place for both: the second picture's value replaces
   the first's.
   Out: nothing; the pairs are written.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   @bug: when there is a second picture, the places of its smaller copies are labelled for set 1 (GS_MIPTBP1_1,
   GS_MIPTBP2_1) and not set 2 (GS_MIPTBP1_2, GS_MIPTBP2_2), so they replace the first picture's. The "no second
   picture" lines below use the right labels. What the player could see: a two-picture surface far from the camera
   could show the wrong small copy. This is Capcom's mistake, kept so the code rebuilds the same.

   Games: Both games.
   Versions: Japanese. */
void flPS2SetMaterialData_sub_mult(s32 tex, GsReg *texa, GsReg *tex1, GsReg *tex0, GsReg *clamp, GsReg *mip1,
                                   GsReg *mip2, s32 tex2, GsReg *tex1b, GsReg *tex0b, GsReg *clampb, GsReg *mip1b,
                                   GsReg *mip2b) {
    /* The first picture, for set 1: its six values, or zeros when there is none. */
    if (tex != 0) {
        Gs_BuildTexRegisters(tex, &texa->data, &tex1->data, &tex0->data, &clamp->data, &mip1->data, &mip2->data,
                                flSystemRenderOperation);
        texa->addr = GS_TEXA;
        tex1->addr = GS_TEX1_1;
        tex0->addr = GS_TEX0_1;
        clamp->addr = GS_CLAMP_1;
        mip1->addr = GS_MIPTBP1_1;
        mip2->addr = GS_MIPTBP2_1;
    } else {
        texa->data = 0;
        texa->addr = GS_TEXA;
        tex1->data = 0;
        tex1->addr = GS_TEX1_1;
        tex0->data = 0;
        tex0->addr = GS_TEX0_1;
        clamp->data = 0;
        clamp->addr = GS_CLAMP_1;
        mip1->data = 0;
        mip1->addr = GS_MIPTBP1_1;
        mip2->data = 0;
        mip2->addr = GS_MIPTBP2_1;
    }
    /* The second picture, for set 2 (names ending "_2"), with the mislabelled pair described above. */
    if (tex2 != 0) {
        Gs_BuildTexRegisters(tex2, &texa->data, &tex1b->data, &tex0b->data, &clampb->data, &mip1b->data,
                                &mip2b->data,
                                flSystemRenderOperation);
        texa->addr = GS_TEXA;
        tex1b->addr = GS_TEX1_2;
        tex0b->addr = GS_TEX0_2;
        clampb->addr = GS_CLAMP_2;
        mip1b->addr = GS_MIPTBP1_1;
        mip2b->addr = GS_MIPTBP2_1;
    } else {
        texa->data = 0;
        texa->addr = GS_TEXA;
        tex1b->data = 0;
        tex1b->addr = GS_TEX1_2;
        tex0b->data = 0;
        tex0b->addr = GS_TEX0_2;
        clampb->data = 0;
        clampb->addr = GS_CLAMP_2;
        mip1b->data = 0;
        mip1b->addr = GS_MIPTBP1_2;
        mip2b->data = 0;
        mip2b->addr = GS_MIPTBP2_2;
    }
}

// src: MH2 0x002EAC30
/* Collects a clay's textures into its two lists: the list by material (material_tex_list) gets each material's
   texture (0: none), the list of textures to load (texture_list) gets each texture once.
   Runs when a clay is set up and while one with no ready-made blocks is drawn.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
static void Model_CollectTextures(ModelEntry *entry, s32 unused) {
    s32 i;
    s32 j;
    ModelMat *material;

    entry->texture_reload_num = 0;
    for (i = 0; i < entry->material_list_num; i++) {
        material = &gRsMaterials[entry->material_list[i]];
        entry->material_tex_list[i] = 0;
        if (material->tex != 0) {
            entry->material_tex_list[i] = material->tex;
            for (j = 0; j < entry->texture_reload_num; j++) {
                if (entry->texture_list[j] == material->tex) {
                    goto next;
                }
            }
            entry->texture_list[entry->texture_reload_num++] = material->tex;
        }
    next:;
    }
}

/* flPS2ClayRetouchMaterialTag: flPS2 stands for Capcom's PS2 hardware code.
   Repairs the packet links of every clay after the engine has moved their memory.
   Runs after the system memory is tidied (flCompact).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
void flPS2ClayRetouchMaterialTag(void) {
    s32 i;

    for (i = 0; i < CLAY_MAX; i++) {
        ModelEntry *entry = &gClays[i];

        if (entry->desc != 0 && entry->model_handle != NULL) {
            flPS2ClayRetouchMaterialTag_sub(entry);
        }
    }
}

/* Repairs one clay's packet links after its memory moved: each material block's call and each link inside its chain
   (a NEXT tag, the DMA mark that says where the next piece is) are moved by the same distance as the memory.
   Called by flPS2ClayRetouchMaterialTag for each clay in use.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
void flPS2ClayRetouchMaterialTag_sub(ModelEntry *g) {
    u32 old = (u32)g->model_data_adrs;
    u32 i;
    u32 *start;
    u32 base = flPS2GetSystemBuffAdrs((s32)g->model_handle);
    u32 next;
    u8 *head;
    u32 chain;
    u32 t;
    u32 *tag;

    g->model_data_adrs = (u8 *)base;
    start = (u32 *)(base + g->vertex_tag_offset);
    head = (u8 *)(base + g->send_data_offset);
    /* Each material: point its block at its chain in the new place. */
    for (i = 0; i < g->material_list_num; i++) {
        chain = base + *start;
        ((u32 *)head)[1] = chain;
        tag = (u32 *)chain;
        head += (*(u16 *)head + 1) * 16;
        do {
            t = *tag;
            /* Walk the chain: step over plain pieces, move each link, stop at the chain's end. */
            switch (t & DMA_TAG_ID) {
            case DMA_CNT:
                tag = (u32 *)((u8 *)tag + ((t & DMA_TAG_QWC) + 1) * 16);
                break;
            case DMA_NEXT:
                next = tag[1] - old;
                next += base;
                tag[1] = next;
                tag = (u32 *)next;
                break;
            case DMA_RET:
                chain = 0;
                break;
            }
        } while (chain != 0);
        start++;
    }
}

/* flExecuteClay: fl stands for Capcom's low-level library.
   Draws clay n (from 1) this frame: queues its packets for DMA, with its textures loaded first and its VU1 program sent
   first when it is not the one loaded. A clay with a kept mesh is built again when the drawing settings changed.
   Returns 1, or 0 when it had to be built again and could not be.
   Runs every frame for each model part on screen: characters, room items, effects, shadows (Model_DrawParts,
   RoomItem_Draw, Effect_Draw and the other drawing steps).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
s32 flExecuteClay(u32 n, s32 unused) {
    ModelEntry *g = &gClays[n - 1];
    MeshDesc mesh;
    u8 *top;
    u32 *q;
    u32 *last;
    u8 *end;
    u8 *buf;
    u8 *base = g->model_data_adrs;

    /* Drawing is off: nothing to do. */
    if (flPs2State.drawOff != 0) {
        return 1;
    }
    /* A clay with a kept mesh: build it again for new drawing settings, use its own material blocks, or build them in
       this frame's memory. */
    if (!(g->flag & MODEL_NO_COPY)) {
        if (g->render_state != flSystemRenderState) {
            flPS2DmaTerminate();
            g->render_state = flSystemRenderState;
            if (g->model_handle != NULL) {
                flPS2ReleaseSystemMemory((s32)g->model_handle);
            }
            flPS2GetMLCLAY(g, &mesh);
            if (flPS2CreateClay(g, &mesh) == 0) {
                return 0;
            }
            flCompact();
            buf = g->model_data_adrs + g->send_data_offset;
        } else if (g->flag & MODEL_PREBUILT) {
            /* Ready-made blocks: use the clay's own blocks where they are (no copy). */
            buf = base + g->send_data_offset;
        } else {
            /* Otherwise build the blocks in this frame's memory. */
            buf = (u8 *)flPS2GetSystemTmpBuff(g->send_data_size, 0x10);
            Model_BuildPartPackets(g, g->material_list_num, g->shader_ptr->pktKind, (s32)buf, g->material_list);
            Model_CollectTextures(g, 0);
        }
        if (g->texture_reload_num != 0) {
            flPS2ReloadTexture(g->texture_reload_num, g->texture_list);
            flPS2RetouchMaterialTexData(g->material_list_num, g->shader_ptr->pktKind, (u32)buf, g->material_tex_list);
        }
    } else if (g->flag & MODEL_PREBUILT) {
        /* A clay with no kept mesh and ready-made blocks: copy the blocks into this frame's memory, and put the
           textures' new places in when they were loaded again. */
        buf = (u8 *)flPS2GetSystemTmpBuff(g->send_data_size, 0x10);
        flPS2_Mem_move16_16A((u128 *)(base + g->send_data_offset), (u128 *)buf, (u32)g->send_data_size >> 4);
        if (g->texture_reload_num != 0) {
            flPS2ReloadTexture(g->texture_reload_num, g->texture_list);
            flPS2RetouchMaterialTexData(g->material_list_num, g->shader_ptr->pktKind, (u32)buf, g->material_tex_list);
        }
    } else {
        /* A clay with no kept mesh and no ready-made blocks: collect its textures, load them again when needed, and
           build the blocks in this frame's memory. */
        buf = (u8 *)flPS2GetSystemTmpBuff(g->send_data_size, 0x10);
        Model_CollectTextures(g, 0);
        if (g->texture_reload_num != 0) {
            flPS2ReloadTexture(g->texture_reload_num, g->texture_list);
        }
        Model_BuildPartPackets(g, g->material_list_num, g->shader_ptr->pktKind, (s32)buf, g->material_list);
    }
    /* Let the VU1 program add its own commands, then send the program itself when another one is loaded. */
    end = buf + g->material_list_num * gModelPktSteps[g->shader_ptr->pktKind];
    flPs2State.unk3F0 = (u32)(g->shader_ptr->codeEnd - g->shader_ptr->codeStart) >> 3;
    top = g->shader_ptr->build(g, (u32)(g->shader_ptr->start - g->shader_ptr->codeStart) >> 3, buf);
    if (flPs2State.unk3EC != g->micro_code_no) {
        flPs2State.unk3EC = g->micro_code_no;
        /* Two DMA marks in this frame's memory: 0x50000001 "call" (kind 5: send the program at upload, then come back)
           and 0xF0000001 "end" (kind 7, with the stop signal). An address is masked with 0x0FFFFFFF to drop its top
           bits, which the hardware copy does not take. */
        q = (u32 *)flPS2GetSystemTmpBuff(0x40, 0x10);
        q[0] = 0x50000001;
        q[1] = (u32)g->shader_ptr->upload;
        *(u64 *)&q[2] = 0;
        last = q + 8;
        last[0] = 0xF0000001;
        last[1] = 0;
        *(u64 *)&last[2] = 0;
        *(u128 *)&q[12] = U128_ZERO;
        *(u128 *)&q[4] = U128_ZERO;
        DmaQueue_AddChain(0, (u32)q & 0x0FFFFFFF, last, &flPs2VIF1Control);
    }
    /* Queue the clay's packets (0x50000000: a "call" mark on its first block). */
    DmaQueue_AddChain(0, ((u32)top & 0x0FFFFFFF) | 0x50000000, (u32 *)end, &flPs2VIF1Control);
    return 1;
}

/* flReleaseClayHandle: fl stands for Capcom's low-level library.
   Frees a clay and its memory, after the packets being sent are finished. Returns 1, or 0 when the number holds no
   clay.
   Runs when a model is let go (the model release steps in gamedata.c), and when a clay could not be built.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
s32 flReleaseClayHandle(u32 handle) {
    ModelEntry *entry = &gClays[handle - 1];

    if (handle == 0) {
        return 0;
    }
    if (handle > CLAY_MAX) {
        return 0;
    }
    if (entry->desc == 0) {
        return 0;
    }
    flPS2DmaTerminate();
    entry->desc = 0;
    if (entry->mlclay_handle != NULL) {
        flPS2ReleaseSystemMemory((s32)entry->mlclay_handle);
    }
    if (entry->model_handle != NULL) {
        flPS2ReleaseSystemMemory((s32)entry->model_handle);
    }
    flMemset(entry, 0, sizeof(ModelEntry));
    flClayNum--;
    return 1;
}

/* Gives one of a clay's materials another texture. Does nothing for a bad clay or material number, or texture 0.
   Runs when the drawing code swaps a texture in a model's lists (bind_render_resource_in_arrays), such as when a
   picture moves in graphics memory.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_clay_texture(u32 handle, s32 material, s32 tex) {
    ModelEntry *entry;

    if (handle == 0 || handle > CLAY_MAX) {
        return;
    }
    if (material < 0 || material >= CLAY_MATERIALS_MAX) {
        return;
    }
    if (tex == 0) {
        return;
    }
    entry = &gClays[handle - 1];
    if (entry->material_tex_list[material] != tex) {
        entry->material_tex_list[material] = tex;
        entry->texture_list[material] = tex;
    }
}
