/* BOTH GAMES | engine > models and animation > vu1_headers.c */
/* Getting a model part ready for VU1, the PS2's second vector unit: a small processor that turns a model's corner
   points into what is drawn on screen (VU1 in docs/GLOSSARY.md). VU1 runs one of 27 small programs for each part,
   picked by what the part needs: lights, fog, a fade colour, a sliding texture (UV scroll), bones (a part that bends)
   or the viewport. Vu1_SelectProgram picks the program; then one of the Vu1Pkt_ functions writes that program's header
   (Pkt: packet): the numbers it needs before the part is drawn, such as the matrices that place the part and show it
   from the camera, the lights' directions and colours, and the fog. The matrix helpers and the light helpers
   (PS2SHADER_ADD_*) work those numbers out. The code is the same as Monster Hunter's ("// src:" lines).
   Games: Both games.
   Versions: Japanese. */
#include "system.h"
#include "capcom/model_2.h"
#include "ps2mem.h"
#include "capcom/fllight.h"
#include "engine_decls.h"
#include "projection_decls.h"


extern u8 gVu1ProgInfo00[], gVu1ProgInfo01[], gVu1ProgInfo02[], gVu1ProgInfo03[], gVu1ProgInfo04[], gVu1ProgInfo05[],
          gVu1ProgInfo06[], gVu1ProgInfo07[], gVu1ProgInfo08[], gVu1ProgInfo09[], gVu1ProgInfo0A[], gVu1ProgInfo0B[],
          gVu1ProgInfo0C[], gVu1ProgInfo0D[], gVu1ProgInfo0E[], gVu1ProgInfo0F[], gVu1ProgInfo10[], gVu1ProgInfo11[],
          gVu1ProgInfo12[], gVu1ProgInfo13[], gVu1ProgInfo14[], gVu1ProgInfo15[], gVu1ProgInfo16[], gVu1ProgInfo17[],
          gVu1ProgInfo18[], gVu1ProgInfo19[], gVu1ProgInfo1A[];

#define SKIN_BONES_MAX 32 /* matrices one skinned model entry can use */

extern FLLight flLIGHT[3];
extern Mat44 flPS2VIEWPORT;

u32 flPS2GetSystemTmpBuff(u32 size, s32 align);

/* The matrices the drawing code leaves in scratchpad memory. */
#define WORLD_MATRICES PS2_SPR(0x70003700) /* one for each bone */
#define VIEW_MATRIX PS2_SPR(0x70003F40)
#define UV_SCROLL PS2_SPR(0x70003FC0)

/* How every header starts: a DMA tag that sends the header and goes on to the clay's packets, then the codes that
   make VU1 finish its last batch and store what follows at the start of its memory. */
typedef struct {
    u32 dmaTag;
    u32 next;
    u64 pad;
    u32 flush;
    u32 nop;
    u32 cycle;
    u32 unpack;
    f32 ambient[4];
} VuHeaderStart;

/* How every header ends: the code that starts the VU1 program. */
typedef struct {
    u32 run;
    u32 nop[3];
} VuHeaderEnd;

typedef struct {
    f32 end;
    f32 perUnit;    /* 1 / the distance over which the fog thickens */
    u32 pad[2];
} VuFog;

/* Three directional lights. */
typedef struct {
    f32 vectors[3][4];
    f32 diffuse[3][4];
    f32 ambient[4];     /* the three lights' together */
} VuDirLights;

/* One directional light and two point lights. */
typedef struct {
    f32 vectors[3][4];
    f32 attenuation[4];
    f32 diffuse[3][4];
    f32 ambient[3][4];
} VuLights;

typedef struct {
    f32 position[3][4];
    f32 attenuation[4];
    f32 diffuse[4];
    f32 ambient[4];
} VuPointLight;

typedef struct {
    Mat44 matrices[SKIN_BONES_MAX];
    f32 normals[SKIN_BONES_MAX][3][4];
} VuBones;

#define VIF_FLUSHA 0x13000000
#define VIF_STCYCL_4_4 0x01000404
#define VIF_UNPACK_V4_32 0x6C000000
#define VIF_MSCALF 0x15000000
#define DMA_NEXT 0x20000000

