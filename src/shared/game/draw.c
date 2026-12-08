/* GAME.BIN: drawing the enemies. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "scene.h"

typedef struct {
    u8 unk0[0x14];
} AnimEntry;

typedef struct Effect {
    s8 active;          /* 0x000 */
    s8 visible;
    u8 unk2[0xE - 2];
    s16 unkE;           /* 0x00E */
    u8 unk10[0x18 - 0x10];
    void (*draw)(struct Effect *e); /* 0x018 */
    struct Effect *next; /* 0x01C */
    u8 unk20[0x200 - 0x20];
    u8 unk200[0x3C];    /* 0x200 */
    u32 flags;          /* 0x23C */
    u8 owner;           /* 0x240 */
} Effect;

typedef struct {
    u8 unk0[0x28];
    u16 player;         /* 0x28: 1-4 */
    u8 unk2A[0x3C - 0x2A];
} EffectOwner;

extern DrawObjFull *D_0023BE04;     /* enemies in use */
extern u8 D_0048AEA3[];
extern s8 D_003B9490[][0x824];      /* what each enemy holds */
extern AnimEntry D_00355A40[];      /* (SUBMAIN.BIN) */
extern DrawObjFull *D_0023BDF4;     /* things in use */
extern u8 D_0048AEA2[];
extern s8 D_0048C02A[];
extern Effect *D_0023BDB8;          /* effects in use */
extern EffectOwner D_003967D0[];
extern DrawObjFull D_00476DD0[8];   /* the players */
extern u8 D_003AEF74;
extern Vec3 D_006D5C00[];
extern DrawObjFull *D_0023BDAC;     /* 0x1F0-byte objects in use */
extern DrawObjFull *D_0023BDE8;     /* 0xC0-byte objects in use */

s8 func_005902F0(f32 *pos, s8 range);
void func_00343E10(s8 *held, AnimEntry *anim, void *obj);
u32 ItemObj_GetTypeFlags(void *o, u32 mask);   /* roomitems.c (an ItemObj) */
void enqueue_callback_work_by_camera_distance(void (*fn)(void *), void *a, void *b);
void render_queued_resource_instance_with_position_state_candidate(void *e);
void flSetRenderState(s32 cmd, u32 arg);
void publish_base_lighting_block(void);
void render_or_enqueue_active_resource(void);

/* Draws each visible auxiliary actor that is within range, with its held object, and marks the others as not
   drawn. */
void draw_visible_auxiliary_actor_callbacks(void) {
    DrawObjFull *o;
    s8 *held;

    for (o = D_0023BE04; o != NULL; o = o->next) {
        if (o->active != 0 && o->visible != 0 && func_005902F0(o->unk38, 1) == 0 && D_0048AEA3[0] == 0) {
            o->draw(o);
            o->drawn = 1;
            if (o->held != 0xFF) {
                held = D_003B9490[o->held];
                if (held[0] != 0) {
                    func_00343E10(held, &D_00355A40[o->unkBB4], o);
                }
            }
        } else {
            o->drawn = 0;
        }
    }
}

/* Drawing the things (0xD90-byte objects: doors, items in the room...). */

/* Draws each visible actor of the list that is within range and marks the others as not drawn. */
void walk_actor_list_tail_to_head(void) {
    DrawObjFull *o;
    ThingDef *defs;

    for (o = D_0023BDF4; o != NULL; o = o->next) {
        defs = D_00357500[o->kind].defs;
        if (o->active != 0 && o->visible != 0 && func_005902F0(o->unk38, defs[o->unk54D].unkC) == 0 &&
            D_0048AEA2[0] == 0) {
            o->draw(o);
            o->drawn = 1;
        } else {
            o->drawn = 0;
        }
    }
}

/* Drawing the effects (0x250-byte objects). Some are lit by a white copy of the first light. */

#ifdef NON_MATCHING /* not matching: 61 instructions differ (original: 130) */
void render_or_enqueue_active_resource(void) {
    Light l;
    Effect *e;
    u16 p;
    DrawObjFull *o;

    if (D_0048C02A[0] != 0) {
        return;
    }
    memcpy(&l, &D_00305FA0.b[0], sizeof(Light));
    l.w[3] = 1.0f;
    l.w[2] = 1.0f;
    l.w[1] = 1.0f;
    l.w[11] = 1.0f;
    l.w[10] = 1.0f;
    l.w[9] = 1.0f;
    for (e = D_0023BDB8; e != NULL; e = e->next) {
        if (e->active == 0 || e->visible == 0) {
            continue;
        }
        if (ItemObj_GetTypeFlags(e, 0x04000000) != 0) {
            enqueue_callback_work_by_camera_distance(render_queued_resource_instance_with_position_state_candidate, e, e->unk200);
        } else if (e->flags & 0x20000) {
            p = D_003967D0[e->owner].player - 1;
            if (p < 4) {
                o = &D_00476DD0[p];
                if (o->kind == D_003AEF74 || func_005902F0(o->unk38, 1) == 0) {
                    flSetRenderState(0x67, o->unkCE8);
                    e->draw(e);
                    flSetRenderState(0x67, -1);
                }
            } else {
                e->draw(e);
            }
        } else {
            if (e->flags & 0x1000) {
                memcpy(&l.w[13], &D_006D5C00[e->unkE], sizeof(Vec3));
                flSetRenderState(0x5A, (u32)&l);
            }
            e->draw(e);
            if (e->flags & 0x1000) {
                publish_base_lighting_block();
            }
        }
    }
    publish_base_lighting_block();
}
#endif

/* Draws each active, visible object of the list. */
void func_00552030(void) {
    DrawObjFull *o;

    for (o = D_0023BDAC; o != NULL; o = o->next) {
        if (o->active & o->visible) {
            o->draw(o);
        }
    }
}

/* Runs the draw callback of each active, visible object of the secondary list. */
void run_enabled_secondary_task_callbacks(void) {
    DrawObjFull *o;

    for (o = D_0023BDE8; o != NULL; o = o->next) {
        if ((o->active & o->visible) && o->draw != NULL) {
            o->draw(o);
        }
    }
}
