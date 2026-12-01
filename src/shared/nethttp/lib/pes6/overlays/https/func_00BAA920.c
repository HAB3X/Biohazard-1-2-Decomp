// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA920.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAA530 BUF_MEM_new
#define func_00BAA920 new_dir
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free

#include "pes6/https/ssleay_091b_types.h"

typedef struct {
    BUF_MEM *buffer;
    int num_dirs;
    char **dirs;
    int *dirs_type;
    int num_dirs_alloced;
} BY_DIR;
typedef struct {
    int init, skip;
    void *method;
    char *method_data;
} X509_LOOKUP;

extern char *func_00BC0A38(int size);
extern BUF_MEM *func_00BAA530(void);
extern void func_00BC0A88(void *ptr);


// src: PES6 src/overlays/https/func_00BAA920.c func_00BAA920
int func_00BAA920(X509_LOOKUP *lookup) {
    BY_DIR *dir = (BY_DIR *)func_00BC0A38(sizeof(BY_DIR));
    if (!dir)
        return 0;
    if (!(dir->buffer = func_00BAA530())) {
        func_00BC0A88(dir);
        return 0;
    }
    dir->num_dirs = 0;
    dir->dirs = 0;
    dir->dirs_type = 0;
    dir->num_dirs_alloced = 0;
    lookup->method_data = (char *)dir;
    return 1;
}
