/* Memory, model packets and skeletons: the heap wrappers, DMA packet groups for meshes and their VU1 programs,
   texture registers in packets, bone matrices (posing a skeleton) and a bone's motion track. */
#include "system.h"
#include "model.h"
#include "ps2mem.h"

#define ALIGN_UP(x, a) (~((a) - 1) & ((x) + (a) - 1))

s32 mflRegisterS(u32 size);
s32 mflRegister(u32 size);
u32 mflRetrieve(s32 handle);
s32 mflRelease(s32 handle);
u32 mflCompact(void);
void flPS2DmaTerminate(void);
void refresh_render_resource_dma(void);
void flCompact(void);

/* DMA packet groups kept in movable memory: after the memory is compacted their chains'
   NEXT addresses are moved along. */
typedef struct {
    u32 layout;         /* 0x00 */
    s32 used;           /* 0x04: the mesh's flags */
    u32 format;         /* 0x08 */
    s32 drawFlags;      /* 0x0C */
    s32 copySize;       /* 0x10 */
    s32 copy;           /* 0x14: memory handle of the mesh's copy */
    s32 size;           /* 0x18: the packets' bytes */
    s32 mem;            /* 0x1C: memory handle */
    u32 base;           /* 0x20: where it was */
    u32 heads;          /* 0x24: offset of the chain headers ({u16 quadwords - 1, ..., u32 start}) */
    s32 unk28;
    u32 starts;         /* 0x2C: offset of the chains' start offsets */
    s32 unk30;
    s32 count;          /* 0x34: materials used, listed at unk60 */
    s32 ntex;           /* 0x38: textures in texList */
    s32 ntris;          /* 0x3C */
    s32 nverts;         /* 0x40 */
    s32 nbatches;       /* 0x44 */
    s32 unk48;          /* 0x48: -1 when the state couldn't be set up */
    u8 *unk4C;          /* 0x4C */
    s32 unk50;
    s32 unk54;
    u8 unk58[8];
    u8 unk60[0x20];     /* 0x60: the materials used (their state slots, gRsMaterials) */
    s32 tex[0x20];      /* 0x80: each one's texture */
    s32 texList[0x20];  /* 0x100: the different textures */
} FlPacketGroup;

extern FlPacketGroup *D_0023BA2C;
extern s32 gModelCount;          /* groups in use */
extern s32 D_0023BA90;          /* drawing flags (gfxstate cmd 2 and others) */
s32 free_packet_group(u32 n);
void Vu1_SelectProgram(FlPacketGroup *g);

/* A VU1 program's description (D_00212760... picked by Vu1_SelectProgram). */
typedef struct {
    u32 unk0;           /* 0x00: sent (as a VIF code) when the program changes */
    u32 unk4;           /* 0x04: the program's end */
    u32 unk8;           /* 0x08: its start */
    u32 unkC;           /* 0x0C */
    u32 (*draw)(FlPacketGroup *g, u32 size, u32 buf); /* 0x10: adds the draw packets after buf */
    s32 matKind;        /* 0x14: index into gModelPktSteps (bytes per matrix) */
    s32 vtxKind;        /* 0x18: index into D_002122E0 ({bytes per vertex, what it has}) */
    s32 primKind;       /* 0x1C: index into D_00212340 ({GS PRIM, GIF REGS, NREG}) */
    u32 batch;          /* 0x20: the most bytes of vertices a batch can take */
    f32 unk24;          /* 0x24: the light scale */
    s32 *mtx;           /* 0x28: {VU address of the matrices, ..., bytes per matrix} */
} VuProg;

extern s32 gModelPktSteps[];
extern s32 D_002122E0[][2];
extern s32 D_00212340[][3];
extern f32 flPS2FrameTexScaleY;          /* frame height / next power of two */
extern f32 flPS2FrameTexScaleX;          /* frame width / next power of two */
extern char D_00223800[];       /* the size mismatch message */
s32 flLogOut(const char *fmt, ...);
u128 *flPS2DmaAddCntTag(u128 *p, s32 qwc, s32 irq, s32 unused);
u128 *flPS2DmaAddNextTag(u128 *p, s32 qwc, u128 *next, s32 irq);
u128 *flPS2DmaAddRetTag(u128 *p, s32 qwc, s32 irq, s32 unused);
u128 *flPS2VIF1CodeAddMscnt(u128 *p);
u32 *flPS2VIF1CodeAddUnpackr(u128 *p, s32 qwc, s32 addr);
void Model_SetupEntry(void *mesh, FlPacketGroup *g, s32 a);
void Model_BuildVifPackets(void *mesh, FlPacketGroup *g);
void Model_CollectTextures(FlPacketGroup *g, s32 a);
void Model_BuildPartPackets(FlPacketGroup *g, s32 count, s32 matKind, u8 *heads, u8 *list);

extern u8 D_00212760[], D_00212790[], D_002127D0[], D_00212800[], D_00212830[], D_00212860[], D_00212890[],
    D_002128C0[], D_002128F0[], D_00212920[], D_00212950[], D_00212980[], D_002129C0[], D_002129F0[], D_00212A20[],
    D_00212A50[], D_00212A90[], D_00212AD0[], D_00212B00[], D_00212B40[], D_00212B70[], D_00212BB0[], D_00212BE0[],
    D_00212C20[], D_00212C50[], D_00212C80[], D_00212CB0[];

s32 flPS2CreateClay(FlPacketGroup *g, void *mesh);
extern u8 gRsMaterials[][0x4C]; /* the material state slots (set by gfxstate commands 0x3A on) */
void Model_BuildPartPacket(u32 chain, u8 *p, u32 matKind, s32 mat);

/* Close the open batch: its UNPACK and header ({kind, size} and the GIF tag for n vertices), then
   an MSCNT. */
#define END_BATCH()                                                                                 \
    {                                                                                               \
        u32 *h_ = flPS2VIF1CodeAddUnpackr((u128 *)unpack, size >> 4, 0);                                      \
        u32 qw_;                                                                                    \
        switch (type) {                                                                             \
        case 0:                                                                                     \
            h_[0] = 1;                                                                              \
            break;                                                                                  \
        case 1:                                                                                     \
            h_[0] = 2;                                                                              \
            break;                                                                                  \
        }                                                                                           \
        qw_ = stride * (n + 2);                                                                     \
        h_[1] = (qw_ >> 4) + 1;                                                                     \
        *(u64 *)&h_[2] = 0;                                                                         \
        *(u64 *)&h_[4] = nreg | ((s64)n | (0x8000 | ((u64)0x4000 << 32)) | prim);                   \
        h_[6] = regs;                                                                               \
        h_[7] = 0;                                                                                  \
        q = (u8 *)flPS2VIF1CodeAddMscnt((u128 *)q);                                                         \
    }

/* Close the chain for material idx at q: the material's first chain ends in a RET; a later one is
   linked from the end of the ones before (their RET made a NEXT). */
#define END_CHAIN(idx)                                                                              \
    {                                                                                               \
        u32 *t_ = (u32 *)first[idx];                                                                \
        if ((u8 *)t_ == chain) {                                                                    \
            flPS2DmaAddRetTag((u128 *)chain, ((u32)(q - chain) >> 4) - 1, 0, 0);                        \
            starts[idx] = chain - base;                                                             \
        } else {                                                                                    \
            do {                                                                                    \
                u32 tag_ = *t_;                                                                     \
                switch (tag_ & 0x70000000) {                                                        \
                case 0x10000000:                                                                    \
                case 0x20000000:                                                                    \
                    t_ = (u32 *)((u8 *)t_ + ((tag_ & 0xFFFF) + 1) * 16);                            \
                    break;                                                                          \
                case 0x60000000:                                                                    \
                    flPS2DmaAddNextTag((u128 *)t_, tag_ & 0xFFFF, (u128 *)chain, 0);                     \
                    t_ = NULL;                                                                      \
                    break;                                                                          \
                }                                                                                   \
            } while (t_ != NULL);                                                                   \
            flPS2DmaAddRetTag((u128 *)chain, ((u32)(q - chain) >> 4) - 1, 0, 0);                        \
        }                                                                                           \
    }

/* A colour channel as the VU program wants it. */
#define CHANNEL(c, raw) ((raw) ? (f32)(u32)(c) : flPS2HalfColorSub((c), 1))

s32 flPS2SetTextureRegister(u32 h, u64 *texa, u64 *tex1, u64 *tex0, u64 *clamp, u64 *mip1, u64 *mip2, u32 flags);
extern u32 flSystemRenderOperation; /* default drawing flags */
extern s32 D_0023BA54; /* the second texture (gfxstate cmd 5) */
u128 *flPS2DmaAddCallTag(u128 *p, s32 qwc, u32 addr, s32 irq);
u32 *flPS2DmaAddEndTag(u32 *tag, s32 qwc, s32 irq, s32 unused);

/* The header for A+D writes: an UNPACK of n + 1 + (qwords) and a GIF tag of n A+D writes. */
#define AD_HEADER(p, n)                                                                             \
    {                                                                                               \
        ((u128 *)(p))[2] = U128_ZERO;                                                               \
        ((u64 *)(p))[6] = (n) | 0x8000 | ((u64)0x10000000 << 32);                                   \
        ((u32 *)(p))[14] = 0xE;                                                                     \
        ((u32 *)(p))[15] = 0;                                                                       \
    }

/* A+D writes with no data (reg ids only). */
#define AD_ZERO(q, reg)                                                                             \
    {                                                                                               \
        ((u64 *)(q))[0] = 0;                                                                        \
        ((u64 *)(q))[1] = (reg);                                                                    \
    }

/* A material's colours as the VU programs want them (the alpha scaled to 0-128). */
#define COLOURS(q, v)                                                                               \
    {                                                                                               \
        ((f32 *)(q))[0] = ((f32 *)(v))[0];                                                          \
        ((f32 *)(q))[1] = ((f32 *)(v))[1];                                                          \
        ((f32 *)(q))[2] = ((f32 *)(v))[2];                                                          \
        ((f32 *)(q))[3] = 128.0f * ((f32 *)(v))[3];                                                 \
    }

#define COLOURS4(q, v)                                                                              \
    {                                                                                               \
        ((f32 *)(q))[0] = ((f32 *)(v))[0];                                                          \
        ((f32 *)(q))[1] = ((f32 *)(v))[1];                                                          \
        ((f32 *)(q))[2] = ((f32 *)(v))[2];                                                          \
        ((f32 *)(q))[3] = ((f32 *)(v))[3];                                                          \
    }

extern s32 D_002821A4[]; /* drawing is off */
extern u32 D_002821A0[]; /* the VU1 program's ... (in doublewords) */
extern s32 D_0028219C[]; /* the program last sent */
void flPS2GetMLCLAY(FlPacketGroup *g, void *mesh);

#define TEX_REGS(p) (u64 *)((p) + 0x40), (u64 *)((p) + 0x50), (u64 *)((p) + 0x60), (u64 *)((p) + 0x70), \
                    (u64 *)((p) + 0x80), (u64 *)((p) + 0x90)

s32 ensure_palette_list_resident(s32 n, s32 *handles);
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);
void copy_quadwords_forward_nonzero_count(u128 *src, u128 *dst, s32 n);
s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
s32 draw_packet_group(u32 n, s32 unused);
void flmatInvert(f32 *out, const f32 *m);
extern f32 flPS2ATTENUATION1[3];
extern f32 D_0027664C[];
extern f32 D_00276650[];
extern f32 D_002766CC[4], D_002766EC[4], D_00276734[4], D_00276754[4];
f32 sqrtf(f32 x);
extern f32 D_00276664[4]; /* the ambient colour */
extern f32 D_00276684[3]; /* the light colour */
extern f32 D_002772A0[4];
extern f32 D_002772B0[4];
extern f32 D_0023BA84; /* the far plane */
extern f32 D_0023BA88; /* the near plane */
extern Mat44 flPS2VIEWPORT;
extern Mat44 flPS2CLIPPROJ;
extern Mat44 D_002771A0;
extern f32 D_002766A0[3]; /* the light's direction */

typedef struct {
    f32 w[4];
} F32x4;

extern f32 D_00276694[3]; /* the three lights: the first's direction */
extern f32 D_002766FC[3]; /* (the directional programs' second and third) */
extern f32 D_00276764[3];
extern f32 D_00276708[3];
extern f32 D_00276770[3];

/* A copy of a decoded motion (tmp->data, data->size bytes) in movable memory; its handle. */
typedef struct {
    u8 unk0[0x18];
    u32 size; /* 0x18 */
} MotionData;

typedef struct {
    u8 unk0[0x14];
    MotionData *data; /* 0x14 */
} MotionTmp;

s32 Mem_Alloc(u32 size, s32 unused);
void rebuild_node_matrices_scale_comp(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz);
void flmatMakeScale(f32 x, f32 y, f32 z, f32 *m);
void flmatInit(f32 *m);
void flmatMul33_2(f32 *a, const f32 *b);
void flmatMul2(f32 *a, const f32 *b);
void Mtx_Mul(f32 *out, const f32 *a, const f32 *b);
void copy_positive_count_of_aligned_64byte_blocks(u128 *src, u128 *dst, s32 n); /* copies n matrices (assembly) */
s32 build_skeleton_bones(FlBone **bones, s32 skel, s32 a, s32 mode);
s32 build_bone_run(FlBone *bones, s32 skel, s32 a, s32 mode);
extern f32 flPS2INITMATRIX[4][4];

/* A skeleton as built by plCreateInitMotionSetFromAHI (chunk.c). */
typedef struct {
    s16 id;
    u16 unk2;
    s16 unk4;
    s16 child; /* 0x06 */
    s16 next; /* 0x08 */
    s16 unkA;
    u8 unkC[4];
    f32 v[3][4]; /* 0x10 */
} SkelFileBone; /* 0x40 */

typedef struct {
    s16 unk0;
    s16 n; /* 0x02 */
    s32 unk4;
    s32 unk8;
    s32 size; /* 0x0C */
    SkelFileBone bones[1]; /* 0x10 */
} SkelFile;

s32 flInitPostureHierarchySISub(FlBone *b, f32 sx, f32 sy, f32 sz, f32 *parent);
s32 flInitPostureHierarchyMAYASub(FlBone *b, f32 sx, f32 sy, f32 sz, f32 *parent);
s32 flGetHierarchyData2(FlBone *b, u8 *skel, s32 i);
void resolve_node_child_sibling_links(FlBone **bones, FlBone *b, FlBone *parent);
s32 flInitPostureHierarchySI(FlBone *b);
s32 flInitPostureHierarchyMAYA(FlBone *b);
void flGetHierarchy3_sub(FlBone *bones, FlBone *b, FlBone *parent);
void flmatRotXYZ33(f32 rx, f32 ry, f32 rz, f32 *m);
s32 flGetMatrixSI(f32 *m, f32 *v, f32 sx, f32 sy, f32 sz);
s32 flGetMatrixWithoutScale(f32 *m, f32 *v);
s32 flGetMatrixMAYA(f32 *m, f32 *v, f32 sx, f32 sy, f32 sz);

/* A bone's track in a motion: its channels (which of the bone's 10 values each animates). */
typedef struct {
    u16 flags; /* 0x0: kind in the top nibble (0x1000 plain, 0x2000 fixed point) */
    s16 nchannels; /* 0x2 */
    s32 channels; /* 0x4: offset in the motion */
} MotionTrack;

typedef struct {
    u8 unk0;
    u8 value; /* 0x1: which of the bone's values */
    u8 unk2[6];
} MotionChannel; /* 0x8 */

extern u8 *D_0023BA14; /* the current motion */
extern f32 D_00239D34; /* 2 pi / 16384: angle units to radians */
f32 flFCVGetValue2(f32 frame, MotionChannel *c, u16 *state);

/* Takes size bytes (rounded up to the heap's alignment) from the bottom of a linear heap, or from its top when
   fromTop is set; returns 0 when it is full. */
