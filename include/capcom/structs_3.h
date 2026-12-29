#ifndef STRUCTS_H
#define STRUCTS_H
/* The records of Capcom's drawing and controller code (the flPS2 functions) that Outbreak uses, from 3rd Strike's
   decomp (sf33rd). */

#include "capcom/plcommon.h"
#include "capcom/libdma_3.h"
#include "capcom/libgraph_4.h"

typedef struct {
    // total size: 0x8
    u8* pFrame;  // offset 0x0, size 0x4
    s32 heapnum; // offset 0x4, size 0x4
} FMS_FRAME;

typedef struct {
    // total size: 0xC
    s16 x;   // offset 0x0, size 0x2
    s16 y;   // offset 0x2, size 0x2
    s16 pow; // offset 0x4, size 0x2
    s16 ang; // offset 0x6, size 0x2
    f32 rad; // offset 0x8, size 0x4
} PAD_STICK;

typedef struct {
    // total size: 0x470
    u32 VideoMode;                    // offset 0x0, size 0x4
    u32 InterlaceMode;                // offset 0x4, size 0x4
    u32 DisplayMode;                  // offset 0x8, size 0x4
    s32 DispWidth;                    // offset 0xC, size 0x4
    s32 DispHeight;                   // offset 0x10, size 0x4
    u32 MAGH;                         // offset 0x14, size 0x4
    u32 FrameBitDepth;                // offset 0x18, size 0x4
    u32 FrameBuffForm;                // offset 0x1C, size 0x4
    u32 FrameBuffPageX;               // offset 0x20, size 0x4
    u32 FrameBuffPageY;               // offset 0x24, size 0x4
    u32 FrameBuffAdrs0;               // offset 0x28, size 0x4
    u32 FrameBuffAdrs1;               // offset 0x2C, size 0x4
    u32 ZBuffBitDepth;                // offset 0x30, size 0x4
    u32 ZBuffForm;                    // offset 0x34, size 0x4
    u32 ZBuffPageX;                   // offset 0x38, size 0x4
    u32 ZBuffPageY;                   // offset 0x3C, size 0x4
    u32 ZBuffAdrs;                    // offset 0x40, size 0x4
    f32 ZBuffMax;                     // offset 0x44, size 0x4
    u32 TextureStartAdrs;             // offset 0x48, size 0x4
    s32 Oddeven;                      // offset 0x4C, size 0x4
    s32 Dbi;                          // offset 0x50, size 0x4
    s32 FrameCount;                   // offset 0x54, size 0x4
    s32 FrameCountNext;               // offset 0x58, size 0x4
    s32 Irq_count;                    // offset 0x5C, size 0x4
    s32 Db_change_enable;             // offset 0x60, size 0x4
    s8 pad64[0xC];                    // offset 0x64, size 0xC
    sceGsDBuffDc Db;                  // offset 0x70, size 0x330
    u32 FrameClearColor;              // offset 0x3A0, size 0x4
    s32 D2dOffsetX;                   // offset 0x3A4, size 0x4
    s32 D2dOffsetY;                   // offset 0x3A8, size 0x4
    s32 ScreenOffsetX;                // offset 0x3AC, size 0x4
    s32 ScreenOffsetY;                // offset 0x3B0, size 0x4
    s32 ScreenDispX;                  // offset 0x3B4, size 0x4
    s32 ScreenDispY;                  // offset 0x3B8, size 0x4
    s32 ScreenAdjustX;                // offset 0x3BC, size 0x4
    s32 ScreenAdjustY;                // offset 0x3C0, size 0x4
    sceDmaChan* DmaChan[10];          // offset 0x3C4, size 0x28
    s32 NowVu1Code;                   // offset 0x3EC, size 0x4
    s32 NowVu1Size;                   // offset 0x3F0, size 0x4
    s32 DrawDisable;                  // offset 0x3F4, size 0x4
    uintptr_t system_memory_start;    // offset 0x3F8, size 0x4
    s32 system_memory_size;           // offset 0x3FC, size 0x4
    u32 SystemStatus;                 // offset 0x400, size 0x4
    s32 SystemIndex;                  // offset 0x404, size 0x4
    uintptr_t SystemTmpBuffStartAdrs; // offset 0x408, size 0x4
    uintptr_t SystemTmpBuffEndAdrs;   // offset 0x40C, size 0x4
    uintptr_t SystemTmpBuffNow;       // offset 0x410, size 0x4
    u32 SystemTmpBuffHandle[2];       // offset 0x414, size 0x8
    u64 RenderTESTStatus1;            // offset 0x420, size 0x8
    u64 RenderTESTStatus2;            // offset 0x428, size 0x8
    u64 RenderZBUFStatus1;            // offset 0x430, size 0x8
    u64 RenderZBUFStatus2;            // offset 0x438, size 0x8
    u64 RenderSCISSORStatus1;         // offset 0x440, size 0x8
    s32 RenderSCISSORValue1[4];       // offset 0x448, size 0x10
    u64 RenderSCISSORStatus2;         // offset 0x458, size 0x8
    s32 RenderSCISSORValue2[4];       // offset 0x460, size 0x10
} FLPS2State;

