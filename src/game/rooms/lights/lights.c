// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > rooms > lights > lights.c */
/* GAME.BIN: the scene's lights, fog and camera defaults. */

#include "common.h"
#include "options.h"
#include "scene.h"
#include "object.h"
#include "model.h"
#include "enemy.h"
#include "camera.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "effect_parts.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "collection_f2.h"
#include "hit_shapes.h"
#include "room_change_decls.h"
#include "shared_decls.h"
#include "queen_leech_actions.h"
#include "lights_decls.h"

/* A light of the room (0x38 bytes). */
typedef struct {
    u8 on;              /* 0x00 */
    u8 group;           /* 0x01: 0: any */
    u8 kind;            /* 0x02: (the second set) 0 point, 2 off, 3/4 ... */
    u8 pad3;
    f32 color[4];       /* 0x04 */
    f32 unk14[4];       /* 0x14 */
    f32 pos[3];         /* 0x24 */
    f32 range;          /* 0x30: its falloff (0: off) */
    f32 reach;          /* 0x34: (the second set) how far it reaches */
} RoomLight;

/* Clears n bytes (the game's inline loop). */
#define CLEAR(p, n)                                                                         \
    {                                                                                       \
        u8 *q_ = (u8 *)(p);                                                                 \
        s32 n_ = (n);                                                                       \
        if (q_ != NULL) {                                                                   \
            do {                                                                            \
                *q_++ = 0;                                                                  \
            } while (--n_ != 0);                                                            \
        }                                                                                   \
    }

/* The characters' light for drawing in room group g: the brightest at the group's point (or the
   own light set, publish_global_light_parameter_blocks). */
typedef struct {
    u8 unk0[0x2B38];
    u8 groupArg[0x18];      /* 0x2B38 */
    f32 groupPos[0x18][3];  /* 0x2B50 */
} RoomGroups;

extern s8 D_0023BF64;
extern s8 gLightSlotsUsed;
extern RoomLight D_007131A0[64];
extern RoomLight D_007123A0[64];     /* the second set (the two strongest light the characters) */
extern u8 gRoomLights[0x80];

/* out = a + b, each component kept within 0..1 (light colours). */

extern RoomGroups D_00470090;

f32 score_light_payload(f32 *l, f32 *p);
void select_top_two_eligible_lights(f32 *p, s32 group);
void publish_global_light_parameter_blocks(void);

void Lights_Init(void);
/* 58 of 325 words differ: the same stores and values, but the compiler schedules the constant loads (0x4304, 0x6F9 as
   float) and the colour stores in a different order */
