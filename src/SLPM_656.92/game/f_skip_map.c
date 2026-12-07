#include "common.h"
#include "ver.h"

extern void *D_24B228;
extern s32 D_0076A708[];
extern s32 D_0076A718[];
void func_006B5E40(void *map);

/* Points the map loader at the file buffer and starts loading the current map definition. */
void func_006AB4B0(void) {
    if (D_24B228 != NULL) {
        D_0076A718[0] = D_0076A708[0];
        func_006B5E40(D_24B228);
    }
}
