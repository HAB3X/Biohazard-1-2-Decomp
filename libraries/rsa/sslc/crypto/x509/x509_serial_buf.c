// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > x509 > x509_serial_buf.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (x509_serial_buf.c).
   X509_get_serialNumber_buf: prints a certificate's serial number into a buffer.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - holding area (buffer): memory that gathers data before it is passed on; a holding channel is a channel that keeps
     one.
   - serial number: the number the issuer gives each certificate it signs.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bio/bio.h"
#include "ssl/crypto/asn1/asn1_2.h"
#include "ssl/crypto/evp/evp_2.h"
#include "ssl/crypto/x509/x509_2.h"
#include "ssl/crypto/objects/objects_2.h"

/* Writes a certificate's serial number (the number its issuer gave it), as hex text, into the caller's memory `buf`,
   cut to the `len` characters there is room for. It writes through a memory channel. Out: `buf`, or nothing when the
   memory channel cannot be made (then `buf` holds empty text).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses for its online login pages; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_serial_buf.c X509_get_serialNumber_buf
char *X509_get_serialNumber_buf(x, buf, len)
X509 *x;
char *buf;
int len;
{
    BIO *bio;

    buf[0] = '\0';
    bio = BIO_new(BIO_s_mem());
    if (bio != NULL) {
        i2a_ASN1_INTEGER(bio, X509_get_serialNumber(x));
        BIO_gets(bio, buf, len);
        BIO_free(bio);
        return (buf);
    }
    return (NULL);
}
