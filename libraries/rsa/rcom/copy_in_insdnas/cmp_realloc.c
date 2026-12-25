// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > cmp_realloc.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, its big-number code (CMP): making a big
   number's record, giving it more room, and freeing it. The memory is always wiped before it is freed, because big
   numbers may hold parts of a private key. The DNAS check (Sony's disc and network check, run before File 2 goes
   online) uses these inside the RSA sums; the player sees only the check's progress. Names are RSA's, from the RCOM
   1.1.0 source in open-bn (the published source of Sony's BB Navigator). Words such as big number, piece and error
   code are explained in libraries/README.md. The CMP error number here: 0x100 (256) out of memory.
   Built into the game: CMP_Constructor, CMP_Destructor and CMP_free. INSDNAS's own CMP_realloc and CMP_reallocNoCopy
   are in rcom_extra_r8e_f2.c.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/cmp_realloc.c
/* This overlay's C already defines these under their address names. */
#define T_free func_006C8E58

#include "rcom/bsafe.h"

#include "rcom/cmp.h"

/* Clears a new big number's record: no memory, length 0. Runs during the DNAS check, at the start of every sum that
   uses a working number.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void CMP_Constructor(CMPInt *x)
{
    x->allocated = 0;
    x->length = 0;
    x->value = 0;
}

/* Frees a big number: wipes its pieces first, since they may be secret, then frees them and clears the record. Runs
   during the DNAS check, at the end of every sum that used a working number.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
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

/* Makes room in a big number for more pieces, keeping its value; the old memory is wiped before it is freed. When
   memory runs out the value is lost: the old pieces are wiped and freed too, and the number is left empty. Out: 0,
   or 0x100 when memory runs out.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_r8e_f2.c (this one's bytes differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_realloc(int newAllocated, CMPInt *x)
{
    unsigned long *p;
    unsigned long *newBuf;

    if (x->allocated >= newAllocated)
        return 0;
    /* No memory yet: just take it. */
    if (x->value == 0) {
        x->allocated = newAllocated;
        p = T_malloc(newAllocated * sizeof(unsigned long));
        x->value = p;
        if (p != 0)
            return 0;
        x->allocated = 0;
        return 0x100;
    }
    /* Take the larger memory, copy the pieces in use across, wipe and free the old. Out of memory: wipe and free the
       old pieces anyway and leave the number empty. */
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

/* Makes room in a big number for more pieces without keeping its value; its length becomes 0. The old memory is
   wiped before it is freed, also when memory runs out (the number is then empty). Out: 0, or 0x100 when memory runs
   out.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_r8e_f2.c (this one's bytes differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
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

/* Frees a big number: wipes its pieces, frees them, and clears the record. It does the same as CMP_Destructor; RSA's
   code has both names, and different callers use each. Runs during the DNAS check, when a key's numbers are thrown
   away.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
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
