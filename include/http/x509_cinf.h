/* Declarations for Sony's web pages library (libhttp) and the secure-connection library under it: the main body of a
   certificate, which certificate_store.h, ssl_records.h and the DNAS check's own copy of the library share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md. */
/* Layout adapted from SSLeay 0.9.0b, crypto/x509/x509.h: Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com), as in
   ssleay_091b_types.h. */
#ifndef PES6_HTTPS_X509_CINF_H
#define PES6_HTTPS_X509_CINF_H

#include "http/ssleay_091b_types.h"

typedef struct x509_cinf_st {
    ASN1_STRING *version;         /* 0x00 */
    ASN1_STRING *serialNumber;    /* 0x04 */
    X509_ALGOR *signature;        /* 0x08 */
    struct X509_name_st *issuer;  /* 0x0C */
    X509_VAL *validity;           /* 0x10 */
    struct X509_name_st *subject; /* 0x14 */
    X509_PUBKEY *key;             /* 0x18 */
    ASN1_STRING *issuerUID;       /* 0x1C */
    ASN1_STRING *subjectUID;      /* 0x20 */
    STACK *extensions;            /* 0x24 */
} X509_CINF;

#endif