#ifdef NON_MATCHING
/* Both games. */
void Lights_Init(void) {
    gSceneLights.a[0].w[7] = 0;
    gSceneLights.a[0].w[6] = 0;
    gSceneLights.a[0].w[3] = 1.0f;
    gSceneLights.a[0].w[20] = 100.0f;
    gSceneLights.a[0].w[2] = 1.0f;
    gSceneLights.a[0].w[1] = 1.0f;
    gSceneLights.a[0].w[5] = 0;
    gSceneLights.a[0].w[0] = 0;
    gSceneLights.a[0].w[18] = 0;
    gSceneLights.b[1].w[17] = 132.0f;
    gSceneLights.a[0].w[17] = 0;
    gSceneLights.b[1].w[18] = 340.0f;
    gSceneLights.a[0].w[16] = 0;
    gSceneLights.a[0].w[19] = 0;
    gSceneLights.a[0].w[21] = 0;
    gSceneLights.b[1].w[16] = 1785;
    gSceneLights.a[1].w[7] = 0;
    gSceneLights.a[1].w[6] = 0;
    gSceneLights.a[1].w[5] = 0;
    gSceneLights.a[1].w[13] = 0;
    gSceneLights.a[1].w[14] = 0;
    gSceneLights.a[1].w[15] = -1.0f;
    gSceneLights.a[1].w[0] = 0;
    gSceneLights.a[2].w[7] = 0;
    gSceneLights.a[2].w[6] = 0;
    gSceneLights.a[2].w[5] = 0;
    gSceneLights.a[2].w[13] = 0;
    gSceneLights.a[2].w[14] = 0;
    gSceneLights.a[2].w[15] = -1.0f;
    gSceneLights.a[2].w[0] = 0;
    gSceneLights.enable[0] = 2;
    gSceneLights.enable[2] = 1;
    gSceneLights.enable[1] = 1;
    gSceneLights.enable[3] = 1;
    gSceneLights.b[0].w[7] = 0;
    gSceneLights.b[0].w[6] = 0;
    gSceneLights.b[0].w[5] = 0;
    gSceneLights.b[0].w[13] = 0;
    gSceneLights.b[0].w[14] = 0;
    gSceneLights.b[0].w[15] = -1.0f;
    gSceneLights.b[0].w[0] = 0;
    gSceneLights.b[1].w[3] = 1.0f;
    gSceneLights.b[1].w[2] = 1.0f;
    gSceneLights.b[1].w[1] = 1.0f;
    gSceneLights.b[1].w[7] = 0;
    gSceneLights.b[1].w[6] = 0;
    gSceneLights.b[1].w[5] = 0;
    gSceneLights.b[1].w[13] = 0;
    gSceneLights.b[1].w[14] = 0;
    gSceneLights.b[1].w[15] = -1.0f;
    gSceneLights.b[2].w[15] = -1.0f;
    gSceneLights.b[1].w[0] = 0;
    gSceneLights.a[1].w[19] = 0;
    gSceneLights.a[1].w[21] = 0;
    gSceneLights.b[2].w[11] = 0;
    gSceneLights.b[2].w[10] = 0;
    gSceneLights.b[2].w[9] = 0;
    gSceneLights.b[2].w[3] = 1.0f;
    gSceneLights.b[2].w[2] = 1.0f;
    gSceneLights.b[2].w[1] = 1.0f;
    gSceneLights.b[2].w[7] = 0;
    gSceneLights.b[2].w[6] = 0;
    gSceneLights.b[2].w[5] = 0;
    gSceneLights.b[2].w[13] = 0;
    gSceneLights.b[2].w[14] = 0;
    gSceneLights.b[2].w[0] = 0;
    gSceneLights.b[2].w[18] = 0;
    gSceneLights.b[2].w[17] = 0;
    gSceneLights.b[2].w[16] = 0;
    gSceneLights.b[2].w[19] = 0;
    gSceneLights.b[2].w[21] = 0;
    gSceneLights.enable[5] = 2;
    gSceneLights.enable[4] = 2;
    gSceneLights.a[0].w[11] = 0.2f;
    gSceneLights.a[0].w[10] = 0.2f;
    gSceneLights.a[0].w[9] = 0.2f;
    gSceneLights.a[1].w[11] = 0.01f;
    gSceneLights.a[1].w[10] = 0.01f;
    gSceneLights.a[1].w[9] = 0.01f;
    gSceneLights.a[1].w[3] = 0.2f;
    gSceneLights.a[1].w[2] = 0.2f;
    gSceneLights.a[1].w[1] = 0.2f;
    gSceneLights.a[2].w[11] = 0.01f;
    gSceneLights.a[2].w[10] = 0.01f;
    gSceneLights.a[2].w[9] = 0.01f;
    gSceneLights.a[2].w[3] = 0.2f;
    gSceneLights.a[2].w[2] = 0.2f;
    gSceneLights.a[2].w[1] = 0.2f;
    gSceneLights.b[0].w[11] = 0.01f;
    gSceneLights.b[0].w[10] = 0.01f;
    gSceneLights.b[0].w[9] = 0.01f;
    gSceneLights.b[0].w[3] = 0.2f;
    gSceneLights.b[0].w[2] = 0.2f;
    gSceneLights.b[0].w[1] = 0.2f;
    gSceneLights.b[1].w[11] = 0.1f;
    gSceneLights.b[1].w[10] = 0.1f;
    gSceneLights.b[1].w[9] = 0.1f;
    gSceneLights.b[1].w[20] = 0.01f;
    gSceneLights.b[2].w[20] = 0.01f;
    flSetRenderState(0xE, 0xFF808080);
    gSceneLights.fogColor[0] = 0;
    gSceneLights.unk31D = -1;
    gSceneLights.fogNear = 100.0f;
    gSceneLights.fogColor[1] = 0;
    gSceneLights.fogColor[2] = 0;
    gSceneLights.ambient[0] = 7;
    gSceneLights.ambient[1] = 0xA;
    gSceneLights.ambient[2] = 0x14;
    gSceneLights.ambient[3] = 0x80;
    gSceneLights.color1[0] = 0xFF;
    gSceneLights.fogFar = 4300;
    gSceneLights.color1[1] = 0xFF;
    gSceneLights.color1[2] = 0xFF;
    gSceneLights.color1[3] = 0xFF;
    gSceneLights.color2[3] = 0xFF;
    gSceneLights.color2[0] = 0x80;
    gSceneLights.color2[1] = 0x80;
    gSceneLights.color2[2] = 0x80;
    memset(&gSceneLights.offset1, 0, sizeof(gSceneLights.offset1));
    memset(&gSceneLights.offset2, 0, sizeof(gSceneLights.offset2));
    memset(&gSceneLights.unk310, 0, sizeof(gSceneLights.unk310));
    memset(&gSceneLights.unk304, 0, sizeof(gSceneLights.unk304));
    memset(&gSceneLights.offset0, 0, sizeof(gSceneLights.offset0));
    memset(D_007131A0, 0, sizeof(D_007131A0));
    D_0023BF64 = 0;
    memset(D_007123A0, 0, sizeof(D_007123A0));
    gLightSlotsUsed = 0;
    D_0023BF5C = 0;
    memset(gRoomLights, 0, sizeof(gRoomLights));
    gSceneLights.unk328 = 0;
    gSceneLights.unk31E = -1;
    gSceneLights.mode = -1;
    gSceneLights.unk32C = 1;
    gSceneLights.unk324 = 0;
    gSceneLights.unk320 = 0;
    gSceneLights.flags = 0;
}
#endif