u32 fmsAllocMemory(LinearHeap *heap, u32 size, s32 fromTop) {
    u32 p;

    size = ALIGN_UP(size, heap->align);
    p = heap->lo;
    if (heap->hi < p + size) {
        return 0;
    }
    if (fromTop) {
        heap->hi -= size;
        return heap->hi;
    }
    heap->lo = p + size;
    return p;
}

/* Fills size bytes at p with value. */
void Mem_Fill(void *p, u8 value, s32 size) {
    u8 *dst = p;
    s32 i;

    for (i = 0; i < size; i++) {
        *dst++ = value;
    }
}

#ifdef NON_MATCHING /* compiles to 9 words: the loop gets two nops and an unfilled branch delay slot; the original is 6 words with count decremented first and the delay slot holding the pointer step */
/* Zeroes count words starting at dst; count must be at least 1. */
void zero_positive_count_of_words_forward(u32 *dst, u32 count) {
    do {
        count--;
        *dst = 0;
        dst++;
    } while (count != 0);
}
#endif

/* Copies count words from src to dst; count must be at least 1. */
void copy_positive_count_of_words_forward(u32 *src, u32 *dst, u32 count);
#ifdef NON_MATCHING   /* compiles to 9 words: the loop gets two nops and an unfilled branch delay slot; the original is 8 words with the pointer step in the delay slot */
void copy_positive_count_of_words_forward(u32 *src, u32 *dst, u32 count) {
    do {
        *dst++ = *src++;
    } while (--count != 0);
}
#endif

#ifdef NON_MATCHING /* compiles to 9 words: the count decrement moves after the load and the branch delay slot is left empty (a nop); the original is 8 words with the decrement first and the pointer step in the delay slot */
/* Copies n 16-byte units from src to dst; n must be at least 1. */
void copy_quadwords_forward_nonzero_count(u128 *src, u128 *dst, s32 n) {
    do {
        n--;
        *dst++ = *src++;
    } while (n != 0);
}
#endif

/* Copies count blocks of two 16-byte units from src to dst; count must be at least 1. */
void copy_positive_count_of_two_quadword_blocks_forward(u128 *src, u128 *dst, s32 count);
#ifdef NON_MATCHING /* 6 of 10 words differ: same loads, stores and steps, but the original loads both units first, stores them, then decrements the count */
void copy_positive_count_of_two_quadword_blocks_forward(u128 *src, u128 *dst, s32 count) {
    do {
        u128 a = src[0];
        u128 b = src[1];
        dst[0] = a;
        dst[1] = b;
        count--;
        src += 2;
        dst += 2;
    } while (count != 0);
}
#endif

// src: MH1 0x0016F770
/* Allocates from the bottom of the engine's linear heap. */
u32 flAllocMemory(u32 size) {
    return fmsAllocMemory(&flFMS, size, 0);
}

// src: MH1 0x0016F7C0
/* Allocates from the top of the engine's linear heap. */
u32 flAllocMemoryS(u32 size) {
    return fmsAllocMemory(&flFMS, size, 1);
}

/* Heap save/restore: remember the bottom pointer in a slot and go back to it later. */
// src: MH1 0x0016AC90
/* Records a heap's current position (the bottom or the top, by slot) in a mark. */
s32 fmsGetFrame(LinearHeap *heap, s32 slot, u32 *mark) {
    mark[0] = (&heap->lo)[slot];
    mark[1] = slot;
    return 1;
}

// src: MH1 0x0016ACB0
/* Puts a heap's position back to a mark, freeing everything allocated since. */
void fmsReleaseFrame(LinearHeap *heap, u32 *mark) {
    (&heap->lo)[mark[1]] = mark[0];
}

// src: MH1 0x0016F790
/* Marks the engine heap's bottom position. */
s32 flGetFrame(u32 *mark) {
    return fmsGetFrame(&flFMS, 0, mark);
}

// src: MH1-SYM 0x0016F7B0
/* Frees everything allocated from the engine heap since the mark. */
void flReleaseFrame(u32 *mark) {
    fmsReleaseFrame(&flFMS, mark);
}

/* Block memory with a retry: when it's full, wait for the GPU to let go of everything, compact, try again. */
s32 Mem_Alloc(u32 size, s32 unused) {
    s32 handle = mflRegisterS(size);
    if (handle == 0) {
        flCompact();
        handle = mflRegister(size);
    }
    return handle;
}

// src: MH1-SYM 0x0016F850
/* Releases a block of movable system memory by handle. */
s32 flPS2ReleaseSystemMemory(s32 handle) {
    return mflRelease(handle);
}

// src: MH1-SYM 0x0016F860
/* Returns the address of a movable system memory block. */
u32 flPS2GetSystemBuffAdrs(s32 handle) {
    return mflRetrieve(handle);
}

// src: MH1-SYM 0x0016F870
/* Waits for the graphics DMA to finish, compacts the movable memory blocks, then fixes the render resources' DMA
   references. */
void flCompact(void) {
    flPS2DmaTerminate();
    mflCompact();
    refresh_render_resource_dma();
}

/* Copies count 16-byte blocks (count at least 1) from src to dst, one block per pass. */
void copy_positive_count_of_16_byte_blocks_using_four_word_loads(u32 *src, u32 *dst, s32 count);
#ifdef NON_MATCHING   /* not matching: 8 of 14 words differ; the compiler moves the count decrement up and loads the 4 words in a different order and registers */
void copy_positive_count_of_16_byte_blocks_using_four_word_loads(u32 *src, u32 *dst, s32 count) {
    u32 d, c, b, a;
    do {
        a = src[0];
        b = src[1];
        c = src[2];
        d = src[3];
        dst[0] = a;
        dst[1] = b;
        dst[2] = c;
        dst[3] = d;
        src += 4;
        dst += 4;
    } while (--count != 0);
}
#endif

/* Copies count 32-byte blocks (count at least 1) from src to dst, one block per pass. */
void copy_positive_count_of_32_byte_blocks_using_eight_word_loads(u32 *src, u32 *dst, s32 count);
#ifdef NON_MATCHING   /* not matching: 12 of 22 words differ; the first word is loaded after the count decrement into another register, so the stores shift by one */
void copy_positive_count_of_32_byte_blocks_using_eight_word_loads(u32 *src, u32 *dst, s32 count) {
    u32 h, g, f, e, d, c, b, a;
    do {
        a = src[0];
        b = src[1];
        c = src[2];
        d = src[3];
        e = src[4];
        f = src[5];
        g = src[6];
        h = src[7];
        dst[0] = a;
        dst[1] = b;
        dst[2] = c;
        dst[3] = d;
        dst[4] = e;
        dst[5] = f;
        dst[6] = g;
        dst[7] = h;
        src += 8;
        dst += 8;
    } while (--count != 0);
}
#endif

/* Moves a group's chains after its memory moved: each NEXT tag's address follows the new base. */
#ifdef NON_MATCHING   /* not matching: register use or instruction order differ; same calls, offsets and constants */
void repatch_resource_dma_chain(FlPacketGroup *g) {
    u32 old = g->base;
    u32 i;
    u32 *start;
    u32 base = flPS2GetSystemBuffAdrs(g->mem);
    u32 t;
    u32 chain;
    u8 *head;
    u32 *tag;

    g->base = base;
    start = (u32 *)(base + g->starts);
    head = (u8 *)(base + g->heads);
    for (i = 0; i < g->count; i++) {
        chain = base + *start;
        ((u32 *)head)[1] = chain;
        tag = (u32 *)chain;
        head += (*(u16 *)head + 1) * 16;
        do {
            t = *tag;
            switch (t & 0x70000000) {
            case 0x10000000:            /* cnt */
                tag = (u32 *)((u8 *)tag + ((t & 0xFFFF) + 1) * 16);
                break;
            case 0x20000000:            /* next */
                t = tag[1] - old;
                t += base;
                tag[1] = t;
                tag = (u32 *)t;
                break;
            case 0x60000000:            /* ret */
                chain = 0;
                break;
            }
        } while (chain != 0);
        start++;
    }
}
#endif

/* Relocates every packet group that has memory. */
/* Relocates every packet group that has memory. */
void refresh_render_resource_dma(void) {
    s32 i;

    for (i = 0; i < 0x280; i++) {
        FlPacketGroup *g = &D_0023BA2C[i];

        if (g->used != 0 && g->mem != 0) {
            repatch_resource_dma_chain(g);
        }
    }
}

#define PICK(n, d)              \
    {                           \
        g->unk48 = (n);         \
        g->unk4C = (d);         \
        return;                 \
    }

/* The VU1 program for the group: by its drawing flags (the low 24 bits; none above) and its mesh
   (flags | format: 0x21035/0x121035 plain, 0x221135/0x321135 with bone weights). unk48 stays -1
   when there's none. */
#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original */
void Vu1_SelectProgram(FlPacketGroup *g) {
    u32 flags;
    u32 fmt;

    g->unk48 = -1;
    g->unk4C = NULL;
    flags = g->drawFlags;
    fmt = g->used | g->format;
    if (flags & 0xFF000000) {
        return;
    }
    switch (flags & 0xFFFFFF) {
    case 0x20080:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0, D_00212760);
        }
        return;
    case 0x8802:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(1, D_00212790);
        }
        if (fmt == 0x221135 || fmt == 0x321135) {
            PICK(2, D_002127D0);
        }
        return;
    case 0x2:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(3, D_00212800);
        }
        if (fmt == 0x121025 || fmt == 0x21025) {
            PICK(4, D_00212830);
        }
        return;
    case 0x20000:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(5, D_00212860);
        }
        if (fmt == 0x121025 || fmt == 0x21025) {
            PICK(6, D_00212890);
        }
        return;
    case 0x4202:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(7, D_002128C0);
        }
        return;
    case 0x4002:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(8, D_002128F0);
        }
        return;
    case 0x4000:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(9, D_00212920);
        }
        return;
    case 0x24000:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0xA, D_00212950);
        }
        return;
    case 0xC202:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0xB, D_00212980);
        }
        if (fmt == 0x221135 || fmt == 0x321135) {
            PICK(0xC, D_002129C0);
        }
        return;
    case 0x2C000:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0xD, D_002129F0);
        }
        return;
    case 0x2C080:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0xE, D_00212A20);
        }
        return;
    case 0x8882:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0xF, D_00212A50);
        }
        if (fmt == 0x221135 || fmt == 0x321135) {
            PICK(0x10, D_00212A90);
        }
        return;
    case 0xC802:
        if (fmt == 0x221135 || fmt == 0x321135) {
            PICK(0x11, D_00212AD0);
        }
        return;
    case 0x2C822:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0x12, D_00212B00);
        }
        if (fmt == 0x221135 || fmt == 0x321135) {
            PICK(0x13, D_00212B40);
        }
        return;
    case 0x2C802:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0x14, D_00212B70);
        }
        if (fmt == 0x221135 || fmt == 0x321135) {
            PICK(0x15, D_00212BB0);
        }
        return;
    case 0x28802:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0x16, D_00212BE0);
        }
        if (fmt == 0x221135 || fmt == 0x321135) {
            PICK(0x17, D_00212C20);
        }
        return;
    case 0x2C380:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0x18, D_00212C50);
        }
        return;
    case 0x24380:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0x19, D_00212C80);
        }
        return;
    case 0x24080:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0x1A, D_00212CB0);
        }
        return;
    }
}
#endif
#undef PICK

/* The mesh's primitives batched for the group's VU1 program: the counts, the materials used and the
   packet memory (its size and layout) for them. */
