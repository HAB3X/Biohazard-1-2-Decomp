// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (x509_serial_buf.c). */
/*
 * X509_get_serialNumber_buf, X509_NAME_ENTRY_get_data_ptr and X509_NAME_ENTRY_get_oid_buf of
 * the SSL-C fork.
 */

#include <stdio.h>
#include "openbn/sslc-2.1.0/crypto/cryptlib.h"
#include "openbn/sslc-2.1.0/crypto/bio/bio.h"
#include "openbn/sslc-2.1.0/crypto/asn1/asn1.h"
#include "openbn/sslc-2.1.0/crypto/evp/evp.h"
#include "openbn/sslc-2.1.0/crypto/x509/x509.h"
#include "openbn/sslc-2.1.0/crypto/objects/objects.h"

// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_serial_buf.c X509_get_serialNumber_buf
char *X509_get_serialNumber_buf(x,buf,len)
X509 *x;
char *buf;
int len; {
    BIO *bio;

    buf[0]='\0';
    bio=BIO_new(BIO_s_mem());
    if (bio != NULL)
        {
        i2a_ASN1_INTEGER(bio,X509_get_serialNumber(x));
        BIO_gets(bio,buf,len);
        BIO_free(bio);
        return(buf);
        }
    return(NULL);
    }