/* Fill in a header's start; start is the address in VU1 memory where the program begins. */
#define START_HEADER(h, clay, packets)                                                          \
    (h)->start.dmaTag = DMA_NEXT | (sizeof(*(h)) / 16 - 1);                                     \
    (h)->start.next = (packets);                                                                \
    (h)->start.pad = 0;                                                                         \
    (h)->start.flush = VIF_FLUSHA;                                                              \
    (h)->start.nop = 0;                                                                         \
    (h)->start.cycle = VIF_STCYCL_4_4;                                                          \
    (h)->start.unpack = VIF_UNPACK_V4_32 | ((sizeof(*(h)) / 16 - 3) << 16);                     \
    (h)->start.ambient[0] = flPS2Ambient[0] * (clay)->shader_ptr->colorScale;                            \
    (h)->start.ambient[1] = flPS2Ambient[1] * (clay)->shader_ptr->colorScale;                            \
    (h)->start.ambient[2] = flPS2Ambient[2] * (clay)->shader_ptr->colorScale;                            \
    (h)->start.ambient[3] = flPS2Ambient[3]

#define END_HEADER(h, program)                                                                  \
    (h)->end.run = (program) | VIF_MSCALF;                                                      \
    (h)->end.nop[0] = 0;                                                                        \
    (h)->end.nop[1] = 0;                                                                        \
    (h)->end.nop[2] = 0

#define SET_FADE(h)                                                                             \
    (h)->fade[0] = flPS2FadeColor[0];                                                           \
    (h)->fade[1] = flPS2FadeColor[1];                                                           \
    (h)->fade[2] = flPS2FadeColor[2];                                                           \
    (h)->fade[3] = flPS2FadeColor[3]

#define SET_FOG(h)                                                                              \
    (h)->fog.end = flFogEnd;                                                                    \
    (h)->fog.perUnit = 1.0f / (flFogEnd - flFogStart);                                          \
    (h)->fog.pad[0] = 0;                                                                        \
    (h)->fog.pad[1] = 0

/* The matrices from the model to the screen and to the clipping volume. */
#define SET_MATRICES(h, modelView)                                                                          \
    flPS2matMul2((h)->toScreen.m[0], (modelView).m[0], WORLD_MATRICES, VIEW_MATRIX, flPS2VIEWPROJ.m[0]);    \
    flPS2matMul((h)->toClip.m[0], (modelView).m[0], flPS2CLIPPROJ.m[0])

/* Each bone's matrix to the view, and the same for normals. */
#define SET_BONES(h, clay, i)                                                                               \
    for (i = 0; i < SKIN_BONES_MAX; i++) {                                                                  \
        if ((clay)->matrix_use_flag & (1 << i)) {                                                                  \
            flPS2matMulNormalize33((h)->bones.normals[i][0], (h)->bones.matrices[i].m[0],                   \
                                   (f32 *)WORLD_MATRICES + i * 16, VIEW_MATRIX);                            \
        }                                                                                                   \
    }

/* The three lights' directions, towards the light. */
#define SET_LIGHT_DIRECTIONS(v)                                                                 \
    (v)[0][0] = -flLIGHT[0].direction.x;                                                       \
    (v)[0][1] = -flLIGHT[0].direction.y;                                                       \
    (v)[0][2] = -flLIGHT[0].direction.z;                                                       \
    (v)[1][0] = -flLIGHT[1].direction.x;                                                       \
    (v)[1][1] = -flLIGHT[1].direction.y;                                                       \
    (v)[1][2] = -flLIGHT[1].direction.z;                                                       \
    (v)[2][0] = -flLIGHT[2].direction.x;                                                       \
    (v)[2][1] = -flLIGHT[2].direction.y;                                                       \
    (v)[2][2] = -flLIGHT[2].direction.z

/* The first light's direction and the other two lights' positions. */
#define SET_LIGHT_VECTORS(v)                                                                    \
    (v)[0][0] = -flLIGHT[0].direction.x;                                                       \
    (v)[0][1] = -flLIGHT[0].direction.y;                                                       \
    (v)[0][2] = -flLIGHT[0].direction.z;                                                       \
    (v)[0][3] = 1.0f;                                                                           \
    (v)[1][0] = flLIGHT[1].position.x;                                                         \
    (v)[1][1] = flLIGHT[1].position.y;                                                         \
    (v)[1][2] = flLIGHT[1].position.z;                                                         \
    (v)[1][3] = 1.0f;                                                                           \
    (v)[2][0] = flLIGHT[2].position.x;                                                         \
    (v)[2][1] = flLIGHT[2].position.y;                                                         \
    (v)[2][2] = flLIGHT[2].position.z;                                                         \
    (v)[2][3] = 1.0f

