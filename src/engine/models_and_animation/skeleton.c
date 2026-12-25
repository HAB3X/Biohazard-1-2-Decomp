/* BOTH GAMES | engine > models and animation > skeleton.c */
/* Skeletons: the bones inside every character and monster model, which the motions (animations) move. A skeleton is a
   tree of bones: each bone has a parent (the bone it hangs from), a first child and a next sibling. A bone's ten pose
   values (FlBone.cur) start with its scale (3), its rotation (3 angles, in radians) and its place (3, in game units). A
   matrix is a 4 by 4 table of numbers that holds a move, a turn and a scale at once; multiplying two matrices puts one
   move after the other. Each bone's world matrix places it in the room, its parent's times its own. The bind pose is
   the pose the model was made in; a bone's skinning matrix (its bind pose undone, then its world matrix) moves the
   model's points with the bone. Maya (the modelling program) skeletons apply a parent's scale differently, so most
   steps here have two ways: SI (the scale passed down) and MAYA. These are Capcom's own library functions (fl...).
   Games: Both games.
   Versions: Japanese. */
#include "system.h"
#include "model.h"
#include "ps2mem.h"
#include "vu0.h"
#include "engine_memory_decls.h"

/* A copy of a decoded motion (tmp->data, data->size bytes) in movable memory; its handle. */
typedef struct {
    u8 unk0[0x18];
    u32 size; /* 0x18 */
} MotionData;

typedef struct {
    u8 unk0[0x14];
    MotionData *data; /* 0x14 */
} MotionTmp;

void flCalcTransSISub(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz);
s32 build_bone_list(FlBone **bones, s32 skel, s32 a, s32 mode);
s32 flGetHierarchy3(FlBone *bones, s32 skel, s32 a, s32 mode);
extern f32 flPS2INITMATRIX[4][4];

#define BONE_MATRICES PS2_SPR(0x70003700) /* the skinning matrices, one for each bone, in the scratchpad */

/* A built skeleton and its bones, as BoneDef and SkelHeader in capcom/model_2.h; that header and model.h share an
   include guard, so the two are repeated here. */
typedef struct {
    s16 id;
    u16 layer;          /* 0x02: the motion layer that moves it */
    u8 pad04[2];
    s16 child;          /* 0x06: -1: none */
    s16 next;           /* 0x08: the next sibling; -1: none */
    s16 unkA;
    u8 pad0C[4];
    f32 v[3][4];        /* 0x10: scale, rotation, translation */
} SkelFileBone;         /* 0x40 */

typedef struct {
    s16 unk0;
    s16 n;              /* 0x02: bones */
    s32 headerSize;     /* 0x04 */
    s32 block;          /* 0x08 */
    s32 size;           /* 0x0C: bytes */
    SkelFileBone bones[1];
} SkelFile;

s32 flInitPostureHierarchySISub(FlBone *b, f32 sx, f32 sy, f32 sz, f32 *parent);
s32 flInitPostureHierarchyMAYASub(FlBone *b, f32 sx, f32 sy, f32 sz, f32 *parent);
s32 flGetHierarchyData2(FlBone *b, u8 *skel, s32 i);
void link_bone_list(FlBone **bones, FlBone *b, FlBone *parent);
s32 flInitPostureHierarchySI(FlBone *b);
s32 flInitPostureHierarchyMAYA(FlBone *b);
void flGetHierarchy3_sub(FlBone *bones, FlBone *b, FlBone *parent);
s32 flGetMatrixSI(f32 *m, f32 *v, f32 sx, f32 sy, f32 sz);
s32 flGetMatrixWithoutScale(f32 *m, f32 *v);
s32 flGetMatrixMAYA(f32 *m, f32 *v, f32 sx, f32 sy, f32 sz);

#define MOTION_KIND 0xF000
#define MOTION_FLOAT 0x1000         /* the channels give the values as they are */
#define MOTION_FIXED 0x2000         /* fixed point: angles in 16384ths of a turn, the rest in 16ths */

/* A bone's ten pose values (FlBone.cur): scale, rotation and translation. */
#define POSE_ROTATION_X 3
#define POSE_ROTATION_Y 4
#define POSE_ROTATION_Z 5
#define POSE_VALUES 10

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

extern u8 *gMotionBase; /* the motion being played: the offsets in its tracks count from here */
extern f32 gFixedAngleToRadian; /* 2 pi / 16384: fixed-point motion angles to radians */
f32 flFCVGetValue2(f32 frame, MotionChannel *c, u16 *state);