/* Adds a value to a colour component and clamps the result to 0 to 255.
   Both games. */
static inline s16 clamp_color(s16 c, s16 add) {
    s16 v;

    v = c + add;
    return v < 0 ? 0 : v > 0xFF ? 0xFF : v;
}

static void add_rgb_vectors(Vec3 *out, Vec3 *v, Vec3 *a);

/* Mode 0: three lights from angles (the third may follow the camera), ambient and fog.
   Both games. */
void publish_primary_scene_light_directions(void) {
    Mat44 m;
    f32 v[3];
    s32 i;
    s16 r;
    s16 g;
    s16 b;
    s16 a;
    f32 far;

    for (i = 0; i < 3; i++) {
        if (gSceneLights.enable[i] == 1) {
            Mtx_SetAngles(gSceneLights.angA[i].x, gSceneLights.angA[i].y, gSceneLights.angA[i].z, &m);
            flvecApplyMat33((Vec3 *)v, &D_006EC0C8, &m);
            gSceneLights.a[i].w[13] = v[0];
            gSceneLights.a[i].w[14] = v[1];
            gSceneLights.a[i].w[15] = v[2];
        }
        if (gSceneLights.enable[i + 3] == 1) {
            if ((gSceneLights.flags & 1) && gGame.msgPlaying == 0) {
                Vec3_Sub((Vec3 *)v, &gCamera.target, &gCamera.pos);
                flvecNormalize((Vec3 *)v);
            } else {
                Mtx_SetAngles(gSceneLights.angB[i].x, gSceneLights.angB[i].y, gSceneLights.angB[i].z, &m);
                flvecApplyMat33((Vec3 *)v, &D_006EC0C8, &m);
            }
            gSceneLights.b[i].w[13] = v[0];
            gSceneLights.b[i].w[14] = v[1];
            gSceneLights.b[i].w[15] = v[2];
        }
    }
    r = clamp_color(gSceneLights.ambient[0], gSceneLights.offset0[0]);
    g = clamp_color(gSceneLights.ambient[1], gSceneLights.offset0[1]);
    b = clamp_color(gSceneLights.ambient[2], gSceneLights.offset0[2]);
    a = clamp_color(gSceneLights.ambient[3], gSceneLights.offset0[3]);
    flSetRenderState(0xF, b | (g << 8 | (a << 24 | r << 16)));
    flSetRenderState(0x10, *(u32 *)&gSceneLights.fogNear);
    far = gSceneLights.fogFar;
    if (gSceneLights.fogNear == far) {
        far += 1.0f;
    }
    flSetRenderState(0x11, *(u32 *)&far);
    flSetRenderState(0x67, -1);
    flSetRenderState(0x14, gSceneLights.fogColor[2] |
                               ((gSceneLights.fogColor[0] << 16) | 0xFF000000 | (gSceneLights.fogColor[1] << 8)));
}

