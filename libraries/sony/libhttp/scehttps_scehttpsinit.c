// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttps_scehttpsinit.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttps.c).
   sceHTTPSInit and sceHTTPSInitCertFromMemory: load the CA certificates and the client certificate and key, from PEM
   files or from memory.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "nethttp/http/scehttp.h"

void scePrintf(const char *fmt, ...);

#include "rcom/r_com.h"
#include "ssl/crypto/err/err_2.h"
#include "nethttp/sslc-2.1.0/crypto/pem/pem.h"
#include "nethttp/rcom-1.1.0/sslcert.h"

extern X509 **x509_list;

extern int ca_num;

extern int cert_style;

extern void *(*malloc_func)(unsigned int size);

extern X509 *user_cert_X509;

extern EVP_PKEY *user_pkey;

extern char cert_file_path[256];

extern char key_file_path[256];

int https_init_common(int mode);

const char D_0071A9E0[] = "malloc failed.\n";

const char D_0071A9F0[] = "BIO_read_filename() failed!!\n";

const char D_0071AA10[] = "CERTIFICATE";

const char D_0071AA20[] = "PEM_read_bio_X509() failed. err = 0x%x\n";

const char D_0071AA48[] = "file path too long.\n";

/* Starts the secure side of the web library using certificate files. No code in the game calls it; it comes with the
   library. In: `mode`, the protocol version (see
   https_init_common); `certfiles`, a list of files holding the trusted authorities' certificates, ended by 0;
   `cafile`, `capath`, the files holding the game's own certificate and private key (either may be 0). Out: 0, or a
   negative number on failure (everything loaded is then freed). The names cafile and capath are open-bn's; here they
   hold the game's own certificate file and key file, not the authorities'. Nothing in the game calls it: the game
   uses sceHTTPSInitCertFromMemory.
   A BIO (used below) is the security library's reader: it reads from a file or from a block of memory.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttps.c sceHTTPSInit
#line 116

int sceHTTPSInit(int mode, char **certfiles, char *cafile, char *capath) {
    int ret;
    int i;
    BIO *bio;
    X509 *x;

    /* Step 1. Start the SSL library (the security code). cert_style 2: certificates come from files
       (sceHTTPSInitCertFromMemory sets 1, from memory). */
    cert_style = 2;
    ret = https_init_common(mode);
    if (ret < 0) {
        return ret;
    }

    /* Step 2. Count the certificate files, get a list that long (4 bytes for each certificate's address), and read one
       certificate from each file. */
    bio = BIO_new(BIO_s_file());

    if (certfiles != 0) {
        for (i = 0; certfiles[i] != 0; i++)
            ;
        ca_num = i;
        x509_list = (X509 **)(*malloc_func)(i * 4);
        if (x509_list == 0) {
            scePrintf(D_0071A9E0 /* "malloc failed.\n" */);
            ret = -1;
            goto done;
        }
        memset(x509_list, 0, ca_num * 4);
        for (i = 0; i < ca_num; i++) {
            if (BIO_read_filename(bio, certfiles[i]) <= 0) {
                scePrintf(D_0071A9F0 /* "BIO_read_filename() failed!!\n" */);
                ret = -1;
                goto done;
            }
            x = (X509 *)PEM_ASN1_read_bio((char *(*)())d2i_X509, D_0071AA10 /* "CERTIFICATE" */, bio, 0, 0);
            if (x == 0) {
                scePrintf(D_0071AA20 /* "PEM_read_bio_X509() failed. err = 0x%x\n" */, ERR_get_error());
                ret = -1;
                goto done;
            }
            x509_list[i] = x;
        }
    }

    /* Step 3. Remember the names of the game's own certificate and key files, each under 256 characters. They are read
       when a connection opens. */
    if (cafile != 0) {
        if ((int)strlen(cafile) >= 256) {
            scePrintf(D_0071AA48 /* "file path too long.\n" */);
            ret = -1;
            goto done;
        }
        strncpy(cert_file_path, cafile, 256);
    } else {
        cert_file_path[0] = 0;
    }

    if (capath != 0) {
        if ((int)strlen(capath) >= 256) {
            scePrintf(D_0071AA48 /* "file path too long.\n" */);
            ret = -1;
            goto done;
        }
        strncpy(key_file_path, capath, 256);
    } else {
        key_file_path[0] = 0;
    }
    ret = 0;