/* flCreateInitMotionSetHandle: fl stands for Capcom's low-level library.
   Copies a model's skeleton (the model file's header gives where it starts; chunk.c reads that header) into memory of
   its own and returns its handle (the number that names that memory). Runs when a model is loaded (load_model_skeleton
   and the door, effect and object loaders). Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00173A80
s32 flCreateInitMotionSetHandle(u32 *hdr) {
    SkelFile *skel = (SkelFile *)hdr[2];
    s32 h = flPS2GetSystemMemoryHandle(skel->size, 4);
    u8 *dst = (u8 *)flPS2GetSystemBuffAdrs(h);
    u32 i;
    u8 *src = (u8 *)skel;

    for (i = 0; i < skel->size; i++) {
        *dst++ = *src++;
    }
    return h;
}

/* flCreateMotionSetHandle: fl stands for Capcom's low-level library.
   Copies a motion's data block into memory of its own, 4 bytes at a time, and returns its handle. Runs when a motion
   file is unpacked (decode_motion_groups_8 and _20). Name: from Monster Hunter 1's symbol table (File 1's list: same
   place, order and size there; the PAL server project's labels give it too).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x00188A30 GUESS (confidence: medium)
s32 flCreateMotionSetHandle(MotionTmp *tmp) {
    MotionData *d = tmp->data;
    s32 h = flPS2GetSystemMemoryHandle(d->size, 4);
    u32 *dst = (u32 *)flPS2GetSystemBuffAdrs(h);
    u32 i;
    u32 *src = (u32 *)d;

    for (i = 0; i < d->size >> 2; i++) {
        *dst++ = *src++;
    }
    return h;
}

/* flReleaseInitMotionSetHandle: fl stands for Capcom's low-level library.
   Frees the memory of a skeleton handle. Runs when a model is let go. Out: always 1. Name: from Monster Hunter 1's
   symbol table (the same Capcom library).
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00173B90
s32 flReleaseInitMotionSetHandle(s32 handle) {
    flPS2ReleaseSystemMemory(handle);
    return 1;
}

/* flReleaseMotionSetHandle: fl stands for Capcom's low-level library.
   Frees the memory of a motion handle. Runs when a motion is let go. Out: always 1. Name: from Monster Hunter 1's
   symbol table (the same Capcom library).
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00173BB0
s32 flReleaseMotionSetHandle(s32 handle) {
    flPS2ReleaseSystemMemory(handle);
    return 1;
}

/* Works out each bone's skinning matrix (how far the skin near that bone moves with it) for the tree from b and puts
   them in the scratchpad (a small, fast memory at 0x70000000), by bone number. The drawing code (vu1_headers.c, which
   builds the lists the graphics chip draws from) reads them there. Runs every frame while a model whose skin bends with
   its bones is drawn: characters in play (Model_DrawParts), the File 2 model viewer and the lobby's characters. Name:
   from Monster Hunter 1's symbol table (the same Capcom library).

   Code note: the walk through the tree is written with goto; a loop gives a different program.

   Games: Both games.
   Versions: Japanese. */
