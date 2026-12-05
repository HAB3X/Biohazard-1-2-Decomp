// cc: ee-gcc2.96 -O2 -G0
/* main: Sony and C runtime library code (libc). */
#define D_00489738 _impure_ptr

#include "syphon/types.h"

extern char D_00489738[];
char * strtok_r();


// src: SYPHON src/lib/libc/libc_11.c strtok
int strtok(int a0, int a1) {
    int tmp0;

    tmp0 = *(int*)D_00489738;
    return strtok_r(a0, a1, (tmp0 + 92));
}

char *strtok_r(char *s, const char *delim, char **lasts);
