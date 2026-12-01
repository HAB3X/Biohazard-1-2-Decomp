// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9CF8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001C03A0 Libc_Bsearch
#define func_001C6158 qsort
#define func_00BD9CF8 sk_find

#include "pes6/https/ssleay_091b_types.h"

extern void *func_001C03A0(const void *__key, const void *__base, size_t __nmemb, size_t __size,
                           int (*_compar)(const void *, const void *));
extern void func_001C6158(void *__base, size_t __nmemb, size_t __size,
                          int (*_compar)(const void *, const void *));


// src: PES6 src/overlays/https/func_00BD9CF8.c func_00BD9CF8
int func_00BD9CF8(STACK *st, char *data) {
    char **r;
    int i;
    int (*comp_func)();
    if (st->comp == 0) {
        for (i = 0; i < st->num; i++)
            if (st->data[i] == data)
                return i;

        return -1;
    }
    comp_func = (int (*)())st->comp;
    if (!st->sorted) {
        func_001C6158((char *)st->data, st->num, sizeof(char *),
                      (int (*)(const void *, const void *))comp_func);
        st->sorted = 1;
    }
    if (data == 0)
        return -1;
    r = (char **)func_001C03A0(&data, (char *)st->data, st->num, sizeof(char *),
                               (int (*)(const void *, const void *))comp_func);
    if (r == 0)
        return -1;
    i = (int)(r - st->data);
    for (; i > 0; i--)
        if ((*st->comp)(&st->data[i - 1], &data) < 0)
            break;

    return i;
}
