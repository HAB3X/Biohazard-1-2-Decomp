#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "gamedecl.h"

s32 func_0058EBD0(void);
extern void (*D_006D5E70[])(u8 *o, DrawObjFull *p);
extern DrawObjFull D_00476DD0[];
extern u8 D_0048C019[];
void dispatch_actor_pose_request_task_with_abort_predicate_candidate(u8 *o);

void dispatch_actor_pose_request_task_with_abort_predicate_candidate(u8 *o) {
    DrawObjFull *p = &D_00476DD0[o[0x100]];

    if (func_0058EBD0()) {
        o[4] = 2;
        *(s16 *)(o + 0xC) = 0;
    }
    if (p->isNpc == 0) {
        D_0048C019[0] = 3;
    }
    D_006D5E70[(s8)o[4]](o, p);
}
