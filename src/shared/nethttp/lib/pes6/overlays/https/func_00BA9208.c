// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9208.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA29D8 BIO_new
#define func_00BA2B20 BIO_free
#define func_00BA91C0 BIO_open_file
#define func_00BA9208 BIO_new_file
#define func_00BA92E0 BIO_s_file
#include "pes6/types.h"
typedef struct Bio Bio;
typedef struct BioMethod BioMethod;
extern BioMethod *func_00BA92E0(void);
extern Bio *func_00BA29D8(BioMethod *);
extern int func_00BA91C0(Bio *, const char *, const char *), func_00BA2B20(Bio *);

// src: PES6 src/overlays/https/func_00BA9208.c func_00BA9208
Bio *func_00BA9208(const char *name, const char *mode) {
    Bio *bio = func_00BA29D8(func_00BA92E0());
    if (bio) {
        if (func_00BA91C0(bio, name, mode) > 0)
            return bio;
        func_00BA2B20(bio);
    }
    return 0;
}
