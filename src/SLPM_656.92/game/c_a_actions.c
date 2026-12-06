#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"

s32 is_idle(void);
extern void (*D_0074DEA0[])(DrawObjFull *o);
extern void (*D_0074DE40[])(DrawObjFull *o);

void dispatch_guest_callback_category_by_session_mode_and_flag100_candidate(DrawObjFull *o) {
    if (is_idle() == 1 && FIELD(o, u8, 0x100) != 0) {
        D_0074DEA0[o->type](o);
    } else {
        D_0074DE40[o->type](o);
    }
}
