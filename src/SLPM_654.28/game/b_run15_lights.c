/* GAME.BIN (File 1 only): light constructors of the 0x680000 range. */

#include "common.h"
#include "ver.h"
#include "thing.h"

/* A light preset: colours, position and reach. */
typedef struct {
    f32 color[4];
    f32 unk10[4];
    f32 pos[3];
    f32 range;
    f32 reach;
} LightDef;

/* The task that holds a light record with the actor it follows. */
typedef struct {
    u8 pad0[0x24];
    Thing *owner; /* 0x24 */
    s32 light;    /* 0x28 */
} LightTask;

/* The surface group byte of an actor. */
typedef struct {
    u8 pad0[0x175];
    u8 surfaceGroup; /* 0x175 */
} SurfaceGroupView;

extern LightDef D_006EC170;
void *create_callback_task(void *owner, void *fn);
s32 allocate_lighting_primary_record(LightDef *def, u8 group, u8 kind);
void func_005A7D30(void);

/* Builds a light from the preset at D_006EC170 placed at pos, binds it to the actor's surface group and starts the task
   that holds it with the actor; an actor that is not in step 0xB of its action 2 gets no light. */
void create_orange_light_task(Thing *t, f32 *pos) {
    LightDef l = D_006EC170;
    LightTask *task;

    if (t != NULL && (t->act[0] != 2 || t->act[1] != 0xB)) {
        return;
    }
    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, func_005A7D30)) != NULL) {
        task->light = allocate_lighting_primary_record(&l, ((SurfaceGroupView *)t)->surfaceGroup, 0);
        task->owner = t;
    }
}
