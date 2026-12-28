// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > models and animation > chunk.c */
/* Reading Capcom's model files, the same library code Monster Hunter uses ("// src:" lines give the Monster Hunter
   function each one matches). Three file kinds come from the disc: AAN, a motion file (how a model moves); AHI, a
   skeleton file (a model's bones and how they hang together); AMO, a model file (its shapes, materials and textures).
   Each file is a header and then chunks, each with a type, a count and a size, so the next chunk is found by adding the
   size. These functions find a chunk, count things and copy them into the forms the drawing code uses. Words such as
   bone, vertex and matrix are in docs/GLOSSARY.md. The functions stay in address order: the compiler only knows which
   registers a function uses when it was written above its caller.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "system.h"
#include "chunk_decls.h"
#include "options.h"

typedef struct {
    u8 type;
    u8 unk1[3];
    u32 count;          /* 0x04 */
    u32 size;           /* 0x08: to the next chunk */
    u8 data[0];         /* 0x0C */
} Chunk;

typedef struct {
    u32 flags;          /* 0x00: bit 31: the last chunk isn't counted */
    u32 count;          /* 0x04 */
    u32 unk8;
    Chunk first[0];     /* 0x0C */
} ChunkFile;

#define NEXT_CHUNK(c) ((Chunk *)((u8 *)(c) + (c)->size))

static ChunkFile *GetFileHeadAHI(void *p);
Chunk *GetDataHeadAHI(ChunkFile *f, s32 type);
static void *GetModelDataAHI(ChunkFile *f, u32 n);
static s32 plAHIGetTreeModelNum2(ChunkFile *f, s32 bone);
static void GetTreeModelNum(ChunkFile *f, s32 bone);

/* --- Motion files (the same chunk layout): a header {u8 kind (1, 2), count, ?, loops, loop time},
   then count motions {?, tracks, size, tracks of {kind << 16 | flags, keys, size, keys}}. Loaded,
   a motion becomes MotionHdr: a table of MotionAnim, each a table of MotionTrack of keys; the
   pointers are kept as offsets from the load address (gMotionLoadBase). --- */

typedef struct {
    u8 kind;            /* 0x00 */
    u8 unk1[3];
    u32 count;          /* 0x04 */
    u32 unk8;
    u32 loops;          /* 0x0C */
    f32 loop;           /* 0x10 */
} MotionFile;

typedef struct {
    u32 type;           /* 0x00: bits 16-23: key kind; bit 31: used; low 9 bits: interpolation */
    s32 count;          /* 0x04 */
    s32 size;           /* 0x08 */
} MotionFileTrack;

typedef struct {
    u8 kind;            /* 0x00: 0x11-0x13, 0x21-0x23 (0x20: none) */
    u8 interp;          /* 0x01 */
    u16 n;              /* 0x02 */
    u32 keys;           /* 0x04 */
} MotionTrack;

typedef struct {
    u16 flags;          /* 0x00: 0x1000, 0x2000: the file's kind */
    u16 n;              /* 0x02 */
    u32 tracks;         /* 0x04 */
} MotionAnim;

typedef struct {
    u16 flags;          /* 0x00: 0x8000 loops */
    s16 n;              /* 0x02 */
    f32 start;          /* 0x04 */
    f32 end;            /* 0x08 */
    f32 loop;           /* 0x0C */
    u32 anims;          /* 0x10 */
    s32 unk14;
    s32 size;           /* 0x18 */
    s32 unk1C;
} MotionHdr;

s32 plAANGetModelNum(void *p);
f32 plGetFcurveStartTime(MotionTrack *t);
f32 plGetFcurveTime(MotionTrack *t);

s32 plGetMotionSizeFromAAN(MotionFileTrack *m);
void plCreateMotionFromAAN(MotionAnim *a, void *p, s32 n);
f32 plAANGetMotionEndTime(MotionAnim *a);
f32 plAANGetMotionStartTime(MotionAnim *a);
void plCreateMotionFromAANSub_SRT(void *p, MotionAnim *a, MotionFileTrack *m, s32 unused);
void plCreateFcurveDataAAN(MotionFileTrack *t, MotionTrack *k);
void plCreateFcurveDataAAN_Linear(MotionFileTrack *t, MotionTrack *k);
void plCreateFcurveDataAAN_Hermite(MotionFileTrack *t, MotionTrack *k);
void plCreateFcurveDataAAN_Complex(MotionFileTrack *t, MotionTrack *k);
void plCreateFcurveDataAAN_LinearShort(MotionFileTrack *t, MotionTrack *k);
void plCreateFcurveDataAAN_HermiteShort(MotionFileTrack *t, MotionTrack *k);
void plCreateFcurveDataAAN_ComplexShort(MotionFileTrack *t, MotionTrack *k);

typedef struct {
    s16 id;             /* 0x00 */
    s16 unk2;           /* 0x02 */
    s16 unk4;
    s16 child;          /* 0x06: -1: none */
    s16 sibling;        /* 0x08 */
    s16 unkA;           /* 0x0A */
    u8 unkC[4];
    f32 m[3][4];        /* 0x10 */
} SkelBone;

typedef struct {
    s16 unk0;
    s16 n;              /* 0x02 */
    s32 unk4;           /* 0x04: 0x10 */
    s32 unk8;
    s32 size;           /* 0x0C */
    SkelBone bones[0];  /* 0x10 */
} Skeleton;

typedef struct {
    f32 w[4];
} Qword;

typedef struct {
    s32 type;
    u32 count;          /* 0x04 */
    u32 size;           /* 0x08 */
    u8 data[0];         /* 0x0C */
} WChunk;

typedef struct {
    s32 type;
    u32 count;          /* 0x04 */
    u32 unk8;
    WChunk first[0];    /* 0x0C */
} WChunkFile;

#define WNEXT(c) ((WChunk *)((u8 *)(c) + (c)->size))
WChunk *plAMOGetModelHead(void *p, u32 n);
static WChunk *GetSubDataAMO(WChunkFile *f, s32 type, s32 n);
WChunk *plAMOGetMaterialHead(void *p, u32 n);
WChunk *plAMOGetTextureHead(void *p, u32 n);
static s32 SearchDirectoryAMO(WChunkFile *f, s32 type);
static s32 GetPrimitiveNumAMOModelMesh(WChunkFile *m, u32 n);
static s32 GetMaterialIndexAMOModelMesh(WChunkFile *m, s32 n, s32 k);
static s32 GetAllPrimitiveNumAMOModelMesh(WChunkFile *m);
static s32 GetIndexListDescAMOModelMesh(WChunkFile *m, u32 n);
static WChunkFile *GetFileHeadAMO(void *p);
static s32 GetPrimCullTypeAMOModelMesh(WChunkFile *m, s32 n, s32 k);
static s32 GetPrimVertexIndexAMOModelMesh(WChunkFile *m, s32 n, s32 k, s32 j);

/* A mesh converted for drawing (built in work memory: Options.unk4C + 0x200000 / + 0x240000). */
typedef struct {
    u32 flags;          /* 0x00: 0x100000 primitives carry an index, 0x200000 a type, 0x1000 their words */
    s32 count;          /* 0x04: primitives */
    u16 *prims;         /* 0x08: per primitive: length | 0x8000 (flagged) or 0x4000, then the above */
    u32 format;         /* 0x0C */
    struct MeshVertex *verts; /* 0x10 */
    s32 nverts;         /* 0x14 */
    s32 vertSize;       /* 0x18: bytes */
    s32 primSize;       /* 0x1C: bytes */
    s16 nmats;          /* 0x20: how many materials the part's material list holds (not bones) */
} MeshOut;

typedef struct MeshVertex {
    f32 pos[3];         /* 0x00 */
    f32 normal[3];      /* 0x0C */
    u32 color;          /* 0x18: ARGB */
    f32 uv[2];          /* 0x1C */
    u32 bones;          /* 0x24: four bytes, the first in the top byte */
    u32 weights;        /* 0x28: their weights (0-255, adding up to 255) */
} MeshVertex;           /* 0x2C */

