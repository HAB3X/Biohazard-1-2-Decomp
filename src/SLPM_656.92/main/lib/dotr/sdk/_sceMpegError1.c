// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Dark Ages of the Rose's decomp (kira-502/dotr-decomp, CC0): src/sdk/libcdvd_1.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define _Error _sceMpegError
#define _Error1 _sceMpegError1
#define func_0019B648 sprintf
#include "dotr/common.h"

// src: DOTR src/sdk/libcdvd_1.c _Error1
void _Error1(s32 code, void *data, s32 detail)  {
    s32 sp0[64];
    func_0019B648(sp0, data, detail);
    _Error(code, sp0);
}

void _Error(s32 code, void *data);

#undef cbfunc_num_00190AE8
#undef scePrintf_00190FF0
#undef scePrintf_001912F0
#undef cd_001912F0
#undef scePrintf_00191608
#undef cd_00191608
#undef scePrintf_00191A58