typedef struct {
    // total size: 0x3C
    u32 channel_id;             // offset 0x0, size 0x4
    u32 queue_size;             // offset 0x4, size 0x4
    s32 handleID;               // offset 0x8, size 0x4
    u32 dma_queue_handle[2];    // offset 0xC, size 0x8
    u32 queue_ctr[2];           // offset 0x14, size 0x8
    u32 queue_ptr0[2];          // offset 0x1C, size 0x8
    u32 queue_ptr1[2];          // offset 0x24, size 0x8
    u32 now_adrs;               // offset 0x2C, size 0x4
    u32 dma_normal_mode_status; // offset 0x30, size 0x4
    uintptr_t old_queue_data;   // offset 0x34, size 0x4
    uintptr_t old_endtag;       // offset 0x38, size 0x4
} FLPS2VIF1Control;

typedef union {
    __int128 I128;  // offset 0x0, size 0x10
    s64 I64[2];     // offset 0x0, size 0x10
    s32 I32[4];     // offset 0x0, size 0x10
    s16 I16[8];     // offset 0x0, size 0x10
    s8 I8[16];      // offset 0x0, size 0x10
    __int128 UI128; // offset 0x0, size 0x10
    u64 UI64[2];    // offset 0x0, size 0x10
    u32 UI32[4];    // offset 0x0, size 0x10
    u16 UI16[8];    // offset 0x0, size 0x10
    u8 UI8[16];     // offset 0x0, size 0x10
    f32 F32[4];     // offset 0x0, size 0x10
    f64 F64[2];     // offset 0x0, size 0x10
} QWORD;

typedef struct {
    // total size: 0xA0
    QWORD dmatag;     // offset 0x0, size 0x10
    QWORD giftag;     // offset 0x10, size 0x10
    QWORD frame_1;    // offset 0x20, size 0x10
    QWORD frame_2;    // offset 0x30, size 0x10
    QWORD zbuf_1;     // offset 0x40, size 0x10
    QWORD zbuf_2;     // offset 0x50, size 0x10
    QWORD xyoffset_1; // offset 0x60, size 0x10
    QWORD xyoffset_2; // offset 0x70, size 0x10
    QWORD dthe;       // offset 0x80, size 0x10
    QWORD colclamp;   // offset 0x90, size 0x10
} FLPS2DB;

