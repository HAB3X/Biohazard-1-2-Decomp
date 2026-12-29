/* BOTH GAMES | include > effect.h */
#ifndef EFFECT_H
#define EFFECT_H

#include "common.h"
#include "object.h"

/* The switches (Obj250L.flags) a standard effect starts with. */
#define EFFECT_FLAGS_STANDARD 0x1A193

/* The effects (0x250 bytes): 0xA8 of them in two lists (by list) plus a free list. In a list,
   next/prev link them; in the free list, prev is the next free one. */
typedef struct Obj250L {
    s8 active;            /* 0x000: in use */
    s8 visible;            /* 0x001: visible */
    u8 unk2;            /* 0x002: list + 6 */
    u8 kind;            /* 0x003 */
    u8 unk4;
    u8 unk5;            /* 0x005 */
    u8 unk6;            /* 0x006: its number in the list when made */
    u8 list;            /* 0x007 */
    u8 act[0xC - 8];
    s16 timer0;           /* 0x00C */
    s16 timer1;           /* 0x00E */
    s16 timer2;
    s16 timer3;
    void *update;       /* 0x014 */
    void *draw;         /* 0x018 */
    struct Obj250L *next; /* 0x01C */
    struct Obj250L *prev; /* 0x020 */
    void *target;       /* 0x024 */
    union {
        u8 unk28[0x4];
        struct {
            void *unk_28;            /* 0x28 / 0x28 */
        };
    };
    DrawObjFull *owner; /* 0x02C: drawn only when its owner was */
    u8 unk30;
    u8 nparts;          /* 0x031 */
    u8 unk32[0x38 - 0x32]; /* 0x032: [0] its colour */
    Vec3 pos;           /* 0x038 */
    f32 ofs[3];         /* 0x044: (with mtx) the offset from it */
    Mat44 mtxCopy;        /* 0x050: its own copy of the matrix it follows */
    union {
        struct {
            u8 unk90[2];
            s16 unk92;               /* 0x092 */
            union {
                u8 unk94[0x8];
                struct {
                    s16 unk_94;      /* 0x94 / 0x94 */
                    u8 unk96[2];
                    void *unk98;     /* 0x98 / 0x98 */
                };
            };
            s16 unk9C;               /* 0x09C */
            u8 unk9E[0xA8 - 0x9E];
        };
        struct {
            s16 rot[4];              /* 0x090: its turn about each axis (the fourth is not used) */
            s16 spin[3];             /* 0x098: added to rot each frame (Effect_StepFallAndFade) */
        };
    };
    union {
        f32 scale;                   /* 0x0A8: an older name for fadeLevel */
        f32 fadeLevel;               /* 0x0A8: how solid it is; fades its parts (EFFECT_PLACE_FADE) */
    };
    u8 unkAC[0xB4 - 0xAC];
    Vec3 size;                       /* 0x0B4: multiplies its parts' places and sizes (EFFECT_PLACE_SCALED) */
    union {
        u8 unkC0[0x28];
        struct {
            s32 unk_C0;              /* 0xC0 / 0xC0 */
            union {
                s32 unkC4;           /* 0xC4 / 0xC4 */
                f32 tumbleSpeed;     /* 0xC4 */
            };
            union {
                s32 unkC8;           /* 0xC8 / 0xC8 */
                f32 riseSpeed;       /* 0xC8 */
            };
            u8 unkCC[4];
            f32 unkD0;               /* 0xD0 / 0xD0 */
            u8 unkD4[4];
            f32 boneOfs[3];          /* 0xD8: where on the bone it rides (Leechman_SpawnLeechEffects) */
            u8 unkE4[4];
            f32 unkE8;               /* 0x0E8 */
            union {
                f32 unkEC;           /* 0x0EC */
                f32 toCamera;        /* 0x0EC: how far its parts are drawn nearer the camera (EFFECT_PLACE_TO_CAMERA) */
            };
        };
        struct {
            Vec3 speed;              /* 0xC0: how far it moves each frame */
            Vec3 gain;               /* 0xCC: added to speed each frame; y is the pull down */
            u8 unkD8[0xE4 - 0xD8];
            Vec3 landing;            /* 0xE4: where what it follows ended (Effect_UpdateSpitDrop) */
        };
    };
    union {
        f32 unkF0;                   /* 0x0F0 */
        f32 fadeStep;                /* 0x0F0: (an effect that fades) how much of it goes each frame */
        f32 cameraPull;              /* 0x0F0: (Effect_UpdateDelayed) how far its parts are moved toward the camera */
    };
    union {
        struct {
            u8 unkF4[2];
            s16 unkF6;               /* 0xF6 / 0xF6 */
            u8 unkF8[28];
        };
        u8 partPlaced[32];           /* 0x0F4: by part, whether it was placed this frame */
    };
    s16 partIds[16];    /* 0x114 */
    void *parts[16];    /* 0x134 */
    union {
        u8 unk174[0x1E4 - 0x174];
        struct {
            u8 pad174[0x24];
            f32 shown;               /* 0x198: how much of it shows, from 0 to 1 */
        };
    };
    f32 unk1E4[3];      /* 0x1E4: where it is drawn (Effect_QueuePictureDraw) */
    Mat44 *mtx;         /* 0x1F0: follows this matrix (pos is then an offset) */
    void *unk1F4;       /* 0x1F4 */
    s32 unk1F8;         /* 0x1F8 */
    u8 unk1FC[2];
    u8 unk1FE;                       /* 0x1FE / 0x1FE */
    union {
        s8 unk1FF;                   /* 0x1FF */
        s8 endMode;                  /* 0x1FF: what it does when its time is up: EFFECT_END_ */
    };
    u32 flags;          /* 0x200 */
    s16 id;             /* 0x204 */
    s16 unk206;         /* 0x206 */
    union {
        u8 unk208[0x2C];
        struct {
            f32 unk_208;             /* 0x208 / 0x208 */
            f32 unk20C;              /* 0x20C / 0x20C */
            f32 unk210;              /* 0x210 / 0x210 */
            f32 unk214;              /* 0x214 / 0x214 */
            union {
                u8 unk218[8];
                struct {
                    f32 swingA;      /* 0x218: how far it has swung */
                    f32 swingB;      /* 0x21C: the same in the other direction */
                };
            };
            f32 unk220;              /* 0x220 / 0x220 */
            f32 unk224;              /* 0x224 / 0x224 */
            u8 unk228[12];
        };
        f32 tint[4];                 /* 0x208: red, green, blue and how solid it is (Effect_SetTint) */
    };
    union {
        s32 unk234;                  /* 0x234: (on an item) its id */
        s16 turnEach;                /* 0x234: (on a drop of liquid) its parts' turn about the depth axis each frame */
    };
    u8 unk238[2];
    union {
        s16 unk23A;                  /* 0x23A */
        s16 modelIndex;              /* 0x23A: which loaded model it is drawn with (Effect_FindModelIndex) */
    };
    union {
        s16 unk23C;                  /* 0x23C */
        s16 soundId;                 /* 0x23C: (Effect_UpdateWithSound) the sound it plays */
        s16 tableFlags;              /* 0x23C: (from the effect table) its EFFECT_TABLE_ switches */
    };
    union {
        s16 unk23E;                  /* 0x23E */
        s16 placeFlags;              /* 0x23E: how its parts are placed: EFFECT_PLACE_ switches */
    };
    union {
        s16 unk240;                  /* 0x240 */
        s16 duration;                /* 0x240: (from the effect table) its whole life, in sixtieths of a second */
    };
    u8 unk242[0x250 - 0x242];
} Obj250L;

/* The worker that flips a material's texture through its pictures (Material_AnimateFrames), one per animated texture
   record of the room: how Room_StartTextureEffects fills an effect's record in. */
typedef struct MaterialAnim {
    u8 unk0[8];
    u8 act[4];          /* 0x008: [0] its step */
    s16 timer0;         /* 0x00C: frames until the next picture */
    s16 timer1;         /* 0x00E: frames each picture stays */
    s16 wait;           /* 0x010: frames before it starts */
    u8 unk12[0x13B - 0x12];
    u8 texture;         /* 0x13B: which of the room's animated textures */
    s8 hold;            /* 0x13C: frames each picture stays, as the record gives it */
    u8 first;           /* 0x13D: the run's first picture */
    u8 last;            /* 0x13E: its last */
    u8 current;         /* 0x13F: the one showing */
} MaterialAnim;

#endif
