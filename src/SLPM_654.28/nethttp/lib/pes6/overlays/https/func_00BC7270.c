// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7270.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C3F4E0 D_007189A0
#define D_00CC9648 D_00720740
#define func_00BC7210 ssl23_get_client_method
#define func_00BC7270 SSLv23_client_method
#define func_00BC73C8 ssl23_connect
#define func_00BC7DD0 sslv23_base_method

#include "pes6/https/client_method.h"
extern void *memcpy(void *, const void *, unsigned int);
extern int D_00C3F4E0;
extern PalClientMethod D_00CC9648;
extern const PalClientMethod *func_00BC7DD0(void);
extern struct ssl_st;
extern int func_00BC73C8(struct ssl_st *);
extern SSL_METHOD *func_00BC7210(int version);

// src: PES6 src/overlays/https/func_00BC7270.c func_00BC7270
SSL_METHOD *func_00BC7270(void) {
    if (D_00C3F4E0) {
        D_00C3F4E0 = 0;
        memcpy((char *)&D_00CC9648, (char *)func_00BC7DD0(), sizeof(PalClientMethod));
        D_00CC9648.base.ssl_connect = func_00BC73C8;
        D_00CC9648.base.get_ssl_method = func_00BC7210;
    }
    return &D_00CC9648.base;
}
