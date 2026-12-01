// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8648.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA2E98 BIO_gets
#define func_00BB8648 OBJ_create_objects
#define func_00BB8868 OBJ_create

#include "pes6/https/ssleay_091b_types.h"

#ifdef VERSION_F2
/* File 2 names only _ctype_ + 1, the address the code reaches (D_002193E9, File 1's name for it) */
extern const char D_002193E9[];
#define _ctype_ (D_002193E9 - 1)
#else
#define _ctype_ D_002193E8
extern const char _ctype_[];
#endif
extern int func_00BA2E98(BIO *bp, char *buf, int size);
extern int func_00BB8868(char *oid, char *sn, char *ln);


// src: PES6 src/overlays/https/func_00BB8648.c func_00BB8648
int func_00BB8648(BIO *in) {
    char buf[512];
    int i;
    int num = 0;
    char *o;
    char *s;
    char *l = (void *)0;
    for (;;) {
        s = (o = (void *)0);
        i = func_00BA2E98(in, buf, 512);
        if (i <= 0)
            return num;
        buf[i - 1] = '\0';
        if (!((_ctype_ + 1)[(unsigned)buf[0]] & ((01 | 02) | 04)))
            return num;
        o = (s = buf);
        while (((_ctype_ + 1)[(unsigned)(*s)] & 04) || ((*s) == '.'))
            s++;

        if ((*s) != '\0') {
            *(s++) = '\0';
            while ((_ctype_ + 1)[(unsigned)(*s)] & 010)
                s++;

            if ((*s) == '\0')
                s = (void *)0;
            else {
                l = s;
                while (((*l) != '\0') && (!((_ctype_ + 1)[(unsigned)(*l)] & 010)))
                    l++;

                if ((*l) != '\0') {
                    *(l++) = '\0';
                    while ((_ctype_ + 1)[(unsigned)(*l)] & 010)
                        l++;

                    if ((*l) == '\0')
                        l = (void *)0;
                } else
                    l = (void *)0;
            }
        } else
            s = (void *)0;
        if ((o == 0) || ((*o) == '\0'))
            return num;
        if (!func_00BB8868(o, s, l))
            return num;
        num++;
    }
}
