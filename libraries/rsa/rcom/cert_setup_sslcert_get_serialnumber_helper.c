// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > cert_setup_sslcert_get_serialnumber_helper.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (cert_setup.c).
   The provider's readers of a certificate's serial number, validity times and DER name.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "nethttp/sslc-2.1.0/crypto/asn1/asn1.h"
#include "ssl/crypto/buffer/buffer.h"
#include "nethttp/sslc-2.1.0/crypto/x509/x509.h"
#include "nethttp/sslc-2.1.0/crypto/pem/pem.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#include "nethttp/rcom-1.1.0/sslcert.h"

/* Reads a certificate's serial number into a small record of kind, bytes and length.
   Out: 1 when read, 0 when not.
   Name: from Monster Hunter's symbol table (the same code); RCOM's source calls it sslcert_get_serialNumber_helper.
   SSLCERT_get_serialNumber_info calls it once it is installed.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/cert_setup.c sslcert_get_serialNumber_helper
int sslcert_get_serialNumber_info(cert, out)
X509 *cert;
sslcert_info *out;
{
    int ret;
    ASN1_STRING *value;

    ret = 0;
    value = (ASN1_STRING *)X509_get_serialNumber(cert);
    if (value != 0 && out != 0) {
        out->len = (unsigned int)value->length;
        out->data = value->data;
        out->type = value->type;
        ret = 1;
    }
    return ret;
}

/* Reads a certificate's "not valid after" date into a small record of kind, bytes and length.
   Out: 1 when read, 0 when not.
   Name: from Monster Hunter's symbol table (the same code); RCOM's source calls it sslcert_get_notAfter_helper.
   SSLCERT_get_notAfter calls it once it is installed.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/cert_setup.c sslcert_get_notAfter_helper
int sslcert_get_notAfter_info(cert, out)
X509 *cert;
sslcert_info *out;
{
    int ret;
    ASN1_STRING *value;

    ret = 0;
    value = (ASN1_STRING *)X509_get_notAfter(cert);
    if (value != 0 && out != 0) {
        out->len = (unsigned int)value->length;
        out->data = value->data;
        out->type = value->type;
        ret = 1;
    }
    return ret;
}

/* Reads a certificate's "not valid before" date into a small record of kind, bytes and length.
   Out: 1 when read, 0 when not.
   Name: from Monster Hunter's symbol table (the same code); RCOM's source calls it sslcert_get_notBefore_helper.
   SSLCERT_get_notBefore calls it once it is installed.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/cert_setup.c sslcert_get_notBefore_helper
int sslcert_get_notBefore_info(cert, out)
X509 *cert;
sslcert_info *out;
{
    int ret;
    ASN1_STRING *value;

    ret = 0;
    value = (ASN1_STRING *)X509_get_notBefore(cert);
    if (value != 0 && out != 0) {
        out->len = (unsigned int)value->length;
        out->data = value->data;
        out->type = value->type;
        ret = 1;
    }
    return ret;
}

/* Reads a whole name from a certificate in its packed form into a small record of kind, bytes and length (kind 45:
   a packed name). Out: 1 when read, 0 when not.
   Name: from Monster Hunter's symbol table (the same code); RCOM's source calls it sslcert_name_get_info_helper.
   SSLCERT_NAME_get_info calls it once it is installed.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/cert_setup.c sslcert_name_get_info_helper
int sslcert_name_get_info(name, out) void *name;
sslcert_info *out;
{
    int ret;
    X509_NAME *nm;

    ret = 0;
    nm = (X509_NAME *)name;
    if (i2d_X509_NAME(nm, 0) > 0 && out != 0 && nm->bytes != 0) {
        out->len = nm->bytes->length;
        out->data = nm->bytes->data;
        out->type = 45;
        ret = 1;
    }
    return ret;
}
