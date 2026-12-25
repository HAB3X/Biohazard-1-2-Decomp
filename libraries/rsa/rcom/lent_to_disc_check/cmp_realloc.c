// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > cmp_realloc.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (cmp_realloc.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/cmp_realloc.c
/*
 * CMP_Constructor, CMP_Destructor, CMP_realloc, CMP_reallocNoCopy and CMP_free.
 */
#include "rcom/bsafe.h"

#include "rcom/cmp.h"


/* Clears a new big-number record: no memory, length 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void CMP_Constructor(CMPInt *x)
{
    x->allocated = 0;
    x->length = 0;
    x->value = 0;
}

/* Frees a big number: wipes its digits first, since they may be secret, then frees them and clears the record. CMP_free
   does the same work; RSA's code calls both names.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Makes room in a big number for more pieces, keeping its value; the old memory is wiped before it is freed. When
   memory runs out the old value is wiped and freed too, and the number is left empty. Out: 0; 0x100 (out of memory).
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Makes room in a big number for more pieces without keeping its value; its length becomes 0. Out: 0; 0x100 (out of
   memory).
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Frees a big number: wipes its digits, frees them, and clears the record. The same work as CMP_Destructor.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
