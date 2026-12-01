/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_codes.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Str_FormatDigits write_col_numeric

#include "mh2/common.h"
#include "mh2/net_codes.h"

#pragma optimization_level 4

extern const char gLockrockKey_0[9];

extern u8 *gLockrockKey;

s32 Net_LockrockObfuscate(u8 *out, u8 *in, u8 seed, s32 len, s32 salt);


/* Writes the n lowest decimal digits of v at out (no terminator). */
// src: MH2 0x0030AB90
// src: MH1 0x005AE5C0
s32 Str_FormatDigits(char *out, s32 value, s32 width) {
    s32 i;

    out += width - 1;
    for (i = 0; i < width; i++) {
        *out-- = value % 10 + '0';
        value /= 10;
    }
    return 0;
}

s32 Str_ParseDigits(s8 *str, s32 len);

s32 Net_ChallengeReply(char *out, s8 *challenge, u16 key);

extern u8 *gLockrockKey;
