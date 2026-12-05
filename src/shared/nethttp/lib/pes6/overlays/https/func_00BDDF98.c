// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_cmp_current_time.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDF98.c. */

#include "pes6/m2c.h"

/* an ASN.1 string, as far as this reaches it */
typedef struct {
    /* 0x00 */ s32 length;
    /* 0x04 */ s32 type;
    /* 0x08 */ s32 data;
} Asn1Str;

M2C_UNK R_time(s32);

extern s32 R_time_new(void);

M2C_UNK R_time_free(s32);

s32 R_time_cmp(s32, s32);

M2C_UNK mpvhook_IsDecodable(s32, s32, M2C_UNK, s32);

// src: PES6 src/overlays/https/func_00BDDF98.c func_00BDDF98
s32 X509_cmp_current_time(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;

    temp_s2 = R_time_new();
    temp_s1 = R_time_new();
    R_time(temp_s2);
    if (((Asn1Str *)arg0)->type == 0x17) {
        mpvhook_IsDecodable(((Asn1Str *)arg0)->data, ((Asn1Str *)arg0)->length, 1, temp_s1);
    }
    temp_s0 = R_time_cmp(temp_s1, temp_s2);
    R_time_free(temp_s1);
    R_time_free(temp_s2);
    return temp_s0;
}
