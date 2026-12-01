/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/bootinit.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "common.h"
#include "sce.h"
#include "options.h"
#include "task.h"
#include "tim2.h"
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber);
extern u32 D_00306650[];    /* (Options) the event list */
extern u32 D_00306654[];
extern char D_00247470[];
extern char D_002474A0[];
/* Texture file names, by texture id range (see func_001D0960); kind 0 is a texture (DATA\ROM\TEX\
   ... .TEX), 1 a model (DATA\ROM\MODEL\...). */
extern char *D_0023A0C8[2];
extern char D_00320A50[];   /* the name */
extern char D_00237F70[];   /* ".TEX" */
extern char D_002472C0[];
extern char D_002472D0[];

char *func_001D4060(s32 n, s32 kind);
char *func_001D40D0(s32 n, s32 kind);
s32 func_001D6FA0(u32 addr);
s32 func_001D6FC0(u32 addr);

char *func_001D4060(s32 n, s32 kind) {
    sprintf(D_00320A50, D_002472C0, D_0023A0C8[kind], n);
    if (kind == 0) {
        strcat(D_00320A50, D_00237F70);
    }
    return D_00320A50;
}

char *func_001D40D0(s32 n, s32 kind) {
    sprintf(D_00320A50, D_002472D0, D_0023A0C8[kind], n);
    if (kind == 0) {
        strcat(D_00320A50, D_00237F70);
    }
    return D_00320A50;
}

/* Loads the event list to addr. */
s32 func_001D6FA0(u32 addr) {
    D_00306650[0] = addr;
    return gfx_decode_image_dispatch(D_00247470, (void *)addr, 1, 0);
}

/* Loads the event list to addr. */
s32 func_001D6FC0(u32 addr) {
    D_00306654[0] = addr;
    return gfx_decode_image_dispatch(D_002474A0, (void *)addr, 1, 0);
}