static s32 ConvertModelMeshAMO(MeshOut *out, WChunkFile *m);
s32 plAMOCreateClayFromImage(MeshOut *out, void *p, u32 n);
static s32 CheckMaterialChangeAMO(WChunkFile *m);
static s32 ConvertModelMeshAMO_NormalModel(MeshOut *out, WChunkFile *m);
static s32 ConvertModelMeshAMO_WeightModel(MeshOut *out, WChunkFile *m);

// src: MH1-SYM 0x0018F0B0
/* GetFileHeadAAN: the start of a motion file, which is its header (AAN: motion file).
   Used by the motion file readers below, while a character's or a room's motions load.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
static Chunk *GetFileHeadAAN(void *p) {
    return p;
}

/* GetModelHeadAAN: finds model n's part of a motion file, by stepping over the parts before it (AAN: motion file).
   The motions start 0x14 (20) bytes in, after the file's header. Used while a motion file is read
   (plCreateMotionFromAAN, plGetMotionSetSizeFromAAN), when a character's or a room's motions load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
MotionFileTrack *GetModelHeadAAN(void *p, s32 n) {
    s32 i;
    u8 *h = (u8 *)GetFileHeadAAN(p);
    u8 *c = h + 0x14;
    MotionFileTrack *t = (MotionFileTrack *)(h + 0x14);

    for (i = 0; i < n; i++) {
        c += t->size;
        t = (MotionFileTrack *)c;
    }
    return t;
}

// src: MH1 0x0018F180
/* plGetLoopInfoAan: answers 1 when a motion file loops, with its loop frame in *loop; else 0 (pl: Capcom's shared
   library; AAN: motion file).
   Called by plCreateMotionSetFromAAN, when a character's or a room's motions load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 plGetLoopInfoAan(void *p, f32 *loop) {
    MotionFile *f = (MotionFile *)GetFileHeadAAN(p);

    s32 r;

    if (f->loops != 0) {
        r = 1;
        *loop = f->loop;
    } else {
        *(s32 *)loop = 0;
        r = 0;
    }
    return r;
}

// src: MH1 0x0018F1D0
/* plGetMotionSetSizeFromAAN: adds up the bytes a motion file needs once loaded, a header for each model plus its tracks
   (pl: Capcom's shared library; AAN: motion file).
   The bytes: 0x20 (32) for the set's header and 4 for each model's place in its list, then for each model 8 for its
   header, 8 for each of its tracks, and its keys. Called by plCreateMotionSetFromAAN, when a character's or a room's
   motions load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 plGetMotionSetSizeFromAAN(void *p) {
    MotionFileTrack *m;
    s32 i;
    s32 n = plAANGetModelNum(p);
    s32 size = n * 4 + 0x20;

    for (i = 0; i < n; i++) {
        m = GetModelHeadAAN(p, i);
        size += 8;
        size += m->count * 8;
        size += plGetMotionSizeFromAAN(m);
    }
    return size;
}

/* plCreateMotionSetFromAAN: loads every motion of a motion file into memory at mem, ready to play, and puts its header
   in out (pl: Capcom's shared library; AAN: motion file). It notes each motion's first and last key time and whether it
   loops. Its links are kept as distances from mem, so the block can be moved. Always answers 1.
   Runs when a character's or a room's motions load: convert_raw_curve_set calls it for each motion of the file.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 plCreateMotionSetFromAAN(MotionHdr *out, u32 mem, void *p) {
    s32 i;
    f32 start;
    f32 loop;
    f32 end;
    MotionHdr *h;
    s32 size = plGetMotionSetSizeFromAAN(p);
    f32 v;
    MotionAnim **a;
    s32 n;

    /* Set up the memory the motions go in, and the header. */
    gMotionLoadBase = mem;
    plFCVSetBaseAddress(mem);
    fmsInitialize(&fms, mem, size, 1);
    h = (MotionHdr *)fmsAllocMemory(&fms, 0x20, 0);
    n = plAANGetModelNum(p);
    h->flags = 0;
    h->n = n;
    h->anims = fmsAllocMemory(&fms, n * 4, 0);
    end = 0.0f;
    h->unk14 = 0;
    h->size = size;
    a = (MotionAnim **)h->anims;
    start = D_00239E08;
    /* Each model's motion, keeping the earliest start and latest end. */
    for (i = 0; i < n; i++) {
        *a = (MotionAnim *)fmsAllocMemory(&fms, 8, 0);
        plCreateMotionFromAAN(*a, p, i);
        v = plAANGetMotionEndTime(*a);
        if (v > end) {
            end = v;
        }
        v = plAANGetMotionStartTime(*a);
        if (v < start) {
            start = v;
        }
        a++;
    }
    h->start = start;
    h->end = end;
    /* Whether it loops, and from which frame. */
    if (plGetLoopInfoAan(p, &loop) != 0) {
        h->flags |= 0x8000;
        h->loop = loop;
    } else {
        h->flags &= 0x7FFF;
        *(s32 *)&h->loop = 0;
    }
    /* Turn the links into distances from mem. */
    for (i = 0; i < n; i++) {
        ((u32 *)h->anims)[i] -= gMotionLoadBase;
    }
    h->anims -= gMotionLoadBase;
    *out = *h;
    out->unk14 = mem;
    return 1;
}

