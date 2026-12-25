// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US ONLY | libraries > rsa > sslc > copy in netdnas > func_00B9E310_f1.c */
/* netdnas (File 1): writes an ASN.1 object identifier as text: its long or short name when it is a known object,
   otherwise the dotted numbers. Returns the length of the text. RCOM 1.1.0, the crypto library under the overlay's
   SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E310.c.
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese; the USA release also has it. */
#include "http/ssleay_091b_types.h"

extern int sprintf(char *to, const char *format, ...);
extern size_t strlen(const char *text);
extern char *strncpy(char *to, const char *from, size_t length);
extern char *func_006E8210(int nid);                                         /* likely OBJ_nid2sn */
extern char *func_006E82C8(int nid);                                         /* likely OBJ_nid2ln */
extern int func_006E8388(ASN1_OBJECT *o);                                    /* likely OBJ_obj2nid */
extern char D_007753B8[];                                                    /* "%d.%ld" */
extern char D_007753C0[];                                                    /* ".%ld" */

/* Writes a packed method name out as text: for a known name, its long or short name text (such as "sha1"); for any
   other, its dotted numbers (such as "1.2.840.113549"). Out: the number of characters, or 0 on failure. SSL-C's
   i2t_ASN1_OBJECT: the disc check's list of names it shares with the secure web program (netdnas.lib.txt) gives
   i2t_ASN1_OBJECT this address. That list already holds the name, so the C keeps the address name.
   Runs during the DNAS check.
   Games: File 1 only.
   Versions: Japanese; the USA release also has it. */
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
    if (buf_len <= 0) {
        return 0;
    }
    if ((a == 0) || (a->data == 0)) {
        buf[0] = '\0';
        return 0;
    }
    nid = func_006E8388(a);
    if (nid == 0) {
        len = a->length;
        p = a->data;
        idx = 0;
        l = 0;
        while (idx < a->length) {
            l |= p[idx] & 0x7f;
            if (!(p[idx] & 0x80)) {
                break;
            }
            l <<= 7L;
            idx++;
        }

        idx++;
        i = (int)(l / 40);
        if (i > 2) {
            i = 2;
        }
        l -= (long)(i * 40);
        sprintf(tbuf, D_007753B8 /* "%d.%ld" */, i, l);
        i = strlen(tbuf);
        strncpy(buf, tbuf, buf_len);
        buf_len -= i;
        buf += i;
        n += i;
        l = 0;
        for (; idx < len; idx++) {
            l |= p[idx] & 0x7f;
            if (!(p[idx] & 0x80)) {
                sprintf(tbuf, D_007753C0 /* ".%ld" */, l);
                i = strlen(tbuf);
                if (buf_len > 0) {
                    strncpy(buf, tbuf, buf_len);
                }
                buf_len -= i;
                buf += i;
                n += i;
                l = 0;
            }
            l <<= 7L;
        }

    } else {
        s = (char *)func_006E82C8(nid);
        if (s == 0) {
            s = (char *)func_006E8210(nid);
        }
        strncpy(buf, s, buf_len);
        n = strlen(s);
    }
    buf[buf_len - 1] = '\0';
    return n;
}