/* A mesh with colours but no texture coordinates (MESH_KEY_RIGID without MESH_FORMAT_UV). */
#define MESH_KEY_PLAIN (MESH_BUILT | MESH_INDEXED | MESH_FORMAT_COLOR)
#define MESH_KEY_PLAIN_MATS (MESH_KEY_PLAIN | MESH_STRIP_MAT)

// src: MH2 0x002F06F0
/* Picks the VU1 program a model part is drawn with, by its drawing settings (gRenderFlags2 when the part was built) and
   its mesh's kind: rigid, bending (skinned) or plain-coloured. Only settings whose top two hex digits are 0 get a
   program. Notes the program's number and its description in g. The number stays -1 when no program fits, and the
   part is not drawn. Runs when a model part is made ready for drawing (flPS2CreateClay); what you see is the part
   lit, fogged or faded as the room needs.
   The settings are on/off switches added together (written in hex). What each switch picks shows in which header
   writer its programs use (the program table in vu_data lists one writer per program): 0x80 the viewport (the part of
   the screen drawn to), 0x200 three direction lights, 0x300 one point light, 0x800 one direction and two point lights,
   0x4000 a sliding texture, 0x8000 fog, 0x20000 a fade colour. 0x2 is on in every lit set and alone picks the plain
   program; what it is for is not known yet. Each case below says its switches in words.
   Ported from Monster Hunter 2's decomp (mh2-decomp, CC0), with this game's table.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
void Vu1_SelectProgram(ModelEntry *g) {
    u32 flags;
    u32 renderKey;
    s32 meshKey;

    g->micro_code_no = -1;
    g->shader_ptr = NULL;
    flags = g->render_state;
    meshKey = g->desc | g->ver_desc;
    renderKey = flags & 0xFFFFFF;
    switch (flags & 0xFF000000) {
    case 0:
        /* Each case is one set of drawing flags; inside it, the mesh's kind picks the program. */
        switch (renderKey) {
        case 0x20080: /* fade colour, viewport */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 0;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo00;
                break;
            }
            break;
        case 0x8802: /* one direction and two point lights, fog */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 1;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo01;
                break;
            case MESH_KEY_SKINNED_MATS:
            case MESH_KEY_SKINNED:
                g->micro_code_no = 2;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo02;
                break;
            }
            break;
        case 0x2: /* no lights, fog, fade or slide */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 3;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo03;
                break;
            case MESH_KEY_PLAIN:
            case MESH_KEY_PLAIN_MATS:
                g->micro_code_no = 4;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo04;
                break;
            }
            break;
        case 0x20000: /* fade colour */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 5;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo05;
                break;
            case MESH_KEY_PLAIN:
            case MESH_KEY_PLAIN_MATS:
                g->micro_code_no = 6;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo06;
                break;
            }
            break;
        case 0x4202: /* three direction lights, sliding texture */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 7;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo07;
                break;
            }
            break;
        case 0x4002: /* sliding texture */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 8;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo08;
                break;
            }
            break;
        case 0x4000: /* sliding texture */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 9;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo09;
                break;
            }
            break;
        case 0x24000: /* fade colour, sliding texture */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 0xA;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo0A;
                break;
            }
            break;
        case 0xC202: /* three direction lights, fog, sliding texture */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 0xB;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo0B;
                break;
            case MESH_KEY_SKINNED_MATS:
            case MESH_KEY_SKINNED:
                g->micro_code_no = 0xC;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo0C;
                break;
            }
            break;
        case 0x2C000: /* fog, fade colour, sliding texture */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 0xD;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo0D;
                break;
            }
            break;
        case 0x2C080: /* fog, fade colour, sliding texture, viewport */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 0xE;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo0E;
                break;
            }
            break;
        case 0x8882: /* one direction and two point lights, fog, viewport */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 0xF;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo0F;
                break;
            case MESH_KEY_SKINNED_MATS:
            case MESH_KEY_SKINNED:
                g->micro_code_no = 0x10;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo10;
                break;
            }
            break;
        case 0xC802: /* one direction and two point lights, fog, sliding texture */
            switch (meshKey) {
            case MESH_KEY_SKINNED_MATS:
            case MESH_KEY_SKINNED:
                g->micro_code_no = 0x11;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo11;
                break;
            }
            break;
        case 0x2C822: /* one direction and two point lights, fog, fade colour, sliding texture; 0x20 changes nothing */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 0x12;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo12;
                break;
            case MESH_KEY_SKINNED_MATS:
            case MESH_KEY_SKINNED:
                g->micro_code_no = 0x13;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo13;
                break;
            }
            break;
        case 0x2C802: /* one direction and two point lights, fog, fade colour, sliding texture */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 0x14;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo14;
                break;
            case MESH_KEY_SKINNED_MATS:
            case MESH_KEY_SKINNED:
                g->micro_code_no = 0x15;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo15;
                break;
            }
            break;
        case 0x28802: /* one direction and two point lights, fog, fade colour */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 0x16;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo16;
                break;
            case MESH_KEY_SKINNED_MATS:
            case MESH_KEY_SKINNED:
                g->micro_code_no = 0x17;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo17;
                break;
            }
            break;
        case 0x2C380: /* one point light, fog, fade colour, sliding texture, viewport */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 0x18;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo18;
                break;
            }
            break;
        case 0x24380: /* one point light, fade colour, sliding texture, viewport */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 0x19;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo19;
                break;
            }
            break;
        case 0x24080: /* fade colour, sliding texture, viewport */
            switch (meshKey) {
            case MESH_KEY_RIGID:
            case MESH_KEY_RIGID_MATS:
                g->micro_code_no = 0x1A;
                g->shader_ptr = (Vu1ProgInfo *)gVu1ProgInfo1A;
                break;
            }
            break;
        }
        break;
    }
}
#undef PICK

