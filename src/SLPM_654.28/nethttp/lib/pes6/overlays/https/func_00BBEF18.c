// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBEF18.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BBEF18 pk_rsa_verify
#define func_00BBF020 pk_rsa_public_decrypt_sslc
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#include "pes6/types.h"
typedef struct CryptoKey CryptoKey;
extern void *func_00BC0A38(u32 bytes);
extern void func_00BC0A88(void *data);
extern s32 func_00BBF020(CryptoKey *key, s32 mode, u8 *output, u32 *outputLength, u32 capacity,
                         const u8 *input, u32 inputLength, s32 options);
extern int memcmp(const void *, const void *, u32);

// src: PES6 src/overlays/https/func_00BBEF18.c func_00BBEF18
s32 func_00BBEF18(CryptoKey *key, s32 unused, const u8 *input, u32 *matches, u32 inputSize,
                  const u8 *suffix, u32 suffixSize, s32 options) {
    s32 result = 1;
    u8 *output = func_00BC0A38(inputSize);
    u32 length;
    u32 equal = 0;
    if (output) {
        result = func_00BBF020(key, 4, output, &length, inputSize, input, inputSize, options);
        if (result == 0 && suffixSize <= length) {
            equal = memcmp(suffix, output + (length - suffixSize), suffixSize) == 0;
        }
    }
    if (matches)
        *matches = equal;
    if (output)
        func_00BC0A88(output);
    return result;
}
