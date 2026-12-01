/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/vu1_packets.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Vu1_PutLightDirs PS2SHADER_ADD_LIGHTVECD3
#define Vu1_MtxMulChain flPS2matMul2

#include "mh2/common.h"
#include "mh2/model.h"
#include "mh2/dma.h"
#include "mh2/light.h"
#include "mh2/vu1_packets.h"
#include "mh2/packet_tim2.h"

extern Vu1ProgInfo gVu1ProgInfo00;
extern Vu1ProgInfo gVu1ProgInfo01;
extern Vu1ProgInfo gVu1ProgInfo02;
extern Vu1ProgInfo gVu1ProgInfo03;
extern Vu1ProgInfo gVu1ProgInfo04;
extern Vu1ProgInfo gVu1ProgInfo05;
extern Vu1ProgInfo gVu1ProgInfo06;
extern Vu1ProgInfo gVu1ProgInfo07;
extern Vu1ProgInfo gVu1ProgInfo08;
extern Vu1ProgInfo gVu1ProgInfo09;
extern Vu1ProgInfo gVu1ProgInfo10;
extern Vu1ProgInfo gVu1ProgInfo11;
extern Vu1ProgInfo gVu1ProgInfo12;
extern Vu1ProgInfo gVu1ProgInfo13;
extern Vu1ProgInfo gVu1ProgInfo14;
extern Vu1ProgInfo gVu1ProgInfo15;
extern Vu1ProgInfo gVu1ProgInfo16;
extern Vu1ProgInfo gVu1ProgInfo17;
extern Vu1ProgInfo gVu1ProgInfo18;
extern Vu1ProgInfo gVu1ProgInfo19;
extern Vu1ProgInfo gVu1ProgInfo20;
extern Vu1ProgInfo gVu1ProgInfo21;
extern Vu1ProgInfo gVu1ProgInfo22;
extern Vu1ProgInfo gVu1ProgInfo23;
extern Vu1ProgInfo gVu1ProgInfo24;
extern Vu1ProgInfo gVu1ProgInfo25;
extern Vu1ProgInfo gVu1ProgInfo26;
extern Vu1ProgInfo gVu1ProgInfo27;
extern Vu1ProgInfo gVu1ProgInfo28;
extern Vu1ProgInfo gVu1ProgInfo29;
extern Vu1ProgInfo gVu1ProgInfo30;
extern Vu1ProgInfo gVu1ProgInfo31;
extern Vu1ProgInfo gVu1ProgInfo32;
extern Vu1ProgInfo gVu1ProgInfo33;
extern Vu1ProgInfo gVu1ProgInfo34;
extern Vu1ProgInfo gVu1ProgInfo35;
extern Vu1ProgInfo gVu1ProgInfo36;
extern Vu1ProgInfo gVu1ProgInfo37;
extern Vu1ProgInfo gVu1ProgInfo38;
extern Vu1ProgInfo gVu1ProgInfo39;
extern Vu1ProgInfo gVu1ProgInfo40;
extern Vu1ProgInfo gVu1ProgInfo41;
extern Vu1ProgInfo gVu1ProgInfo42;
extern Vu1ProgInfo gVu1ProgInfo43;
extern Vu1ProgInfo gVu1ProgInfo44;
extern Vu1ProgInfo gVu1ProgInfo45;
extern Vu1ProgInfo gVu1ProgInfo46;
extern Vu1ProgInfo gVu1ProgInfo47;
extern Vu1ProgInfo gVu1ProgInfo48;
extern Vu1ProgInfo gVu1ProgInfo49;
extern Vu1ProgInfo gVu1ProgInfo50;
extern Vu1ProgInfo gVu1ProgInfo51;
extern Vu1ProgInfo gVu1ProgInfo52;
extern Vu1ProgInfo gVu1ProgInfo53;
extern Vu1ProgInfo gVu1ProgInfo54;
extern Vu1ProgInfo gVu1ProgInfo55;
extern Vu1ProgInfo gVu1ProgInfo56;
extern Vu1ProgInfo gVu1ProgInfo57;
extern Vu1ProgInfo gVu1ProgInfo58;
extern Vu1ProgInfo gVu1ProgInfo59;

void Vu1_SelectProgram(ModelEntry *entry, MeshDesc *mesh);

void Vu1_MtxMul(f32 *dst, f32 *a, f32 *b);