#ifdef NON_MATCHING /* not matching: register use or instruction order differ; same calls, offsets and constants */
void Model_SetupEntry(void *mesh, FlPacketGroup *g, s32 unused) {
    s8 used[0x20];
    VuProg *vp = (VuProg *)g->unk4C;
    u16 *p;
    s32 count;
    s32 lastIdx;
    s32 idx;
    s32 lastType;
    s32 type;
    s32 cur;
    s32 n;
    s32 total;
    s32 chunk;
    u32 limit;
    u32 flags;
    u16 len;
    s32 vsize;
    s32 i;

    total = 0;
    chunk = 0;
    Mem_Fill(used, 0, sizeof(used));
    p = ((u16 **)mesh)[2];
    count = ((s32 *)mesh)[1];
    lastIdx = -1;
    idx = 0;
    lastType = -1;
    type = 0;
    cur = 0;
    n = 0;
    g->nverts = 0;
    g->ntris = 0;
    g->nbatches = 0;
    limit = vp->batch + 0x20;
    for (i = 0; i < count; i++) {
        len = *p & 0x3FFF;
        g->nverts += len;
        g->ntris += len - 2;
        flags = ((u32 *)mesh)[0];
        p++;
        if (flags & 0x100000) {
            idx = *p++;
        }
        if (flags & 0x200000) {
            type = *p++;
        }
        if (flags & 0x1000) {
            p += len;
        }
        if (lastIdx != idx) {
            if (n != 0) {
                chunk += cur;
                n = 0;
                total += chunk;
            }
            lastIdx = idx;
            used[idx] = 1;
            lastType = type;
            g->nbatches++;
            chunk = 0x30;
            cur = 0x20;
        } else if (lastType != type) {
            if (n != 0) {
                chunk += cur;
                n = 0;
                if (chunk + limit >= 0x100000) {
                    total += chunk;
                    chunk = 0x10;
                }
            }
            lastType = type;
            chunk += 0x20;
            cur = 0x20;
        }
        if (len > 0) {
            vsize = D_002122E0[vp->vtxKind][0];
            do {
                if ((u32)(cur + vsize) >= vp->batch) {
                    chunk += cur;
                    if (chunk + limit >= 0x100000) {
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
    g->size = total;
    g->count = 0;
    for (i = 0; i < 0x20; i++) {
        if (used[i]) {
            g->unk60[g->count++] = i;
        }
    }
    g->unk30 = (g->count * 4 + 0xF) & ~0xF;
    g->unk28 = (gModelPktSteps[vp->matKind] * g->count + 0xF) & ~0xF;
    g->unk28 += 0x20;
    g->starts = (g->size + 0xF) & ~0xF;
    g->heads = g->starts + ((g->unk30 + 0xF) & ~0xF);
    g->mem = Mem_Alloc(((total + 0xF) & ~0xF) + ((g->unk30 + 0xF) & ~0xF) + ((g->unk28 + 0xF) & ~0xF), 3);
    g->base = flPS2GetSystemBuffAdrs(g->mem);
}
#endif

/* A colour byte for the VU programs: unit 0: PS2 scale (0x80 is full; 0xFF gives 128.0), else
   0-1. */
// src: MH1 0x0016C690
/* Converts one colour component to the range a lit program wants: a half-intensity value in units of 1 (0xFF gives
   128), or a fraction of 255 clamped to 0..1. */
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

/* Build the group's packets: per material, a DMA chain of batches (UNPACK of a header and up to
   vp->batch bytes of vertices, then MSCNT), each vertex as the VU program wants it (position with
   the ADC bit on a strip's first two, normal with an alternating sign, colour, UV, matrices and
   weights). */
#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original */
void Model_BuildVifPackets(void *mesh, FlPacketGroup *g) {
    s32 bone[4];
    s32 weight[4];
    u8 *first[0x20];
    VuProg *vp = (VuProg *)g->unk4C;
    u32 has = D_002122E0[vp->vtxKind][1];
    u32 *mo = (u32 *)mesh;
    u8 *base;
    u32 *starts;
    u8 *q;
    u8 *chain = NULL;
    u8 *unpack = NULL;
    u8 *v0 = NULL;
    u8 *v1 = NULL;
    u8 *v2 = NULL;
    u16 *p;
    u32 primBits;
    u64 prim;
    u64 nreg;
    u32 regs;
    s32 stride;
    u32 limit;
    s32 lastIdx;
    s32 idx;
    s32 type;
    s32 newType;
    s32 n;
    u32 size;
    s32 vsize;
    s32 sign;
    s32 count;
    s32 i;
    s32 k;
    s32 b;
    u32 len;
    u32 c;

    for (i = 0; i < 4; i++) {
        bone[i] = 0;
        weight[i] = 0;
    }
    for (i = 0x1F; i >= 0; i--) {
        first[i] = NULL;
    }
    primBits = D_00212340[vp->primKind][0];
    regs = D_00212340[vp->primKind][1];
    nreg = D_00212340[vp->primKind][2];
    if ((g->drawFlags & 0x18000) == 0x8000) {
        primBits |= 0x20;
    }
    base = (u8 *)flPS2GetSystemBuffAdrs(g->mem);
    q = base;
    prim = (u64)primBits << 47;
    n = 0;
    p = ((u16 **)mesh)[2];
    lastIdx = -1;
    count = mo[1];
    idx = 0;
    newType = 0;
    type = -1;
    stride = nreg * 16;
    limit = vp->batch + 0x20;
    starts = (u32 *)(base + g->starts);
    nreg <<= 60;
    size = 0;
    for (i = 0; i < count; i++) {
        len = *p++;
        sign = 0;
        if (mo[0] & 0x100000) {
            idx = *p++;
        }
        if (mo[0] & 0x200000) {
            newType = *p++;
        }
        if (lastIdx != idx) {
            if (n != 0) {
                END_BATCH();
                END_CHAIN(lastIdx);
                n = 0;
            }
            lastIdx = idx;
            type = newType;
            chain = q;
            if (first[idx] == NULL) {
                first[idx] = q;
            }
            unpack = q + 0x10;
            size = 0x20;
            q += 0x40;
        } else if (type != newType) {
            if (n != 0) {
                END_BATCH();
                n = 0;
                if (limit + (u32)(q - chain) >= 0x100000) {
                    flPS2DmaAddCntTag((u128 *)chain, ((u32)(q - chain) >> 4) - 1, 0, 0);
                    chain = q;
                    q += 0x10;
                    n = 0;
                }
            }
            unpack = q;
            q += 0x30;
            type = newType;
            size = 0x20;
        }
        len &= 0x3FFF;
        for (k = 0; (u32)k < len; k++) {
            vsize = D_002122E0[vp->vtxKind][0];
            if (size + vsize >= vp->batch) {
                END_BATCH();
                unpack = q;
                if (limit + (u32)(q - chain) >= 0x100000) {
                    flPS2DmaAddCntTag((u128 *)chain, ((u32)(q - chain) >> 4) - 1, 0, 0);
                    chain = q;
                    q += 0x10;
                    unpack = q;
                }
                size = 0x20;
                q += 0x30;
                n = 0;
            }
            size += vsize;
            n++;
            switch (mo[3]) {
            case 0x25:
                if (mo[0] & 0x1000) {
                    v0 = (u8 *)mo[4] + *p++ * 0x1C;
                } else {
                    v0 += 0x1C;
                }
                if (has & 1) {
                    ((f32 *)q)[0] = ((f32 *)v0)[0];
                    ((f32 *)q)[1] = ((f32 *)v0)[1];
                    ((f32 *)q)[2] = ((f32 *)v0)[2];
                    ((u32 *)q)[3] = k < 2 ? 0x8000 : 0;
                    q += 0x10;
                }
                if (has & 2) {
                    ((f32 *)q)[0] = ((f32 *)v0)[3];
                    ((f32 *)q)[1] = ((f32 *)v0)[4];
                    ((f32 *)q)[2] = ((f32 *)v0)[5];
                    ((u32 *)q)[3] = sign == 0 ? 0x3F800000 : 0xBF800000;
                    q += 0x10;
                }
                if (has & 4) {
                    c = ((u32 *)v0)[6];
                    ((f32 *)q)[0] = CHANNEL((c >> 16) & 0xFF, !(g->drawFlags & 0xF00));
                    ((f32 *)q)[1] = CHANNEL((c >> 8) & 0xFF, !(g->drawFlags & 0xF00));
                    ((f32 *)q)[2] = CHANNEL(c & 0xFF, !(g->drawFlags & 0xF00));
                    ((f32 *)q)[3] = flPS2HalfColorSub((c >> 24) & 0xFF, 0);
                    q += 0x10;
                }
                break;
            case 0x35:
                if (mo[0] & 0x1000) {
                    v1 = (u8 *)mo[4] + *p++ * 0x24;
                } else {
                    v1 += 0x24;
                }
                if (has & 1) {
                    ((f32 *)q)[0] = ((f32 *)v1)[0];
                    ((f32 *)q)[1] = ((f32 *)v1)[1];
                    ((f32 *)q)[2] = ((f32 *)v1)[2];
                    ((u32 *)q)[3] = k < 2 ? 0x8000 : 0;
                    q += 0x10;
                }
                if (has & 2) {
                    ((f32 *)q)[0] = ((f32 *)v1)[3];
                    ((f32 *)q)[1] = ((f32 *)v1)[4];
                    ((f32 *)q)[2] = ((f32 *)v1)[5];
                    ((u32 *)q)[3] = sign == 0 ? 0x3F800000 : 0xBF800000;
                    q += 0x10;
                }
                if (has & 4) {
                    c = ((u32 *)v1)[6];
                    ((f32 *)q)[0] = flPS2HalfColorSub((c >> 16) & 0xFF, (g->drawFlags & 0xF00) != 0);
                    ((f32 *)q)[1] = flPS2HalfColorSub((c >> 8) & 0xFF, (g->drawFlags & 0xF00) != 0);
                    ((f32 *)q)[2] = flPS2HalfColorSub(c & 0xFF, (g->drawFlags & 0xF00) != 0);
                    ((f32 *)q)[3] = flPS2HalfColorSub((c >> 24) & 0xFF, 0);
                    q += 0x10;
                }
                if (has & 8) {
                    ((f32 *)q)[0] = ((f32 *)v1)[7];
                    ((f32 *)q)[1] = ((f32 *)v1)[8];
                    ((u32 *)q)[2] = 0x3F800000;
                    ((u32 *)q)[3] = 0;
                    if (g->layout & 0x20) {
                        ((f32 *)q)[0] *= flPS2FrameTexScaleX;
                        ((f32 *)q)[1] *= flPS2FrameTexScaleY;
                    }
                    q += 0x10;
                }
                break;
            case 0x135:
                if (mo[0] & 0x1000) {
                    v2 = (u8 *)mo[4] + *p++ * 0x2C;
                } else {
                    v2 += 0x2C;
                }
                if (has & 1) {
                    ((f32 *)q)[0] = ((f32 *)v2)[0];
                    ((f32 *)q)[1] = ((f32 *)v2)[1];
                    ((f32 *)q)[2] = ((f32 *)v2)[2];
                    ((u32 *)q)[3] = k < 2 ? 0x8000 : 0;
                    q += 0x10;
                }
                if (has & 2) {
                    ((f32 *)q)[0] = ((f32 *)v2)[3];
                    ((f32 *)q)[1] = ((f32 *)v2)[4];
                    ((f32 *)q)[2] = ((f32 *)v2)[5];
                    ((u32 *)q)[3] = sign == 0 ? 0x3F800000 : 0xBF800000;
                    q += 0x10;
                }
                if (has & 4) {
                    c = ((u32 *)v2)[6];
                    ((f32 *)q)[0] = flPS2HalfColorSub((c >> 16) & 0xFF, (g->drawFlags & 0xF00) != 0);
                    ((f32 *)q)[1] = flPS2HalfColorSub((c >> 8) & 0xFF, (g->drawFlags & 0xF00) != 0);
                    ((f32 *)q)[2] = flPS2HalfColorSub(c & 0xFF, (g->drawFlags & 0xF00) != 0);
                    ((f32 *)q)[3] = flPS2HalfColorSub((c >> 24) & 0xFF, 0);
                    q += 0x10;
                }
                if (has & 8) {
                    ((f32 *)q)[0] = ((f32 *)v2)[7];
                    ((f32 *)q)[1] = ((f32 *)v2)[8];
                    ((u32 *)q)[2] = 0x3F800000;
                    ((u32 *)q)[3] = 0;
                    if (g->layout & 0x20) {
                        ((f32 *)q)[0] *= flPS2FrameTexScaleX;
                        ((f32 *)q)[1] *= flPS2FrameTexScaleY;
                    }
                    q += 0x10;
                }
                if ((has & 0x10) && (has & 0x20)) {
                    u32 *mq = (u32 *)q;
                    f32 *wq = (f32 *)(q + 0x10);

                    c = ((u32 *)v2)[9];
                    bone[0] = (c >> 24) & 0xFF;
                    bone[1] = (c >> 16) & 0xFF;
                    bone[2] = (c >> 8) & 0xFF;
                    bone[3] = c & 0xFF;
                    c = ((u32 *)v2)[10];
                    weight[0] = (c >> 24) & 0xFF;
                    weight[1] = (c >> 16) & 0xFF;
                    weight[2] = (c >> 8) & 0xFF;
                    weight[3] = c & 0xFF;
                    *(u128 *)q = U128_ZERO;
                    *(u128 *)(q + 0x10) = U128_ZERO;
                    q += 0x20;
                    switch (type) {
                    case 0:
                        mq[0] = vp->mtx[0] + bone[0] * 4;
                        g->unk54 |= 1 << bone[0];
                        mq[1] = vp->mtx[0] + vp->mtx[1] * 4 + bone[0] * vp->mtx[2];
                        ((u32 *)wq)[0] = 0x42C80000; /* 100.0f */
                        break;
                    case 1:
                        for (b = 0; b < 4; b++) {
                            mq[b] = vp->mtx[0] + bone[b] * 4;
                            g->unk54 |= 1 << bone[b];
                            wq[b] = weight[b] / 255.0f;
                        }
                        break;
                    }
                }
                break;
            }
            sign ^= 1;
        }
    }
    if (n != 0) {
        END_BATCH();
    }
    END_CHAIN(lastIdx);
    if (g->size != q - base) {
        flLogOut(D_00223800, base, q, g->size);
    }
}
#endif

/* A+D writes of a texture's registers (TEXA, TEX1_1, TEX0_1, CLAMP_1, MIPTBP1_1, MIPTBP2_1);
   texture 0 writes zeros. */
// src: MH1 0x0016D0A0
/* Fills one material's texture register entries for a texture (or zeros for none), each paired with its GS
   register number. */
void flPS2SetMaterialData_sub(s32 tex, u64 *texa, u64 *tex1, u64 *tex0, u64 *clamp, u64 *mip1, u64 *mip2) {
    if (tex != 0) {
        flPS2SetTextureRegister(tex, texa, tex1, tex0, clamp, mip1, mip2, flSystemRenderOperation);
        texa[1] = 0x3B;
        tex1[1] = 0x14;
        tex0[1] = 6;
        clamp[1] = 8;
        mip1[1] = 0x34;
        mip2[1] = 0x36;
    } else {
        texa[0] = 0;
        texa[1] = 0x3B;
        tex1[0] = 0;
        tex1[1] = 0x14;
        tex0[0] = 0;
        tex0[1] = 6;
        clamp[0] = 0;
        clamp[1] = 8;
        mip1[0] = 0;
        mip1[1] = 0x34;
        mip2[0] = 0;
        mip2[1] = 0x36;
    }
}

/* The same for two textures, the second to context 2's registers (TEX1_2, TEX0_2, CLAMP_2,
   MIPTBP1_2, MIPTBP2_2). */
// src: MH1 0x0016D190
/* The same for a material with two textures, the second using the next set of registers. */
void flPS2SetMaterialData_sub_mult(s32 tex, u64 *texa, u64 *tex1, u64 *tex0, u64 *clamp, u64 *mip1, u64 *mip2, s32 tex2,
                                   u64 *tex1b, u64 *tex0b, u64 *clampb, u64 *mip1b, u64 *mip2b) {
    if (tex != 0) {
        flPS2SetTextureRegister(tex, texa, tex1, tex0, clamp, mip1, mip2, flSystemRenderOperation);
        texa[1] = 0x3B;
        tex1[1] = 0x14;
        tex0[1] = 6;
        clamp[1] = 8;
        mip1[1] = 0x34;
        mip2[1] = 0x36;
    } else {
        texa[0] = 0;
        texa[1] = 0x3B;
        tex1[0] = 0;
        tex1[1] = 0x14;
        tex0[0] = 0;
        tex0[1] = 6;
        clamp[0] = 0;
        clamp[1] = 8;
        mip1[0] = 0;
        mip1[1] = 0x34;
        mip2[0] = 0;
        mip2[1] = 0x36;
    }
    if (tex2 != 0) {
        flPS2SetTextureRegister(tex2, texa, tex1b, tex0b, clampb, mip1b, mip2b, flSystemRenderOperation);
        texa[1] = 0x3B;
        tex1b[1] = 0x15;
        tex0b[1] = 7;
        clampb[1] = 9;
        mip1b[1] = 0x34;
        mip2b[1] = 0x36;
    } else {
        texa[0] = 0;
        texa[1] = 0x3B;
        tex1b[0] = 0;
        tex1b[1] = 0x15;
        tex0b[0] = 0;
        tex0b[1] = 7;
        clampb[0] = 0;
        clampb[1] = 9;
        mip1b[0] = 0;
        mip1b[1] = 0x35;
        mip2b[0] = 0;
        mip2b[1] = 0x37;
    }
}

/* A material's part of the group's packet: a DMA call of its chain (chain) after the material's
   registers and colours for the VU program (by matKind), ending in an MSCNT. */
#ifdef NON_MATCHING /* not matching: register use or instruction order differ; same calls, offsets and constants */
void Model_BuildPartPacket(u32 chain, u8 *p, u32 matKind, s32 mat) {
    u8 *m = gRsMaterials[mat];
    s32 power;
    s32 shift;
    s32 exact;

    switch (matKind) {
    case 0:
        flPS2DmaAddCallTag((u128 *)p, 0xC, chain, 0);
        flPS2VIF1CodeAddUnpackr((u128 *)(p + 0x10), 0xA, 0);
        AD_HEADER(p, 6);
        flPS2SetMaterialData_sub(*(s32 *)(m + 0x44), (u64 *)(p + 0x40), (u64 *)(p + 0x50), (u64 *)(p + 0x60),
                                 (u64 *)(p + 0x70), (u64 *)(p + 0x80), (u64 *)(p + 0x90));
        COLOURS(p + 0xA0, m + 4);
        COLOURS4(p + 0xB0, m + 0x24);
        flPS2VIF1CodeAddMscnt((u128 *)(p + 0xC0));
        break;
    case 1:
        flPS2DmaAddCallTag((u128 *)p, 0xC, chain, 0);
        flPS2VIF1CodeAddUnpackr((u128 *)(p + 0x10), 0xA, 0);
        AD_HEADER(p, 6);
        AD_ZERO(p + 0x40, 0x3B);
        AD_ZERO(p + 0x50, 0x14);
        AD_ZERO(p + 0x60, 6);
        AD_ZERO(p + 0x70, 8);
        AD_ZERO(p + 0x80, 0x34);
        AD_ZERO(p + 0x90, 0x36);
        COLOURS(p + 0xA0, m + 4);
        COLOURS4(p + 0xB0, m + 0x24);
        flPS2VIF1CodeAddMscnt((u128 *)(p + 0xC0));
        break;
    case 2:
        flPS2DmaAddCallTag((u128 *)p, 0xE, chain, 0);
        flPS2VIF1CodeAddUnpackr((u128 *)(p + 0x10), 0xC, 0);
        AD_HEADER(p, 6);
        flPS2SetMaterialData_sub(*(s32 *)(m + 0x44), (u64 *)(p + 0x40), (u64 *)(p + 0x50), (u64 *)(p + 0x60),
                                 (u64 *)(p + 0x70), (u64 *)(p + 0x80), (u64 *)(p + 0x90));
        COLOURS(p + 0xA0, m + 4);
        COLOURS4(p + 0xB0, m + 0x24);
        COLOURS4(p + 0xC0, m + 0x14);
        power = *(s32 *)(m + 0x48);
        switch (power) {
        default:
            shift = power - 1;
            exact = 0;
            break;
        case 0:
        case 1:
        case 2:
            shift = 1;
            exact = 1;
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
        }
        ((s32 *)p)[0x34] = shift;
        ((s32 *)p)[0x35] = exact;
        ((s32 *)p)[0x36] = 0;
        ((s32 *)p)[0x37] = 0;
        flPS2VIF1CodeAddMscnt((u128 *)(p + 0xE0));
        break;
    case 3:
        flPS2DmaAddCallTag((u128 *)p, 0xA, chain, 0);
        flPS2VIF1CodeAddUnpackr((u128 *)(p + 0x10), 8, 0);
        AD_HEADER(p, 6);
        flPS2SetMaterialData_sub(*(s32 *)(m + 0x44), (u64 *)(p + 0x40), (u64 *)(p + 0x50), (u64 *)(p + 0x60),
                                 (u64 *)(p + 0x70), (u64 *)(p + 0x80), (u64 *)(p + 0x90));
        flPS2VIF1CodeAddMscnt((u128 *)(p + 0xA0));
        break;
    case 4:
        flPS2DmaAddCallTag((u128 *)p, 0xB, chain, 0);
        flPS2VIF1CodeAddUnpackr((u128 *)(p + 0x10), 9, 0);
        AD_HEADER(p, 6);
        AD_ZERO(p + 0x40, 0x3B);
        AD_ZERO(p + 0x50, 0x14);
        AD_ZERO(p + 0x60, 6);
        AD_ZERO(p + 0x70, 8);
        AD_ZERO(p + 0x80, 0x34);
        AD_ZERO(p + 0x90, 0x36);
        ((u128 *)p)[0xA] = U128_ZERO;
        flPS2VIF1CodeAddMscnt((u128 *)(p + 0xB0));
        break;
    case 5:
        flPS2DmaAddCallTag((u128 *)p, 0x10, chain, 0);
        flPS2VIF1CodeAddUnpackr((u128 *)(p + 0x10), 0xE, 0);
        AD_HEADER(p, 0xB);
        flPS2SetMaterialData_sub_mult(*(s32 *)(m + 0x44), (u64 *)(p + 0x40), (u64 *)(p + 0x50), (u64 *)(p + 0x60),
                                      (u64 *)(p + 0x70), (u64 *)(p + 0x80), (u64 *)(p + 0x90), D_0023BA54,
                                      (u64 *)(p + 0xA0), (u64 *)(p + 0xB0), (u64 *)(p + 0xC0), (u64 *)(p + 0xD0),
                                      (u64 *)(p + 0xE0));
        COLOURS(p + 0xF0, m + 4);
        flPS2VIF1CodeAddMscnt((u128 *)(p + 0x100));
        break;
    }
}
#endif

/* match: reading a size through this loads it before the copy's other arguments, as the original does. */
static inline u32 U32Val(u32 v) {
    return v;
}

/* A packet group from a converted mesh (MeshOut, chunk.c) in this layout: its number (1-based),
   0 when it couldn't be built. Unless layout bit 2, a copy of the mesh is kept with it. */
s32 alloc_clay_render_resource(u32 *mesh, u32 layout) {
    u32 i;
    FlPacketGroup *g;
    u8 *p;

    for (i = 0; i < 0x280; i++) {
        if (D_0023BA2C[i].used == 0) {
            break;
        }
    }
    g = &D_0023BA2C[i];
    Mem_Fill(g, 0, sizeof(FlPacketGroup));
    g->used = mesh[0];
    g->format = mesh[3];
    g->layout = layout;
    g->unk50 = 0;
    g->unk54 = 0;
    if (!(layout & 4)) {
        g->copySize = 0x30;
        g->copySize += (mesh[7] + 0xF) & ~0xF;
        g->copySize += (mesh[6] + 0xF) & ~0xF;
        g->copy = Mem_Alloc(g->copySize, 3);
        p = (u8 *)flPS2GetSystemBuffAdrs(g->copy);
        flMemcpy((s8 *)p, (s8 *)mesh, 0x24);
        p += 0x30;
        flMemcpy((s8 *)p, (s8 *)mesh[2], U32Val(mesh[7]));
        p += (mesh[7] + 0xF) & ~0xF;
        flMemcpy((s8 *)p, (s8 *)mesh[4], U32Val(mesh[6]));
    }
    g->drawFlags = D_0023BA90;
    if (flPS2CreateClay(g, mesh) == 0) {
        free_packet_group(i + 1);
        return 0;
    }
    return i + 1;
}

/* Each matrix block's texture registers (count blocks from buf, one texture each from tex). */
// src: MH1 0x0016CEC0
/* Rewrites the texture entries of count materials in a packet buffer, using the packet size of the material kind. */
void flPS2RetouchMaterialTexData(s32 count, u32 matKind, u32 buf, s32 *tex) {
    s32 size = gModelPktSteps[matKind];
    s32 i;

    switch (matKind) {
    case 0:
        for (i = 0; i < count; i++) {
            flPS2SetMaterialData_sub(*tex, TEX_REGS(buf));
            buf += size;
            tex++;
        }
        return;
    case 1:
        break;
    case 2:
        for (i = 0; i < count; i++) {
            flPS2SetMaterialData_sub(*tex, TEX_REGS(buf));
            buf += size;
            tex++;
        }
        break;
    case 3:
        for (i = 0; i < count; i++) {
            flPS2SetMaterialData_sub(*tex, TEX_REGS(buf));
            buf += size;
            tex++;
        }
        break;
    case 4:
        break;
    case 5:
        for (i = 0; i < count; i++) {
            flPS2SetMaterialData_sub_mult(*tex, TEX_REGS(buf), D_0023BA54, (u64 *)(buf + 0xA0), (u64 *)(buf + 0xB0),
                                          (u64 *)(buf + 0xC0), (u64 *)(buf + 0xD0), (u64 *)(buf + 0xE0));
            buf += size;
            tex++;
        }
        break;
    }
}

/* Draws packet group n (1-based): its matrices (rebuilt when the drawing flags changed, copied
   or rebuilt when the group keeps none), its textures, then its VU1 program's packets, queued
   for DMA (the program itself first when it changed). */
#ifdef NON_MATCHING /* 11 words differ: in the last else branch the move of the temp buffer into s1 is not placed in the delay slot of the Model_CollectTextures call; the DMA tag constant 0x50000001 is built in a0 instead of v1, which shifts 3 later instruction slots */
s32 draw_packet_group(u32 n, s32 unused) {
    u8 mesh[0x30];
    FlPacketGroup *g = &D_0023BA2C[n - 1];
    u32 buf;
    u32 base = g->base;
    u32 out;
    u32 end;
    u32 *q;
    VuProg *vp;

    if (D_002821A4[0] != 0) {
        return 1;
    }
    if (!(g->layout & 4)) {
        if (g->drawFlags != D_0023BA90) {
            flPS2DmaTerminate();
            g->drawFlags = D_0023BA90;
            if (g->mem != 0) {
                flPS2ReleaseSystemMemory(g->mem);
            }
            flPS2GetMLCLAY(g, mesh);
            if (flPS2CreateClay(g, mesh) == 0) {
                return 0;
            }
            flCompact();
            buf = g->base + g->heads;
        } else if (g->layout & 2) {
            buf = base + g->heads;
        } else {
            buf = flPS2GetSystemTmpBuff(g->unk28, 0x10);
            Model_BuildPartPackets(g, g->count, ((VuProg *)g->unk4C)->matKind, (u8 *)buf, g->unk60);
            Model_CollectTextures(g, 0);
        }
        if (g->ntex != 0) {
            ensure_palette_list_resident(g->ntex, g->texList);
            flPS2RetouchMaterialTexData(g->count, ((VuProg *)g->unk4C)->matKind, buf, g->tex);
        }
    } else if (g->layout & 2) {
        buf = flPS2GetSystemTmpBuff(g->unk28, 0x10);
        copy_quadwords_forward_nonzero_count((u128 *)(base + g->heads), (u128 *)buf, (u32)g->unk28 >> 4);
        if (g->ntex != 0) {
            ensure_palette_list_resident(g->ntex, g->texList);
            flPS2RetouchMaterialTexData(g->count, ((VuProg *)g->unk4C)->matKind, buf, g->tex);
        }
    } else {
        buf = flPS2GetSystemTmpBuff(g->unk28, 0x10);
        Model_CollectTextures(g, 0);
        if (g->ntex != 0) {
            ensure_palette_list_resident(g->ntex, g->texList);
        }
        Model_BuildPartPackets(g, g->count, ((VuProg *)g->unk4C)->matKind, (u8 *)buf, g->unk60);
    }
    vp = (VuProg *)g->unk4C;
    end = buf + gModelPktSteps[vp->matKind] * g->count;
    D_002821A0[0] = (vp->unkC - vp->unk8) >> 3;
    vp = (VuProg *)g->unk4C;
    out = vp->draw(g, (vp->unk4 - vp->unk8) >> 3, buf);
    if (D_0028219C[0] != g->unk48) {
        D_0028219C[0] = g->unk48;
        q = (u32 *)flPS2GetSystemTmpBuff(0x40, 0x10);
        q[0] = 0x50000001;
        q[1] = ((VuProg *)g->unk4C)->unk0;
        ((u64 *)q)[1] = 0;
        q[8] = 0xF0000001;
        q[9] = 0;
        ((u64 *)q)[5] = 0;
        ((u128 *)q)[3] = U128_ZERO;
        ((u128 *)q)[1] = U128_ZERO;
        DmaQueue_AddChain(0, (u32)q & 0x0FFFFFFF, q + 8, &flPs2VIF1Control);
    }
    DmaQueue_AddChain(0, (out & 0x0FFFFFFF) | 0x50000000, (u32 *)end, &flPs2VIF1Control);
    return 1;
}
#endif

/* clang-format off */
/* ab = a * b, dst = ab * c (4x4): the model-view matrix and model to clip space in one. Static and
   defined before its callers, so they keep values in caller-saved registers across the call (as do the
   other static VU0 helpers below). Was MH2's Vu1_MtxMulChain in vu1_packets.c. */
// src: MH2 0x002F1840
// src: MH1-SYM 0x0017BEA0
static asm void flPS2matMul2(f32 *dst, f32 *ab, f32 *a, f32 *b, f32 *c) {
    .set noreorder
    lqc2 vf4, 0x0(a3)
    lqc2 vf5, 0x10(a3)
    lqc2 vf6, 0x20(a3)
    lqc2 vf7, 0x30(a3)
    lqc2 vf8, 0x0(a2)
    lqc2 vf9, 0x10(a2)
    lqc2 vf10, 0x20(a2)
    lqc2 vf11, 0x30(a2)
    vmulax.xyzw ACC, vf4, vf8x
    vmadday.xyzw ACC, vf5, vf8y
    vmaddaz.xyzw ACC, vf6, vf8z
    vmaddw.xyzw vf8, vf7, vf8w
    vmulax.xyzw ACC, vf4, vf9x
    vmadday.xyzw ACC, vf5, vf9y
    vmaddaz.xyzw ACC, vf6, vf9z
    vmaddw.xyzw vf9, vf7, vf9w
    vmulax.xyzw ACC, vf4, vf10x
    vmadday.xyzw ACC, vf5, vf10y
    vmaddaz.xyzw ACC, vf6, vf10z
    vmaddw.xyzw vf10, vf7, vf10w
    vmulax.xyzw ACC, vf4, vf11x
    vmadday.xyzw ACC, vf5, vf11y
    vmaddaz.xyzw ACC, vf6, vf11z
    vmaddw.xyzw vf11, vf7, vf11w
    sqc2 vf8, 0x0(a1)
    sqc2 vf9, 0x10(a1)
    sqc2 vf10, 0x20(a1)
    sqc2 vf11, 0x30(a1)
    lqc2 vf4, 0x0(t0)
    lqc2 vf5, 0x10(t0)
    lqc2 vf6, 0x20(t0)
    lqc2 vf7, 0x30(t0)
    vmulax.xyzw ACC, vf4, vf8x
    vmadday.xyzw ACC, vf5, vf8y
    vmaddaz.xyzw ACC, vf6, vf8z
    vmaddw.xyzw vf8, vf7, vf8w
    vmulax.xyzw ACC, vf4, vf9x
    vmadday.xyzw ACC, vf5, vf9y
    vmaddaz.xyzw ACC, vf6, vf9z
    vmaddw.xyzw vf9, vf7, vf9w
    vmulax.xyzw ACC, vf4, vf10x
    vmadday.xyzw ACC, vf5, vf10y
    vmaddaz.xyzw ACC, vf6, vf10z
    vmaddw.xyzw vf10, vf7, vf10w
    vmulax.xyzw ACC, vf4, vf11x
    vmadday.xyzw ACC, vf5, vf11y
    vmaddaz.xyzw ACC, vf6, vf11z
    vmaddw.xyzw vf11, vf7, vf11w
    sqc2 vf8, 0x0(a0)
    sqc2 vf9, 0x10(a0)
    sqc2 vf10, 0x20(a0)
    sqc2 vf11, 0x30(a0)
    jr ra
    nop
}
/* clang-format on */

/* out = a * b (4x4, rows). */
static void multiply_matrix4_to_output(f32 *out, const f32 *a, const f32 *b) {
    /* clang-format off */
    asm {
        .set noreorder
        lqc2 vf4, 0x0(b)
        lqc2 vf5, 0x10(b)
        lqc2 vf6, 0x20(b)
        lqc2 vf7, 0x30(b)
        lqc2 vf8, 0x0(a)
        lqc2 vf9, 0x10(a)
        lqc2 vf10, 0x20(a)
        lqc2 vf11, 0x30(a)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf8, vf7, vf8w
        vmulax.xyzw ACC, vf4, vf9x
        vmadday.xyzw ACC, vf5, vf9y
        vmaddaz.xyzw ACC, vf6, vf9z
        vmaddw.xyzw vf9, vf7, vf9w
        vmulax.xyzw ACC, vf4, vf10x
        vmadday.xyzw ACC, vf5, vf10y
        vmaddaz.xyzw ACC, vf6, vf10z
        vmaddw.xyzw vf10, vf7, vf10w
        vmulax.xyzw ACC, vf4, vf11x
        vmadday.xyzw ACC, vf5, vf11y
        vmaddaz.xyzw ACC, vf6, vf11z
        vmaddw.xyzw vf11, vf7, vf11w
        sqc2 vf8, 0x0(out)
        sqc2 vf9, 0x10(out)
        sqc2 vf10, 0x20(out)
        sqc2 vf11, 0x30(out)
    }
    /* clang-format on */
}

/* The point v in m's inverse, as three rows (x, 0, 0, 1), (y, ...), (z, ...); *f its scale. */
// src: MH1-SYM 0x0017C1C0
static void PS2SHADER_ADD_LIGHTVECP1(f32 *out, f32 *f, const f32 *m, const f32 *v) {
    f32 inv[16];
    f32 *p;

    flmatInvert(inv, m);
    p = inv;
    /* clang-format off */
    asm {
        .set noreorder
        lqc2 vf4, 0x0(v)
        lqc2 vf5, 0x0(p)
        lqc2 vf6, 0x10(p)
        lqc2 vf7, 0x20(p)
        lqc2 vf8, 0x30(p)
        vmulax.xyzw ACC, vf5, vf4x
        vmadday.xyzw ACC, vf6, vf4y
        vmaddaz.xyzw ACC, vf7, vf4z
        vmaddw.xyzw vf4, vf8, vf4w
        vmove.xyzw vf5, vf0
        vmove.xyzw vf6, vf0
        vmove.xyzw vf7, vf0
        vaddx.x vf5, vf5, vf4x
        vaddy.x vf6, vf6, vf4y
        vaddz.x vf7, vf7, vf4z
        sqc2 vf5, 0x0(out)
        sqc2 vf6, 0x10(out)
        sqc2 vf7, 0x20(out)
    }
    /* clang-format on */
    *f = flPS2ATTENUATION1[0];
}

/* The ambient colour into a, the light's (times s, at most s; alpha 128) into b. */
static void copy_first_light_clamped(f32 *a, f32 *b, f32 s) {
    a[0] = D_00276664[0];
    a[1] = D_00276664[1];
    a[2] = D_00276664[2];
    a[3] = D_00276664[3];
    b[0] = D_00276684[0] * s;
    b[1] = D_00276684[1] * s;
    b[2] = D_00276684[2] * s;
    b[3] = 128.0f;
    if (!(b[0] <= s)) {
        b[0] = s;
    }
    if (!(b[1] <= s)) {
        b[1] = s;
    }
    if (!(b[2] <= s)) {
        b[2] = s;
    }
}

/* Rows 0, 1 and 3 of the scratchpad matrix at 0x3FC0. */
static void copy_scratchpad_render_vectors(f32 *out) {
    f32 *m = (f32 *)PS2_SPR(0x70003FC0);

    /* clang-format off */
    asm {
        .set noreorder
        lqc2 vf4, 0x0(m)
        lqc2 vf5, 0x10(m)
        lqc2 vf6, 0x30(m)
        sqc2 vf4, 0x0(out)
        sqc2 vf5, 0x10(out)
        sqc2 vf6, 0x20(out)
    }
    /* clang-format on */
}

/* Takes the three light directions dirs[0..2] into model space (each times the transpose
 * of the 3x3 part of model, the model's matrix, which undoes its rotation), normalises them
 * and stores them transposed in dst, so that the VU1 program gets the three N.L with
 * one matrix product. */
// src: MH2 0x002F1920
// src: MH1-SYM 0x0017C0E0
static asm void PS2SHADER_ADD_LIGHTVECD3(f32 *dst, f32 *model, f32 *dirs) {
    .set noreorder
    lqc2 vf7, 0x0(a1)
    lqc2 vf8, 0x10(a1)
    lqc2 vf9, 0x20(a1)
    vaddx.x vf4, vf0, vf7x
    vaddy.x vf5, vf0, vf7y
    vaddz.x vf6, vf0, vf7z
    vaddx.y vf4, vf0, vf8x
    vaddy.y vf5, vf0, vf8y
    vaddz.y vf6, vf0, vf8z
    vaddx.z vf4, vf0, vf9x
    vaddy.z vf5, vf0, vf9y
    vaddz.z vf6, vf0, vf9z
    lqc2 vf7, 0x0(a2)
    lqc2 vf8, 0x10(a2)
    lqc2 vf9, 0x20(a2)
    vmulax.xyz ACC, vf4, vf7x
    vmadday.xyz ACC, vf5, vf7y
    vmaddz.xyz vf7, vf6, vf7z
    vmulax.xyz ACC, vf4, vf8x
    vmadday.xyz ACC, vf5, vf8y
    vmaddz.xyz vf8, vf6, vf8z
    vmulax.xyz ACC, vf4, vf9x
    vmadday.xyz ACC, vf5, vf9y
    vmaddz.xyz vf9, vf6, vf9z
    vmul.xyz vf10, vf7, vf7
    vaddy.x vf10, vf10, vf10y
    vaddz.x vf10, vf10, vf10z
    vrsqrt Q, vf0w, vf10x
    vwaitq
    vmulq.xyz vf7, vf7, Q
    vmul.xyz vf10, vf8, vf8
    vaddy.x vf10, vf10, vf10y
    vaddz.x vf10, vf10, vf10z
    vrsqrt Q, vf0w, vf10x
    vwaitq
    vmulq.xyz vf8, vf8, Q
    vmul.xyz vf10, vf9, vf9
    vaddy.x vf10, vf10, vf10y
    vaddz.x vf10, vf10, vf10z
    vrsqrt Q, vf0w, vf10x
    vwaitq
    vmulq.xyz vf9, vf9, Q
    vaddx.x vf10, vf0, vf7x
    vaddy.x vf11, vf0, vf7y
    vaddz.x vf12, vf0, vf7z
    vaddx.y vf10, vf0, vf8x
    vaddy.y vf11, vf0, vf8y
    vaddz.y vf12, vf0, vf8z
    vaddx.z vf10, vf0, vf9x
    vaddy.z vf11, vf0, vf9y
    vaddz.z vf12, vf0, vf9z
    sqc2 vf10, 0x0(a0)
    sqc2 vf11, 0x10(a0)
    sqc2 vf12, 0x20(a0)
    jr ra
    nop
}
/* clang-format on */

/* Three lights into m's frame, as columns: the first a direction (normalized, through the transpose of the
   3x3 part), the other two through m's inverse; f the lighting constants. */
// src: MH1-SYM 0x0017C3E0 GUESS (confidence: high; PS2SHADER_ADD_LIGHTVECD1P2_2 with an inverse)
static void PS2SHADER_ADD_LIGHTVECD1P2(f32 *out, f32 *f, const f32 *m, const f32 *l) {
    f32 inv[16];
    f32 *p;

    flmatInvert(inv, m);
    p = inv;
    /* clang-format off */
    asm {
        .set noreorder
        lqc2 vf10, 0x0(m)
        lqc2 vf11, 0x10(m)
        lqc2 vf12, 0x20(m)
        vaddx.x vf7, vf0, vf10x
        vaddy.x vf8, vf0, vf10y
        vaddz.x vf9, vf0, vf10z
        vaddx.y vf7, vf0, vf11x
        vaddy.y vf8, vf0, vf11y
        vaddz.y vf9, vf0, vf11z
        vaddx.z vf7, vf0, vf12x
        vaddy.z vf8, vf0, vf12y
        vaddz.z vf9, vf0, vf12z
        lqc2 vf10, 0x0(l)
        vmulax.xyz ACC, vf7, vf10x
        vmadday.xyz ACC, vf8, vf10y
        vmaddz.xyz vf10, vf9, vf10z
        vmul.xyz vf7, vf10, vf10
        vaddy.x vf7, vf7, vf7y
        vaddz.x vf7, vf7, vf7z
        vrsqrt Q, vf0w, vf7x
        vwaitq
        vmulq.xyz vf4, vf10, Q
        lqc2 vf7, 0x0(p)
        lqc2 vf8, 0x10(p)
        lqc2 vf9, 0x20(p)
        lqc2 vf10, 0x30(p)
        lqc2 vf11, 0x10(l)
        lqc2 vf12, 0x20(l)
        vmulax.xyzw ACC, vf7, vf11x
        vmadday.xyzw ACC, vf8, vf11y
        vmaddaz.xyzw ACC, vf9, vf11z
        vmaddw.xyzw vf5, vf10, vf11w
        vmulax.xyzw ACC, vf7, vf12x
        vmadday.xyzw ACC, vf8, vf12y
        vmaddaz.xyzw ACC, vf9, vf12z
        vmaddw.xyzw vf6, vf10, vf12w
        vaddx.x vf7, vf0, vf4x
        vaddy.x vf8, vf0, vf4y
        vaddz.x vf9, vf0, vf4z
        vaddx.y vf7, vf0, vf5x
        vaddy.y vf8, vf0, vf5y
        vaddz.y vf9, vf0, vf5z
        vaddx.z vf7, vf0, vf6x
        vaddy.z vf8, vf0, vf6y
        vaddz.z vf9, vf0, vf6z
        sqc2 vf7, 0x0(out)
        sqc2 vf8, 0x10(out)
        sqc2 vf9, 0x20(out)
    }
    /* clang-format on */
    f[0] = 0.0f;
    f[1] = D_0027664C[0];
    f[2] = D_00276650[0];
}

/* The three lights' colours folded into one: the ambient parts (w 0), then the ambient plus light times s, at
   most s (alpha 128). */
// src: MH1-SYM 0x0017C8A0 GUESS (confidence: medium; PS2SHADER_ADD_LIGHTCOL3_2's one-colour form)
static void PS2SHADER_ADD_LIGHTCOL3(f32 *out, f32 s) {
    F32x4 v[6];
    F32x4 *p = v;

    v[0] = *(F32x4 *)D_00276664;
    v[1] = *(F32x4 *)D_00276684;
    v[2] = *(F32x4 *)D_002766CC;
    v[3] = *(F32x4 *)D_002766EC;
    v[4] = *(F32x4 *)D_00276734;
    v[5] = *(F32x4 *)D_00276754;
    /* clang-format off */
    asm {
        .set noreorder
        lqc2 vf4, 0x0(p)
        lqc2 vf5, 0x20(p)
        lqc2 vf6, 0x40(p)
        lqc2 vf7, 0x10(p)
        lqc2 vf8, 0x30(p)
        lqc2 vf9, 0x50(p)
        vsub.w vf4, vf0, vf0
        vsub.w vf5, vf0, vf0
        vsub.w vf6, vf0, vf0
        mfc1 t0, s
        ctc2.ni t0, vi21
        vadda.xyz ACC, vf7, vf8
        vmaddw.xyz vf10, vf9, vf0w
        sqc2 vf4, 0x0(out)
        sqc2 vf5, 0x10(out)
        sqc2 vf6, 0x20(out)
        vmuli.xyz vf10, vf10, I
        vminii.xyz vf10, vf10, I
        sqc2 vf10, 0x30(out)
    }
    /* clang-format on */
    out[15] = 128.0f;
}

/* Packet header for the simplest unlit program: the ambient colour (scaled) and the matrices. */
u32 build_c0_matrix_param_chain(FlPacketGroup *g, u32 code, u32 buf) {
    f32 m[16];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0xC0, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x2000000B;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6C090000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    flPS2matMul2(f + 12, m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 28, m, (f32 *)&flPS2CLIPPROJ);
    p[44] = code | 0x15000000;
    p[45] = 0;
    p[46] = 0;
    p[47] = 0;
    return (u32)p;
}

/* The same with the fade colour. */
u32 func_00199AC0(FlPacketGroup *g, u32 code, u32 buf) {
    f32 m[16];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0xD0, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x2000000C;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6C0A0000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_002772A0[0];
    f[13] = D_002772A0[1];
    f[14] = D_002772A0[2];
    f[15] = D_002772A0[3];
    flPS2matMul2(f + 16, m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 32, m, (f32 *)&flPS2CLIPPROJ);
    p[48] = code | 0x15000000;
    p[49] = 0;
    p[50] = 0;
    p[51] = 0;
    return (u32)p;
}

/* Fade colour, matrices and the UV scroll. */
u32 func_00199C10(FlPacketGroup *g, u32 code, u32 buf) {
    f32 m[16];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0x100, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x2000000F;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6C0D0000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_002772A0[0];
    f[13] = D_002772A0[1];
    f[14] = D_002772A0[2];
    f[15] = D_002772A0[3];
    flPS2matMul2(f + 16, m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 32, m, (f32 *)&flPS2CLIPPROJ);
    copy_scratchpad_render_vectors(f + 48);
    p[60] = code | 0x15000000;
    p[61] = 0;
    p[62] = 0;
    p[63] = 0;
    return (u32)p;
}

/* Fade colour, matrices, UV scroll and fog. */
u32 func_00199D60(FlPacketGroup *g, u32 code, u32 buf) {
    f32 m[16];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0x110, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x20000010;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6C0E0000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_002772A0[0];
    f[13] = D_002772A0[1];
    f[14] = D_002772A0[2];
    f[15] = D_002772A0[3];
    flPS2matMul2(f + 16, m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 32, m, (f32 *)&flPS2CLIPPROJ);
    copy_scratchpad_render_vectors(f + 48);
    f[60] = D_0023BA84;
    f[61] = 1.0f / (D_0023BA84 - D_0023BA88);
    p[62] = 0;
    p[63] = 0;
    p[64] = code | 0x15000000;
    p[65] = 0;
    p[66] = 0;
    p[67] = 0;
    return (u32)p;
}

/* Fade colour, matrices, UV scroll, fog and the viewport. */
u32 func_00199EE0(FlPacketGroup *g, u32 code, u32 buf) {
    f32 m[16];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0x150, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x20000014;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6C120000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_002772A0[0];
    f[13] = D_002772A0[1];
    f[14] = D_002772A0[2];
    f[15] = D_002772A0[3];
    flPS2matMul2(f + 16, m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 32, m, (f32 *)&flPS2CLIPPROJ);
    copy_scratchpad_render_vectors(f + 48);
    *(Mat44 *)(f + 64) = flPS2VIEWPORT;
    f[60] = D_0023BA84;
    f[61] = 1.0f / (D_0023BA84 - D_0023BA88);
    p[62] = 0;
    p[63] = 0;
    p[80] = code | 0x15000000;
    p[81] = 0;
    p[82] = 0;
    p[83] = 0;
    return (u32)p;
}

/* Fade colour, matrices and the viewport. */
u32 func_0019A090(FlPacketGroup *g, u32 code, u32 buf) {
    f32 m[16];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0x110, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x20000010;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6C0E0000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_002772A0[0];
    f[13] = D_002772A0[1];
    f[14] = D_002772A0[2];
    f[15] = D_002772A0[3];
    flPS2matMul2(f + 16, m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 32, m, (f32 *)&flPS2CLIPPROJ);
    *(Mat44 *)(f + 48) = flPS2VIEWPORT;
    p[64] = code | 0x15000000;
    p[65] = 0;
    p[66] = 0;
    p[67] = 0;
    return (u32)p;
}

/* Three directional lights: ambient, matrices, light directions and colour, UV scroll. */
u32 build_160_light_param_chain(FlPacketGroup *g, u32 code, u32 buf) {
    f32 m[16];
    f32 v[12];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0x160, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x20000015;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6C130000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    flPS2matMul2(f + 12, m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 28, m, (f32 *)&flPS2CLIPPROJ);
    v[0] = -D_00276694[0];
    v[1] = -D_00276694[1];
    v[2] = -D_00276694[2];
    v[4] = -D_002766FC[0];
    v[5] = -D_002766FC[1];
    v[6] = -D_002766FC[2];
    v[8] = -D_00276764[0];
    v[9] = -D_00276764[1];
    v[10] = -D_00276764[2];
    PS2SHADER_ADD_LIGHTVECD3(f + 44, (f32 *)PS2_SPR(0x70003700), v);
    PS2SHADER_ADD_LIGHTCOL3(f + 56, ((VuProg *)g->unk4C)->unk24);
    copy_scratchpad_render_vectors(f + 72);
    p[84] = code | 0x15000000;
    p[85] = 0;
    p[86] = 0;
    p[87] = 0;
    return (u32)p;
}

/* The same with fog. */
u32 func_001998C0(FlPacketGroup *g, u32 code, u32 buf) {
    f32 m[16];
    f32 v[12];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0x170, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x20000016;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6C140000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    flPS2matMul2(f + 12, m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 28, m, (f32 *)&flPS2CLIPPROJ);
    v[0] = -D_00276694[0];
    v[1] = -D_00276694[1];
    v[2] = -D_00276694[2];
    v[4] = -D_002766FC[0];
    v[5] = -D_002766FC[1];
    v[6] = -D_002766FC[2];
    v[8] = -D_00276764[0];
    v[9] = -D_00276764[1];
    v[10] = -D_00276764[2];
    PS2SHADER_ADD_LIGHTVECD3(f + 44, (f32 *)PS2_SPR(0x70003700), v);
    PS2SHADER_ADD_LIGHTCOL3(f + 56, ((VuProg *)g->unk4C)->unk24);
    copy_scratchpad_render_vectors(f + 72);
    f[84] = D_0023BA84;
    f[85] = 1.0f / (D_0023BA84 - D_0023BA88);
    p[86] = 0;
    p[87] = 0;
    p[88] = code | 0x15000000;
    p[89] = 0;
    p[90] = 0;
    p[91] = 0;
    return (u32)p;
}

/* The draw packets' header for the lit VU1 programs: the matrices, the light and the fog, then
   a call into buf and the program's start (MSCAL code). */
u32 build_lit_packet_header(FlPacketGroup *g, u32 code, u32 buf) {
    f32 m[16];
    f32 v[4];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0x1B0, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x2000001A;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6C180000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_002772A0[0];
    f[13] = D_002772A0[1];
    f[14] = D_002772A0[2];
    f[15] = D_002772A0[3];
    f[16] = D_0023BA84;
    f[17] = 1.0f / (D_0023BA84 - D_0023BA88);
    p[18] = 0;
    p[19] = 0;
    flPS2matMul2(f + 20, m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 36, m, (f32 *)&flPS2CLIPPROJ);
    *(Mat44 *)(f + 52) = flPS2VIEWPORT;
    copy_scratchpad_render_vectors(f + 68);
    v[0] = D_002766A0[0];
    v[3] = 1.0f;
    v[1] = D_002766A0[1];
    v[2] = D_002766A0[2];
    PS2SHADER_ADD_LIGHTVECP1(f + 80, f + 92, PS2_SPR(0x70003700), v);
    copy_first_light_clamped(f + 96, f + 100, ((VuProg *)g->unk4C)->unk24);
    p[104] = code | 0x15000000;
    p[105] = 0;
    p[106] = 0;
    p[107] = 0;
    return (u32)p;
}

/* The lit programs' header without fog. */
u32 build_lit_packet_header_no_fog(FlPacketGroup *g, u32 code, u32 buf) {
    f32 m[16];
    f32 v[4];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0x1A0, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x20000019;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6C170000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_002772A0[0];
    f[13] = D_002772A0[1];
    f[14] = D_002772A0[2];
    f[15] = D_002772A0[3];
    flPS2matMul2(f + 16, m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 32, m, (f32 *)&flPS2CLIPPROJ);
    *(Mat44 *)(f + 48) = flPS2VIEWPORT;
    copy_scratchpad_render_vectors(f + 64);
    v[0] = D_002766A0[0];
    v[3] = 1.0f;
    v[1] = D_002766A0[1];
    v[2] = D_002766A0[2];
    PS2SHADER_ADD_LIGHTVECP1(f + 76, f + 88, PS2_SPR(0x70003700), v);
    copy_first_light_clamped(f + 92, f + 96, ((VuProg *)g->unk4C)->unk24);
    p[100] = code | 0x15000000;
    p[101] = 0;
    p[102] = 0;
    p[103] = 0;
    return (u32)p;
}

/* m = a * b; n = m's 3x3 rows normalized (w 0). */
// src: MH1-SYM 0x0017C000
static void flPS2matMulNormalize33(f32 *n, f32 *m, const f32 *a, const f32 *b) {
    /* clang-format off */
    asm {
        .set noreorder
         lqc2       vf4, 0x0(b)
         lqc2       vf5, 0x10(b)
         lqc2       vf6, 0x20(b)
         lqc2       vf7, 0x30(b)
         lqc2       vf8, 0x0(a)
         lqc2       vf9, 0x10(a)
         lqc2       vf10, 0x20(a)
         lqc2       vf11, 0x30(a)
         vmulax.xyzw ACC, vf4, vf8x
         vmadday.xyzw ACC, vf5, vf8y
         vmaddaz.xyzw ACC, vf6, vf8z
         vmaddw.xyzw vf8, vf7, vf8w
         vmulax.xyzw ACC, vf4, vf9x
         vmadday.xyzw ACC, vf5, vf9y
         vmaddaz.xyzw ACC, vf6, vf9z
         vmaddw.xyzw vf9, vf7, vf9w
         vmulax.xyzw ACC, vf4, vf10x
         vmadday.xyzw ACC, vf5, vf10y
         vmaddaz.xyzw ACC, vf6, vf10z
         vmaddw.xyzw vf10, vf7, vf10w
         vmulax.xyzw ACC, vf4, vf11x
         vmadday.xyzw ACC, vf5, vf11y
         vmaddaz.xyzw ACC, vf6, vf11z
         vmaddw.xyzw vf11, vf7, vf11w
         sqc2       vf8, 0x0(m)
         sqc2       vf9, 0x10(m)
         sqc2       vf10, 0x20(m)
         sqc2       vf11, 0x30(m)
         vmul.xyz   vf5, vf8, vf8
         vmul.xyz   vf6, vf9, vf9
         vmul.xyz   vf7, vf10, vf10
         vsub.w     vf8, vf0, vf0
         vaddy.x    vf5, vf5, vf5y
         vaddy.x    vf6, vf6, vf6y
         vaddy.x    vf7, vf7, vf7y
         vsub.w     vf9, vf0, vf0
         vaddz.x    vf5, vf5, vf5z
         vaddz.x    vf6, vf6, vf6z
         vaddz.x    vf7, vf7, vf7z
         vsub.w     vf10, vf0, vf0
         vrsqrt     Q, vf0w, vf5x
         vwaitq
         vmulq.xyz  vf8, vf8, Q
         vrsqrt     Q, vf0w, vf6x
         vwaitq
         vmulq.xyz  vf9, vf9, Q
         vrsqrt     Q, vf0w, vf7x
         vwaitq
         vmulq.xyz  vf10, vf10, Q
         sqc2       vf8, 0x0(n)
         sqc2       vf9, 0x10(n)
         sqc2       vf10, 0x20(n)
    }
    /* clang-format on */
}

/* Three lights into m's frame, as columns: the first a direction (normalized, through the 3x3
   part), the other two through all of m; f the lighting constants. */
// src: MH1-SYM 0x0017C5D0
static void PS2SHADER_ADD_LIGHTVECD1P2_2(f32 *out, f32 *f, const f32 *m, const f32 *l) {
    /* clang-format off */
    asm {
        .set noreorder
         lqc2       vf7, 0x0(m)
         lqc2       vf8, 0x10(m)
         lqc2       vf9, 0x20(m)
         lqc2       vf10, 0x30(m)
         lqc2       vf11, 0x0(l)
         vmulax.xyz ACC, vf7, vf11x
         vmadday.xyz ACC, vf8, vf11y
         vmaddz.xyz vf11, vf9, vf11z
         vmul.xyz   vf12, vf11, vf11
         vaddy.x    vf12, vf12, vf12y
         vaddz.x    vf12, vf12, vf12z
         vrsqrt     Q, vf0w, vf12x
         vwaitq
         vmulq.xyz  vf4, vf11, Q
         lqc2       vf11, 0x10(l)
         lqc2       vf12, 0x20(l)
         vmulax.xyzw ACC, vf7, vf11x
         vmadday.xyzw ACC, vf8, vf11y
         vmaddaz.xyzw ACC, vf9, vf11z
         vmaddw.xyzw vf5, vf10, vf11w
         vmulax.xyzw ACC, vf7, vf12x
         vmadday.xyzw ACC, vf8, vf12y
         vmaddaz.xyzw ACC, vf9, vf12z
         vmaddw.xyzw vf6, vf10, vf12w
         vaddx.x    vf7, vf0, vf4x
         vaddy.x    vf8, vf0, vf4y
         vaddz.x    vf9, vf0, vf4z
         vaddx.y    vf7, vf0, vf5x
         vaddy.y    vf8, vf0, vf5y
         vaddz.y    vf9, vf0, vf5z
         vaddx.z    vf7, vf0, vf6x
         vaddy.z    vf8, vf0, vf6y
         vaddz.z    vf9, vf0, vf6z
         sqc2       vf7, 0x0(out)
         sqc2       vf8, 0x10(out)
         sqc2       vf9, 0x20(out)
    }
    /* clang-format on */
    f[0] = 0.0f;
    f[1] = D_0027664C[0];
    f[2] = D_00276650[0];
}

/* The three lights' colours: the ambient parts (w 0), then the light parts times s, at most s
   (alpha 128). */
// src: MH1-SYM 0x0017C960
static void PS2SHADER_ADD_LIGHTCOL3_2(f32 *out, f32 s) {
    F32x4 v[6];
    F32x4 *p = v;

    v[0] = *(F32x4 *)D_00276664;
    v[1] = *(F32x4 *)D_00276684;
    v[2] = *(F32x4 *)D_002766CC;
    v[3] = *(F32x4 *)D_002766EC;
    v[4] = *(F32x4 *)D_00276734;
    v[5] = *(F32x4 *)D_00276754;
    /* clang-format off */
    asm {
        .set noreorder
        lqc2 vf4, 0x0(p)
        lqc2 vf5, 0x20(p)
        lqc2 vf6, 0x40(p)
        lqc2 vf7, 0x10(p)
        lqc2 vf8, 0x30(p)
        lqc2 vf9, 0x50(p)
        vsub.w vf4, vf0, vf0
        vsub.w vf5, vf0, vf0
        vsub.w vf6, vf0, vf0
        mfc1 t0, s
        ctc2.ni t0, vi21
        sqc2 vf4, 0x0(out)
        sqc2 vf5, 0x10(out)
        sqc2 vf6, 0x20(out)
        vmuli.xyz vf7, vf7, I
        vmuli.xyz vf8, vf8, I
        vmuli.xyz vf9, vf9, I
        vnop
        vminii.xyz vf7, vf7, I
        vminii.xyz vf8, vf8, I
        vminii.xyz vf9, vf9, I
        vnop
        sqc2 vf7, 0x30(out)
        sqc2 vf8, 0x40(out)
        sqc2 vf9, 0x50(out)
    }
    /* clang-format on */
    out[23] = 128.0f;
    out[19] = 128.0f;
    out[15] = 128.0f;
}

/* A directional and two point lights: fog, matrices, light vectors and colours. */
u32 func_0019A210(FlPacketGroup *g, u32 code, u32 buf) {
    f32 m[16];
    f32 l[12];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0x170, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x20000016;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6C140000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_0023BA84;
    f[13] = 1.0f / (D_0023BA84 - D_0023BA88);
    p[14] = 0;
    p[15] = 0;
    flPS2matMul2(f + 16, m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 32, m, (f32 *)&flPS2CLIPPROJ);
    l[0] = -D_00276694[0];
    l[1] = -D_00276694[1];
    l[2] = -D_00276694[2];
    l[3] = 1.0f;
    l[4] = D_00276708[0];
    l[5] = D_00276708[1];
    l[6] = D_00276708[2];
    l[7] = 1.0f;
    l[8] = D_00276770[0];
    l[9] = D_00276770[1];
    l[10] = D_00276770[2];
    l[11] = 1.0f;
    PS2SHADER_ADD_LIGHTVECD1P2(f + 48, f + 60, (f32 *)PS2_SPR(0x70003700), l);
    PS2SHADER_ADD_LIGHTCOL3_2(f + 64, ((VuProg *)g->unk4C)->unk24);
    p[88] = code | 0x15000000;
    p[89] = 0;
    p[90] = 0;
    p[91] = 0;
    return (u32)p;
}

/* The same with the viewport matrix. */
u32 func_0019A690(FlPacketGroup *g, u32 code, u32 buf) {
    f32 m[16];
    f32 l[12];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0x1B0, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x2000001A;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6C180000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_0023BA84;
    f[13] = 1.0f / (D_0023BA84 - D_0023BA88);
    p[14] = 0;
    p[15] = 0;
    flPS2matMul2(f + 16, m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 32, m, (f32 *)&flPS2CLIPPROJ);
    *(Mat44 *)(f + 48) = flPS2VIEWPORT;
    l[0] = -D_00276694[0];
    l[1] = -D_00276694[1];
    l[2] = -D_00276694[2];
    l[3] = 1.0f;
    l[4] = D_00276708[0];
    l[5] = D_00276708[1];
    l[6] = D_00276708[2];
    l[7] = 1.0f;
    l[8] = D_00276770[0];
    l[9] = D_00276770[1];
    l[10] = D_00276770[2];
    l[11] = 1.0f;
    PS2SHADER_ADD_LIGHTVECD1P2(f + 64, f + 76, (f32 *)PS2_SPR(0x70003700), l);
    PS2SHADER_ADD_LIGHTCOL3_2(f + 80, ((VuProg *)g->unk4C)->unk24);
    p[104] = code | 0x15000000;
    p[105] = 0;
    p[106] = 0;
    p[107] = 0;
    return (u32)p;
}

/* The same as func_0019A210 with the fade colour. */
u32 func_0019AB70(FlPacketGroup *g, u32 code, u32 buf) {
    f32 m[16];
    f32 l[12];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0x180, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x20000017;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6C150000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_002772A0[0];
    f[13] = D_002772A0[1];
    f[14] = D_002772A0[2];
    f[15] = D_002772A0[3];
    f[16] = D_0023BA84;
    f[17] = 1.0f / (D_0023BA84 - D_0023BA88);
    p[18] = 0;
    p[19] = 0;
    flPS2matMul2(f + 20, m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 36, m, (f32 *)&flPS2CLIPPROJ);
    l[0] = -D_00276694[0];
    l[1] = -D_00276694[1];
    l[2] = -D_00276694[2];
    l[3] = 1.0f;
    l[4] = D_00276708[0];
    l[5] = D_00276708[1];
    l[6] = D_00276708[2];
    l[7] = 1.0f;
    l[8] = D_00276770[0];
    l[9] = D_00276770[1];
    l[10] = D_00276770[2];
    l[11] = 1.0f;
    PS2SHADER_ADD_LIGHTVECD1P2(f + 52, f + 64, (f32 *)PS2_SPR(0x70003700), l);
    PS2SHADER_ADD_LIGHTCOL3_2(f + 68, ((VuProg *)g->unk4C)->unk24);
    p[92] = code | 0x15000000;
    p[93] = 0;
    p[94] = 0;
    p[95] = 0;
    return (u32)p;
}

/* The same with the fade colour and UV scroll. */
u32 func_0019B050(FlPacketGroup *g, u32 code, u32 buf) {
    f32 m[16];
    f32 l[12];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0x1B0, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x2000001A;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6C180000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_002772A0[0];
    f[13] = D_002772A0[1];
    f[14] = D_002772A0[2];
    f[15] = D_002772A0[3];
    f[16] = D_0023BA84;
    f[17] = 1.0f / (D_0023BA84 - D_0023BA88);
    p[18] = 0;
    p[19] = 0;
    flPS2matMul2(f + 20, m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 36, m, (f32 *)&flPS2CLIPPROJ);
    copy_scratchpad_render_vectors(f + 52);
    l[0] = -D_00276694[0];
    l[1] = -D_00276694[1];
    l[2] = -D_00276694[2];
    l[3] = 1.0f;
    l[4] = D_00276708[0];
    l[5] = D_00276708[1];
    l[6] = D_00276708[2];
    l[7] = 1.0f;
    l[8] = D_00276770[0];
    l[9] = D_00276770[1];
    l[10] = D_00276770[2];
    l[11] = 1.0f;
    PS2SHADER_ADD_LIGHTVECD1P2(f + 64, f + 76, (f32 *)PS2_SPR(0x70003700), l);
    PS2SHADER_ADD_LIGHTCOL3_2(f + 80, ((VuProg *)g->unk4C)->unk24);
    p[104] = code | 0x15000000;
    p[105] = 0;
    p[106] = 0;
    p[107] = 0;
    return (u32)p;
}

/* Skinned, a directional and two point lights: fog, matrices and up to 32 bones with their normal matrices. */
u32 func_0019A410(FlPacketGroup *g, u32 code, u32 buf) {
    f32 l[12];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0xF70, 0x10);
    f32 *f = (f32 *)p;
    s32 i;

    p[0] = 0x200000F6;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6CF40000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_0023BA84;
    f[13] = 1.0f / (D_0023BA84 - D_0023BA88);
    p[14] = 0;
    p[15] = 0;
    *(Mat44 *)(f + 16) = D_002771A0;
    *(Mat44 *)(f + 32) = flPS2CLIPPROJ;
    for (i = 0; i < 32; i++) {
        if (g->unk54 & (1 << i)) {
            flPS2matMulNormalize33(f + 600 + i * 12, f + 88 + i * 16, (f32 *)PS2_SPR(0x70003700) + i * 16,
                                   PS2_SPR(0x70003F40));
        }
    }
    l[0] = -D_00276694[0];
    l[1] = -D_00276694[1];
    l[2] = -D_00276694[2];
    l[3] = 1.0f;
    l[4] = D_00276708[0];
    l[5] = D_00276708[1];
    l[6] = D_00276708[2];
    l[7] = 1.0f;
    l[8] = D_00276770[0];
    l[9] = D_00276770[1];
    l[10] = D_00276770[2];
    l[11] = 1.0f;
    PS2SHADER_ADD_LIGHTVECD1P2_2(f + 48, f + 60, (f32 *)PS2_SPR(0x70003F40), l);
    PS2SHADER_ADD_LIGHTCOL3_2(f + 64, ((VuProg *)g->unk4C)->unk24);
    p[984] = code | 0x15000000;
    p[985] = 0;
    p[986] = 0;
    p[987] = 0;
    return (u32)p;
}

/* The same with the viewport matrix. */
u32 func_0019A8C0(FlPacketGroup *g, u32 code, u32 buf) {
    f32 l[12];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0xFB0, 0x10);
    f32 *f = (f32 *)p;
    s32 i;

    p[0] = 0x200000FA;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6CF80000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_0023BA84;
    f[13] = 1.0f / (D_0023BA84 - D_0023BA88);
    p[14] = 0;
    p[15] = 0;
    *(Mat44 *)(f + 16) = D_002771A0;
    *(Mat44 *)(f + 32) = flPS2CLIPPROJ;
    *(Mat44 *)(f + 48) = flPS2VIEWPORT;
    for (i = 0; i < 32; i++) {
        if (g->unk54 & (1 << i)) {
            flPS2matMulNormalize33(f + 616 + i * 12, f + 104 + i * 16, (f32 *)PS2_SPR(0x70003700) + i * 16,
                                   PS2_SPR(0x70003F40));
        }
    }
    l[0] = -D_00276694[0];
    l[1] = -D_00276694[1];
    l[2] = -D_00276694[2];
    l[3] = 1.0f;
    l[4] = D_00276708[0];
    l[5] = D_00276708[1];
    l[6] = D_00276708[2];
    l[7] = 1.0f;
    l[8] = D_00276770[0];
    l[9] = D_00276770[1];
    l[10] = D_00276770[2];
    l[11] = 1.0f;
    PS2SHADER_ADD_LIGHTVECD1P2_2(f + 64, f + 76, (f32 *)PS2_SPR(0x70003F40), l);
    PS2SHADER_ADD_LIGHTCOL3_2(f + 80, ((VuProg *)g->unk4C)->unk24);
    p[1000] = code | 0x15000000;
    p[1001] = 0;
    p[1002] = 0;
    p[1003] = 0;
    return (u32)p;
}

/* The same as func_0019A410 with the fade colour. */
u32 func_0019ADA0(FlPacketGroup *g, u32 code, u32 buf) {
    f32 l[12];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0xF80, 0x10);
    f32 *f = (f32 *)p;
    s32 i;

    p[0] = 0x200000F7;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6CF50000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_002772A0[0];
    f[13] = D_002772A0[1];
    f[14] = D_002772A0[2];
    f[15] = D_002772A0[3];
    f[16] = D_0023BA84;
    f[17] = 1.0f / (D_0023BA84 - D_0023BA88);
    p[18] = 0;
    p[19] = 0;
    *(Mat44 *)(f + 20) = D_002771A0;
    *(Mat44 *)(f + 36) = flPS2CLIPPROJ;
    for (i = 0; i < 32; i++) {
        if (g->unk54 & (1 << i)) {
            flPS2matMulNormalize33(f + 604 + i * 12, f + 92 + i * 16, (f32 *)PS2_SPR(0x70003700) + i * 16,
                                   PS2_SPR(0x70003F40));
        }
    }
    l[0] = -D_00276694[0];
    l[1] = -D_00276694[1];
    l[2] = -D_00276694[2];
    l[3] = 1.0f;
    l[4] = D_00276708[0];
    l[5] = D_00276708[1];
    l[6] = D_00276708[2];
    l[7] = 1.0f;
    l[8] = D_00276770[0];
    l[9] = D_00276770[1];
    l[10] = D_00276770[2];
    l[11] = 1.0f;
    PS2SHADER_ADD_LIGHTVECD1P2_2(f + 52, f + 64, (f32 *)PS2_SPR(0x70003F40), l);
    PS2SHADER_ADD_LIGHTCOL3_2(f + 68, ((VuProg *)g->unk4C)->unk24);
    p[988] = code | 0x15000000;
    p[989] = 0;
    p[990] = 0;
    p[991] = 0;
    return (u32)p;
}

/* The same as func_0019A410 with UV scroll. */
u32 func_0019BB50(FlPacketGroup *g, u32 code, u32 buf) {
    f32 l[12];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0xFA0, 0x10);
    f32 *f = (f32 *)p;
    s32 i;

    p[0] = 0x200000F9;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6CF70000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_0023BA84;
    f[13] = 1.0f / (D_0023BA84 - D_0023BA88);
    p[14] = 0;
    p[15] = 0;
    *(Mat44 *)(f + 16) = D_002771A0;
    *(Mat44 *)(f + 32) = flPS2CLIPPROJ;
    for (i = 0; i < 32; i++) {
        if (g->unk54 & (1 << i)) {
            flPS2matMulNormalize33(f + 612 + i * 12, f + 100 + i * 16, (f32 *)PS2_SPR(0x70003700) + i * 16,
                                   PS2_SPR(0x70003F40));
        }
    }
    copy_scratchpad_render_vectors(f + 48);
    l[0] = -D_00276694[0];
    l[1] = -D_00276694[1];
    l[2] = -D_00276694[2];
    l[3] = 1.0f;
    l[4] = D_00276708[0];
    l[5] = D_00276708[1];
    l[6] = D_00276708[2];
    l[7] = 1.0f;
    l[8] = D_00276770[0];
    l[9] = D_00276770[1];
    l[10] = D_00276770[2];
    l[11] = 1.0f;
    PS2SHADER_ADD_LIGHTVECD1P2_2(f + 60, f + 72, (f32 *)PS2_SPR(0x70003F40), l);
    PS2SHADER_ADD_LIGHTCOL3_2(f + 76, ((VuProg *)g->unk4C)->unk24);
    p[996] = code | 0x15000000;
    p[997] = 0;
    p[998] = 0;
    p[999] = 0;
    return (u32)p;
}

/* Copies the scratchpad matrices (from 0x70003700) whose bit is set in mask to out. Hand-written assembly in the
   original (no compiler form comes close), kept as assembly like flPS2matMul2 above. Static and defined before its
   caller, so func_0019B950 keeps its packet in v0 across the call. */
static asm void copy_masked_scratchpad_matrices(u128 *out, u32 mask) {
    .set noreorder
    lui $v1, 0x7000
    addiu $t2, $zero, 1
    ori $t3, $v1, 0x3700
L_loop:
    and $v1, $a1, $t2
    beqz $v1, L_skip
    nop
    lq $a2, 0x0($t3)
    lq $a3, 0x10($t3)
    lq $t0, 0x20($t3)
    lq $t1, 0x30($t3)
    sq $a2, 0x0($a0)
    sq $a3, 0x10($a0)
    sq $t0, 0x20($a0)
    sq $t1, 0x30($a0)
L_skip:
    sll $t2, $t2, 1
    addiu $a0, $a0, 0x40
    bnez $t2, L_loop
    addiu $t3, $t3, 0x40
    jr $ra
    nop
}

/* Skinned, three directional lights: the bones' matrices, light directions and colour, fog and UV scroll. */
u32 func_0019B950(FlPacketGroup *g, u32 code, u32 buf) {
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0xF70, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x200000F6;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6CF40000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    multiply_matrix4_to_output(f + 12, (f32 *)PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 28, (f32 *)PS2_SPR(0x70003F40), (f32 *)&flPS2CLIPPROJ);
    f[44] = -D_00276694[0];
    f[45] = -D_00276694[1];
    f[46] = -D_00276694[2];
    f[48] = -D_002766FC[0];
    f[49] = -D_002766FC[1];
    f[50] = -D_002766FC[2];
    f[52] = -D_00276764[0];
    f[53] = -D_00276764[1];
    f[54] = -D_00276764[2];
    copy_masked_scratchpad_matrices((u128 *)(f + 88), g->unk54);
    PS2SHADER_ADD_LIGHTCOL3(f + 56, ((VuProg *)g->unk4C)->unk24);
    f[72] = D_0023BA84;
    f[73] = 1.0f / (D_0023BA84 - D_0023BA88);
    p[74] = 0;
    p[75] = 0;
    copy_scratchpad_render_vectors(f + 76);
    p[984] = code | 0x15000000;
    p[985] = 0;
    p[986] = 0;
    p[987] = 0;
    return (u32)p;
}

/* The skinned lit programs' header: as build_lit_packet_header's, with up to 32 bone matrices (and their
   normal matrices) and three lights. */
u32 build_skinned_lit_packet_header(FlPacketGroup *g, u32 code, u32 buf) {
    f32 l[12];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0xFB0, 0x10);
    f32 *f = (f32 *)p;
    s32 i;

    p[0] = 0x200000FA;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6CF80000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_002772A0[0];
    f[13] = D_002772A0[1];
    f[14] = D_002772A0[2];
    f[15] = D_002772A0[3];
    f[16] = D_0023BA84;
    f[17] = 1.0f / (D_0023BA84 - D_0023BA88);
    p[18] = 0;
    p[19] = 0;
    *(Mat44 *)(f + 20) = D_002771A0;
    *(Mat44 *)(f + 36) = flPS2CLIPPROJ;
    for (i = 0; i < 32; i++) {
        if (g->unk54 & (1 << i)) {
            flPS2matMulNormalize33(f + 616 + i * 12, f + 104 + i * 16, (f32 *)PS2_SPR(0x70003700) + i * 16,
                                   PS2_SPR(0x70003F40));
        }
    }
    copy_scratchpad_render_vectors(f + 52);
    l[0] = -D_00276694[0];
    l[1] = -D_00276694[1];
    l[2] = -D_00276694[2];
    l[3] = 1.0f;
    l[4] = D_00276708[0];
    l[5] = D_00276708[1];
    l[6] = D_00276708[2];
    l[7] = 1.0f;
    l[8] = D_00276770[0];
    l[9] = D_00276770[1];
    l[10] = D_00276770[2];
    l[11] = 1.0f;
    PS2SHADER_ADD_LIGHTVECD1P2_2(f + 64, f + 76, PS2_SPR(0x70003F40), l);
    PS2SHADER_ADD_LIGHTCOL3_2(f + 80, ((VuProg *)g->unk4C)->unk24);
    p[1000] = code | 0x15000000;
    p[1001] = 0;
    p[1002] = 0;
    p[1003] = 0;
    return (u32)p;
}