void flSetSkinTrans(FlBone *b) {
    FlBone *root = b;

/* Visit every bone: this one, then its children, then its siblings, then back up to the parent's next sibling. */
top:
    flmatMul((f32 *)BONE_MATRICES + b->id * 16, b->pose[0], b->world[0]);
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

/* Works out each bone's skinning matrix (its bind pose's inverse times its world matrix: what bends the model's skin to
   the pose) into out, by bone number (16 numbers each), for the tree from b.
   Runs every frame for each character, enemy and lobby figure on screen, before its model is drawn (Model_DrawParts,
   Lobby_DrawAvatarModel, LowZombie_DrawCrowd).
   match: the same walk as flSetSkinTrans.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00173FB0
void flSetSkinTransMatrixList(f32 *out, FlBone *b) {
    FlBone *root = b;

/* The same walk through the tree as flSetSkinTrans. */
top:
    flmatMul(out + b->id * 16, b->pose[0], b->world[0]);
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

/* flSetMatrixList: fl stands for Capcom's low-level library.
   Copies the matrices one part of a model uses (list: how many, then their bone numbers) from mats into the scratchpad,
   one after the other, ready for drawing that part. Runs for each part drawn. Name: from Monster Hunter 1's symbol
   table (the same Capcom library).
   Games: Both games.
   Versions: Japanese. */
void flSetMatrixList(s16 *list, f32 *mats) {
    s32 i = 0;
    s32 n = list[0];
    s16 *p = list + 1;

    for (; i < n; p++, i++) {
        flPS2_Mem_move64((u128 *)(mats + *p * 16), (u128 *)((u8 *)BONE_MATRICES + i * 64), 1);
    }
}

/* Gives how many bones a skeleton handle has (0 for no skeleton). Name: worked out from what it does.
   Called when a model's skeleton loads (load_model_skeleton).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x00189530 GUESS (confidence: medium)
s32 get_skeleton_bone_count(s32 h) {
    SkelFile *s = (SkelFile *)flPS2GetSystemBuffAdrs(h);

    if (s != NULL) {
        return s->n;
    }
    return 0;
}

/* Works out the world matrices of the tree from b under parent, starting at scale 1. The game calls it when it poses a
   model. Name: from Monster Hunter 1's symbol table (the same Capcom library).
   Games: Both games.
   Versions: Japanese. */
void flCalcTransSI(FlBone *b, f32 *parent) {
    flCalcTransSISub(b, parent, 1.0f, 1.0f, 1.0f);
}

/* Works out one bone's world matrix (where the bone sits and faces in the room) and then its children's and
   siblings'. The order: the bone's own scale, its turn, then the parents' scale undone together with its place, then
   its parent's matrix. Children get this bone's scale. Name: from Monster Hunter 1's symbol table (the same Capcom
   library).
   Called each frame a character's bones are worked out, for example while a dog or licker turns its head to you.
   Games: Both games.
   Versions: Japanese. */
void flCalcTransSISub(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz) {
    f32 t[4][4];
    f32 x = b->cur[0][0];
    f32 y = b->cur[0][1];
    f32 z = b->cur[0][2];

    /* Build the matrix: this bone's scale, its turn, the parents' scale undone with its place, then the parent's
       matrix. */
    flmatMakeScale((f32 *)b->world, x, y, z);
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
    /* Then the children (under this bone) and the next sibling (under the same parent). */
    if (b->child != NULL) {
        flCalcTransSISub(b->child, (f32 *)b->world, x, y, z);
    }
    if (b->next != NULL) {
        flCalcTransSISub(b->next, parent, sx, sy, sz);
    }
}

/* Sets up a run of bones from a Maya skeleton (flGetHierarchy3 with mode 1). Runs when a model is loaded. Name: worked
   out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 build_bone_run_maya(FlBone *bones, s32 skel) {
    return flGetHierarchy3(bones, skel, 0, 1);
}

/* flGetHierarchy3: fl stands for Capcom's low-level library.
   Sets up a run of bones (one after the other in memory) from a skeleton handle: cleared, read from the skeleton,
   linked into a tree, and put in the bind pose the SI way (mode 0) or the Maya way (mode 1). Out: always 1. Name: from
   the game's symbols (Monster Hunter 1's symbol table, the same library).
   Games: Both games.
   Versions: Japanese. */
s32 flGetHierarchy3(FlBone *bones, s32 skel, s32 unused, s32 mode) {
    s16 n;
    u8 *s;
    s32 i;

    s = (u8 *)flPS2GetSystemBuffAdrs(skel);
    n = ((SkelFile *)s)->n;
    /* Clear every bone: no links, no motion, no extra steps (cnsFunc), the identity matrix. */
    for (i = 0; i < n; i++) {
        bones[i].nbones = n;
        bones[i].nextIdx = -1;
        bones[i].childIdx = -1;
        bones[i].next = NULL;
        bones[i].child = NULL;
        bones[i].motion = 0;
        bones[i].track = 0;
        bones[i].cnsFunc = 0;
        bones[i].cnsData = 0;
        flmatInit((f32 *)bones[i].local);
    }
    for (i = 0; i < n; i++) {
        flGetHierarchyData2(&bones[i], s, i);
    }
    /* Link the tree from bone 0, then set the bind pose. */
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

/* Links bone b to its parent, and through it its children and siblings, in a run of bones. flGetHierarchy3 calls it
   when a model's skeleton loads. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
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

/* Sets up a Maya skeleton's bones held as a list of bone places (each entry says where in memory one bone is), with
   build_bone_list in mode 1. Name: worked out from what it does.
   Called when a model's skeleton loads.
   Games: Both games.
   Versions: Japanese. */
s32 build_bone_list_maya(FlBone **bones, s32 skel) {
    return build_bone_list(bones, skel, 0, 1);
}

/* As flGetHierarchy3, for bones held as a list of bone places (each entry says where in memory one bone is): cleared,
   read from the skeleton, linked from bone 0, and put in the bind pose (mode 0 SI, 1 Maya). Out: always 1. Name:
   worked out from what it does.
   Called when a model's skeleton loads.
   Games: Both games.
   Versions: Japanese. */
s32 build_bone_list(FlBone **bones, s32 skel, s32 unused, s32 mode) {
    s16 n;
    u8 *s;
    s32 i;

    s = (u8 *)flPS2GetSystemBuffAdrs(skel);
    n = ((SkelFile *)s)->n;
    /* Clear every bone, then read each one from the skeleton. */
    for (i = 0; i < n; i++) {
        bones[i]->nbones = n;
        bones[i]->nextIdx = -1;
        bones[i]->childIdx = -1;
        bones[i]->next = NULL;
        bones[i]->child = NULL;
        bones[i]->motion = 0;
        bones[i]->track = 0;
        bones[i]->cnsFunc = 0;
        bones[i]->cnsData = 0;
        flmatInit((f32 *)bones[i]->local);
    }
    for (i = 0; i < n; i++) {
        flGetHierarchyData2(bones[i], s, i);
    }
    /* Link the tree from bone 0, then set the bind pose. */
    link_bone_list(bones, bones[0], NULL);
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

/* Links bone b to its parent, and through it its children and siblings, for bones held as a list of bone places (each
   entry says where in memory one bone is). Name: worked out from what it does.
   Called when a model's skeleton loads.
   Games: Both games.
   Versions: Japanese. */
void link_bone_list(FlBone **bones, FlBone *b, FlBone *parent) {
    if (parent != NULL) {
        b->parent = parent;
    }
    if (b->childIdx != -1) {
        b->child = bones[b->childIdx];
        link_bone_list(bones, b->child, b);
    }
    if (b->nextIdx != -1) {
        b->next = bones[b->nextIdx];
        link_bone_list(bones, b->next, parent);
    }
}

/* Puts the tree from b in its bind pose the SI way, starting at scale 1. Out: always 1. Name: from Monster Hunter 1's
   symbol table (the same Capcom library).
   Called when a model's skeleton loads.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00174A00
s32 flInitPostureHierarchySI(FlBone *b) {
    return flInitPostureHierarchySISub(b, 1.0f, 1.0f, 1.0f, (f32 *)flPS2INITMATRIX);
}

/* Puts one bone in its bind pose and notes that pose undone (pose), then its children and siblings. The pose values
   come back from the bind values; the children get the parents' scales multiplied together. Out: always 1. Name: from
   Monster Hunter 1's decomp (mh1-xbox).
   Called when a model's skeleton loads.
   Games: Both games.
   Versions: Japanese. */
s32 flInitPostureHierarchySISub(FlBone *b, f32 sx, f32 sy, f32 sz, f32 *parent) {
    f32 m[4][4];
    s32 i;

    for (i = 0; i < POSE_VALUES; i++) {
        (&b->cur[0][0])[i] = (&b->bind[0][0])[i];
    }
    flGetMatrixSI((f32 *)b->local, (f32 *)b->cur, sx, sy, sz);
    flmatMul((f32 *)m, (f32 *)b->local, parent);
    flmatInvert((f32 *)b->pose, (f32 *)m);
    if (b->child != NULL) {
        flInitPostureHierarchySISub(b->child, sx * b->cur[0][0], sy * b->cur[0][1], sz * b->cur[0][2], (f32 *)m);
    }
    if (b->next != NULL) {
        flInitPostureHierarchySISub(b->next, sx, sy, sz, parent);
    }
    return 1;
}

/* Puts the tree from b in its bind pose the Maya way, starting at scale 1. Out: always 1. Name: from Monster Hunter 1's
   symbol table (the same Capcom library).
   Called when a model's skeleton loads.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00174B40
s32 flInitPostureHierarchyMAYA(FlBone *b) {
    return flInitPostureHierarchyMAYASub(b, 1.0f, 1.0f, 1.0f, (f32 *)flPS2INITMATRIX);
}

/* As flInitPostureHierarchySISub, but the bone's own matrix holds only its turn and place; its scale goes into the
   matrix passed to the children instead. Out: always 1. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called when a model's skeleton loads.
   Games: Both games.
   Versions: Japanese. */
s32 flInitPostureHierarchyMAYASub(FlBone *b, f32 sx, f32 sy, f32 sz, f32 *parent) {
    f32 m[4][4];
    f32 t[4][4];
    s32 i;

    for (i = 0; i < POSE_VALUES; i++) {
        (&b->cur[0][0])[i] = (&b->bind[0][0])[i];
    }
    flGetMatrixWithoutScale((f32 *)b->local, (f32 *)b->cur);
    flGetMatrixMAYA((f32 *)t, (f32 *)b->cur, sx, sy, sz);
    flmatMul((f32 *)m, (f32 *)t, parent);
    flmatInvert((f32 *)b->pose, (f32 *)m);
    if (b->child != NULL) {
        flInitPostureHierarchyMAYASub(b->child, sx * b->cur[0][0], sy * b->cur[0][1], sz * b->cur[0][2], (f32 *)m);
    }
    if (b->next != NULL) {
        flInitPostureHierarchyMAYASub(b->next, sx, sy, sz, parent);
    }
    return 1;
}

/* flGetMatrixWithoutScale: fl stands for Capcom's low-level library.
   Builds a matrix from a bone's turn (its values 4 to 6) and place (values 7 to 9), without its scale.
   Out: always 1. Name: from
   Monster Hunter 1's decomp (mh1-xbox).
   Called every frame while bones are posed, and when a skeleton loads.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00174C90
s32 flGetMatrixWithoutScale(f32 *m, f32 *v) {
    flmatInit(m);
    flmatRotXYZ33(m, v[3], v[4], v[5]);
    m[12] = v[6];
    m[13] = v[7];
    m[14] = v[8];
    return 1;
}

/* Builds a bone's matrix the SI way: its scale times the parents' scale, its turn, then the parents' scale undone with
   its place (the bone's values 7 to 9). Out: always 1. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called when a model's skeleton loads.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00174CF0
s32 flGetMatrixSI(f32 *m, f32 *v, f32 sx, f32 sy, f32 sz) {
    f32 r[4][4];
    f32 t[4][4];

    flmatMakeScale(m, v[0] * sx, v[1] * sy, v[2] * sz);
    flmatInit((f32 *)r);
    flmatRotXYZ33((f32 *)r, v[3], v[4], v[5]);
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

/* As flGetMatrixSI, but the bone's own scale is not multiplied by the parents'. Out: always 1. Name: from Monster
   Hunter 1's decomp (mh1-xbox).
   Called when a model's skeleton loads.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00174DE0
s32 flGetMatrixMAYA(f32 *m, f32 *v, f32 sx, f32 sy, f32 sz) {
    f32 r[4][4];
    f32 t[4][4];

    flmatMakeScale(m, v[0], v[1], v[2]);
    flmatInit((f32 *)r);
    flmatRotXYZ33((f32 *)r, v[3], v[4], v[5]);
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

/* flGetHierarchyData2: fl stands for Capcom's low-level library.
   Reads bone i of a skeleton file into b: its numbers, its links (first child, next sibling) and its scale, turn and
   place, as both its bind pose and its pose now. Out: always 1. Name: from Monster Hunter 1's symbol table (the same
   Capcom library).
   Called when a model's skeleton loads.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00174EC0
s32 flGetHierarchyData2(FlBone *b, u8 *skel, s32 i) {
    SkelFileBone *e = ((SkelFile *)skel)->bones;

    e += i;

    b->modelDataId = e->unkA;
    b->id = e->id;
    b->layer = e->layer;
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

/* Works out a bone's pose values at one frame of its motion track (an f-curve: a value that changes over time, kept as
   key points). Runs every frame for each moving bone (anim.c). Plain tracks give the values as they are; fixed-point
   tracks give angles in 16384ths of a turn (turned into radians) and the rest in 16ths. The bind input is not used.
   Out: always 1. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 flGetFcurveValue(MotionTrack *t, f32 *bind, f32 *cur, f32 frame, u16 *state) {
    if (t != NULL) {
        switch (t->flags & MOTION_KIND) {
        case MOTION_FLOAT: {
            /* Plain values: each channel sets one of the bone's ten values. */
            s32 i;
            MotionChannel *c;
            u8 k;

            c = (MotionChannel *)(t->channels + (u32)gMotionBase);
            for (i = 0; i < t->nchannels; i++, c++) {
                k = c->value;
                cur[k] = flFCVGetValue2(frame, c, &state[k]);
            }
            break;
        }
        case MOTION_FIXED: {
            /* Fixed point: angles to radians, the rest divided by 16. */
            u16 k;
            f32 *p;
            MotionChannel *c;
            s32 i;

            c = (MotionChannel *)(t->channels + (u32)gMotionBase);
            for (i = 0; i < t->nchannels; i++, c++) {
                k = c->value;
                p = &cur[k];
                *p = flFCVGetValue2(frame, c, &state[k]);
                switch (k) {
                case POSE_ROTATION_X:
                case POSE_ROTATION_Y:
                case POSE_ROTATION_Z:
                    *p *= gFixedAngleToRadian;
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
