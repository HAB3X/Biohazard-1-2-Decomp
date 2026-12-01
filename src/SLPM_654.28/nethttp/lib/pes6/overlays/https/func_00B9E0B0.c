// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E0B0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E0B0 a2d_ASN1_OBJECT
#define func_00BB3380 ERR_put_error

typedef unsigned int size_t;
size_t func_001C80F0__as_strlen(const char *) __asm__("strlen");
extern size_t func_001C80F0__as_strlen(const char *);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);


// src: PES6 src/overlays/https/func_00B9E0B0.c func_00B9E0B0
int func_00B9E0B0(unsigned char *out, int olen, char *buf, int num) {
    int i;
    int first;
    int len = 0;
    int c;
    char tmp[24];
    char *p;
    unsigned long l;
    if (num == 0)
        return 0;
    else if (num == (-1))
        num = func_001C80F0__as_strlen(buf);
    p = buf;
    c = *(p++);
    num--;
    if ((c >= '0') && (c <= '2')) {
        first = (c - '0') * 40;
    } else {
        func_00BB3380(13, 100, 119, (void *)0, 0);
        goto err;
    }
    if (num <= 0) {
        func_00BB3380(13, 100, 126, (void *)0, 0);
        goto err;
    }
    c = *(p++);
    num--;
    for (;;) {
        if (num <= 0)
            break;
        if ((c != '.') && (c != ' ')) {
            func_00BB3380(13, 100, 122, (void *)0, 0);
            goto err;
        }
        l = 0;
        for (;;) {
            if (num <= 0)
                break;
            num--;
            c = *(p++);
            if ((c == ' ') || (c == '.'))
                break;
            if ((c < '0') || (c > '9')) {
                func_00BB3380(13, 100, 121, (void *)0, 0);
                goto err;
            }
            l = (l * 10L) + ((long)(c - '0'));
        }

        if (len == 0) {
            if ((first < 2) && (l >= 40)) {
                func_00BB3380(13, 100, 132, (void *)0, 0);
                goto err;
            }
            l += (long)first;
        }
        i = 0;
        for (;;) {
            tmp[i++] = ((unsigned char)l) & 0x7f;
            l >>= 7L;
            if (l == 0L)
                break;
        }

        if (out != ((void *)0)) {
            if ((len + i) > olen) {
                func_00BB3380(13, 100, 16, (void *)0, 0);
                goto err;
            }
            while ((--i) > 0)
                out[len++] = tmp[i] | 0x80;

            out[len++] = tmp[0];
        } else
            len += i;
    }

    return len;
err:
    return 0;
}
