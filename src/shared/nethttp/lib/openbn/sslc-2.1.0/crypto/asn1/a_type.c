// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (a_type.c). */
/* crypto/asn1/a_type.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 * See crypto/README for full SSLeay licensing terms.
 */
/* ASN1err(ASN1_F_ASN1_TYPE_NEW,ASN1_R_ERROR_STACK);
 * ASN1err(ASN1_F_D2I_ASN1_BYTES,ASN1_R_ERROR_STACK);
 * ASN1err(ASN1_F_D2I_ASN1_BYTES,ASN1_R_WRONG_TAG);
 * ASN1err(ASN1_F_ASN1_COLLATE_PRIMATIVE,ASN1_R_WRONG_TAG);
 */

#include <stdio.h>
#include "openbn/sslc-2.1.0/crypto/cryptlib.h"
#include "openbn/sslc-2.1.0/crypto/asn1/asn1_mac.h"

#line 11 /* the line number is part of the binary */

#ifndef NOPROTO
void ASN1_TYPE_component_free(ASN1_TYPE *a);
#else
void ASN1_TYPE_component_free();
#endif

// src: OPENBN ref/sslc-2.1.0/crypto/asn1/a_type.c ASN1_TYPE_get
int ASN1_TYPE_get(a)
ASN1_TYPE *a; {
    if (a->value.ptr != NULL)
        return(a->type);
    else
        return(0);
    }

void ASN1_TYPE_component_free();
