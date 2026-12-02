// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E310.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define __udivdi3 func_00110580
#define func_001C80F0 func_0010AE98
#define func_00BB8220 func_006E8210
#define func_00BB82D8 func_006E82C8
#define func_00BB8398 func_006E8388
#define sprintf func_0010A570
#define strncpy func_0010B338

typedef unsigned int size_t;
extern int sprintf(char *, const char *, ...);
extern size_t func_001C80F0(const char *);
extern char *strncpy(char *, const char *, size_t);
typedef struct asn1_object_st {
    char *sn;
    char *ln;
    int nid;
    int length;
    unsigned char *data;
    int flags;
} ASN1_OBJECT;
extern char *func_00BB82D8(int n);
extern char *func_00BB8220(int n);
extern int func_00BB8398(ASN1_OBJECT *o);


extern char D_007753B8[];
extern char D_007753C0[];
// src: PES6 src/overlays/https/func_00B9E310.c func_00B9E310
int func_006CEE80(char *buf, int buf_len, ASN1_OBJECT *a) {
    int i;
    int idx = 0;
    int n = 0;
    int len;
    int nid;
    unsigned long l;
    unsigned char *p;
    char *s;
    char tbuf[40];
    if (buf_len <= 0)
        return 0;
    if ((a == 0) || (a->data == 0)) {
        buf[0] = '\0';
        return 0;
    }
    nid = func_00BB8398(a);
    if (nid == 0) {
        len = a->length;
        p = a->data;
        idx = 0;
        l = 0;
        while (idx < a->length) {
            l |= p[idx] & 0x7f;
            if (!(p[idx] & 0x80))
                break;
            l <<= 7L;
            idx++;
        }

        idx++;
        i = (int)(l / 40);
        if (i > 2)
            i = 2;
        l -= (long)(i * 40);
        sprintf(tbuf, D_007753B8 /* "%d.%ld" */, i, l);
        i = func_001C80F0(tbuf);
        strncpy(buf, tbuf, buf_len);
        buf_len -= i;
        buf += i;
        n += i;
        l = 0;
        for (; idx < len; idx++) {
            l |= p[idx] & 0x7f;
            if (!(p[idx] & 0x80)) {
                sprintf(tbuf, D_007753C0 /* ".%ld" */, l);
                i = func_001C80F0(tbuf);
                if (buf_len > 0)
                    strncpy(buf, tbuf, buf_len);
                buf_len -= i;
                buf += i;
                n += i;
                l = 0;
            }
            l <<= 7L;
        }

    } else {
        s = (char *)func_00BB82D8(nid);
        if (s == 0)
            s = (char *)func_00BB8220(nid);
        strncpy(buf, s, buf_len);
        n = func_001C80F0(s);
    }
    buf[buf_len - 1] = '\0';
    return n;
}