/* ab = a * b, dst = ab * c (4x4): the model-view matrix and model to clip space in one. */
// src: MH2 0x002F1840
// src: MH1-SYM 0x0017BEA0
asm void Vu1_MtxMulChain(f32 *dst, f32 *ab, f32 *a, f32 *b, f32 *c) {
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


/* Takes the three light directions dirs[0..2] into model space (each times the transpose
 * of the 3x3 part of model, the model's matrix, which undoes its rotation), normalises them
 * and stores them transposed in dst, so that the VU1 program gets the three N.L with
 * one matrix product. */
// src: MH2 0x002F1920
// src: MH1-SYM 0x0017C0E0
asm void Vu1_PutLightDirs(f32 *dst, f32 *model, f32 *dirs) {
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

typedef struct Vec4 {
    f32 x, y, z, w;
} Vec4;

extern Light gRsLights[3];

void Vu1_PutLightColors(Vec4 *dst, f32 scale);

extern u8 gMtxUv[];

void Vu1_PutUvMatrix(f32 *dst);

extern f32 gMtxSlots[];
extern f32 gMtxView[];
extern f32 gMtxProjClip[];
extern f32 gViewportMtx[];
extern f32 gGsColor2F[];
extern f32 gGsColorF[];
extern f32 gGsFogFar;
extern f32 gGsFogNear;
extern f32 gMtxProj[];

#define VU1_PKT_BYTES(n) (((n) + 3) * 16)
#define VU1_PKT_QWC(n) ((n) + 2)    /* the DMA tag's count: what follows it */

#define VU1_PKT_HEAD(pkt, n, next)                  \
    (pkt)[0] = DMA_TAG_NEXT | VU1_PKT_QWC(n);       \
    (pkt)[1] = (u32)(next);                         \
    *(u64 *)&(pkt)[2] = 0;                          \
    (pkt)[4] = VIF_FLUSHA;                          \
    (pkt)[5] = 0;                                   \
    (pkt)[6] = VIF_STCYCL(4, 4);                    \
    (pkt)[7] = VIF_UNPACK_V4_32(n, 0)

#define VU1_PKT_END(pkt, n, start)                  \
    (pkt)[8 + 4 * (n)] = VIF_MSCALF(start);         \
    (pkt)[9 + 4 * (n)] = 0;                         \
    (pkt)[10 + 4 * (n)] = 0;                        \
    (pkt)[11 + 4 * (n)] = 0

void Vu1_CopyMatrixSlots(MtxSlot *dst, u32 mask);

u8 *Vu1Pkt_L(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_SL(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_Plain(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_LD(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_D(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_LE(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_E(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_LDE(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_DE(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_LV(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_V(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_LDV(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_DV(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_LVE(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_VE(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_LDVE(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_DVE(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_DVP(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_DVEP(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_LP(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_LDVEP(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_P(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_VP(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_SLD(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_SDV(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_SLE(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_SVE(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_DP(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_EP(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_DEP(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_SLDE(ModelEntry *entry, u32 start, u8 *next);

u8 *Vu1Pkt_VEP(ModelEntry *entry, u32 start, u8 *next);

extern u32 Vu1Prog00[];
extern u32 Vu1Prog01[];
extern u32 Vu1Prog02[];
extern u32 Vu1Prog03[];
extern u32 Vu1Prog04[];
extern u32 Vu1Prog05[];
extern u32 Vu1Prog06[];
extern u32 Vu1Prog07[];
extern u32 Vu1Prog08[];
extern u32 Vu1Prog09[];
extern u32 Vu1Prog10[];
extern u32 Vu1Prog11[];
extern u32 Vu1Prog12[];
extern u32 Vu1Prog13[];
extern u32 Vu1Prog14[];
extern u32 Vu1Prog15[];
extern u32 Vu1Prog16[];
extern u32 Vu1Prog17[];
extern u32 Vu1Prog18[];
extern u32 Vu1Prog19[];
extern u32 Vu1Prog20[];
extern u32 Vu1Prog21[];
extern u32 Vu1Prog22[];
extern u32 Vu1Prog23[];
extern u32 Vu1Prog24[];
extern u32 Vu1Prog25[];
extern u32 Vu1Prog26[];
extern u32 Vu1Prog27[];
extern u32 Vu1Prog28[];
extern u32 Vu1Prog29[];
extern u32 Vu1Prog30[];
extern u32 Vu1Prog31[];
extern u32 Vu1Prog32[];
extern u32 Vu1Prog33[];
extern u32 Vu1Prog34[];
extern u32 Vu1Prog35[];
extern u32 Vu1Prog36[];
extern u32 Vu1Prog37[];
extern u32 Vu1Prog38[];
extern u32 Vu1Prog39[];
extern u32 Vu1Prog40[];
extern u32 Vu1Prog41[];
extern u32 Vu1Prog42[];
extern u32 Vu1Prog43[];
extern u32 Vu1Prog44[];
extern u32 Vu1Prog45[];
extern u32 Vu1Prog46[];
extern u32 Vu1Prog47[];
extern u32 Vu1Prog48[];
extern u32 Vu1Prog49[];
extern u32 Vu1Prog50[];
extern u32 Vu1Prog51[];
extern u32 Vu1Prog52[];
extern u32 Vu1Prog53[];
extern u32 Vu1Prog54[];
extern u32 Vu1Prog55[];
extern u32 Vu1Prog56[];
extern u32 Vu1Prog57[];
extern u32 Vu1Prog58[];
extern u32 Vu1Prog59[];
extern Vu1ProgInfo gVu1ProgInfo00;
extern Vu1BoneLayout gVu1BoneLayout01;
extern Vu1ProgInfo gVu1ProgInfo01;
extern Vu1ProgInfo gVu1ProgInfo02;
extern Vu1ProgInfo gVu1ProgInfo03;
extern Vu1BoneLayout gVu1BoneLayout04;
extern Vu1ProgInfo gVu1ProgInfo04;
extern Vu1ProgInfo gVu1ProgInfo05;
extern Vu1ProgInfo gVu1ProgInfo06;
extern Vu1ProgInfo gVu1ProgInfo07;
extern Vu1ProgInfo gVu1ProgInfo08;
extern Vu1ProgInfo gVu1ProgInfo09;
extern Vu1ProgInfo gVu1ProgInfo10;
extern Vu1ProgInfo gVu1ProgInfo11;
extern Vu1ProgInfo gVu1ProgInfo12;
extern Vu1ProgInfo gVu1ProgInfo13;
extern Vu1ProgInfo gVu1ProgInfo14;
extern Vu1BoneLayout gVu1BoneLayout15;
extern Vu1ProgInfo gVu1ProgInfo15;
extern Vu1ProgInfo gVu1ProgInfo16;
extern Vu1ProgInfo gVu1ProgInfo17;
extern Vu1ProgInfo gVu1ProgInfo18;
extern Vu1BoneLayout gVu1BoneLayout19;
extern Vu1ProgInfo gVu1ProgInfo19;
extern Vu1ProgInfo gVu1ProgInfo20;
extern Vu1ProgInfo gVu1ProgInfo21;
extern Vu1ProgInfo gVu1ProgInfo22;
extern Vu1ProgInfo gVu1ProgInfo23;
extern Vu1ProgInfo gVu1ProgInfo24;
extern Vu1ProgInfo gVu1ProgInfo25;
extern Vu1ProgInfo gVu1ProgInfo26;
extern Vu1BoneLayout gVu1BoneLayout27;
extern Vu1ProgInfo gVu1ProgInfo27;
extern Vu1ProgInfo gVu1ProgInfo28;
extern Vu1ProgInfo gVu1ProgInfo29;
extern Vu1ProgInfo gVu1ProgInfo30;
extern Vu1ProgInfo gVu1ProgInfo31;
extern Vu1ProgInfo gVu1ProgInfo32;
extern Vu1ProgInfo gVu1ProgInfo33;
extern Vu1ProgInfo gVu1ProgInfo34;
extern Vu1ProgInfo gVu1ProgInfo35;
extern Vu1ProgInfo gVu1ProgInfo36;
extern Vu1BoneLayout gVu1BoneLayout37;
extern Vu1ProgInfo gVu1ProgInfo37;
extern Vu1ProgInfo gVu1ProgInfo38;
extern Vu1ProgInfo gVu1ProgInfo39;
extern Vu1ProgInfo gVu1ProgInfo40;
extern Vu1ProgInfo gVu1ProgInfo41;
extern Vu1ProgInfo gVu1ProgInfo42;
extern Vu1ProgInfo gVu1ProgInfo43;
extern Vu1ProgInfo gVu1ProgInfo44;
extern Vu1ProgInfo gVu1ProgInfo45;
extern Vu1ProgInfo gVu1ProgInfo46;
extern Vu1ProgInfo gVu1ProgInfo47;
extern Vu1ProgInfo gVu1ProgInfo48;
extern Vu1ProgInfo gVu1ProgInfo49;
extern Vu1BoneLayout gVu1BoneLayout50;
extern Vu1ProgInfo gVu1ProgInfo50;
extern Vu1ProgInfo gVu1ProgInfo51;
extern Vu1BoneLayout gVu1BoneLayout52;
extern Vu1ProgInfo gVu1ProgInfo52;
extern Vu1ProgInfo gVu1ProgInfo53;
extern Vu1ProgInfo gVu1ProgInfo54;
extern Vu1ProgInfo gVu1ProgInfo55;
extern Vu1ProgInfo gVu1ProgInfo56;
extern Vu1ProgInfo gVu1ProgInfo57;
extern Vu1ProgInfo gVu1ProgInfo58;
extern Vu1ProgInfo gVu1ProgInfo59;