typedef struct {
    // total size: 0x140
    QWORD dmatag;         // offset 0x0, size 0x10
    QWORD giftag;         // offset 0x10, size 0x10
    QWORD clr_fba;        // offset 0x20, size 0x10
    QWORD clr_scissor;    // offset 0x30, size 0x10
    QWORD clr_test;       // offset 0x40, size 0x10
    QWORD clr_prim;       // offset 0x50, size 0x10
    QWORD clr_rgbaq;      // offset 0x60, size 0x10
    QWORD clr_xyz2_0;     // offset 0x70, size 0x10
    QWORD clr_xyz2_1;     // offset 0x80, size 0x10
    QWORD acr_scissor_1;  // offset 0x90, size 0x10
    QWORD acr_scissor_2;  // offset 0xA0, size 0x10
    QWORD acr_test_1;     // offset 0xB0, size 0x10
    QWORD acr_test_2;     // offset 0xC0, size 0x10
    QWORD acr_zbuf_1;     // offset 0xD0, size 0x10
    QWORD acr_zbuf_2;     // offset 0xE0, size 0x10
    QWORD acr_fba_1;      // offset 0xF0, size 0x10
    QWORD acr_fba_2;      // offset 0x100, size 0x10
    QWORD acr_pabe;       // offset 0x110, size 0x10
    QWORD acr_prmodecont; // offset 0x120, size 0x10
    QWORD acr_dimx;       // offset 0x130, size 0x10
} FLPS2DrawStart;

