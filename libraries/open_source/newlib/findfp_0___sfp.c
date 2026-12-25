// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > findfp_0___sfp.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/findfp.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libc/newlib_stdio.h"
#include "cri/string_2.h"
#include "libc/newlib_mallocr.h"
#define NDYNAMIC 4
#define ENOMEM 12

struct _glue *__sfmoreglue(struct _reent *d, int n);

/* Finds a free open-file record (the C library's notes on one open file) for the C library, making another group of
   records when all are taken, and sets it to its starting state. fopen calls it. In: `d`, the library's working
   record. Out: the record, or 0 with "out of memory" noted.
   Name: newlib's own name, as Digimon World 4's decomp has it. In this game the online code's security library (SSL)
   opens files with fopen.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/findfp.c __sfp
FILE *__sfp(struct _reent *d)  {
    FILE *fp;
    int n;
    struct _glue *g;

    /* Step 1. On first use, set up the three standard files (__sinit). */
    if (!d->__sdidinit)
        __sinit(d);
    /* Step 2. Walk the groups for a record that is not in use. At the end, add a group. */
    for (g = &d->__sglue;; g = g->_next) {
        for (fp = g->_iobs, n = g->_niobs; --n >= 0; fp++)
            if (fp->_flags == 0)
                goto found;
        if (g->_next == NULL && (g->_next = __sfmoreglue(d, NDYNAMIC)) == NULL)
            break;
    }
    d->_errno = ENOMEM;
    return NULL;

found:
    /* Step 3. Mark the record taken and empty every field. */
    fp->_flags = 1;
    fp->_p = NULL;
    fp->_w = 0;
    fp->_r = 0;
    fp->_bf._base = NULL;
    fp->_bf._size = 0;
    fp->_lbfsize = 0;
    fp->_file = -1;
    fp->_ub._base = NULL;
    fp->_ub._size = 0;
    fp->_lb._base = NULL;
    fp->_lb._size = 0;
    fp->_data = d;
    return fp;
}

void __sinit(struct _reent *s);