/* Mode 1: ambient and the first light as it is. */

/* Sends the scene's primary colour, clamped with its offsets, to the render state, and its second colour when
   enabled.
   Both games. */
void Lights_ApplyPrimaryColour(void) {
    s16 r;
    s16 g;
    s16 b;
    s16 a;

    r = clamp_color(gSceneLights.color1[0], gSceneLights.offset1[0]);
    g = clamp_color(gSceneLights.color1[1], gSceneLights.offset1[1]);
    b = clamp_color(gSceneLights.color1[2], gSceneLights.offset1[2]);
    a = clamp_color(gSceneLights.color1[3], gSceneLights.offset1[3]);
    flSetRenderState(0xE, b | (g << 8 | (a << 24 | r << 16)));
    if (gSceneLights.enable[0] != 0) {
        flSetRenderState(0x5A, (u32)&gSceneLights.a[0]);
    }
}

/* Mode 2: ambient and the second set of lights, the first moved by unk304.
   Both games. */
void Lights_ApplySecondSet(void) {
    Light l;
    s16 r;
    s16 g;
    s16 b;
    s16 a;

    r = clamp_color(gSceneLights.color2[0], gSceneLights.offset2[0]);
    g = clamp_color(gSceneLights.color2[1], gSceneLights.offset2[1]);
    b = clamp_color(gSceneLights.color2[2], gSceneLights.offset2[2]);
    a = clamp_color(gSceneLights.color2[3], gSceneLights.offset2[3]);
    flSetRenderState(0xE, b | (g << 8 | (a << 24 | r << 16)));
    if (gSceneLights.enable[3] != 0) {
        memcpy(&l, &gSceneLights.b[0], sizeof(Light));
        add_rgb_vectors((Vec3 *)&l.w[1], (Vec3 *)&gSceneLights.b[0].w[1], &gSceneLights.unk304);
        add_rgb_vectors((Vec3 *)&l.w[9], (Vec3 *)&gSceneLights.b[0].w[9], &gSceneLights.unk304);
        flSetRenderState(0x5A, (u32)&l);
    }
    if (gSceneLights.enable[4] != 0) {
        flSetRenderState(0x5B, (u32)&gSceneLights.b[1]);
    }
    if (gSceneLights.enable[5] != 0) {
        flSetRenderState(0x5C, (u32)&gSceneLights.b[2]);
    }
}

/* Sets the lighting mode (0-2) unless it is already set.
   Both games. */
void Lights_SetMode(s32 mode) {
    if (gSceneLights.mode != mode) {
        switch (mode) {
        case 0:
            publish_primary_scene_light_directions();
            break;
        case 1:
            Lights_ApplyPrimaryColour();
            break;
        case 2:
            Lights_ApplySecondSet();
            break;
        }
        gSceneLights.mode = mode;
    }
}

#ifdef VERSION_F2
extern u8 Character_DrawBlobShadow[];
#endif
/* A blob shadow under o, on the floor below its shadow point when that is close under it.
   Both games. */
void queue_ground_projected_effect(DrawObjFull *o) {
    f32 p[3];
    u8 kind;

    if (o->unk1A8 != 0 && (f32)((s16 *)o->unk1A8)[1] > 0.0f && D_0048BF88[0] == 0) {
        set_shadow_from_shadow_def(o);
        p[0] = o->shadowX;
        p[2] = o->shadowZ;
        p[1] = 50.0f + o->pos[1];
        p[1] = Coll_GetFloorHeight(p, &kind, 0xFF);
        if (p[1] < 10.0f + o->pos[1]) {
            p[1] += 3.0f;
#ifdef VERSION_F2
            DrawCb_AddByCameraDistance(Character_DrawBlobShadow, o, p);
#else
            DrawCb_AddByCameraDistance(Character_DrawBlobShadow, o, p);
#endif
        }
    }
}