/* The smallest header (the shadow programs): the light scale, the matrices, no Mat44 copy. */
u32 build_f0_matrix_param_chain(FlPacketGroup *g, u32 code, u32 buf) {
    f32 m[16];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0xF0, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x2000000E;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6C0C0000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    flPS2matMul2(f + 12, m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 28, m, (f32 *)&flPS2CLIPPROJ);
    copy_scratchpad_render_vectors(f + 44);
    p[56] = code | 0x15000000;
    p[57] = 0;
    p[58] = 0;
    p[59] = 0;
    return (u32)p;
}

/* The same for the unlit programs: the matrices only. */
u32 build_unlit_packet_header(FlPacketGroup *g, u32 code, u32 buf) {
    f32 m[16];
    u32 *p = (u32 *)flPS2GetSystemTmpBuff(0x140, 0x10);
    f32 *f = (f32 *)p;

    p[0] = 0x20000013;
    p[1] = buf;
    ((u64 *)p)[1] = 0;
    p[4] = 0x13000000;
    p[5] = 0;
    p[6] = 0x01000404;
    p[7] = 0x6C110000;
    f[8] = D_002772B0[0] * ((VuProg *)g->unk4C)->unk24;
    f[9] = D_002772B0[1] * ((VuProg *)g->unk4C)->unk24;
    f[10] = D_002772B0[2] * ((VuProg *)g->unk4C)->unk24;
    f[11] = D_002772B0[3];
    f[12] = D_002772A0[0];
    f[13] = D_002772A0[1];
    f[14] = D_002772A0[2];
    f[15] = D_002772A0[3];
    flPS2matMul2(f + 16, m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40), (f32 *)&D_002771A0);
    multiply_matrix4_to_output(f + 32, m, (f32 *)&flPS2CLIPPROJ);
    copy_scratchpad_render_vectors(f + 48);
    *(Mat44 *)(f + 60) = flPS2VIEWPORT;
    p[76] = code | 0x15000000;
    p[77] = 0;
    p[78] = 0;
    p[79] = 0;
    return (u32)p;
}

