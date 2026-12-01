// cc: ee-gcc2.9-991111 -O2
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DA838.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_003B31F8 _f_no_decode
#define D_005E5F40 buf
#define func_002D9D28 sceNetcnfifInit
#define func_002DA838 sceNetcnfifCheckSpecialProvider
#define func_002DB028 sce_call_rpc
#include "pes6/types.h"

s8 * func_001C7F58__as_strcpy(s8 *, s8 *) __asm__("strcpy");
extern s8 *func_001C7F58__as_strcpy(s8 *, s8 *);
extern s32 func_002D9D28(void);
extern s32 func_002DB028(void *, void *, s32);

extern char D_003B31F8[];
extern char D_006B9780[];
extern char D_005E5F40[];


// src: PES6 src/sdk/netcnfif/func_002DA838.c func_002DA838
s32 func_002DA838(s32 arg0, s32 arg1, s32 arg2) {
    char *entry;
    func_002D9D28();
    entry = D_005E5F40;
    func_001C7F58__as_strcpy(((void *)entry) + 0x10, (s8 *)arg0);
    *((s32 *)(((s8 *)((void *)entry)) + 8)) = arg1;
    func_001C7F58__as_strcpy(((void *)entry) + 0x110, (s8 *)arg2);
    *((s32 *)(((s8 *)((void *)D_005E5F40)) + 4)) = (s32)(*((s32 *)D_003B31F8));
    return func_002DB028((void *)D_006B9780, (void *)D_005E5F40, 0xA);
}