/* Step 4. Close the file reader. On failure, undo everything. */
done:
    BIO_free(bio);
    if (ret < 0) {
        sceHTTPSTerminate();
    }
    return ret;
}

const char D_0071AA60[] = "BIO_new_mem() failed.\n";

const char D_0071AA78[] = "%c";

const char D_0071AA80[] = "PEM_read_bio_X509() failed\n";

const char D_0071AAA0[] = "PRIVATE KEY";

const char D_0071AAB0[] = "PEM_read_bio_PrivateKey() failed\n";

/* Starts the secure side of the web library using certificates held in memory (built into the game) and not in files.
   In: `mode`, the protocol version (see https_init_common); `ncert`, `certs`, the trusted authorities' certificates as
   text; `ca`, `key`, the game's own certificate and private key as text (either may be 0). Out: 0, or a negative
   number on failure (everything loaded is then freed). `ca` is open-bn's name; it holds the game's own certificate,
   not an authority's. HttpTaskInitialize (cp_http.c) calls it when the game's web browser starts (Browser_Start).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttps.c sceHTTPSInitCertFromMemory
int sceHTTPSInitCertFromMemory(int mode, int ncert, HttpsMemCert *certs, HttpsMemCert *ca, HttpsMemCert *key) {
    int ret;
    BIO *bio;
    int i;
    unsigned int j;
    X509 *x;

    /* Step 1. Start the SSL library and make a reader (a BIO, see sceHTTPSInit) that reads from memory. cert_style 1:
       certificates come from memory. */
    cert_style = 1;
    ret = https_init_common(mode);
    if (ret < 0) {
        return ret;
    }

    bio = BIO_new_mem();
    if (bio == 0) {
        scePrintf(D_0071AA60 /* "BIO_new_mem() failed.\n" */);
        return -1;
    }

    ca_num = 0;
    x509_list = 0;
    user_cert_X509 = 0;
    user_pkey = 0;

    /* Step 2. Get a list for the trusted certificates (4 bytes for each certificate's address). Feed each one's text to
       the reader one letter at a time and read it back as a certificate. */
    if (certs != 0 && ncert > 0) {
        ca_num = ncert;
        x509_list = (X509 **)malloc_func(ncert * 4);
        if (x509_list == 0) {
            scePrintf(D_0071A9E0 /* "malloc failed.\n" */);
            ret = -1;
            goto out;
        }
        memset(x509_list, 0, ca_num * 4);
        for (i = 0; i < ca_num; i++) {
            for (j = 0; j < certs[i].len; j++) {
                BIO_printf(bio, D_0071AA78 /* "%c" */, certs[i].data[j]);
            }
            x = (X509 *)PEM_ASN1_read_bio((char *(*)())d2i_X509, D_0071AA10 /* "CERTIFICATE" */, bio, 0, 0);
            if (x == 0) {
                scePrintf(D_0071AA80 /* "PEM_read_bio_X509() failed\n" */);
                ret = -1;
                goto out;
            }
            x509_list[i] = x;
        }
    }
    BIO_reset(bio);

    /* Step 3. The game's own certificate, read in the same way. */
    if (ca != 0) {
        for (j = 0; j < ca->len; j++) {
            BIO_printf(bio, D_0071AA78 /* "%c" */, ca->data[j]);
        }
        user_cert_X509 = (X509 *)PEM_ASN1_read_bio((char *(*)())d2i_X509, D_0071AA10 /* "CERTIFICATE" */, bio, 0, 0);
        if (user_cert_X509 == 0) {
            scePrintf(D_0071AA80 /* "PEM_read_bio_X509() failed\n" */);
            ret = -1;
            goto out;
        }
    }
    BIO_reset(bio);

    /* Step 4. The game's private key, read in the same way. */
    if (key != 0) {
        for (j = 0; j < key->len; j++) {
            BIO_printf(bio, D_0071AA78 /* "%c" */, key->data[j]);
        }
        user_pkey =
            (EVP_PKEY *)PEM_ASN1_read_bio((char *(*)())d2i_PrivateKey, D_0071AAA0 /* "PRIVATE KEY" */, bio, 0, 0);
        if (user_pkey == 0) {
            scePrintf(D_0071AAB0 /* "PEM_read_bio_PrivateKey() failed\n" */);
            ret = -1;
            goto out;
        }
    }
    ret = 0;
/* Step 5. Free the reader. On failure, undo everything. */
out:
    BIO_free(bio);
    if (ret < 0) {
        sceHTTPSTerminate();
    }
    return ret;
}
