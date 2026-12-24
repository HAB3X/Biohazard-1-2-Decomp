/* Declarations for the web and secure-connection code in the game's network programs: the names, record layouts and
   function lists that its files share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* NETHTTP.BIN: the ASN.1 types and helpers many of SSL-C's decoders and encoders here share.
   The layouts are adapted from SSLeay 0.9.1b: Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com). See
   LICENSES/SSLeay.txt and THIRD_PARTY.md. */
#ifndef NETHTTP_SSLC_ASN1_H
#define NETHTTP_SSLC_ASN1_H

typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    long flags;
} ASN1_STRING;

typedef struct asn1_object_st {
    char *sn;
    char *ln;
    int nid;
    int length;
    unsigned char *data;
    int flags;
} ASN1_OBJECT;

/* the state SSLeay's ASN.1 decoding macros keep */
typedef struct asn1_ctx_st {
    unsigned char *p;   /* 0x00 */
    int eos;            /* 0x04 */
    int error;          /* 0x08 */
    int inf;            /* 0x0C */
    int tag;            /* 0x10 */
    int xclass;         /* 0x14 */
    long slen;          /* 0x18 */
    unsigned char *max; /* 0x20 */
    unsigned char *q;   /* 0x24 */
    unsigned char **pp; /* 0x28 */
    int line;           /* 0x2C */
} ASN1_CTX;             /* 0x30 */

extern int asn1_Finish(ASN1_CTX *c);
extern int asn1_GetSequence(ASN1_CTX *c, long *length);
extern void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass);
extern int ASN1_object_size(int constructed, int length, int tag);
extern void asn1_add_error(unsigned char *address, int offset);

#endif