enum _FLSETRENDERSTATE {
    FLRENDER_CULL = 0,
    FLRENDER_LIGHTING = 1,
    FLRENDER_SPECULAR = 2,
    FLRENDER_WRAP = 3,
    FLRENDER_TEXSTAGE0 = 4,
    FLRENDER_TEXSTAGE1 = 5,
    FLRENDER_TEXSTAGE2 = 6,
    FLRENDER_TEXSTAGE3 = 7,
    FLRENDER_TEXOPE0 = 8,
    FLRENDER_TEXOPE1 = 9,
    FLRENDER_TEXOPE2 = 10,
    FLRENDER_TEXOPE3 = 11,
    FLRENDER_SCISSOR = 12,
    FLRENDER_BLENDOPE = 13,
    FLRENDER_AMBIENT = 14,
    FLRENDER_FOGCOLOR = 15,
    FLRENDER_FOGSTART = 16,
    FLRENDER_FOGEND = 17,
    FLRENDER_FOGENABLE = 18,
    FLRENDER_FLIP = 19,
    FLRENDER_BACKCOLOR = 20,
    FLRENDER_MATERIAL = 21,
    FLRENDER_VIEW = 22,
    FLRENDER_PROJ = 23,
    FLRENDER_VIEWPORT = 24,
    FLRENDER_UVSCRMATRIX = 25,
    FLRENDER_WORLD0 = 26,
    FLRENDER_WORLD1 = 27,
    FLRENDER_WORLD2 = 28,
    FLRENDER_WORLD3 = 29,
    FLRENDER_WORLD4 = 30,
    FLRENDER_WORLD5 = 31,
    FLRENDER_WORLD6 = 32,
    FLRENDER_WORLD7 = 33,
    FLRENDER_WORLD8 = 34,
    FLRENDER_WORLD9 = 35,
    FLRENDER_WORLD10 = 36,
    FLRENDER_WORLD11 = 37,
    FLRENDER_WORLD12 = 38,
    FLRENDER_WORLD13 = 39,
    FLRENDER_WORLD14 = 40,
    FLRENDER_WORLD15 = 41,
    FLRENDER_WORLD16 = 42,
    FLRENDER_WORLD17 = 43,
    FLRENDER_WORLD18 = 44,
    FLRENDER_WORLD19 = 45,
    FLRENDER_WORLD20 = 46,
    FLRENDER_WORLD21 = 47,
    FLRENDER_WORLD22 = 48,
    FLRENDER_WORLD23 = 49,
    FLRENDER_WORLD24 = 50,
    FLRENDER_WORLD25 = 51,
    FLRENDER_WORLD26 = 52,
    FLRENDER_WORLD27 = 53,
    FLRENDER_WORLD28 = 54,
    FLRENDER_WORLD29 = 55,
    FLRENDER_WORLD30 = 56,
    FLRENDER_WORLD31 = 57,
    FLRENDER_MATERIAL0 = 58,
    FLRENDER_MATERIAL1 = 59,
    FLRENDER_MATERIAL2 = 60,
    FLRENDER_MATERIAL3 = 61,
    FLRENDER_MATERIAL4 = 62,
    FLRENDER_MATERIAL5 = 63,
    FLRENDER_MATERIAL6 = 64,
    FLRENDER_MATERIAL7 = 65,
    FLRENDER_MATERIAL8 = 66,
    FLRENDER_MATERIAL9 = 67,
    FLRENDER_MATERIAL10 = 68,
    FLRENDER_MATERIAL11 = 69,
    FLRENDER_MATERIAL12 = 70,
    FLRENDER_MATERIAL13 = 71,
    FLRENDER_MATERIAL14 = 72,
    FLRENDER_MATERIAL15 = 73,
    FLRENDER_MATERIAL16 = 74,
    FLRENDER_MATERIAL17 = 75,
    FLRENDER_MATERIAL18 = 76,
    FLRENDER_MATERIAL19 = 77,
    FLRENDER_MATERIAL20 = 78,
    FLRENDER_MATERIAL21 = 79,
    FLRENDER_MATERIAL22 = 80,
    FLRENDER_MATERIAL23 = 81,
    FLRENDER_MATERIAL24 = 82,
    FLRENDER_MATERIAL25 = 83,
    FLRENDER_MATERIAL26 = 84,
    FLRENDER_MATERIAL27 = 85,
    FLRENDER_MATERIAL28 = 86,
    FLRENDER_MATERIAL29 = 87,
    FLRENDER_MATERIAL30 = 88,
    FLRENDER_MATERIAL31 = 89,
    FLRENDER_LIGHT0 = 90,
    FLRENDER_LIGHT1 = 91,
    FLRENDER_LIGHT2 = 92,
    FLRENDER_SHADER = 93,
    FLRENDER_ALPHABLENDMODE = 94,
    FLRENDER_ALPHATEST = 95,
    FLRENDER_ALPHAREF = 96,
    FLRENDER_ALPHABLENDENABLE = 97,
    FLRENDER_UVSCROLL = 98,
    FLRENDER_TEXTUREFILTER = 99,
    FLRENDER_TEXTUREADDRESSING = 100,
    FLRENDER_RENDERTARGET = 101,
    FLRENDER_FADECOLORENABLE = 102,
    FLRENDER_FADECOLOR = 103,
    FLRENDER_MIPMAPBIAS = 104,
    FLRENDER_MIPMAPARG1 = 105,
    FLRENDER_MIPMAPARG2 = 106,
    FLRENDER_MIPMAPFILTER = 107,
    FLRENDER_ZWRITE = 108,
    FLRENDER_ZOPE = 109,
};

typedef struct {
    // total size: 0x18
    u8* memoryblock;   // offset 0x0, size 0x4
    u8* baseandcap[2]; // offset 0x4, size 0x8
    u8* frame[2];      // offset 0xC, size 0x8
    s32 align;         // offset 0x14, size 0x4
} FL_FMS;

