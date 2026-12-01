// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD0878.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BD0878 ssl2_part_read
#define func_00BD09A0 ssl_mt_error

#include "pes6/types.h"
typedef struct {
    s32 length;
    char *data;
    s32 capacity;
} SSLBuffer;
typedef struct {
    u8 reserved00[0x3c];
    SSLBuffer *init_buf;
    s32 init_num;
} SSL;
extern void func_00BB3380(int library, int function, int reason, char *file, int line);
extern int func_00BD09A0(int error);

// src: PES6 src/overlays/https/func_00BD0878.c func_00BD0878
int func_00BD0878(SSL *s, unsigned long function, int count) {
    unsigned char *data;
    int error;
    if (s->init_num == 0 && count >= 3) {
        data = (unsigned char *)s->init_buf->data;
        if (data[0] == 0) {
            error = (data[1] << 8) | data[2];
            func_00BB3380(20, (int)function, func_00BD09A0(error), 0, 0);
        }
    }
    if (count < 0)
        return count;
    s->init_num += count;
    return 0;
}
