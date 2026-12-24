// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > cmp_realloc.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (cmp_realloc.c).
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/cmp_realloc.c
/*
 * CMP_Constructor, CMP_Destructor, CMP_realloc, CMP_reallocNoCopy and CMP_free.
 */
#include "rcom/bsafe.h"

#include "rcom/cmp.h"


/* Clears the header of a new CMPInt.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
void CMP_Constructor(CMPInt *x)
{
    x->allocated = 0;
    x->length = 0;
    x->value = 0;
}

/* Wipes the buffer, frees it and clears the header.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
void CMP_Destructor(CMPInt *x)
{
    if (x->value != 0) {
        T_memset(x->value, 0, x->allocated * sizeof(unsigned long));
        T_free(x->value);
        x->value = 0;
    }
    x->allocated = 0;
    x->length = 0;
}

/* Grows x->value to newAllocated words, copying the contents and wiping and freeing the old buffer.
 * 0x100 when the allocation fails.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
int CMP_realloc(int newAllocated, CMPInt *x)
{
    unsigned long *p;
    unsigned long *newBuf;

    if (x->allocated >= newAllocated)
        return 0;
    if (x->value == 0) {
        x->allocated = newAllocated;
        p = T_malloc(newAllocated * sizeof(unsigned long));
        x->value = p;
        if (p != 0)
            return 0;
        x->allocated = 0;
        return 0x100;
    }
    newBuf = T_malloc(newAllocated * sizeof(unsigned long));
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

/* As CMP_realloc without keeping the contents: x->length becomes 0.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
int CMP_reallocNoCopy(int newAllocated, CMPInt *x)
{
    unsigned long *p;
    unsigned long *newBuf;

    if (x->allocated >= newAllocated)
        return 0;
    if (x->value == 0) {
        x->allocated = newAllocated;
        p = T_malloc(newAllocated * sizeof(unsigned long));
        x->value = p;
        if (p != 0)
            return 0;
        x->allocated = 0;
        return 0x100;
    }
    newBuf = T_malloc(newAllocated * sizeof(unsigned long));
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

/* Wipes the buffer, frees it and clears the header, as CMP_Destructor.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
void CMP_free(CMPInt *x)
{
    if (x->value != 0) {
        T_memset(x->value, 0, x->allocated * sizeof(unsigned long));
        T_free(x->value);
        x->value = 0;
    }
    x->allocated = 0;
    x->length = 0;
}
