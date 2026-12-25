// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -fno-strength-reduce -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttps_verify.c */
/* Source: decompiled for this project from the game's code, on open-bn's SSL-C headers; no donor code.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttps.c): SSL-C's certificate verification callback. Only this
   function needs -fno-strength-reduce: the original indexes certs[i] in its loop that prints the certificates. */

#include <stdio.h>
#include <string.h>
#include "nethttp/http/scehttp.h"

void scePrintf(const char *fmt, ...);

#include "rcom/r_com.h"
#include "ssl/crypto/err/err_2.h"
#include "nethttp/sslc-2.1.0/crypto/pem/pem.h"
#include "nethttp/rcom-1.1.0/sslcert.h"
#define HTTPS_SET_INTERNAL_ERR(p) do { *(p) = -2003; } while (0)

extern int ca_num;

/* the CA certificates loaded */
extern X509 **x509_list;

void print_cert_info(X509 *x);

int verify_cert_expiration(X509 **certs, int ncert, int flags, int *err);

int verify_subject_name(const char *host, X509 *cert);

const char D_0071B0B8[] = "No Certificate!!\n";

const char D_0071B0D0[] = "recved cert %d:\n";

const char D_0071B0E8[] = "\n";

const char D_0071B0F0[] = "expiration check failed.\n";

const char D_0071B110[] = "ssl_errnum = %d\n";

const char D_0071B128[] = "Could not match client certificate to Server CA!!\n";

const char D_0071B160[] = "Could not match cert's commonName to it's hostname.\n";

const char D_0071B198[] = "X509 verification failed.\n";

/* Decides whether to trust the server at the other end of a secure connection. The SSL library calls it with the
   certificates the server sent; sceHTTPSOpen hands it over when a secure connection opens. This is what stops the
   game talking to a server that only pretends to be the lobby.
   In: `certs`, `ncert`, the server's certificates; `conn`, the connection; `out`, where to put a reason number. Out: 1
   to trust, 0 to refuse; on refusal the connection's SSL error says why (the library's internal error when no
   certificate came at all, -2006 no trusted authority signed it, -2007 the name is not the server's, -2001 the
   signature is wrong, or a date error). The connection's ssl_flags pick the checks: 0x04 the server's name, 0x08
   and 0x10 (0x18) the dates, 0x40 print the certificates for developers.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ssl_verify_cb(void *unused, X509 **certs, int ncert, struct sceHTTPClient *conn, long *out) {
    int err = 0;
    int i;
    int j;
    X509_NAME *issuer;
    EVP_PKEY *pkey;
    int r;

    /* Step 1. No certificate at all: refuse. (The empty first branch is how Sony's code is written: at least one
       certificate goes straight on.) */
    if (ncert > 0) {
    } else {
        scePrintf(D_0071B0B8 /* "No Certificate!!\n" */);
        HTTPS_SET_INTERNAL_ERR(&err);
        goto out;
    }

    /* Step 2. Print the certificates for developers when the trace switch is on. */
    if (conn->ssl_flags & 0x40) {
        i = 0;
        if (ncert > 0) {
            do {
                scePrintf(D_0071B0D0 /* "recved cert %d:\n" */, i);
                print_cert_info(certs[i]);
                scePrintf(D_0071B0E8 /* "\n" */);
            } while (++i < ncert);
        }
    }

    /* Step 3. Check the dates, when asked to. */
    if (conn->ssl_flags & 0x18) {
        r = verify_cert_expiration(certs, ncert, conn->ssl_flags, &err);
        if (r == -1) {
            goto out;
        }
        if (r != 0) {
            scePrintf(D_0071B0F0 /* "expiration check failed.\n" */);
            scePrintf(D_0071B110 /* "ssl_errnum = %d\n" */, err);
            *out = r;
            goto out;
        }
    }

    /* Step 4. Find a trusted authority whose name is the issuer named in one of the certificates. When asked to, also
       check that the first certificate was issued to the very server being connected to. */
    for (i = 0; i < ncert; i++) {
        issuer = X509_get_issuer_name(certs[i]);
        for (j = 0; j < ca_num; j++) {
            if (X509_NAME_cmp(issuer, X509_get_subject_name(x509_list[j])) == 0) {
                pkey = X509_get_pubkey(x509_list[j]);
                if (conn->ssl_flags & 4) {
                    if (verify_subject_name(conn->uri->host, certs[0]) < 0) {
                        scePrintf(D_0071B160 /* "Could not match cert's commonName to it's hostname.\n" */);
                        err = -2007;
                        goto out;
                    }
                }
                goto verify;
            }
        }
    }
    /* No trusted authority issued any of them: refuse. */
    scePrintf(D_0071B128 /* "Could not match client certificate to Server CA!!\n" */);
    err = -2006;
    goto out;
verify:
    /* Step 5. Check the certificate's signature with the authority's key: only the real authority could have made
       that signature, so a forged certificate fails here. */
    if (X509_verify(certs[i], pkey) != 0) {
        return 1;
    }
    scePrintf(D_0071B198 /* "X509 verification failed.\n" */);
    err = -2001;
out:
    conn->ssl_errnum = err;
    return 0;
}