typedef union {
    u32 etc; // offset 0x0, size 0x4
    struct /* @anon1 */ {
        // total size: 0x4
        u8 vib;  // offset 0x0, size 0x1
        u8 etc0; // offset 0x1, size 0x1
        u8 etc1; // offset 0x2, size 0x1
        u8 etc2; // offset 0x3, size 0x1
    } gc;        // offset 0x0, size 0x4
    struct /* @anon4 */ {
        // total size: 0x4
        u8 port; // offset 0x0, size 0x1
        u8 slot; // offset 0x1, size 0x1
        u8 vib;  // offset 0x2, size 0x1
        u8 etc;  // offset 0x3, size 0x1
    } ps;        // offset 0x0, size 0x4
    struct /* @anon6 */ {
        // total size: 0x4
        u8 socket1; // offset 0x0, size 0x1
        u8 socket2; // offset 0x1, size 0x1
        u16 etc;    // offset 0x2, size 0x2
    } dc;           // offset 0x0, size 0x4
    struct /* @anon8 */ {
        // total size: 0x4
        void* handle; // offset 0x0, size 0x4
    } xbox;           // offset 0x0, size 0x4
} PAD_CONN;

typedef struct {
    // total size: 0x10
    u8 pow[16]; // offset 0x0, size 0x10
} PAD_ANSHOT;

typedef struct {
    // total size: 0x88
    u8 state;           // offset 0x0, size 0x1
    u8 anstate;         // offset 0x1, size 0x1
    u16 kind;           // offset 0x2, size 0x2
    PAD_CONN conn;      // offset 0x4, size 0x4
    u32 sw;             // offset 0x8, size 0x4
    u32 sw_old;         // offset 0xC, size 0x4
    u32 sw_new;         // offset 0x10, size 0x4
    u32 sw_off;         // offset 0x14, size 0x4
    u32 sw_chg;         // offset 0x18, size 0x4
    PAD_ANSHOT anshot;  // offset 0x1C, size 0x10
    PAD_STICK stick[2]; // offset 0x2C, size 0x18
    u32 sw_repeat;      // offset 0x44, size 0x4
    union /* @anon9 */ {
        u16 work; // offset 0x0, size 0x2
        struct /* @anon10 */ {
            // total size: 0x2
            u8 press; // offset 0x0, size 0x1
            u8 sw_up; // offset 0x1, size 0x1
        } ctr;        // offset 0x0, size 0x2
    } rpsw[32];       // offset 0x48, size 0x40
} FLPAD;

typedef struct {
    // total size: 0x34
    u8 state;           // offset 0x0, size 0x1
    u8 anstate;         // offset 0x1, size 0x1
    u16 kind;           // offset 0x2, size 0x2
    PAD_CONN conn;      // offset 0x4, size 0x4
    u32 sw;             // offset 0x8, size 0x4
    PAD_ANSHOT anshot;  // offset 0xC, size 0x10
    PAD_STICK stick[2]; // offset 0x1C, size 0x18
} TARPAD;

typedef struct {
    // total size: 0x2C
    u8 conf_sw[32]; // offset 0x0, size 0x20
    u8 flip_lever;  // offset 0x20, size 0x1
    u8 flip_ast1;   // offset 0x21, size 0x1
    u8 flip_ast2;   // offset 0x22, size 0x1
    u8 free;        // offset 0x23, size 0x1
    s16 abut_on;    // offset 0x24, size 0x2
    s16 ast1_on;    // offset 0x26, size 0x2
    s16 ast2_on;    // offset 0x28, size 0x2
    u16 free2;      // offset 0x2A, size 0x2
} FLPAD_CONFIG;

typedef struct {
    // total size: 0x8
    s16 x; // offset 0x0, size 0x2
    s16 y; // offset 0x2, size 0x2
    u32 c; // offset 0x4, size 0x4
} Pixel;

typedef struct {
    // total size: 0x8
    s16 x1; // offset 0x0, size 0x2
    s16 y1; // offset 0x2, size 0x2
    s16 x2; // offset 0x4, size 0x2
    s16 y2; // offset 0x6, size 0x2
} Rect;