/* Frees packet group n (1-based). */
s32 free_packet_group(u32 n) {
    FlPacketGroup *g = &D_0023BA2C[n - 1];

    if (n == 0) {
        return 0;
    }
    if (n > 0x280) {
        return 0;
    }
    if (g->used == 0) {
        return 0;
    }
    flPS2DmaTerminate();
    g->used = 0;
    if (g->copy != 0) {
        flPS2ReleaseSystemMemory(g->copy);
    }
    if (g->mem != 0) {
        flPS2ReleaseSystemMemory(g->mem);
    }
    Mem_Fill(g, 0, sizeof(FlPacketGroup));
    gModelCount--;
    return 1;
}

/* Frees the memory block behind an initial motion set handle. */
// src: MH1-SYM 0x00173B90
s32 flReleaseInitMotionSetHandle(s32 handle) {
    flPS2ReleaseSystemMemory(handle);
    return 1;
}

/* Copies a motion's data block into new memory and returns its handle. */
// src: PAL-SERVER 0x00188A30 GUESS (confidence: medium)
s32 clone_motion_data(MotionTmp *tmp) {
    MotionData *d = tmp->data;
    s32 h = Mem_Alloc(d->size, 4);
    u32 *dst = (u32 *)flPS2GetSystemBuffAdrs(h);
    u32 i;
    u32 *src = (u32 *)d;

    for (i = 0; i < d->size >> 2; i++) {
        *dst++ = *src++;
    }
    return h;
}