/* The task that holds a light record with the actor it follows. */
typedef struct {
    u8 pad0[0x24];
    Thing *owner;     /* 0x24 */
    RoomLight *light; /* 0x28 */
} LightTask;

/* The surface group byte of an actor. */
typedef struct {
    u8 pad0[0x175];
    u8 surfaceGroup; /* 0x175 */
} SurfaceGroupView;

RoomLight *allocate_lighting_primary_record(void *def, u8 group, u8 kind);

/* Builds a light from the orange preset placed at pos, binds it to the actor's surface group and starts the task
   that holds it with the actor; an actor that is not in step 0xB of its action 2 gets no light, and in File 2
   none is made while feature 0xAE is off.
   Both games. */
void create_orange_light_task(Thing *t, Vec3 *pos) {
    /* Each game has its own copy of the orange preset. */
#ifdef VERSION_F2
    LightDef l = D_0072DA00;
#else
    LightDef l = D_006EC170;
#endif
    LightTask *task;

#ifdef VERSION_F2
    if (disabled_feature_query_zero(0xAE) != 0) {
        return;
    }
#endif
    if (t != NULL && (t->act[0] != 2 || t->act[1] != 0xB)) {
        return;
    }
    *(Vec3 *)l.pos = *pos;
    if ((task = create_callback_task(0, func_005A7D30)) != NULL) {
        task->light = allocate_lighting_primary_record(&l, ((SurfaceGroupView *)t)->surfaceGroup, 0);
        task->owner = t;
    }
}

/* Draws o's shadow as the scene says for its kind: the model's own (queue_drop_shadow, needing its
   character data) or a blob (queue_ground_projected_effect).
   Both games. */