/* plCreateMotionFromAAN: loads motion n of a motion file into a, by the file's kind (1 or 2) (pl: Capcom's shared
   library; AAN: motion file).
   Called by plCreateMotionSetFromAAN for each model the file moves, when motions load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void plCreateMotionFromAAN(MotionAnim *a, void *p, s32 n) {
    MotionFileTrack *m;
    MotionFile *f;

    if (plAANGetModelNum(p) < n) {
        return;
    }
    if ((m = GetModelHeadAAN(p, n)) == NULL) {
        return;
    }
    f = (MotionFile *)GetFileHeadAAN(p);
    if (f == NULL) {
        return;
    }
    switch (f->kind) {
    case 1:
        a->flags = 0x1000;
        break;
    case 2:
        a->flags = 0x2000;
        break;
    }
    switch (a->flags & 0xF000) {
    case 0x1000:
    case 0x2000:
        plCreateMotionFromAANSub_SRT(p, a, m, 0);
        break;
    }
}

/* Loads one motion's tracks (SRT: scale, rotate, translate, the three ways a bone can change). Each track used gets its
   keys and its way of moving between keys (one of nine); tracks not used are marked kind 0x20.
   Called by plCreateMotionFromAAN, when motions load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void plCreateMotionFromAANSub_SRT(void *p, MotionAnim *a, MotionFileTrack *m, s32 unused) {
    MotionTrack *tracks;
    MotionFileTrack *t;
    s32 n = m->count;
    MotionTrack *k;
    u32 type;
    s32 i;

    a->n = n;
    tracks = (MotionTrack *)fmsAllocMemory(&fms, n * 8, 0);
    a->tracks = (u32)tracks;
    for (i = 0; i < n; i++) {
        tracks[i].kind = 0x20;
        tracks[i].n = 0;
    }
    t = (MotionFileTrack *)((u8 *)m + 0xC);
    for (i = 0; i < n; i++) {
        type = t->type;
        if (type & 0x80000000) {
            k = &tracks[i];
            plCreateFcurveDataAAN(t, k);
            switch (type & 0x1FF) {
            case 1:
                k->interp = 0;
                break;
            case 2:
                k->interp = 1;
                break;
            case 4:
                k->interp = 2;
                break;
            case 8:
                k->interp = 3;
                break;
            case 0x10:
                k->interp = 4;
                break;
            case 0x20:
                k->interp = 5;
                break;
            case 0x40:
                k->interp = 6;
                break;
            case 0x80:
                k->interp = 7;
                break;
            case 0x100:
                k->interp = 8;
                break;
            }
        }
        t = (MotionFileTrack *)((u8 *)t + t->size);
    }
    a->tracks -= gMotionLoadBase;
}

// src: MH1 0x0018F9F0
/* plCreateFcurveDataAAN: copies one track's keys out of a motion file, using the copier for its key format (pl:
   Capcom's shared library; Fcurve: a track of keys over time; AAN: motion file). The formats: straight lines, smooth
   curves (hermite) or both (complex), each kept either as decimal numbers (4 bytes each) or as short whole numbers (2
   bytes each, the "Short" forms).
   Called by plCreateMotionFromAANSub_SRT for each track, when motions load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void plCreateFcurveDataAAN(MotionFileTrack *t, MotionTrack *k) {
    switch ((t->type & 0xFF0000) >> 16) {
    case 0x21:
        plCreateFcurveDataAAN_Linear(t, k);
        break;
    case 0x22:
        plCreateFcurveDataAAN_Hermite(t, k);
        break;
    case 0x23:
        plCreateFcurveDataAAN_Complex(t, k);
        break;
    case 0x11:
        plCreateFcurveDataAAN_LinearShort(t, k);
        break;
    case 0x12:
        plCreateFcurveDataAAN_HermiteShort(t, k);
        break;
    case 0x13:
        plCreateFcurveDataAAN_ComplexShort(t, k);
        break;
    }
}

// src: MH1 0x0018FAC0
/* plCreateFcurveDataAAN_Linear: copies a track's straight-line keys (a time and a value each, decimal numbers of 4
   bytes) into new key
   memory (pl: Capcom's shared library; Fcurve: a track of keys over time; AAN: motion file).
   Called by plCreateFcurveDataAAN, when motions load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void plCreateFcurveDataAAN_Linear(MotionFileTrack *t, MotionTrack *k) {
    f32 *src = (f32 *)((u8 *)t + 0xC);
    f32 *dst;
    s32 i;

    k->kind = 0x21;
    k->interp = 0;
    k->n = t->count;
    dst = (f32 *)fmsAllocMemory(&fms, k->n * 8, 0);
    k->keys = (u32)dst;
    for (i = 0; i < k->n; i++) {
        dst[0] = src[0];
        dst[1] = src[1];
        src += 2;
        dst += 2;
    }
    k->keys -= gMotionLoadBase;
}

// src: MH1 0x0018FB70
/* plCreateFcurveDataAAN_Hermite: copies a track's smooth-curve keys (four decimal numbers of 4 bytes each) into new
   key memory
   (pl: Capcom's shared library; Fcurve: a track of keys over time; AAN: motion file).
   Called by plCreateFcurveDataAAN, when motions load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void plCreateFcurveDataAAN_Hermite(MotionFileTrack *t, MotionTrack *k) {
    f32 *src = (f32 *)((u8 *)t + 0xC);
    f32 *dst;
    s32 i;

    k->kind = 0x22;
    k->interp = 0;
    k->n = t->count;
    dst = (f32 *)fmsAllocMemory(&fms, k->n * 16, 0);
    k->keys = (u32)dst;
    for (i = 0; i < k->n; i++) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        src += 4;
        dst += 4;
    }
    k->keys -= gMotionLoadBase;
}

// src: MH1 0x0018FC30
/* plCreateFcurveDataAAN_Complex: copies a track's keys of either kind (five numbers of 4 bytes each) into new key
   memory
   (pl: Capcom's shared library; Fcurve: a track of keys over time; AAN: motion file).
   Called by plCreateFcurveDataAAN, when motions load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void plCreateFcurveDataAAN_Complex(MotionFileTrack *t, MotionTrack *k) {
    f32 *src = (f32 *)((u8 *)t + 0xC);
    f32 *dst;
    s32 i;

    k->kind = 0x23;
    k->interp = 0;
    k->n = t->count;
    dst = (f32 *)fmsAllocMemory(&fms, k->n * 20, 0);
    k->keys = (u32)dst;
    for (i = 0; i < k->n; i++) {
        ((u32 *)dst)[0] = ((u32 *)src)[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        src += 5;
        dst += 5;
    }
    k->keys -= gMotionLoadBase;
}

// src: MH1 0x0018FD00
/* plCreateFcurveDataAAN_LinearShort: copies a track's straight-line keys, kept as short whole numbers (2 bytes
   each), into new key memory (pl: Capcom's
   shared library; Fcurve: a track of keys over time; AAN: motion file).
   Called by plCreateFcurveDataAAN, when motions load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void plCreateFcurveDataAAN_LinearShort(MotionFileTrack *t, MotionTrack *k) {
    u16 *src = (u16 *)((u8 *)t + 0xC);
    u16 *dst;
    s32 i;

    k->kind = 0x11;
    k->interp = 0;
    k->n = t->count;
    dst = (u16 *)fmsAllocMemory(&fms, k->n * 4, 0);
    k->keys = (u32)dst;
    for (i = 0; i < k->n; i++) {
        dst[0] = src[0];
        dst[1] = src[1];
        src += 2;
        dst += 2;
    }
    k->keys -= gMotionLoadBase;
}

// src: MH1 0x0018FDB0
/* plCreateFcurveDataAAN_HermiteShort: copies a track's smooth-curve keys, kept as short whole numbers (2 bytes
   each), into new key memory (pl: Capcom's
   shared library; Fcurve: a track of keys over time; AAN: motion file).
   Called by plCreateFcurveDataAAN, when motions load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void plCreateFcurveDataAAN_HermiteShort(MotionFileTrack *t, MotionTrack *k) {
    u16 *src = (u16 *)((u8 *)t + 0xC);
    u16 *dst;
    s32 i;

    k->kind = 0x12;
    k->interp = 0;
    k->n = t->count;
    dst = (u16 *)fmsAllocMemory(&fms, k->n * 8, 0);
    k->keys = (u32)dst;
    for (i = 0; i < k->n; i++) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        src += 4;
        dst += 4;
    }
    k->keys -= gMotionLoadBase;
}

// src: MH1 0x0018FE70
/* plCreateFcurveDataAAN_ComplexShort: copies a track's keys of either kind, six short whole numbers (2 bytes each) a
   key, into new key memory (pl: Capcom's
   shared library; Fcurve: a track of keys over time; AAN: motion file).
   Called by plCreateFcurveDataAAN, when motions load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void plCreateFcurveDataAAN_ComplexShort(MotionFileTrack *t, MotionTrack *k) {
    u16 *src = (u16 *)((u8 *)t + 0xC);
    u16 *dst;
    s32 i;

    k->kind = 0x13;
    k->interp = 0;
    k->n = t->count;
    dst = (u16 *)fmsAllocMemory(&fms, k->n * 12, 0);
    k->keys = (u32)dst;
    for (i = 0; i < k->n; i++) {
        *(u32 *)dst = *(u32 *)src;
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        src += 6;
        dst += 6;
    }
    k->keys -= gMotionLoadBase;
}

// src: MH1 0x0018FF40
/* plAANGetMotionEndTime: the latest end time among a motion's tracks (pl: Capcom's shared library; AAN: motion file).
   Called by plCreateMotionSetFromAAN, when motions load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
f32 plAANGetMotionEndTime(MotionAnim *a) {
    f32 t = 0.0f;
    f32 v;
    s32 i;

    for (i = 0; i < (s16)a->n; i++) {
        v = plGetFcurveTime((MotionTrack *)(a->tracks + gMotionLoadBase) + i);
        if (v > t) {
            t = v;
        }
    }
    return t;
}

// src: MH1 0x0018FFE0
/* plAANGetMotionStartTime: the earliest start time among a motion's tracks (pl: Capcom's shared library; AAN: motion
   file).
   It starts from a very large time (D_00239E08) so any track's start is earlier. Called by plCreateMotionSetFromAAN,
   when motions load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
f32 plAANGetMotionStartTime(MotionAnim *a) {
    f32 t = D_00239E08;
    f32 v;
    s32 i;

    for (i = 0; i < (s16)a->n; i++) {
        v = plGetFcurveStartTime((MotionTrack *)(a->tracks + gMotionLoadBase) + i);
        if (v < t) {
            t = v;
        }
    }
    return t;
}

// src: MH1 0x00190080
/* plAANGetModelNum: how many models a motion file moves (pl: Capcom's shared library; Num: count; AAN: motion file).
   Used while a motion file is read, when a character's or a room's motions load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 plAANGetModelNum(void *p) {
    return GetFileHeadAAN(p)->count;
}

// src: MH1 0x001900A0
/* plAHIGetModelNum: how many models (bones) a skeleton file holds, not counting its end marker: when the top bit of
   the file's flags is set (0x80000000), its last chunk is the marker and is left out (pl: Capcom's shared library;
   Num: count; AHI: skeleton file).
   Runs when a model's skeleton loads: a body's bones, a door's, an effect's, a room object's (the loaders in
   motionload.c).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 plAHIGetModelNum(void *p) {
    ChunkFile *f = GetFileHeadAHI(p);
    s32 n = f->count;

    if (f->flags & 0x80000000) {
        n--;
    }
    return n;
}

// src: MH1 0x001900E0
/* plAHIGetTreeNum: how many bone trees a skeleton file holds (pl: Capcom's shared library; Num: count; AHI: skeleton
   file).
   Runs when a model's skeleton loads (the loaders in motionload.c and plCreateInitMotionSetFromAHI).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 plAHIGetTreeNum(ChunkFile *f) {
    Chunk *c = GetDataHeadAHI(f, 0);

    if (c != NULL) {
        return c->count;
    }
    return 0;
}

// src: MH1 0x00190110
/* plAHIGetTreeRootModel: the bone at the root of bone tree n, or -1 when there is none (pl: Capcom's shared library;
   AHI: skeleton file).
   Runs when a model's skeleton loads (the loaders in motionload.c and plCreateInitMotionSetFromAHI).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 plAHIGetTreeRootModel(ChunkFile *f, u32 n) {
    Chunk *c = GetDataHeadAHI(f, 0);

    if (c != NULL && n < c->count) {
        return ((s32 *)c->data)[n];
    }
    return -1;
}

// src: MH1 0x00190170
/* plAHIGetTreeModelNum: how many bones bone tree n has (pl: Capcom's shared library; Num: count; AHI: skeleton file).
   Used by plCreateInitMotionSetFromAHI and plGetInitMotionSetSizeFromAHI, when a skeleton loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 plAHIGetTreeModelNum(ChunkFile *f, u32 n) {
    return plAHIGetTreeModelNum2(f, plAHIGetTreeRootModel(f, n));
}

// src: MH1 0x001901A0
/* plAHIGetTreeModelNum2: how many bones hang below one bone, itself included (pl: Capcom's shared library; Num: count;
   AHI: skeleton file).
   It sets the shared counter tree_model_num to 0, lets GetTreeModelNum add one for each bone, and answers the count.
   Called by plAHIGetTreeModelNum, when a skeleton loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 plAHIGetTreeModelNum2(ChunkFile *f, s32 bone) {
    tree_model_num = 0;
    GetTreeModelNum(f, bone);
    return tree_model_num;
}

// src: MH1 0x001901C0
/* GetTreeModelNum: counts one for this bone, then goes on through its child and its sibling (the next bone at the same
   level), adding to the count.
   A bone's data holds its child's number third (b[2]) and its sibling's fourth (b[3]); -1 is none. Called by
   plAHIGetTreeModelNum2, and by itself, when a skeleton loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static void GetTreeModelNum(ChunkFile *f, s32 bone) {
    s32 *b;

    tree_model_num++;
    b = GetModelDataAHI(f, bone);
    if (b[2] != -1) {
        GetTreeModelNum(f, b[2]);
    }
    if (b[3] != -1) {
        GetTreeModelNum(f, b[3]);
    }
}

// src: MH1-SYM 0x00190230
/* GetFileHeadAHI: the start of a skeleton file, which is its header (AHI: skeleton file).
   Used by the skeleton file readers below, when a model's skeleton loads.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
static ChunkFile *GetFileHeadAHI(void *p) {
    return p;
}

// src: MH1-SYM 0x00190240
/* GetDataHeadAHI: finds the first chunk of the type in a skeleton file, or nothing (NULL, an empty address) when there
   is none (AHI: skeleton file).
   Used by plAHIGetTreeNum and plAHIGetTreeRootModel, when a skeleton loads.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
Chunk *GetDataHeadAHI(ChunkFile *f, s32 type) {
    u32 i;
    u32 n = GetFileHeadAHI(f)->count;

    f = (ChunkFile *)f->first;
    for (i = 0; i < n; i++) {
        if (((Chunk *)f)->type == type) {
            return (Chunk *)f;
        }
        f = (ChunkFile *)NEXT_CHUNK((Chunk *)f);
    }
    return NULL;
}

// src: MH1-SYM 0x001902B0
/* GetModelDataHeadAHI: finds bone chunk n of a skeleton file, counting only the chunks whose type is not 0 (AHI:
   skeleton file).
   Used by GetModelDataAHI, when a skeleton loads.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
Chunk *GetModelDataHeadAHI(ChunkFile *f, u32 n) {
    u32 k = 0;
    u32 i;
    u32 count = GetFileHeadAHI(f)->count;

    if (n < count) {
        f = (ChunkFile *)f->first;
        for (i = 0; i < count; i++) {
            if (((Chunk *)f)->type != 0) {
                if (k == n) {
                    return (Chunk *)f;
                }
                k++;
            }
            f = (ChunkFile *)NEXT_CHUNK((Chunk *)f);
        }
    }
    return NULL;
}

// src: MH1 0x00190340
/* GetModelDataAHI: the data of bone chunk n, or nothing (NULL) when there is no such chunk (AHI: skeleton file).
   Used while a skeleton is read (GetTreeModelNum, plCreateInitMotionSetFromAHI), when a model's skeleton loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static void *GetModelDataAHI(ChunkFile *f, u32 n) {
    Chunk *c = GetModelDataHeadAHI(f, n);

    if (c != NULL) {
        return c->data;
    }
    return NULL;
}

// src: MH1 0x00190370
/* plGetInitMotionSetSizeFromAHI: the bytes one bone tree's starting pose needs: 0x40 a bone and a 16-byte header
   (pl: Capcom's shared library; AHI: skeleton file).
   Called by plCreateInitMotionSetFromAHI, when a skeleton loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 plGetInitMotionSetSizeFromAHI(ChunkFile *f, s32 root) {
    if (root >= plAHIGetTreeNum(f)) {
        return 0;
    }
    return (plAHIGetTreeModelNum(f, root) << 6) + 0x10;
}

/* plCreateInitMotionSetFromAHI: builds bone tree root's starting pose (its skeleton) in out from a skeleton file: each
   bone's number, its child and sibling (counted from the tree's first bone) and its matrix (pl: Capcom's shared
   library; AHI: skeleton file). Each bone also keeps two more numbers from the file (its 18th number in unk2, its 17th
   in unkA; what they hold is not known yet). hdr gets a copy of out's first 16 bytes (its header), with its third
   4-byte number set to out's address. Answers 0 when there is no such tree, else 1.
   Runs when a model's skeleton loads (create_init_motion_set, once for each bone tree).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 plCreateInitMotionSetFromAHI(Qword *hdr, Skeleton *out, ChunkFile *f, s32 root) {
    s32 *src;
    s32 n;
    s32 first;
    SkelBone *b;
    s32 i;
    s32 k;

    if (root >= plAHIGetTreeNum(f)) {
        return 0;
    }
    /* The skeleton's size and bone count; every matrix starts at 0. */
    out->size = plGetInitMotionSetSizeFromAHI(f, root);
    out->n = n = plAHIGetTreeModelNum(f, root);
    b = out->bones;
    out->unk4 = 0x10;
    out->unk8 = 0;
    for (i = 0; i < n; i++) {
        for (k = 0; k < 4; k++) {
            b[i].m[0][k] = 0;
            b[i].m[1][k] = 0;
            b[i].m[2][k] = 0;
        }
    }
    /* Each bone: its links and its matrix from the file. */
    first = plAHIGetTreeRootModel(f, root);
    for (i = 0; i < n; i++) {
        src = GetModelDataAHI(f, i + first);
        b->id = src[0];
        b->unk2 = src[0x11];
        b->child = src[2];
        b->sibling = src[3];
        if (b->child != -1) {
            b->child -= (s16)first;
        }
        if (b->sibling != -1) {
            b->sibling -= (s16)first;
        }
        b->unkA = src[0x10];
        for (k = 0; k < 4; k++) {
            b->m[0][k] = *(f32 *)((s32)src + (k * 4 + 16));
            b->m[1][k] = *(f32 *)((s32)src + (k * 4 + 32));
            b->m[2][k] = *(f32 *)((s32)src + (k * 4 + 48));
        }
        b++;
    }
    *hdr = *(Qword *)out;
    ((Skeleton **)hdr)[2] = out;
    return 1;
}