/* Frees the memory block behind a motion set handle. */
// src: MH1-SYM 0x00173BB0
s32 flReleaseMotionSetHandle(s32 handle) {
    flPS2ReleaseSystemMemory(handle);
    return 1;
}

/* A skeleton (see chunk.c: hdr's word 2 points at it, word 3 is its size) copied to memory of its
   own: the handle. */
// src: MH1 0x00173A80
s32 flCreateInitMotionSetHandle(u32 *hdr) {
    u32 *skel = (u32 *)hdr[2];
    s32 h = Mem_Alloc(skel[3], 4);
    u8 *dst = (u8 *)flPS2GetSystemBuffAdrs(h);
    u32 i;
    u8 *src = (u8 *)skel;

    for (i = 0; i < skel[3]; i++) {
        *dst++ = *src++;
    }
    return h;
}

/* A skeleton handle's bone count. */
// src: PAL-SERVER 0x00189530 GUESS (confidence: medium)
s32 record_get_count16(s32 h) {
    s16 *s = (s16 *)flPS2GetSystemBuffAdrs(h);

    if (s != NULL) {
        return s[1];
    }
    return 0;
}

/* Each bone's skinning matrix (its bind pose's inverse times its world matrix) into out, by its
   number, for the tree from root. */
// src: MH1 0x00173FB0
void flSetSkinTransMatrixList(f32 *out, FlBone *b) {
    FlBone *root = b;

top:
    Mtx_Mul(out + b->id * 16, b->pose[0], b->world[0]);
    if (b->child != NULL) {
        b = b->child;
        goto top;
    }
    if (b->next != NULL) {
        b = b->next;
        goto top;
    }
    while (b != root) {
        if (b->next != NULL) {
            b = b->next;
            goto top;
        }
        b = b->parent;
    }
}

