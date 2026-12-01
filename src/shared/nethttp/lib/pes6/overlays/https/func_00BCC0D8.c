// cc: ee-gcc2.9-991111 -O2
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC0D8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB1F50 EVP_DigestUpdate
#define func_00BCC0D8 ssl3_finish_mac
#include "pes6/types.h"
typedef struct {
    u8 reserved00[0xf8];
    void *md5, *sha1;
} SSL3State;
typedef struct {
    u8 reserved00[0x54];
    SSL3State *s3;
} SSL;
extern void func_00BB1F50(void *, const void *, u32);

// src: PES6 src/overlays/https/func_00BCC0D8.c func_00BCC0D8
void func_00BCC0D8(SSL *s, const void *message, u32 length) {
    func_00BB1F50(s->s3->md5, message, length);
    func_00BB1F50(s->s3->sha1, message, length);
}