void choose_actor_auxiliary_geometry(DrawObjFull *o) {
    s32 m;

    switch (o->type) {
    case 0:
        if (o->npcModel != 0) {
            m = gSceneLights.shadows & 3;
            if (m == 0 || m == 2) {
                queue_ground_projected_effect(o);
            }
        } else if (o->kind == gGame.playerNo) {
            m = gSceneLights.shadows & 3;
            if (m == 0) {
                if (((Slot1468 *)o->model)->unk1460 != NULL) {
                    queue_drop_shadow(o);
                }
            } else if (m == 2) {
                queue_ground_projected_effect(o);
            }
        } else {
            m = (gSceneLights.shadows & 0xC) >> 2;
            if (m == 0) {
                if (((Slot1468 *)o->model)->unk1460 != NULL) {
                    queue_drop_shadow(o);
                }
            } else if (m == 2) {
                queue_ground_projected_effect(o);
            }
        }
        break;
    case 1:
        if (((Slot1468 *)o->model)->unk1460 != NULL) {
            m = (gSceneLights.shadows & 0x30) >> 4;
            if (m == 0) {
                queue_drop_shadow(o);
            } else if (m == 2) {
                queue_ground_projected_effect(o);
            }
        }
        break;
    case 2:
        m = (gSceneLights.shadows & 0xC0) >> 6;
        if (m == 0) {
#ifdef VERSION_F2
            if (gThingKinds[o->kind].defs[FIELD(o, u16, 0xBD2)].hasData == 0
                    || ((Slot1468 *)o->model)->unk1460 == NULL) {
#else
            if (gThingKinds[o->kind].defs[o->virusHold3].hasData == 0 || ((Slot1468 *)o->model)->unk1460 == NULL) {
#endif
                queue_ground_projected_effect(o);
            } else {
                queue_drop_shadow(o);
            }
        } else if (m == 2) {
            queue_ground_projected_effect(o);
        }
        break;
    }
}

/* Makes room light i (out of range or off: none) the characters' light.
   Both games. */
void publish_selected_auxiliary_light_payload(s32 i) {
    RoomLight *l;

    if (i >= 0 && i < 64) {
        l = &D_007131A0[i];
        if (l->on) {
            memcpy(&gSceneLights.a[0].w[1], l->color, 0x10);
            memcpy(&gSceneLights.a[0].w[9], l->unk14, 0x10);
            memcpy(&gSceneLights.a[0].w[16], l->pos, 0xC);
            gSceneLights.a[0].w[20] = l->range;
        } else {
            memset(&gSceneLights.a[0], 0, 0x68);
        }
    } else {
        memset(&gSceneLights.a[0], 0, 0x68);
    }
    if (gSceneLights.enable[0] != 0) {
        flSetRenderState(0x5A, (u32)&gSceneLights.a[0]);
    }
    gSceneLights.mode = -1;
}

/* The brightest room light at p (of the group, or of any with 0) becomes the characters'.
   Both games. */
void scan_sixty_four_auxiliary_lights(f32 *p, s32 group) {
    RoomLight *l;
    f32 max;
    f32 v;
    s16 best;
    s16 i;

    best = -1;
    i = 0;
    max = 0.0f;
    for (; i < 64; i++) {
        l = &D_007131A0[i];
        if (l->on == 0 || l->range == 0.0f) {
            continue;
        }
        if (group != 0 && l->group != 0 && (group & 0xFF) != (l->group & 0xFF)) {
            continue;
        }
        v = score_light_payload(l->color, p);
        if (max < v) {
            max = v;
            best = i;
        }
    }
    publish_selected_auxiliary_light_payload(best);
}

/* A free light of the second set (marked on), or NULL.
   Both games. */
RoomLight *Light_AllocSlot(void) {
    s32 i;
    RoomLight *l;
    RoomLight *r = NULL;

    if (gLightSlotsUsed >= 0x40) {
        return r;
    }
    for (i = 0; i < 64; i++) {
        l = &D_007123A0[i];
        if (l->on == 0) {
            r = l;
            l->on = 1;
            gLightSlotsUsed++;
            break;
        }
    }
    return r;
}

/* Frees a light of the second set; 1 when it was on.
   Both games. */
s32 Light_FreeSlot(RoomLight *l) {
    if (gLightSlotsUsed <= 0) {
        return 0;
    }
    if (l != NULL && l->on != 0) {
        memset(l, 0, sizeof(RoomLight));
        gLightSlotsUsed--;
        return 1;
    }
    return 0;
}

/* Adds a light of the second set from def (0x34 bytes: color on), of the group and kind.
   Both games. */
RoomLight *allocate_lighting_primary_record(void *def, u8 group, u8 kind) {
    RoomLight *l;

    if ((l = Light_AllocSlot()) != NULL) {
        if (def != NULL) {
            memcpy(l->color, def, 0x34);
        }
        l->group = group;
        l->kind = kind;
    }
    return l;
}

/* How bright light l (from its colour) is at p: its brightest channel, falling off with the
   distance; -1 without either.
   Both games. */
f32 score_light_payload(f32 *l, f32 *p) {
    f32 k;
    f32 d;
    f32 m;

    if (l == NULL || p == NULL) {
        return -1.0f;
    }
    d = flvecCalcDistance(l + 8, p);
    if (d == 0.0f) {
        k = D_00239CA8;
    } else {
        k = 1.0f / (l[11] * d);
    }
    m = l[0];
    if (m < l[1]) {
        m = l[1];
    }
    if (m < l[2]) {
        m = l[2];
    }
    return k * m;
}

/* How bright light l (from its colour) is at p: falling off to 0 at l[12] by a quarter cosine,
   times its brightest channel; -1 without either.
   Both games. */
f32 evaluate_cosine_radial_light_weight(f32 *l, f32 *p) {
    f32 r = 0.0f;
    f32 d;
    f32 m;

    if (l == NULL || p == NULL) {
        return -1.0f;
    }
    if (l[12] == 0.0f) {
        return r;
    }
    d = flvecCalcDistance(l + 8, p);
    if (d <= l[12]) {
        r = flCos(D_00239CDC * (d / l[12]));
        m = l[0];
        if (m < l[1]) {
            m = l[1];
        }
        if (m < l[2]) {
            m = l[2];
        }
        r *= m;
    }
    return r;
}
/* The two strongest lights of the second set at p (of the group, or any with 0) become the
   characters' other two lights (Scene b[1], b[2]); kind 0 lights over D_00239CE0 count 0.5,
   kind 4 1, kind 2 none; the others' colours are scaled to their strength and added to the
   ambient (unk310).
   Both games. */
#ifdef NON_MATCHING   /* register allocation and the lights' address arithmetic */
void select_top_two_eligible_lights(f32 *p, s32 group) {
    s8 idx[2];
    f32 best[2];
    f32 c2[4];
    f32 c1[4];
    RoomLight *l;
    f32 *c;
    f32 v;
    f32 m;
    s32 i;

    CLEAR(best, 8);
    *(s16 *)idx = D_0023AE8C;
    if (p == NULL) {
        return;
    }
    for (i = 0; i < 64; i++) {
        l = &D_007123A0[i];
        if (l->on == 0 || l->range <= 0.0f) {
            continue;
        }
        if (group != 0 && l->group != 0 && (group & 0xFF) != (l->group & 0xFF)) {
            continue;
        }
        c = l->color;
        if (l->kind == 2) {
            continue;
        }
        if (l->kind == 0) {
            v = evaluate_cosine_radial_light_weight(c, p);
            if (v > 0.0f && c[11] > D_00239CE0) {
                v = 0.5f;
            }
        } else if (l->kind == 4) {
            v = 1.0f;
        } else {
            v = evaluate_cosine_radial_light_weight(c, p);
        }
        if (!(v <= best[0])) {
            best[1] = best[0];
            idx[1] = idx[0];
            best[0] = v;
            idx[0] = i;
        } else if (!(v <= best[1])) {
            best[1] = v;
            idx[1] = i;
        }
    }
    for (i = 0; i < 2; i++) {
        if (idx[i] >= 0) {
            l = &D_007123A0[idx[i]];
            c = l->color;
            if (l->kind == 0 || l->kind == 3 || l->kind == 4) {
                memcpy(&gSceneLights.b[i + 1].w[1], c, 0x10);
                memcpy(&gSceneLights.b[i + 1].w[9], c + 4, 0x10);
                memcpy(&gSceneLights.b[i + 1].w[16], c + 8, 0xC);
                gSceneLights.b[i + 1].w[20] = c[11];
            } else {
                m = c[0];
                if (m < c[1]) {
                    m = c[1];
                }
                if (m < c[2]) {
                    m = c[2];
                }
                best[i] = best[i] / m;
                c1[0] = c[0] * best[i];
                c1[1] = c[1] * best[i];
                c1[2] = c[2] * best[i];
                c2[0] = c[4] * best[i];
                c2[1] = c[5] * best[i];
                c2[2] = c[6] * best[i];
                add_rgb_vectors((Vec3 *)&gSceneLights.b[i + 1].w[1], (Vec3 *)c1, &gSceneLights.unk310);
                add_rgb_vectors((Vec3 *)&gSceneLights.b[i + 1].w[9], (Vec3 *)c2, &gSceneLights.unk310);
                memcpy(&gSceneLights.b[i + 1].w[16], c + 8, 0xC);
                gSceneLights.b[i + 1].w[20] = c[11];
            }
        } else {
            memset(&gSceneLights.b[i + 1], 0, sizeof(Light));
        }
    }
    if (gSceneLights.enable[4] != 0) {
        flSetRenderState(0x5B, (u32)&gSceneLights.b[1]);
    }
    if (gSceneLights.enable[5] != 0) {
        flSetRenderState(0x5C, (u32)&gSceneLights.b[2]);
    }
    gSceneLights.mode = -1;
}
#endif

/* Adds two colour vectors and limits each component to 0 to 1.
   Both games. */
static void add_rgb_vectors(Vec3 *out, Vec3 *a, Vec3 *b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    out->x = out->x < 0.0f ? 0.0f : out->x > 1.0f ? 1.0f : out->x;
    out->y = out->y < 0.0f ? 0.0f : out->y > 1.0f ? 1.0f : out->y;
    out->z = out->z < 0.0f ? 0.0f : out->z > 1.0f ? 1.0f : out->z;
}

/* Hands the renderer the enabled lights: command 0x5A gets mode 2's first light moved by unk304, 0x5B and
   0x5C get mode 0's second and third as they are; then no mode is current.
   Both games. */
void publish_global_light_parameter_blocks(void) {
    Light l;

    if (gSceneLights.enable[3] != 0) {
        memcpy(&l, &gSceneLights.b[0], sizeof(Light));
        add_rgb_vectors((Vec3 *)&l.w[1], (Vec3 *)&gSceneLights.b[0].w[1], &gSceneLights.unk304);
        add_rgb_vectors((Vec3 *)&l.w[9], (Vec3 *)&gSceneLights.b[0].w[9], &gSceneLights.unk304);
        flSetRenderState(0x5A, (u32)&l);
    }
    if (gSceneLights.enable[1] != 0) {
        flSetRenderState(0x5B, (u32)&gSceneLights.a[1]);
    }
    if (gSceneLights.enable[2] != 0) {
        flSetRenderState(0x5C, (u32)&gSceneLights.a[2]);
    }
    gSceneLights.mode = -1;
}

/* Restores the renderer's first light (mode 2's, moved by unk304).
   Both games. */
void publish_base_lighting_block(void) {
    Light l;

    memcpy(&l, &gSceneLights.b[0], sizeof(Light));
    add_rgb_vectors((Vec3 *)&l.w[1], (Vec3 *)&gSceneLights.b[0].w[1], &gSceneLights.unk304);
    add_rgb_vectors((Vec3 *)&l.w[9], (Vec3 *)&gSceneLights.b[0].w[9], &gSceneLights.unk304);
    flSetRenderState(0x5A, (u32)&l);
}

/* Publishes the global light settings, or picks the best of sixty-four auxiliary lights when the caller does not
   own the lights.
   Both games. */
void route_global_light_publication(u8 g, u8 own) {
    if (own == 1) {
        publish_global_light_parameter_blocks();
        return;
    }
    scan_sixty_four_auxiliary_lights(D_00470090.groupPos[g], D_00470090.groupArg[g]);
}

/* A new entry from Light_AllocRecord with src's 0x34 bytes (when given) copied in at 4 and b at 1.
   Both games. */
void *allocate_lighting_auxiliary_record(void *src, s32 b) {
    u8 *e;

    if ((e = Light_AllocRecord()) != NULL) {
        if (src != NULL) {
            memcpy(e + 4, src, 0x34);
        }
        e[1] = b;
    }
    return e;
}

/* Selects the held weapon's motion channel table from the player's bank and resets its frame and flags.
   Both games. */
void Weapon_SelectMotionSet(DrawObjFull *o, s32 which) {
    ItemObj *w;
    s32 **hdr;

    if (o->handItem == 0) {
        return;
    }
    w = gRoomItems[o->handItem].obj;
    if (w == NULL) {
        return;
    }
    if (o->type == 0) {
        w->anim = 1;
        hdr = (s32 **)D_00713FC0[o->kind];
        w->animData = (u8 *)hdr;
    } else {
        w->anim = 0;
        return;
    }
    if (which == 0) {
        if (gRoomItems[o->handItem].count != 0) {
            if (*(u8 *)&o->unkB99 == 0) {
                w->animTbl = hdr[0];
            } else {
                w->animTbl = hdr[1];
            }
        } else {
            if (*(u8 *)&o->unkB99 == 0) {
                w->animTbl = hdr[8];
            } else {
                w->animTbl = hdr[9];
            }
        }
    } else if (which == 1) {
        if (*(u8 *)&o->unkB99 == 0) {
            w->animTbl = hdr[2];
        } else {
            w->animTbl = hdr[3];
        }
    } else if (which == 2) {
        if (*(u8 *)&o->unkB99 == 0) {
            w->animTbl = hdr[4];
        } else {
            w->animTbl = hdr[5];
        }
    } else {
        if (*(u8 *)&o->unkB99 == 0) {
            w->animTbl = hdr[6];
        } else {
            w->animTbl = hdr[7];
        }
    }
    if (w->animTbl == NULL) {
        w->anim = 0;
        return;
    }
    w->frame = 0;
    w->done[0] = 0;
    w->done[1] = 0;
    w->done[2] = 0;
    w->done[3] = 0;
    w->done[4] = 0;
    w->done[5] = 0;
    w->unk3E[0] = 0;
    w->animTbl = (s32 *)((u32)w->animTbl + (u32)w->animData);
}
