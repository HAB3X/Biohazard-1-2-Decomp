// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9B10.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC0A60 R_realloc
#define func_00BD9B10 sk_insert

typedef unsigned int size_t;
extern void *func_00BC0A60(void *__r, size_t __size, size_t oldBytes);
typedef struct stack_st {
    int num;
    char **data;
    int sorted;
    int num_alloc;
    int (*comp)();
} STACK;


// src: PES6 src/overlays/https/func_00BD9B10.c func_00BD9B10
int func_00BD9B10(STACK *st, char *data, int loc) {
    char **s;
    if (st->num_alloc <= (st->num + 1)) {
        s = (char **)func_00BC0A60(st->data, sizeof(*s) * st->num_alloc * 2,
                                   sizeof(*s) * st->num_alloc);
        if (s == ((void *)0))
            return 0;
        st->data = s;
        st->num_alloc *= 2;
    }
    if ((loc >= ((int)st->num)) || (loc < 0))
        st->data[st->num] = data;
    else {
        int i;
        char **f;
        char **t;
        f = st->data - 1;
        t = st->data;
        for (i = st->num; i > loc; i--)
            t[i] = f[i];

        st->data[loc] = data;
    }
    st->num++;
    st->sorted = 0;
    return st->num;
}