/* The same into the scratchpad's matrix area. */
void build_node_matrix_palette(FlBone *b) {
    FlBone *root = b;

top:
    Mtx_Mul((f32 *)PS2_SPR(0x70003700) + b->id * 16, b->pose[0], b->world[0]);
    if (b->child != NULL) {
        b = b->child;
        goto top;
    }
    if (b->next != NULL) {
        b = b->next;
        goto top;
    }
    while (b != root) {
        if (b->next != NULL) {
            b = b->next;
            goto top;
        }
        b = b->parent;
    }
}

/* The matrices a part uses (list: a count, then their numbers) into the scratchpad's area. */
void gather_palette_matrices(s16 *list, f32 *mats) {
    s32 i = 0;
    s32 n = list[0];
    s16 *p = list + 1;

    for (; i < n; p++, i++) {
        copy_positive_count_of_aligned_64byte_blocks((u128 *)(mats + *p * 16), (u128 *)((u8 *)PS2_SPR(0x70003700) + i * 64), 1);
    }
}

/* World matrices of the tree from b at scale 1, under parent. */
void rebuild_node_matrices_unit_scale(FlBone *b, f32 *parent) {
    rebuild_node_matrices_scale_comp(b, parent, 1.0f, 1.0f, 1.0f);
}

/* Each bone's world matrix: its scale, the inverse of the parents' scale, its local translation,
   times its parent's. */
