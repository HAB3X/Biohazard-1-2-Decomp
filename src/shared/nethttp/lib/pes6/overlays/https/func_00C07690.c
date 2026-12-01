// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C07690.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00C07690 sceHTTPCloneURI
#define func_00C07798 sceHTTPFreeURI
#define func_00C08B78 sceHTTPLibStrsave
#define func_00C0B6F8 xcalloc
#include "pes6/https/client_state.h"
extern void *func_00C0B6F8(u32 count, u32 size);
extern char *func_00C08B78(const char *s);

// src: PES6 src/overlays/https/func_00C07690.c func_00C07690
HttpAddress *func_00C07690(const HttpAddress *src) {
    HttpAddress *dst;
    if (!src)
        return 0;
    dst = func_00C0B6F8(1, sizeof(*dst));
    if (!dst)
        return 0;
    dst->component[0] = func_00C08B78(src->component[0]);
    if (!dst->component[0] && src->component[0])
        goto failed;
    dst->component[1] = func_00C08B78(src->component[1]);
    if (!dst->component[1] && src->component[1])
        goto failed;
    dst->component[2] = func_00C08B78(src->component[2]);
    if (!dst->component[2] && src->component[2])
        goto failed;
    dst->component[3] = func_00C08B78(src->component[3]);
    if (!dst->component[3] && src->component[3])
        goto failed;
    dst->number = src->number;
    dst->suffix[0] = func_00C08B78(src->suffix[0]);
    if (!dst->suffix[0] && src->suffix[0])
        goto failed;
    dst->suffix[1] = func_00C08B78(src->suffix[1]);
    if (!dst->suffix[1] && src->suffix[1])
        goto failed;
    return dst;
failed:
    func_00C07798(dst);
    return 0;
}