/* The second kind of chunk file (meshes): word types. Type 2 is the table of meshes (sub-files),
   5 the strips (count = the strip's length), 6 indices, 7 vertices (12 bytes), 8 normals (12),
   10 uvs (8), 11 colors (16), 12 weights, 0x50000 a part's material list, 0xF0000 its draw states (0x48
   bytes), 0x100000 its matrix list (model_2.h names them MODEL_CHUNK_*). */

// src: MH1 0x00190720
/* plAMOGetModelAttribute: copies model n's draw settings (18 numbers of 4 bytes, 0x48 bytes in all) out of a model
   file (pl: Capcom's shared library; AMO: model file). Answers 0 once copied, -1 when the model has none, -2 when
   their version is not 1.
   Runs when a model loads (load_model_parts): a character, a room, an item, an effect.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 plAMOGetModelAttribute(u32 *out, void *p, u32 n) {
    WChunk *c = plAMOGetModelHead(p, n);
    u32 *src;

    if (c->type != 4) {
        return -1;
    }
    c = GetSubDataAMO((WChunkFile *)c, 0xF0000, 0);
    if (c == NULL) {
        return -1;
    }
    src = (u32 *)c->data;
    out[0] = src[0];
    if ((out[0] & 0xFFFF0000) != 0x10000) {
        return -2;
    }
    out[0] = src[0];
    out[1] = src[1];
    out[2] = src[2];
    out[3] = src[3];
    out[4] = src[4];
    out[5] = src[5];
    out[6] = src[6];
    out[7] = src[7];
    out[8] = src[8];
    out[9] = src[9];
    out[10] = src[10];
    out[11] = src[11];
    out[12] = src[12];
    out[13] = src[13];
    out[14] = src[14];
    out[15] = src[15];
    out[16] = src[16];
    out[17] = src[17];
    return 0;
}

// src: MH1 0x00190850
/* plAMOGetModelNum: how many models (parts, each a shape made of triangles) a model file holds (pl: Capcom's shared
   library; Num: count; AMO: model file).
   Runs when a model loads (load_model_parts).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 plAMOGetModelNum(void *p) {
    WChunkFile *f = GetFileHeadAMO(p);
    WChunk *c;

    if (SearchDirectoryAMO(f, 2) != 0) {
        return 0;
    }
    c = GetSubDataAMO(f, 2, 0);
    if (c == NULL) {
        return 0;
    }
    return c->count;
}

// src: MH1 0x00190970
/* plAMOGetMaterialNum: how many materials (a surface's look: colour, texture, shine) a model file holds (pl: Capcom's
   shared library; Num: count; AMO: model file).
   Runs when a model loads its materials (load_model_materials).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 plAMOGetMaterialNum(void *p) {
    WChunkFile *f = GetFileHeadAMO(p);
    WChunk *c;

    if (SearchDirectoryAMO(f, 9) != 0) {
        return 0;
    }
    c = GetSubDataAMO(f, 9, 0);
    if (c == NULL) {
        return 0;
    }
    return c->count;
}

// src: PAL-SERVER 0x0019A110 GUESS (confidence: medium)
/* plAMOGetMaterialData: the data of material n of a model file, or nothing (NULL) when there is none (pl: Capcom's
   shared library; AMO: model file).
   Runs when a model loads its materials (load_model_materials).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
void *plAMOGetMaterialData(void *p, u32 n) {
    WChunk *c = plAMOGetMaterialHead(p, n);

    if (c == NULL) {
        return NULL;
    }
    return c->data;
}

// src: MH1-SYM 0x00190C70
/* plAMOGetTextureData: the picture data of texture n in a model file, or nothing (NULL) when it is missing (pl:
   Capcom's shared
   library; AMO: model file).
   Runs when a model loads its materials and pictures (load_model_materials).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
void *plAMOGetTextureData(void *p, u32 n) {
    WChunk *c = plAMOGetTextureHead(p, n);

    if (c == NULL) {
        return NULL;
    }
    return c->data;
}

// src: MH1 0x00190CA0
/* plAMOGetMaterialListNum: how many entries mesh n's material list has (chunk 0x50000); 0 when it has none (pl:
   Capcom's shared library; Num: count; AMO: model file).
   Runs when a model loads (load_model_parts, plAMOCreateClayFromImage).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 plAMOGetMaterialListNum(void *p, u32 n) {
    WChunk *c = plAMOGetModelHead(p, n);

    if (c == NULL) {
        return 0;
    }
    c = GetSubDataAMO((WChunkFile *)c, 0x50000, 0);
    if (c == NULL) {
        return 0;
    }
    return c->count;
}

// src: MH1-SYM 0x00190E20
/* GetFileHeadAMO: the header of a model file (the file itself) (AMO: model file).
   Used by the model file readers here, when a model loads.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
static WChunkFile *GetFileHeadAMO(void *p) {
    return p;
}

// src: MH2 0x002F6FA0
// src: MH1 0x00190E30
/* SearchDirectoryAMO: answers 0 when the chunk has a child chunk of the type, else -1 (AMO: model file).
   Used by the model file readers here, when a model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 SearchDirectoryAMO(WChunkFile *f, s32 type) {
    WChunk *c = (WChunk *)f;   /* walks the children, starting from f (as the original's code does) */
    u32 i = 0;
    u32 count = c->count;

    for (c = c + 1; i < count; i++) {
        if (c->type == type) {
            return 0;
        }
        c = WNEXT(c);
    }
    return -1;
}

