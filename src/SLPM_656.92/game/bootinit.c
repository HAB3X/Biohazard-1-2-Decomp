/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/bootinit.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "common.h"
#include "sce.h"
#include "options.h"
#include "task.h"
#include "tim2.h"
void flCompact(void);

void func_001D0300(s32 first, s32 n);
void func_005CFF10(void);
void func_005D3690(void);

/* The logos' textures. */
void func_005CFF10(void) {
    func_001D0300(16384, 1);
    flCompact();
}

/* The logos' textures. */
void func_005D3690(void) {
    func_001D0300(9728, 1);
    flCompact();
}
