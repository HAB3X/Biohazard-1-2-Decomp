#include "common.h"
#include "object.h"

extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];
extern u8 D_0048BF89[];
extern u8 D_00389696[];
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);
void publish_terminal_state(DrawObjFull *p);
s32 func_0066E470(u32 *args);

s32 func_0066E470(u32 *args) {
    if (Char_IsOutOfGame(&D_00476DD0[D_0048BF7D[0]], 0) != 0) {
        return 0;
    }
    D_0048BF89[0] = 1;
    D_00389696[0] = 1;
    publish_terminal_state(&D_00476DD0[D_0048BF7D[0]]);
    return 0;
}