// src: MH2 0x002F7000
// src: MH1 0x00190E90
/* GetSubDataAMO: finds the chunk's n-th child of the type (of any type for type -1), or NULL when there is none (AMO:
   model file). It and the functions using it are private to this file (static), as the original's code shows (see
   model_file.c).
   Used by every mesh reader below, when a model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static WChunk *GetSubDataAMO(WChunkFile *f, s32 type, s32 n) {
    s32 i;
    s32 count;
    WChunk *c = (WChunk *)f;   /* walks the children, starting from f (as the original's code does) */

    if (type != -1) {
        count = c->count;
        i = 0;
        for (c = c + 1; i < count; i++) {
            if (c->type == type) {
                if (n == 0) {
                    return c;
                }
                n--;
            }
            c = WNEXT(c);
        }
    } else if ((u32)n < c->count) {
        c = c + 1;
        for (i = 0; i < n; i++) {
            c = WNEXT(c);
        }
        return c;
    }
    return NULL;
}

// src: MH1 0x00190FC0
/* GetIndexListNumAMOModelMesh: how many strips a mesh has (a strip is a run of triangles that share edges); -1 when
   none (Num: count; AMO: model file).
   Used while a model's meshes are turned into drawing data (ConvertModelMeshAMO_NormalModel and _WeightModel), when a
   model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 GetIndexListNumAMOModelMesh(WChunkFile *m) {
    WChunk *c = GetSubDataAMO(m, 5, 0);

    if (c == NULL) {
        return -1;
    }
    return c->count;
}

/* GetIndexListDescAMOModelMesh: strip n's type (AMO: model file).
   Answers -1 when the mesh has no strip list or no strip n. Used by ConvertModelMeshAMO_WeightModel, when a model
   loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 GetIndexListDescAMOModelMesh(WChunkFile *m, u32 n) {
    WChunk *c = GetSubDataAMO(m, 5, 0);
    s32 i;

    if (c == NULL) {
        return -1;
    }
    if (c->count <= n) {
        return -1;
    }
    c = c + 1;
    for (i = 0; i < (s32)n; i++) {
        c = WNEXT(c);
    }
    return c->type;
}

/* GetPrimitiveNumAMOModelMesh: how many shapes (primitives) strip n holds (Num: count; AMO: model file).
   Used while a model's meshes are turned into drawing data, when a model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 GetPrimitiveNumAMOModelMesh(WChunkFile *m, u32 n) {
    WChunk *c = GetSubDataAMO(m, 5, 0);
    s32 i;

    if (c == NULL) {
        return -1;
    }
    if (c->count <= n) {
        return -1;
    }
    c = c + 1;
    for (i = 0; i < (s32)n; i++) {
        c = WNEXT(c);
    }
    return c->count;
}

/* GetAllPrimitiveNumAMOModelMesh: how many shapes (primitives) all of a mesh's strips hold (Num: count; AMO: model
   file).
   Used while a model's meshes are turned into drawing data, when a model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 GetAllPrimitiveNumAMOModelMesh(WChunkFile *m) {
    u32 n;
    u32 i;
    s32 sum = 0;

    if ((n = GetIndexListNumAMOModelMesh(m)) == -1) {
        return -1;
    }
    for (i = 0; i < n; i++) {
        sum += GetPrimitiveNumAMOModelMesh(m, i);
    }
    return sum;
}

// src: MH1 0x00191270
/* GetVertexNumAMOModelMesh: how many corner points (vertices) a mesh has; -1 when none (Num: count; AMO: model file).
   Used while a model's meshes are turned into drawing data, when a model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 GetVertexNumAMOModelMesh(WChunkFile *m) {
    WChunk *c = GetSubDataAMO(m, 0x70000, 0);

    if (c == NULL) {
        return -1;
    }
    return c->count;
}

/* GetMaterialIndexAMOModelMesh: strip n's k-th material number (AMO: model file).
   Used by CheckMaterialChangeAMO, when a model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 GetMaterialIndexAMOModelMesh(WChunkFile *m, s32 n, s32 k) {
    WChunk *c;
    WChunk *d;
    s32 sum = 0;
    s32 i;

    if (GetIndexListNumAMOModelMesh(m) < n) {
        return -1;
    }
    c = GetSubDataAMO(m, 5, 0);
    if (c == NULL) {
        return -1;
    }
    d = c + 1;
    for (i = 0; i < n; i++) {
        sum += d->count;
        d = WNEXT(d);
    }
    sum += k;
    c = GetSubDataAMO(m, 0x60000, 0);
    if (c == NULL) {
        return -1;
    }
    return ((s32 *)c->data)[sum];
}

/* GetPrimVertexNumAMOModelMesh: how many corner points strip n's k-th shape has (Num: count; AMO: model file).
   Used while a model's meshes are turned into drawing data, when a model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 GetPrimVertexNumAMOModelMesh(WChunkFile *m, s32 n, s32 k) {
    WChunk *c;
    u32 *p;
    u32 len;
    s32 i;

    if (GetIndexListNumAMOModelMesh(m) < n) {
        return -1;
    }
    c = GetSubDataAMO(m, 5, 0);
    if (c == NULL) {
        return -1;
    }
    p = (u32 *)((WChunkFile *)c)->first;
    for (i = 0; i < n; i++) {
        p = (u32 *)WNEXT((WChunk *)p);
    }
    p = (u32 *)((WChunk *)p)->data;
    for (i = 0; i <= k; i++) {
        len = *p & 0x7FFFFFFF;
        p = (u32 *)((u8 *)p + (len * 4 + 4));
    }
    return len;
}

/* GetPrimCullTypeAMOModelMesh: strip n's k-th shape's cull mark: the top bit (0x80000000) of the shape's first
   number, which also holds its length in the lower bits; culling is leaving out the back of a shape (AMO: model
   file). -1 when there is no such strip.
   Used while a model's meshes are turned into drawing data, when a model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 GetPrimCullTypeAMOModelMesh(WChunkFile *m, s32 n, s32 k) {
    WChunk *c;
    u32 *p;
    u32 flag;
    s32 i;

    if (GetIndexListNumAMOModelMesh(m) < n) {
        return -1;
    }
    c = GetSubDataAMO(m, 5, 0);
    if (c == NULL) {
        return -1;
    }
    p = (u32 *)((WChunkFile *)c)->first;
    for (i = 0; i < n; i++) {
        p = (u32 *)WNEXT((WChunk *)p);
    }
    p = (u32 *)((WChunk *)p)->data;
    for (i = 0; i <= k; i++) {
        flag = *p & 0x80000000;
        p = (u32 *)((u8 *)p + ((*p & 0x7FFFFFFF) * 4 + 4));
    }
    return flag != 0;
}

/* GetPrimVertexIndexAMOModelMesh: strip n's k-th shape's j-th corner point number (AMO: model file).
   Called by ConvertModelMeshAMO_NormalModel and _WeightModel, when a model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 GetPrimVertexIndexAMOModelMesh(WChunkFile *m, s32 n, s32 k, s32 j) {
    WChunk *c;
    u32 *p;
#ifndef VERSION_F2_PAL
    u32 *q;
#endif
    s32 i;

    if (GetIndexListNumAMOModelMesh(m) < n) {
        return -1;
    }
    c = GetSubDataAMO(m, 5, 0);
    if (c == NULL) {
        return -1;
    }
    p = (u32 *)((WChunkFile *)c)->first;
    for (i = 0; i < n; i++) {
        p = (u32 *)WNEXT((WChunk *)p);
    }
    p = (u32 *)((WChunk *)p)->data;
    for (i = 0; i < k; i++) {
        p = (u32 *)((u8 *)p + ((*p & 0x7FFFFFFF) * 4 + 4));
    }
#ifndef VERSION_F2_PAL
    q = p + 1;
#endif
    if (j >= (s32)(*p & 0x7FFFFFFF)) {
        return -1;
    }
#ifdef VERSION_F2_PAL
    return p[j + 1];
#else
    return q[j];
#endif
}

/* GetVertexAMOModelMesh: corner point n's place (three numbers) (AMO: model file).
   Used while a model's meshes are turned into drawing data, when a model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static f32 *GetVertexAMOModelMesh(WChunkFile *m, s32 n) {
    WChunk *c = GetSubDataAMO(m, 0x70000, 0);

    if (c == NULL) {
        return NULL;
    }
    return (f32 *)c->data + n * 3;
}

/* GetNormalAMOModelMesh: corner point n's normal: the way the surface faces there, for lighting (AMO: model file).
   Used while a model's meshes are turned into drawing data, when a model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static f32 *GetNormalAMOModelMesh(WChunkFile *m, s32 n) {
    WChunk *c = GetSubDataAMO(m, 0x80000, 0);

    if (c == NULL) {
        return NULL;
    }
    return (f32 *)c->data + n * 3;
}

/* GetStAMOModelMesh: corner point n's texture place (S and T, also called U and V: where on the picture it sits) (AMO:
   model file).
   Used while a model's meshes are turned into drawing data, when a model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static f32 *GetStAMOModelMesh(WChunkFile *m, s32 n) {
    WChunk *c = GetSubDataAMO(m, 0xA0000, 0);

    if (c == NULL) {
        return NULL;
    }
    return (f32 *)c->data + n * 2;
}

/* GetVertexColorAMOModelMesh: corner point n's colour (AMO: model file).
   Used while a model's meshes are turned into drawing data, when a model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static f32 *GetVertexColorAMOModelMesh(WChunkFile *m, s32 n) {
    WChunk *c = GetSubDataAMO(m, 0xB0000, 0);

    if (c == NULL) {
        return NULL;
    }
    return (f32 *)c->data + n * 4;
}

/* GetWeightNumAMOModelMesh: how many bones pull on corner point n (its weights) (Num: count; AMO: model file).
   Used by ConvertModelMeshAMO_WeightModel, when a bending model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 GetWeightNumAMOModelMesh(WChunkFile *m, s32 n) {
    WChunk *c = GetSubDataAMO(m, 0xC0000, 0);
    s32 *p;
    s32 i;
    s32 k;

    if (c == NULL) {
        return -1;
    }
    p = (s32 *)c->data;
    for (i = 0; i < n; i++) {
        k = *p;
        p++;
        p += k * 2;
    }
    return *p;
}

/* GetWeightAMOModelMesh: corner point n's k-th weight: a bone and how much it pulls (AMO: model file).
   Used by ConvertModelMeshAMO_WeightModel, when a bending model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 *GetWeightAMOModelMesh(WChunkFile *m, s32 n, s32 k) {
    WChunk *c = GetSubDataAMO(m, 0xC0000, 0);
    s32 *p;
    s32 i;
    s32 j;

    if (c == NULL) {
        return NULL;
    }
    p = (s32 *)c->data;
    for (i = 0; i < n; i++) {
        j = *p;
        p++;
        p += j * 2;
    }
    if (k >= *p) {
        return NULL;
    }
    p++;
    p += k * 2;
    return p;
}

// src: PAL-SERVER 0x0019AAF0 GUESS (confidence: medium)
/* plAMOCreateClayFromImage: converts mesh n of a model file into the form the drawing code uses ("clay"); only meshes
   of type 4 are converted, types 3, 6, 7 and 8 are left (pl: Capcom's shared library; AMO: model file).
   Runs when a model loads (load_model_parts), once for each of its meshes.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
s32 plAMOCreateClayFromImage(MeshOut *out, void *p, u32 n) {
    WChunk *c;
    WChunk *m;

    GetFileHeadAMO(p); /* the original passes p on, not the result */
    c = GetSubDataAMO(p, 2, 0);
    if (c == NULL) {
        return 0;
    }
    if (c->count <= n) {
        return 0;
    }
    if ((m = plAMOGetModelHead(p, n)) == NULL) {
        return 0;
    }
    switch (m->type) {
    case 3:
    case 6:
    case 7:
    case 8:
        return 0;
    case 4:
        out->nmats = plAMOGetMaterialListNum(p, n);
        return ConvertModelMeshAMO(out, (WChunkFile *)m);
    }
    return 0;
}