typedef struct {
    // total size: 0x40
    f32 _11; // offset 0x0, size 0x4
    f32 _12; // offset 0x4, size 0x4
    f32 _13; // offset 0x8, size 0x4
    f32 _14; // offset 0xC, size 0x4
    f32 _21; // offset 0x10, size 0x4
    f32 _22; // offset 0x14, size 0x4
    f32 _23; // offset 0x18, size 0x4
    f32 _24; // offset 0x1C, size 0x4
    f32 _31; // offset 0x20, size 0x4
    f32 _32; // offset 0x24, size 0x4
    f32 _33; // offset 0x28, size 0x4
    f32 _34; // offset 0x2C, size 0x4
    f32 _41; // offset 0x30, size 0x4
    f32 _42; // offset 0x34, size 0x4
    f32 _43; // offset 0x38, size 0x4
    f32 _44; // offset 0x3C, size 0x4
} Matrix;

typedef union {
    f32 f[16];   // offset 0x0, size 0x40
    f32 a[4][4]; // offset 0x0, size 0x40
    Matrix m;    // offset 0x0, size 0x40
} MTX;

typedef struct {
    // total size: 0x18
    u8 state;       // offset 0x0, size 0x1
    u8 phase;       // offset 0x1, size 0x1
    u8 port;        // offset 0x2, size 0x1
    u8 slot;        // offset 0x3, size 0x1
    u8 kind;        // offset 0x4, size 0x1
    u8 vib;         // offset 0x5, size 0x1
    u8 socket_id;   // offset 0x6, size 0x1
    u8 pad_id;      // offset 0x7, size 0x1
    __int128* buff; // offset 0x8, size 0x4,
    u32 bprofile;   // offset 0xC, size 0x4
    u32 vprofile;   // offset 0x10, size 0x4
    u32 vib_timer;  // offset 0x14, size 0x4
} PS2Slot;

typedef struct {
    // total size: 0x1C
    uintptr_t parent;   // offset 0x0, size 0x4
    uintptr_t child;    // offset 0x4, size 0x4
    FLTexture* tex_ptr; // offset 0x8, size 0x4
    u32 desc;           // offset 0xC, size 0x4
    u32 flag;           // offset 0x10, size 0x4
    s16 tbp;            // offset 0x14, size 0x2
    s16 block_size;     // offset 0x16, size 0x2
    s16 block_align;    // offset 0x18, size 0x2
    u16 dummy;          // offset 0x1A, size 0x2
} LPVram;

typedef struct {
    // total size: 0x8
    s16 be_flag;    // offset 0x0, size 0x2
    s16 tbp;        // offset 0x2, size 0x2
    u32 block_size; // offset 0x4, size 0x4
} VRAMBlockHeader;

#include "capcom/fllight.h"

typedef struct {
    // total size: 0x4C
    u32 desc;         // offset 0x0, size 0x4
    FLColor diffuse;  // offset 0x4, size 0x10
    FLColor specular; // offset 0x14, size 0x10
    FLColor ambient;  // offset 0x24, size 0x10
    FLColor emissive; // offset 0x34, size 0x10
    u32 tex;          // offset 0x44, size 0x4
    s32 power;        // offset 0x48, size 0x4
} FLMaterial;

typedef struct {
    // total size: 0x80
    struct {
        // total size: 0x10
        QWORD data; // offset 0x0, size 0x10
    } dmatag;       // offset 0x0, size 0x10

    struct {
        // total size: 0x10
        QWORD data; // offset 0x0, size 0x10
    } giftag;       // offset 0x10, size 0x10

    QWORD bitbltbuf; // offset 0x20, size 0x10
    QWORD trxpos;    // offset 0x30, size 0x10
    QWORD trxreg;    // offset 0x40, size 0x10
    QWORD trxdir;    // offset 0x50, size: 0x10

    struct {
        // total size: 0x10
        QWORD data; // offset 0x0, size 0x10
    } giftag1;      // offset 0x60, size 0x10

    struct {
        // total size: 0x10
        QWORD data; // offset 0x0, size 0x10
    } dmatag1;      // offset 0x70, size 0x10
} FLPS2LoadImageData;

#endif
