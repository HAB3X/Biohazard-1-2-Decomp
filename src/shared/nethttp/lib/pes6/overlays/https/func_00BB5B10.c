// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5B10.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB5638 HMAC_new
#define func_00BB5708 HMAC_free
#define func_00BB5888 HMAC_Init
#define func_00BB5A30 HMAC_Update
#define func_00BB5A38 HMAC_Final
#define func_00BB5B10 HMAC

#include "pes6/types.h"
typedef struct HmacContext HmacContext;
typedef struct env_md_st DigestMethod;
extern u8 D_007206F8[];
extern HmacContext *func_00BB5638(void);
extern int func_00BB5888(HmacContext *, const u8 *key, int keyLen, const DigestMethod *digest);
extern void func_00BB5A30(HmacContext *, const u8 *data, int length);
extern int func_00BB5A38(HmacContext *, u8 *output, unsigned int *size);
extern void func_00BB5708(HmacContext *);

// src: PES6 src/overlays/https/func_00BB5B10.c func_00BB5B10
u8 *func_00BB5B10(const DigestMethod *digest, const u8 *key, int keyLen, const u8 *data, int length,
                  u8 *output, unsigned int *size) {
    u8 *result = 0;
    HmacContext *ctx;
    if (!output)
        output = D_007206F8;
    ctx = func_00BB5638();
    if (func_00BB5888(ctx, key, keyLen, digest)) {
        func_00BB5A30(ctx, data, length);
        result = func_00BB5A38(ctx, output, size) ? output : 0;
    }
    if (ctx)
        func_00BB5708(ctx);
    return result;
}