/* ConvertModelMeshAMO: converts a mesh, as a model whose corners follow bones (weights) or a plain one (AMO: model
   file).
   Called by plAMOCreateClayFromImage, when a model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 ConvertModelMeshAMO(MeshOut *out, WChunkFile *m) {
    if (SearchDirectoryAMO(m, 0xC0000) != 0) {
        return ConvertModelMeshAMO_NormalModel(out, m);
    }
    return ConvertModelMeshAMO_WeightModel(out, m);
}

/* CheckMaterialChangeAMO: answers 1 when the mesh's strips use more than one material (not all the same as strip 0's
   first), else 0 (AMO: model file).
   Used while a model's meshes are turned into drawing data, when a model loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
static s32 CheckMaterialChangeAMO(WChunkFile *m) {
    s32 i;
    s32 k;
    s32 n;
    s32 count;
    s32 first;

    first = GetMaterialIndexAMOModelMesh(m, 0, 0);
    n = GetIndexListNumAMOModelMesh(m);
    for (i = 0; i < n; i++) {
        count = GetPrimitiveNumAMOModelMesh(m, i);
        for (k = 0; k < count; k++) {
            if (first != GetMaterialIndexAMOModelMesh(m, i, k)) {
                return 1;
            }
        }
    }
    return 0;
}

#pragma push
#pragma optimization_level 4
/* ConvertModelMeshAMO_WeightModel: converts a mesh whose corners follow bones, for a character that bends (AMO: model
   file). The shapes go into a list of short whole numbers (2 bytes each); each corner becomes a drawing corner
   (MeshVertex: 0x2C bytes) with its place, facing, texture place, colour, and up to four bones with their pulls
   (0-255, the last bone used taking what rounding left). Answers 0 when a part is too big (over 0x40000 bytes,
   256 KB) or there is no work memory; else 1.
   Called by ConvertModelMeshAMO, when a bending model (a character) loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   match: the file is built with the original's compiler version (3.0b38) and this function with its own
   setting; the steps follow Monster Hunter 2's same routine (Mesh_BuildSkinned in mh2-decomp). With other settings or
   another order the rebuilt code differs.

   Games: Both games.
   Versions: Japanese. */