/* clang-format on */

/* Multiplies two 4x4 matrices (grids of 16 numbers that place and turn a thing): out = a times b (fl: Capcom's
   drawing library). Every header writer uses it (through SET_MATRICES) each frame a part is drawn, to join the
   model's place and camera view with the clipping projection (the box outside which nothing is drawn).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
static void flPS2matMul(f32 *out, const f32 *a, const f32 *b) {
    /* match: written in VU0 instructions (the main processor's maths unit), which the compiler cannot write. */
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

/* clang-format off */
/* Multiplies three 4x4 matrices in one go: ab = a times b, then dst = ab times c. The header writers use it to join
   the model's place with the camera (ab: where the part is seen from the camera) and then with the screen projection
   (dst: where it lands on screen). Each header writer calls it each frame a part is drawn.
   Name: from Monster Hunter 1's symbols (MH2's decomp called it Vu1_MtxMulChain).
   match: kept as assembly; it sits before its callers so the compiled callers come out the same as the original.
   Games: Both games.
   Versions: Japanese. */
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

// src: MH1-SYM 0x0017C000
/* Multiplies two matrices (m = a times b) and gives n, m's turn part with each row made one unit long, for turning the
   surfaces' facing directions (fl: Capcom's drawing library). The bending parts' header writers call it for each
   bone matrix they write.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
static void flPS2matMulNormalize33(f32 *n, f32 *m, const f32 *a, const f32 *b) {
    /* match: written in VU0 instructions (the main processor's maths unit), which the compiler cannot write. */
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

/* Gets the three direction lights ready for a part: turns each light's direction back by the way the model is turned,
   so the direction is seen from the model's own point of view, makes each one unit long, and writes the three into
   dst side by side. VU1 then works out with one multiply how much each light hits each surface. Vu1Pkt_Dir3Scroll and
   Vu1Pkt_Dir3ScrollFog call it each frame a part with three direction lights is drawn.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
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

// src: MH1-SYM 0x0017C1C0
/* Gets one point light (a light that shines out from one spot, like a bulb) ready for a part: works out where the
   light's spot v is as seen from the model (by undoing the model's place and turn, m), writes it as three rows for
   VU1, and writes the light's strength into f. The point-light header writers call it each frame such a part is
   drawn.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
static void PS2SHADER_ADD_LIGHTVECP1(f32 *out, f32 *f, const f32 *m, const f32 *v) {
    f32 inv[16];
    f32 *p;

    flmatInvert(inv, m);
    p = inv;
    /* match: written in VU0 instructions (the main processor's maths unit), which the compiler cannot write. */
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

/* clang-format on */