void rebuild_node_matrices_scale_comp(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz) {
    f32 t[4][4];
    f32 x = b->cur[0][0];
    f32 y = b->cur[0][1];
    f32 z = b->cur[0][2];

    flmatMakeScale(x, y, z, (f32 *)b->world);
    flmatInit((f32 *)t);
    t[0][0] = 1.0f / sx;
    t[1][1] = 1.0f / sy;
    t[2][2] = 1.0f / sz;
    t[3][0] = b->local[3][0];
    t[3][1] = b->local[3][1];
    t[3][2] = b->local[3][2];
    flmatMul33_2((f32 *)b->world, (f32 *)b->local);
    flmatMul2((f32 *)b->world, (f32 *)t);
    flmatMul2((f32 *)b->world, parent);
    if (b->child != NULL) {
        rebuild_node_matrices_scale_comp(b->child, (f32 *)b->world, x, y, z);
    }
    if (b->next != NULL) {
        rebuild_node_matrices_scale_comp(b->next, parent, sx, sy, sz);
    }
}

/* The same into a run of bones. */
s32 func_00192D20(FlBone *bones, s32 skel) {
    return build_bone_run(bones, skel, 0, 1);
}

/* Set the skeleton's bones up in blocks. */
s32 func_00192F20(FlBone **bones, s32 skel) {
    return build_skeleton_bones(bones, skel, 0, 1);
}

/* The bones from a skeleton handle: cleared, read from the skeleton, linked, and posed (mode 0 or
   1) from the root. */
s32 build_skeleton_bones(FlBone **bones, s32 skel, s32 unused, s32 mode) {
    s16 n;
    u8 *s;
    s32 i;

    s = (u8 *)flPS2GetSystemBuffAdrs(skel);
    n = ((s16 *)s)[1];
    for (i = 0; i < n; i++) {
        bones[i]->nbones = n;
        bones[i]->nextIdx = -1;
        bones[i]->childIdx = -1;
        bones[i]->next = NULL;
        bones[i]->child = NULL;
        bones[i]->motion = 0;
        bones[i]->track = 0;
        bones[i]->unk178 = 0;
        bones[i]->unk17C = 0;
        flmatInit((f32 *)bones[i]->local);
    }
    for (i = 0; i < n; i++) {
        flGetHierarchyData2(bones[i], s, i);
    }
    resolve_node_child_sibling_links(bones, bones[0], NULL);
    switch (mode) {
    case 0:
        flInitPostureHierarchySI(bones[0]);
        break;
    case 1:
        flInitPostureHierarchyMAYA(bones[0]);
        break;
    }
    return 1;
}

/* build_skeleton_bones for a run of bones. */
s32 build_bone_run(FlBone *bones, s32 skel, s32 unused, s32 mode) {
    s16 n;
    u8 *s;
    s32 i;

    s = (u8 *)flPS2GetSystemBuffAdrs(skel);
    n = ((s16 *)s)[1];
    for (i = 0; i < n; i++) {
        bones[i].nbones = n;
        bones[i].nextIdx = -1;
        bones[i].childIdx = -1;
        bones[i].next = NULL;
        bones[i].child = NULL;
        bones[i].motion = 0;
        bones[i].track = 0;
        bones[i].unk178 = 0;
        bones[i].unk17C = 0;
        flmatInit((f32 *)bones[i].local);
    }
    for (i = 0; i < n; i++) {
        flGetHierarchyData2(&bones[i], s, i);
    }
    flGetHierarchy3_sub(bones, bones, NULL);
    switch (mode) {
    case 0:
        flInitPostureHierarchySI(bones);
        break;
    case 1:
        flInitPostureHierarchyMAYA(bones);
        break;
    }
    return 1;
}

/* resolve_node_child_sibling_links for a run of bones. */
// src: MH1 0x00174940
void flGetHierarchy3_sub(FlBone *bones, FlBone *b, FlBone *parent) {
    if (parent != NULL) {
        b->parent = parent;
    }
    if (b->childIdx != -1) {
        b->child = &bones[b->childIdx];
        flGetHierarchy3_sub(bones, b->child, b);
    }
    if (b->nextIdx != -1) {
        b->next = &bones[b->nextIdx];
        flGetHierarchy3_sub(bones, b->next, parent);
    }
}

/* Link bone b (and, through it, its children and siblings) to its parent. */
void resolve_node_child_sibling_links(FlBone **bones, FlBone *b, FlBone *parent) {
    if (parent != NULL) {
        b->parent = parent;
    }
    if (b->childIdx != -1) {
        b->child = bones[b->childIdx];
        resolve_node_child_sibling_links(bones, b->child, b);
    }
    if (b->nextIdx != -1) {
        b->next = bones[b->nextIdx];
        resolve_node_child_sibling_links(bones, b->next, parent);
    }
}

/* Pose the tree from b at scale 1 (the two ways). */
// src: MH1-SYM 0x00174A00
s32 flInitPostureHierarchySI(FlBone *b) {
    return flInitPostureHierarchySISub(b, 1.0f, 1.0f, 1.0f, (f32 *)flPS2INITMATRIX);
}

/* The bind pose of the tree from b: each bone's matrix (scale from the parents' scales) times its
   parent's. */
s32 flInitPostureHierarchySISub(FlBone *b, f32 sx, f32 sy, f32 sz, f32 *parent) {
    f32 m[4][4];
    s32 i;

    for (i = 0; i < 10; i++) {
        (&b->cur[0][0])[i] = (&b->bind[0][0])[i];
    }
    flGetMatrixSI((f32 *)b->local, (f32 *)b->cur, sx, sy, sz);
    Mtx_Mul((f32 *)m, (f32 *)b->local, parent);
    flmatInvert((f32 *)b->pose, (f32 *)m);
    if (b->child != NULL) {
        flInitPostureHierarchySISub(b->child, sx * b->cur[0][0], sy * b->cur[0][1], sz * b->cur[0][2], (f32 *)m);
    }
    if (b->next != NULL) {
        flInitPostureHierarchySISub(b->next, sx, sy, sz, parent);
    }
    return 1;
}

/* Sets up a bone tree's rest pose with unit scale, for skeletons in Maya format. */
// src: MH1-SYM 0x00174B40
s32 flInitPostureHierarchyMAYA(FlBone *b) {
    return flInitPostureHierarchyMAYASub(b, 1.0f, 1.0f, 1.0f, (f32 *)flPS2INITMATRIX);
}

/* The same with the local matrix only rotation and translation (the scale applied separately). */
s32 flInitPostureHierarchyMAYASub(FlBone *b, f32 sx, f32 sy, f32 sz, f32 *parent) {
    f32 m[4][4];
    f32 t[4][4];
    s32 i;

    for (i = 0; i < 10; i++) {
        (&b->cur[0][0])[i] = (&b->bind[0][0])[i];
    }
    flGetMatrixWithoutScale((f32 *)b->local, (f32 *)b->cur);
    flGetMatrixMAYA((f32 *)t, (f32 *)b->cur, sx, sy, sz);
    Mtx_Mul((f32 *)m, (f32 *)t, parent);
    flmatInvert((f32 *)b->pose, (f32 *)m);
    if (b->child != NULL) {
        flInitPostureHierarchyMAYASub(b->child, sx * b->cur[0][0], sy * b->cur[0][1], sz * b->cur[0][2], (f32 *)m);
    }
    if (b->next != NULL) {
        flInitPostureHierarchyMAYASub(b->next, sx, sy, sz, parent);
    }
    return 1;
}

/* Rotation (v[3..5]) and translation (v[6..8]). */
// src: MH1 0x00174C90
s32 flGetMatrixWithoutScale(f32 *m, f32 *v) {
    flmatInit(m);
    flmatRotXYZ33(v[3], v[4], v[5], m);
    m[12] = v[6];
    m[13] = v[7];
    m[14] = v[8];
    return 1;
}

/* Scale (v[0..2] times s), rotation, then translation, the parents' scale taken back out. */
// src: MH1 0x00174CF0
s32 flGetMatrixSI(f32 *m, f32 *v, f32 sx, f32 sy, f32 sz) {
    f32 r[4][4];
    f32 t[4][4];

    flmatMakeScale(v[0] * sx, v[1] * sy, v[2] * sz, m);
    flmatInit((f32 *)r);
    flmatRotXYZ33(v[3], v[4], v[5], (f32 *)r);
    flmatInit((f32 *)t);
    t[0][0] = 1.0f / sx;
    t[1][1] = 1.0f / sy;
    t[2][2] = 1.0f / sz;
    t[3][0] = v[6];
    t[3][1] = v[7];
    t[3][2] = v[8];
    flmatMul2(m, (f32 *)r);
    flmatMul2(m, (f32 *)t);
    return 1;
}

/* The same without the parents' scale on this bone's own. */
// src: MH1 0x00174DE0
s32 flGetMatrixMAYA(f32 *m, f32 *v, f32 sx, f32 sy, f32 sz) {
    f32 r[4][4];
    f32 t[4][4];

    flmatMakeScale(v[0], v[1], v[2], m);
    flmatInit((f32 *)r);
    flmatRotXYZ33(v[3], v[4], v[5], (f32 *)r);
    flmatInit((f32 *)t);
    t[0][0] = 1.0f / sx;
    t[1][1] = 1.0f / sy;
    t[2][2] = 1.0f / sz;
    t[3][0] = v[6];
    t[3][1] = v[7];
    t[3][2] = v[8];
    flmatMul2(m, (f32 *)r);
    flmatMul2(m, (f32 *)t);
    return 1;
}

/* Bone i of the skeleton: its ids, links and vectors. */
// src: MH1-SYM 0x00174EC0
s32 flGetHierarchyData2(FlBone *b, u8 *skel, s32 i) {
    SkelFileBone *e = ((SkelFile *)skel)->bones;

    e += i;

    b->unk174 = e->unkA;
    b->id = e->id;
    b->layer = e->unk2;
    b->childIdx = e->child;
    b->nextIdx = e->next;
    b->cur[0][0] = b->bind[0][0] = e->v[0][0];
    b->cur[0][1] = b->bind[0][1] = e->v[0][1];
    b->cur[0][2] = b->bind[0][2] = e->v[0][2];
    b->cur[1][0] = b->bind[1][0] = e->v[1][0];
    b->cur[1][1] = b->bind[1][1] = e->v[1][1];
    b->cur[1][2] = b->bind[1][2] = e->v[1][2];
    b->cur[2][0] = b->bind[2][0] = e->v[2][0];
    b->cur[2][1] = b->bind[2][1] = e->v[2][1];
    b->cur[2][2] = b->bind[2][2] = e->v[2][2];
    b->track = 0;
    b->motion = 0;
    return 1;
}

/* Evaluates track at frame into cur (fixed-point tracks: angles to radians, the rest / 16). */
s32 flGetFcurveValue(MotionTrack *t, f32 *bind, f32 *cur, f32 frame, u16 *state) {
    if (t != NULL) {
        switch (t->flags & 0xF000) {
        case 0x1000: {
            s32 i;
            MotionChannel *c;
            u8 k;

            c = (MotionChannel *)(t->channels + (u32)D_0023BA14);
            for (i = 0; i < t->nchannels; i++, c++) {
                k = c->value;
                cur[k] = flFCVGetValue2(frame, c, &state[k]);
            }
            break;
        }
        case 0x2000: {
            u16 k;
            f32 *p;
            MotionChannel *c;
            s32 i;

            c = (MotionChannel *)(t->channels + (u32)D_0023BA14);
            for (i = 0; i < t->nchannels; i++, c++) {
                k = c->value;
                p = &cur[k];
                *p = flFCVGetValue2(frame, c, &state[k]);
                switch (k) {
                case 3:
                case 4:
                case 5:
                    *p *= D_00239D34;
                    break;
                default:
                    *p /= 16.0f;
                    break;
                }
            }
            break;
        }
        }
    }
    return 1;
}

/* Sets packet group n's (1-based) texture i. */
void set_render_resource_binding(u32 n, s32 i, s32 tex) {
    FlPacketGroup *g;

    if (n == 0 || n > 0x280) {
        return;
    }
    if (i < 0 || i >= 0x20) {
        return;
    }
    if (tex == 0) {
        return;
    }
    g = &D_0023BA2C[n - 1];
    if (g->tex[i] != tex) {
        g->tex[i] = tex;
        g->texList[i] = tex;
    }
}

/* Stores a 32-bit value into count consecutive words (count is at least 1). */
void fill_positive_count_of_words_with_supplied_low32_value(u32 *dst, s32 count, u32 value);
#ifdef NON_MATCHING   /* 9 words vs 6: the loop is the same, but the compiler leaves both branch delay slots as nop and stores before it decrements; the original decrements first and fills the delay slot with the pointer step */
void fill_positive_count_of_words_with_supplied_low32_value(u32 *dst, s32 count, u32 value) {
    do {
        *dst++ = value;
    } while (--count != 0);
}
#endif

/* Copies count 16-byte blocks (count is at least 1), moving each as two doublewords. */
typedef struct {
    u64 lo;
    u64 hi;
} Block16;

void copy_positive_count_of_16_byte_blocks_using_two_doubleword_loads(Block16 *src, Block16 *dst, s32 count);
#ifdef NON_MATCHING   /* same 10 words, 6 differ: the compiler moves the counter decrement and pointer steps in between the loads and stores; the original loads both doublewords, stores both, then decrements */
void copy_positive_count_of_16_byte_blocks_using_two_doubleword_loads(Block16 *src, Block16 *dst, s32 count) {
    do {
        *dst++ = *src++;
    } while (--count != 0);
}
#endif

/* Copies count 64-byte blocks (count is at least 1), moving each as four quadwords. */
#ifdef NON_MATCHING   /* same 14 words, 9 differ: the compiler loads and stores in another register order and moves the counter decrement between the loads and stores; the original loads four quadwords, stores four, then decrements and steps the pointers */
void copy_positive_count_of_aligned_64byte_blocks(u128 *src, u128 *dst, s32 count) {
    do {
        u128 a = src[0];
        u128 b = src[1];
        u128 c = src[2];
        u128 e = src[3];

        dst[0] = a;
        dst[1] = b;
        dst[2] = c;
        dst[3] = e;
        count--;
        src += 4;
        dst += 4;
    } while (count != 0);
}
#endif