static s32 ConvertModelMeshAMO_WeightModel(MeshOut *out, WChunkFile *m) {
    s32 i;
    s32 k;
    s32 j;
    s32 nprims;
    s32 n;
    u8 *c;
    s32 type;
    s32 total;
    s32 size;
    s32 last;
    s32 len;
    s32 w[4];
    f32 *f;
    s32 *wt;
    s32 bones[4];
    s32 nstrips;

    SearchDirectoryAMO(m, 0xA0000);
    out->flags = 0x221000;
    /* Count the strips and shapes; note whether they change material. */
    nstrips = GetIndexListNumAMOModelMesh(m);
    out->count = GetAllPrimitiveNumAMOModelMesh(m);
    if (CheckMaterialChangeAMO(m) == 1) {
        out->flags |= 0x100000;
    }
    total = 0;
    for (i = 0; i < nstrips; i++) {
        nprims = GetPrimitiveNumAMOModelMesh(m, i);
        for (k = 0; k < nprims; k++) {
            total += GetPrimVertexNumAMOModelMesh(m, i, k);
        }
    }
    /* The shapes' list size; too big, or no work memory: give up. */
    size = (out->count + total) * 2;
    if (out->flags & 0x100000) {
        size += out->count * 2;
    }
    if (out->flags & 0x200000) {
        size += out->count * 2;
    }
    if (D_0023BAC8 < size) {
        D_0023BAC8 = size;
    }
    if (size > 0x40000) {
        return 0;
    }
    if (gOptions.workMemory == 0) {
        return 0;
    }
    /* Write each shape: its length, its back flag, then its corner numbers. */
    out->prims = (u16 *)(gOptions.workMemory + 0x200000);
    out->primSize = size;
    c = (u8 *)out->prims;
    for (i = 0; i < nstrips; i++) {
        nprims = GetPrimitiveNumAMOModelMesh(m, i);
        type = GetIndexListDescAMOModelMesh(m, i);
        for (k = 0; k < nprims; k++) {
            len = GetPrimVertexNumAMOModelMesh(m, i, k);
            *(u16 *)c = len;
            if (GetPrimCullTypeAMOModelMesh(m, i, k) != 0) {
                *(u16 *)c |= 0x8000;
            } else {
                *(u16 *)c |= 0x4000;
            }
            c += 2;
            if (out->flags & 0x100000) {
                *(u16 *)c = GetMaterialIndexAMOModelMesh(m, i, k);
                c += 2;
            }
            if (out->flags & 0x200000) {
                switch (type) {
                case 0x30000:
                    *(u16 *)c = 0;
                    break;
                case 0x40000:
                    *(u16 *)c = 1;
                    break;
                }
                c += 2;
            }
            if (out->flags & 0x1000) {
                for (j = 0; j < len; j++) {
                    *(u16 *)c = GetPrimVertexIndexAMOModelMesh(m, i, k, j);
                    c += 2;
                }
            }
        }
    }
    out->format = 0x35;
    out->format |= 0x100;
    /* The corners' size; too big, or no work memory: give up. */
    out->nverts = GetVertexNumAMOModelMesh(m);
    size = out->nverts * sizeof(MeshVertex);
    if (D_0023BAC8 < size) {
        D_0023BAC8 = size;
    }
    if (size > 0x40000) {
        return 0;
    }
    if (gOptions.workMemory == 0) {
        return 0;
    }
    /* Each corner: place, facing, texture place, colour. */
    out->verts = (MeshVertex *)(gOptions.workMemory + 0x240000);
    out->vertSize = size;
    c = (u8 *)out->verts;
    for (i = 0; i < out->nverts; i++) {
        f = GetVertexAMOModelMesh(m, i);
        ((MeshVertex *)c)->pos[0] = f[0];
        ((MeshVertex *)c)->pos[1] = f[1];
        ((MeshVertex *)c)->pos[2] = f[2];
        f = GetNormalAMOModelMesh(m, i);
        ((MeshVertex *)c)->normal[0] = f[0];
        ((MeshVertex *)c)->normal[1] = f[1];
        ((MeshVertex *)c)->normal[2] = f[2];
        f = GetStAMOModelMesh(m, i);
        ((MeshVertex *)c)->uv[0] = f[0];
        ((MeshVertex *)c)->uv[1] = f[1];
        f = GetVertexColorAMOModelMesh(m, i);
        ((MeshVertex *)c)->color = ((u32)f[3] << 24) | ((u32)f[0] << 16) | ((u32)f[1] << 8) | (u32)f[2];
        ((MeshVertex *)c)->bones = 0;
        ((MeshVertex *)c)->weights = 0;
        /* Its bones' pulls, out of 255; the last used bone takes what rounding left; empty places close up. */
        n = GetWeightNumAMOModelMesh(m, i);
        w[0] = 0;
        w[1] = 0;
        w[2] = 0;
        w[3] = 0;
        last = 0;
        bones[0] = 0;
        bones[1] = 0;
        bones[2] = 0;
        bones[3] = 0;
        for (k = 0; k < n; k++) {
            wt = GetWeightAMOModelMesh(m, i, k);
            w[k] = (s32)(255.0f * *(f32 *)&wt[1] / 100.0f) & 0xFF;
            if (0 < w[k]) {
                last = k;
            }
            bones[k] = *(u8 *)wt;
        }
        w[last] += 255 - w[0] - w[1] - w[2] - w[3];
        for (k = 0; k < n - 1; k++) {
            if (w[k] == 0) {
                w[k] = w[k + 1];
                bones[k] = bones[k + 1];
                w[k + 1] = 0;
            }
        }
        ((MeshVertex *)c)->weights = (w[0] << 24) | (w[1] << 16) | (w[2] << 8) | w[3];
        ((MeshVertex *)c)->bones = (bones[0] << 24) | (bones[1] << 16) | (bones[2] << 8) | bones[3];
        c += sizeof(MeshVertex);
    }
    return 1;
}
#pragma pop