// src: MH1-SYM 0x0017C360 (the symbol list's place; an older guess put it at 0x0017C3E0)
/* Gets three lights ready for a part, as seen from the model (m: the model's place and turn), written side by side:
   the first is a direction light (turned back by the model's turn and made one unit long), the other two are point
   lights (their spots moved back by the model's place and turn). f gets the numbers VU1 needs to fade the point
   lights with distance. The lit header writers (Vu1Pkt_Lit...) call it each frame such a part is drawn.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
static void PS2SHADER_ADD_LIGHTVECD1P2(f32 *out, f32 *f, const f32 *m, const f32 *l) {
    f32 inv[16];
    f32 *p;

    flmatInvert(inv, m);
    p = inv;
    /* match: written in VU0 instructions (the main processor's maths unit), which the compiler cannot write. */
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
    f[1] = flPS2ATTENUATION1[1];
    f[2] = flPS2ATTENUATION1[2];
}

// src: MH1-SYM 0x0017C5D0
/* As PS2SHADER_ADD_LIGHTVECD1P2, for bending parts: the two point lights' spots are moved through the whole of m (its
   place, turn and size) rather than just undoing its place and turn. The lit bending header writers
   (Vu1Pkt_Lit...Bones) call it each frame such a part is drawn.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
static void PS2SHADER_ADD_LIGHTVECD1P2_2(f32 *out, f32 *f, const f32 *m, const f32 *l) {
    /* match: written in VU0 instructions (the main processor's maths unit), which the compiler cannot write. */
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
    f[1] = flPS2ATTENUATION1[1];
    f[2] = flPS2ATTENUATION1[2];
}

// src: MH1-SYM 0x0017C7F0 (the symbol list's place; an older guess put it at 0x0017C8A0)
/* Writes the three lights' colours for VU1: first the room's even light everywhere (ambient), then the ambient light
   plus each light, times s. s is full brightness on the graphics chip's scale (the header writers pass 128); each
   colour part is kept at most s, and the see-through part (alpha) is 128, fully solid. The three-direction-light
   header writers call it each frame such a part is drawn.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
static void PS2SHADER_ADD_LIGHTCOL3(f32 *out, f32 s) {
    FLColor v[6];
    FLColor *p = v;

    v[0] = flLIGHT[0].diffuse;
    v[1] = flLIGHT[0].ambient;
    v[2] = flLIGHT[1].diffuse;
    v[3] = flLIGHT[1].ambient;
    v[4] = flLIGHT[2].diffuse;
    v[5] = flLIGHT[2].ambient;
    /* match: written in VU0 instructions (the main processor's maths unit), which the compiler cannot write. */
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

// src: MH1-SYM 0x0017C960
/* Writes the three lights' colours for VU1: first the room's even light everywhere (ambient), then each light times
   s, not added to the ambient light. s is full brightness on the graphics chip's scale (the header writers pass 128);
   each colour part is kept at most s, and the see-through part (alpha) is 128, fully solid. The lit header writers
   (Vu1Pkt_Lit...) call it each frame such a part is drawn.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
static void PS2SHADER_ADD_LIGHTCOL3_2(f32 *out, f32 s) {
    FLColor v[6];
    FLColor *p = v;

    v[0] = flLIGHT[0].diffuse;
    v[1] = flLIGHT[0].ambient;
    v[2] = flLIGHT[1].diffuse;
    v[3] = flLIGHT[1].ambient;
    v[4] = flLIGHT[2].diffuse;
    v[5] = flLIGHT[2].ambient;
    /* match: written in VU0 instructions (the main processor's maths unit), which the compiler cannot write. */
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

/* Writes light 0's colours for a part with one point light: its diffuse colour (the colour it shines on what faces
   it) into a, and its ambient colour (its even light everywhere) times s into b. s is full brightness on the graphics
   chip's scale (the header writers pass 128); each part of b is kept at most s, and b's see-through part (alpha) is
   128, fully solid. The point-light header writers call it each frame such a part is drawn.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
static void PS2SHADER_ADD_LIGHTCOL1(f32 *a, f32 *b, f32 s) {
    a[0] = flLIGHT[0].diffuse.r;
    a[1] = flLIGHT[0].diffuse.g;
    a[2] = flLIGHT[0].diffuse.b;
    a[3] = flLIGHT[0].diffuse.a;
    b[0] = flLIGHT[0].ambient.r * s;
    b[1] = flLIGHT[0].ambient.g * s;
    b[2] = flLIGHT[0].ambient.b * s;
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

/* Copies rows 0, 1 and 3 of the texture slide matrix (UV scroll: sliding a texture across its surface, as for running
   water) for VU1. The matrix is kept in the scratchpad (the processor's small fast memory), 16,320 bytes (0x3FC0) in.
   The sliding-texture header writers call it each frame such a part is drawn.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
static void PS2SHADER_ADD_UVSCROLL(f32 *out) {
    f32 *m = (f32 *)UV_SCROLL;

    /* match: written in VU0 instructions (the main processor's maths unit), which the compiler cannot write. */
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

