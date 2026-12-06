#include "common.h"
#include "object.h"
#include "enemy.h"
#include "scene.h"

typedef struct {
    u8 unk0[0x14];
} AnimEntry;
extern DrawObjFull *D_0023BE04;
extern u8 D_0048AEA3[];
extern s8 D_003B9490[][0x824];
extern AnimEntry D_00355A40[];
s8 func_005902F0(f32 *pos, s8 range);
void func_00343E10(s8 *held, AnimEntry *anim, void *obj);

void draw_visible_auxiliary_actor_callbacks_and_optional_scene_attachment(void) {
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