/* ConvertModelMeshAMO_NormalModel: converts a mesh whose corners do not follow bones, for a thing that does not bend
   (AMO: model file). The shapes go into a list as ConvertModelMeshAMO_WeightModel's (without a type); each corner keeps
   its place, facing, colour and, when the mesh has them, texture places: 0x24 (36) bytes a corner, or 0x1C (28)
   without (the space kept is 36 either way). Answers 0 when a part is too big or there is no work memory; else 1.
   Called by ConvertModelMeshAMO, when a model that does not bend loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Code note: the corner loop is written out once for each layout (with texture places, without) and the steps follow
   Monster Hunter 2's same routine (Mesh_BuildRigid in mh2-decomp), as the original's code needs.

   Games: Both games.
   Versions: Japanese. */
static s32 ConvertModelMeshAMO_NormalModel(MeshOut *out, WChunkFile *m) {
    s32 vi;
    s32 size;
    s32 nstrips;
    s32 i;
    s32 k;
    u16 *p;
    s32 nprims;
    s32 len;
    s32 total;
    s32 uv;
    s32 j;
    u8 *v;
    f32 *f;

    uv = 0;
    if (SearchDirectoryAMO(m, 0xA0000) == 0) {
        uv = 1;
    }
    out->flags = 0x21000;
    /* Count the strips and shapes. */
    nstrips = GetIndexListNumAMOModelMesh(m);
    out->count = GetAllPrimitiveNumAMOModelMesh(m);
    if (CheckMaterialChangeAMO(m) == 1) {
        out->flags |= 0x100000;
    }
    total = 0;
    for (i = 0; i < nstrips; i++) {
        nprims = GetPrimitiveNumAMOModelMesh(m, i);
        for (k = 0; k < nprims; k++) {
            total += GetPrimVertexNumAMOModelMesh(m, i, k);
        }
    }
    /* The shapes' list size; too big, or no work memory: give up. */
    size = (out->count + total) * 2;
    if (out->flags & 0x100000) {
        size += out->count * 2;
    }
    if (D_0023BAC8 < size) {
        D_0023BAC8 = size;
    }
    if (size > 0x40000) {
        return 0;
    }
    if (gOptions.workMemory == 0) {
        return 0;
    }
    /* Write each shape's length, flag and corner numbers. */
    out->prims = (u16 *)(gOptions.workMemory + 0x200000);
    out->primSize = size;
    p = out->prims;
    for (i = 0; i < nstrips; i++) {
        nprims = GetPrimitiveNumAMOModelMesh(m, i);
        for (k = 0; k < nprims; k++) {
            len = GetPrimVertexNumAMOModelMesh(m, i, k);
            *p = len;
            if (GetPrimCullTypeAMOModelMesh(m, i, k) != 0) {
                *p |= 0x8000;
            } else {
                *p |= 0x4000;
            }
            p++;
            if (out->flags & 0x100000) {
                *p++ = GetMaterialIndexAMOModelMesh(m, i, k);
            }
            if (out->flags & 0x1000) {
                for (j = 0; j < len; j++) {
                    *p++ = GetPrimVertexIndexAMOModelMesh(m, i, k, j);
                }
            }
        }
    }
    out->format = 0x25;
    if (uv) {
        out->format |= 0x10;
    }
    /* The corners, with or without texture places. */
    out->nverts = GetVertexNumAMOModelMesh(m);
    size = out->nverts * 0x24;
    if (D_0023BAC8 < size) {
        D_0023BAC8 = size;
    }
    if (size > 0x40000) {
        return 0;
    }
    if (gOptions.workMemory == 0) {
        return 0;
    }
    out->verts = (MeshVertex *)(gOptions.workMemory + 0x240000);
    out->vertSize = size;
    v = (u8 *)out->verts;
    for (vi = 0; vi < out->nverts; vi++) {
        if (uv) {
            f = GetVertexAMOModelMesh(m, vi);
            ((f32 *)v)[0] = f[0];
            ((f32 *)v)[1] = f[1];
            ((f32 *)v)[2] = f[2];
            f = GetNormalAMOModelMesh(m, vi);
            ((f32 *)v)[3] = f[0];
            ((f32 *)v)[4] = f[1];
            ((f32 *)v)[5] = f[2];
            f = GetStAMOModelMesh(m, vi);
            ((f32 *)v)[7] = f[0];
            ((f32 *)v)[8] = f[1];
            f = GetVertexColorAMOModelMesh(m, vi);
            ((u32 *)v)[6] = ((u32)f[3] << 24) | ((u32)f[0] << 16) | ((u32)f[1] << 8) | (u32)f[2];
            v += 0x24;
        } else {
            f = GetVertexAMOModelMesh(m, vi);
            ((f32 *)v)[0] = f[0];
            ((f32 *)v)[1] = f[1];
            ((f32 *)v)[2] = f[2];
            f = GetNormalAMOModelMesh(m, vi);
            ((f32 *)v)[3] = f[0];
            ((f32 *)v)[4] = f[1];
            ((f32 *)v)[5] = f[2];
            f = GetVertexColorAMOModelMesh(m, vi);
            ((u32 *)v)[6] = ((u32)f[3] << 24) | ((u32)f[0] << 16) | ((u32)f[1] << 8) | (u32)f[2];
            v += 0x1C;
        }
    }
    return 1;
}
