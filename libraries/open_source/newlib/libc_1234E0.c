// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_1234E0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_1234E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef struct { unsigned char *_p; int _r; } FILE_001235F8;

extern int __srefill(FILE_001235F8 *);

extern void *Libc_Memchr(const void *, int, unsigned int);

extern void *memcpy(void *, const void *, unsigned int);

/* Reads one line of text from a file, up to a size limit (the C library's fgets). In: `buf`, `n`, where to put the
   line and how much room there is; `fp`, the file. Out: `buf`, or 0 when the file had nothing left.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_1234E0.c Libc_Fgets
char *Libc_Fgets(char *buf, int n, FILE_001235F8 *fp)  {
    unsigned int len;
    char *s;
    unsigned char *p, *t;

    /* Step 1. Room for at least one character and the end mark is needed. */
    if (n < 2)
        return 0;

    s = buf;
    n--;
    /* Step 2. When the file's read-ahead is empty, refill it. Nothing more: return what was read so far, or 0. */
    do {
        if ((len = fp->_r) <= 0) {
            if (__srefill(fp)) {
                if (s == buf)
                    return 0;
                break;
            }
            len = fp->_r;
        }
        /* Step 3. Look for a line end in the read-ahead, within the room left. */
        p = fp->_p;
        if (len > n)
            len = n;
        t = (unsigned char *)Libc_Memchr((void *)p, '\n', len);
        /* Found: copy up to and including it, add the end mark, and return. */
        if (t != 0) {
            len = ++t - p;
            fp->_r -= len;
            fp->_p = t;
            (void)memcpy((void *)s, (void *)p, len);
            s[len] = 0;
            return buf;
        }
        /* Not found: copy all of it and go round again. */
        fp->_r -= len;
        fp->_p += len;
        (void)memcpy((void *)s, (void *)p, len);
        s += len;
    } while ((n -= len) != 0);
    /* Step 4. The room ran out: add the end mark. */
    *s = 0;
    return buf;
}

#if 0 /* merge_units */
#endif /* merge_units */
#undef Newlib_Sfmoreglue /* merge_units */
