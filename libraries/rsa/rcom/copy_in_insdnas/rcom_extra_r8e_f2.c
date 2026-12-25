// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_r8e_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: the game's own copies of RSA's CMP_realloc and CMP_reallocNoCopy (the bodies
   are the library's own; the #define below stands for this program's address name): giving a big number more room.
   The memory is always wiped before it is freed, because big numbers may hold parts of a private key. The DNAS check
   (Sony's disc and network check, run before File 2 goes online) uses them inside the RSA sums; the player sees only
   the check's progress. Words such as big number and piece are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#define T_free func_006C8E58

#include "rcom/bsafe.h"
#include "rcom/cmp.h"

/* Makes room in a big number for more pieces, keeping its value; the old memory is wiped before it is freed. When
   memory runs out the value is lost: the old pieces are wiped and freed too, and the number is left empty. Out: 0,
   or 0x100 (256) when memory runs out. Runs during the DNAS check, inside the RSA sums.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 CMP_realloc
int CMP_realloc(int newAllocated, CMPInt *x)
{
    unsigned long *p;
    unsigned long *newBuf;
    unsigned int size = newAllocated * sizeof(unsigned long);

    if (x->allocated >= newAllocated)
        return 0;
    /* No memory yet: just take it. */
    if (x->value == 0) {
        x->allocated = newAllocated;
        p = T_malloc(size);
        x->value = p;
        if (p != 0)
            return 0;
        x->allocated = 0;
        return 0x100;
    }
    /* Take the larger memory, copy the pieces in use across, wipe and free the old. Out of memory: wipe and free the
       old pieces anyway and leave the number empty. */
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

/* Makes room in a big number for more pieces without keeping its value; its length becomes 0. The old memory is
   wiped before it is freed, also when memory runs out (the number is then empty). Out: 0, or 0x100 (256) when memory
   runs out.
   Runs during the DNAS check, inside the RSA sums.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 CMP_reallocNoCopy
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