/* Copies the bone matrices a bending part uses from the scratchpad (the processor's small fast memory; they start
   at 0x70003700) to out. mask holds one on/off switch per bone matrix: matrix n is copied when switch n is on.
   Vu1Pkt_Dir3ScrollFogBones calls it each frame such a part is drawn.
   Name: from Monster Hunter 1's symbols.
   match: kept as assembly (no C form gives the same program); it sits before its caller so the caller comes out
   the same as the original.
   Games: Both games.
   Versions: Japanese. */
static asm void PS2SHADER_FLMATRIX_COPY(u128 *out, u32 mask) {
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

/* Vu1Pkt_Plain: writes the header for the simplest programs, with no lights, fog, fade or slide: the room's base light
   (ambient, scaled, which every header starts with) and the matrices (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 3 and 4 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_Plain(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        Mat44 toScreen;
        Mat44 toClip;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_MATRICES(h, modelView);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_Dir3Scroll: writes the header for three direction lights and a sliding texture: base light, matrices, the
   lights' directions and colour, and the slide (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 7 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_Dir3Scroll(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        Mat44 toScreen;
        Mat44 toClip;
        VuDirLights lights;
        f32 scroll[3][4];
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    f32 dirs[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_MATRICES(h, modelView);
    SET_LIGHT_DIRECTIONS(dirs);
    PS2SHADER_ADD_LIGHTVECD3(h->lights.vectors[0], (f32 *)WORLD_MATRICES, dirs[0]);
    PS2SHADER_ADD_LIGHTCOL3(h->lights.diffuse[0], g->shader_ptr->colorScale);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_Scroll: writes the header for an unlit part with a sliding texture: the matrices and the texture slide (VU1
   drawing packet).
   Runs each frame a part drawn with VU1 program 8 and 9 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_Scroll(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        Mat44 toScreen;
        Mat44 toClip;
        f32 scroll[3][4];
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_MATRICES(h, modelView);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_Dir3ScrollFog: as Vu1Pkt_Dir3Scroll, with fog (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 11 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_Dir3ScrollFog(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        Mat44 toScreen;
        Mat44 toClip;
        VuDirLights lights;
        f32 scroll[3][4];
        VuFog fog;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    f32 dirs[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_MATRICES(h, modelView);
    SET_LIGHT_DIRECTIONS(dirs);
    PS2SHADER_ADD_LIGHTVECD3(h->lights.vectors[0], (f32 *)WORLD_MATRICES, dirs[0]);
    PS2SHADER_ADD_LIGHTCOL3(h->lights.diffuse[0], g->shader_ptr->colorScale);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    SET_FOG(h);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_Fade: writes the header for a part with a fade colour: the colour and the matrices (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 5 and 6 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_Fade(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        Mat44 toScreen;
        Mat44 toClip;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_MATRICES(h, modelView);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_FadeScroll: writes the fade colour, the matrices and the texture slide (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 10 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_FadeScroll(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        Mat44 toScreen;
        Mat44 toClip;
        f32 scroll[3][4];
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_MATRICES(h, modelView);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_FadeScrollFog: writes the fade colour, the matrices, the texture slide and the fog (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 13 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_FadeScrollFog(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        Mat44 toScreen;
        Mat44 toClip;
        f32 scroll[3][4];
        VuFog fog;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_MATRICES(h, modelView);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    SET_FOG(h);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_FadeScrollFogView: writes the fade colour, the matrices, the texture slide, the fog and the viewport (the part
   of the screen drawn to) (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 14
 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_FadeScrollFogView(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        Mat44 toScreen;
        Mat44 toClip;
        f32 scroll[3][4];
        VuFog fog;
        Mat44 viewport;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_MATRICES(h, modelView);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    h->viewport = flPS2VIEWPORT;
    SET_FOG(h);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_FadeView: writes the fade colour, the matrices and the viewport (the part of the screen drawn to) (VU1
   drawing packet).
   Runs each frame a part drawn with VU1 program 0 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_FadeView(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        Mat44 toScreen;
        Mat44 toClip;
        Mat44 viewport;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_MATRICES(h, modelView);
    h->viewport = flPS2VIEWPORT;
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFog: writes the header for one direction light and two point lights: the fog, the matrices, and the lights'
   places and colours (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 1 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_LitFog(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        VuLights lights;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FOG(h);
    SET_MATRICES(h, modelView);
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2(h->lights.vectors[0], h->lights.attenuation, (f32 *)WORLD_MATRICES, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->shader_ptr->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFogBones: as Vu1Pkt_LitFog for a part that bends: up to 32 bone matrices, each with its facing matrix (the
   bone's turn alone, for turning the surfaces' facing directions) (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 2 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_LitFogBones(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        VuLights lights;
        VuBones bones;
        VuHeaderEnd end;
    } Header;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);
    s32 i;

    START_HEADER(h, g, buf);
    SET_FOG(h);
    h->toScreen = flPS2VIEWPROJ;
    h->toClip = flPS2CLIPPROJ;
    SET_BONES(h, g, i);
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2_2(h->lights.vectors[0], h->lights.attenuation, (f32 *)VIEW_MATRIX, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->shader_ptr->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFogView: as Vu1Pkt_LitFog, with the viewport matrix (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 15 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_LitFogView(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        Mat44 viewport;
        VuLights lights;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FOG(h);
    SET_MATRICES(h, modelView);
    h->viewport = flPS2VIEWPORT;
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2(h->lights.vectors[0], h->lights.attenuation, (f32 *)WORLD_MATRICES, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->shader_ptr->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFogViewBones: as Vu1Pkt_LitFogBones, with the viewport matrix (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 16 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_LitFogViewBones(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        Mat44 viewport;
        VuLights lights;
        VuBones bones;
        VuHeaderEnd end;
    } Header;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);
    s32 i;

    START_HEADER(h, g, buf);
    SET_FOG(h);
    h->toScreen = flPS2VIEWPROJ;
    h->toClip = flPS2CLIPPROJ;
    h->viewport = flPS2VIEWPORT;
    SET_BONES(h, g, i);
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2_2(h->lights.vectors[0], h->lights.attenuation, (f32 *)VIEW_MATRIX, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->shader_ptr->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFadeFog: as Vu1Pkt_LitFog, with the fade colour (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 22 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_LitFadeFog(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        VuLights lights;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_FOG(h);
    SET_MATRICES(h, modelView);
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2(h->lights.vectors[0], h->lights.attenuation, (f32 *)WORLD_MATRICES, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->shader_ptr->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFadeFogBones: as Vu1Pkt_LitFogBones, with the fade colour (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 23 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_LitFadeFogBones(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        VuLights lights;
        VuBones bones;
        VuHeaderEnd end;
    } Header;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);
    s32 i;

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_FOG(h);
    h->toScreen = flPS2VIEWPROJ;
    h->toClip = flPS2CLIPPROJ;
    SET_BONES(h, g, i);
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2_2(h->lights.vectors[0], h->lights.attenuation, (f32 *)VIEW_MATRIX, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->shader_ptr->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFadeFogScroll: as Vu1Pkt_LitFadeFog, with the texture slide (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 18 and 20 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_LitFadeFogScroll(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        f32 scroll[3][4];
        VuLights lights;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_FOG(h);
    SET_MATRICES(h, modelView);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2(h->lights.vectors[0], h->lights.attenuation, (f32 *)WORLD_MATRICES, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->shader_ptr->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFadeFogScrollBones: Vu1Pkt_ stands for VU1 drawing packet.
   Vu1Pkt_LitFadeFogScrollBones: the header of the bending lit programs with fade, fog and a sliding texture: the fade
   colour, the fog, the matrices, the texture slide, three lights (one direction light and two point lights) and up
   to 32 bone matrices, each with its facing matrix (the bone's turn alone, for turning the surfaces' facing
   directions). No viewport (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 19 and 21 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_LitFadeFogScrollBones(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        f32 scroll[3][4];
        VuLights lights;
        VuBones bones;
        VuHeaderEnd end;
    } Header;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);
    s32 i;

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_FOG(h);
    h->toScreen = flPS2VIEWPROJ;
    h->toClip = flPS2CLIPPROJ;
    SET_BONES(h, g, i);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2_2(h->lights.vectors[0], h->lights.attenuation, (f32 *)VIEW_MATRIX, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->shader_ptr->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_PointFadeFogScrollView: Vu1Pkt_ stands for VU1 drawing packet.
   Vu1Pkt_PointFadeFogScrollView: the header for a part lit by one point light, with fade, fog, a sliding texture and
   the viewport (the part of the screen drawn to): the fade colour, the fog, the matrices, the viewport, the texture
   slide and the light's place and colours. As every header, it ends by going on to buf and starting the VU1 program
   (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 24 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_PointFadeFogScrollView(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        Mat44 viewport;
        f32 scroll[3][4];
        VuPointLight light;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    f32 position[4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_FOG(h);
    SET_MATRICES(h, modelView);
    h->viewport = flPS2VIEWPORT;
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    position[0] = flLIGHT[0].position.x;
    position[3] = 1.0f;
    position[1] = flLIGHT[0].position.y;
    position[2] = flLIGHT[0].position.z;
    PS2SHADER_ADD_LIGHTVECP1(h->light.position[0], h->light.attenuation, WORLD_MATRICES, position);
    PS2SHADER_ADD_LIGHTCOL1(h->light.diffuse, h->light.ambient, g->shader_ptr->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_PointFadeScrollView: as Vu1Pkt_PointFadeFogScrollView, without fog (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 25 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_PointFadeScrollView(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        Mat44 toScreen;
        Mat44 toClip;
        Mat44 viewport;
        f32 scroll[3][4];
        VuPointLight light;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    f32 position[4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_MATRICES(h, modelView);
    h->viewport = flPS2VIEWPORT;
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    position[0] = flLIGHT[0].position.x;
    position[3] = 1.0f;
    position[1] = flLIGHT[0].position.y;
    position[2] = flLIGHT[0].position.z;
    PS2SHADER_ADD_LIGHTVECP1(h->light.position[0], h->light.attenuation, WORLD_MATRICES, position);
    PS2SHADER_ADD_LIGHTCOL1(h->light.diffuse, h->light.ambient, g->shader_ptr->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_Dir3ScrollFogBones: the header for a part that bends, lit by three direction lights: the bones' matrices, the
   lights' directions and colour, fog and the texture slide (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 12 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_Dir3ScrollFogBones(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        Mat44 toScreen;
        Mat44 toClip;
        VuDirLights lights;
        VuFog fog;
        f32 scroll[3][4];
        VuBones bones;
        VuHeaderEnd end;
    } Header;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    flPS2matMul(h->toScreen.m[0], (f32 *)VIEW_MATRIX, flPS2VIEWPROJ.m[0]);
    flPS2matMul(h->toClip.m[0], (f32 *)VIEW_MATRIX, flPS2CLIPPROJ.m[0]);
    SET_LIGHT_DIRECTIONS(h->lights.vectors);
    PS2SHADER_FLMATRIX_COPY((u128 *)h->bones.matrices, g->matrix_use_flag);
    PS2SHADER_ADD_LIGHTCOL3(h->lights.diffuse[0], g->shader_ptr->colorScale);
    SET_FOG(h);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFogScrollBones: as Vu1Pkt_LitFogBones, with the texture slide (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 17 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_LitFogScrollBones(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        f32 scroll[3][4];
        VuLights lights;
        VuBones bones;
        VuHeaderEnd end;
    } Header;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);
    s32 i;

    START_HEADER(h, g, buf);
    SET_FOG(h);
    h->toScreen = flPS2VIEWPROJ;
    h->toClip = flPS2CLIPPROJ;
    SET_BONES(h, g, i);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2_2(h->lights.vectors[0], h->lights.attenuation, (f32 *)VIEW_MATRIX, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->shader_ptr->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_FadeScrollView: the header for an unlit part with fade, a sliding texture and the viewport: the fade colour,
   the matrices, the texture slide and the viewport (VU1 drawing packet).
   Runs each frame a part drawn with VU1 program 26 is drawn (Model_Draw calls it through the program
   table; Vu1_SelectProgram picks the program).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Vu1Pkt_FadeScrollView(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        Mat44 toScreen;
        Mat44 toClip;
        f32 scroll[3][4];
        Mat44 viewport;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_MATRICES(h, modelView);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    h->viewport = flPS2VIEWPORT;
    END_HEADER(h, start);
    return (u32)h;
}
