// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > rcom_extra_b4.c */
/* netdnas: growing a big number's buffer, from the RSA RCOM library (the bodies are the library's own).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#define CMP_realloc func_0071E3F8
#define CMP_reallocNoCopy func_0071E4F0

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define T_free func_007143C0
#define T_malloc func_00714330
#endif

#include "rcom/bsafe.h"
#include "rcom/cmp.h"


// src: OPENBN ref/rcom-1.1.0 CMP_realloc
/* Makes room in a big number for more pieces, keeping its value; the old memory is wiped before it is freed. Out: 0;
   0x100 when memory runs out.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_realloc(int newAllocated, CMPInt *x)
{
    unsigned long *p;
    unsigned long *newBuf;
    unsigned int size = newAllocated * sizeof(unsigned long);

    if (x->allocated >= newAllocated)
        return 0;
    if (x->value == 0) {
        x->allocated = newAllocated;
        p = T_malloc(size);
        x->value = p;
        if (p != 0)
            return 0;
        x->allocated = 0;
        return 0x100;
    }
    newBuf = T_malloc(size);
    if (newBuf != 0) {
        T_memcpy(newBuf, x->value, x->length * sizeof(unsigned long));
        T_memset(x->value, 0, x->allocated * sizeof(unsigned long));
        T_free(x->value);
        x->allocated = newAllocated;
        x->value = newBuf;
        return 0;
    }
    T_memset(x->value, 0, x->allocated * sizeof(unsigned long));
    T_free(x->value);
    x->allocated = 0;
    x->length = 0;
    x->value = 0;
    return 0x100;
}

// src: OPENBN ref/rcom-1.1.0 CMP_reallocNoCopy
/* Makes room in a big number for more pieces without keeping its value; its length becomes 0. Out: 0; 0x100 when
   memory runs out.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_reallocNoCopy(int newAllocated, CMPInt *x)
{
    unsigned long *p;
    unsigned long *newBuf;
    unsigned int size = newAllocated * sizeof(unsigned long);

    if (x->allocated >= newAllocated)
        return 0;
    if (x->value == 0) {
        x->allocated = newAllocated;
        p = T_malloc(size);
        x->value = p;
        if (p != 0)
            return 0;
        x->allocated = 0;
        return 0x100;
    }
    newBuf = T_malloc(size);
    if (newBuf != 0) {
        T_memset(x->value, 0, x->allocated * sizeof(unsigned long));
        T_free(x->value);
        x->allocated = newAllocated;
        x->length = 0;
        x->value = newBuf;
        return 0;
    }
    T_memset(x->value, 0, x->allocated * sizeof(unsigned long));
    T_free(x->value);
    x->allocated = 0;
    x->length = 0;
    x->value = 0;
    return 0x100;
}
