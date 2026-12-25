// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttps_open.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttps.c): opening the TLS connection.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include <string.h>
#include "nethttp/http/scehttp.h"

void scePrintf(const char *fmt, ...);

#include "rcom/r_com.h"
#include "ssl/crypto/err/err_2.h"
#include "nethttp/sslc-2.1.0/crypto/pem/pem.h"
#include "nethttp/rcom-1.1.0/sslcert.h"

extern SSL_METHOD *meth;

extern int cert_style;

/* 2: certificate and key from files, 1: loaded from memory */
extern char cert_file_path[256];

extern char key_file_path[256];

extern X509 *user_cert_X509;

extern EVP_PKEY *user_pkey;

int ssl_verify_cb(void *unused, X509 **certs, int ncert, struct sceHTTPClient *conn, long *out);

void ssl_info_cb(SSL *ssl, int where, int ret);

void ssl_alert_cb(SSL *ssl, int where, int ret);

int bio_dump_cb(void *unused1, int type, const char *src, int len, int unused5, int ret);

extern char D_0071AAD8[];

extern char D_0071AAF0[];

extern char D_0071AB00[];

extern char D_0071AB20[];

extern char D_0071AB40[];

extern char D_0071AB50[];

extern char D_0071AB68[];

extern char D_0071AB90[];

extern char D_0071ABA8[];

extern char D_0071ABC8[];

extern char D_0071ABE0[];

extern char D_0071AC08[];

extern char D_0071AC20[];

extern char D_0071AC30[];

/* Opens the secure (SSL) layer on a web connection whose network connection is already open, and carries out the
   opening exchange with the server, in which the two sides agree on secret keys and the server proves who it is.
   In: `c`, the connection. Out: 0 when the secure layer is up; -1 on failure, with the secure layer closed and the
   connection's SSL error set (-2001 for a failed exchange, -2003 for a set-up fault, or the certificate check's own
   number). open_connection and connect_proxy (http_connect.c) call it for each HTTPS address (a secure one), after
   the network connection is made.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttps.c sceHTTPSOpen
int sceHTTPSOpen(struct sceHTTPClient *c) {
    int ret;
    int done;
    BIO *bio;

    done = 0;
    /* Step 1. Make the SSL settings record for the chosen protocol version. Options 0xffff switch on all of the SSL
       library's fixes for servers known to break the rules. */
    c->ssl_ctx = SSL_CTX_new(meth);
    if (c->ssl_ctx == 0) {
        scePrintf(D_0071AAD8 /* "SSL_CTX_new() failed\n" */);
        ret = -2003;
        goto closeFail;
    }
    /* SSL library options 0xFFFF: its lowest sixteen option switches all on; what each does is not known yet. */
    SSL_CTX_ctrl(c->ssl_ctx, SSL_CTRL_OPTIONS, 0xffff, NULL);

    /* Step 2. Give it the game's own certificate, from a file or from memory, if the game has one. */
    if (cert_style == 2 && cert_file_path[0] != 0) {
        scePrintf(D_0071AAF0 /* "cert file = %s\n" */, cert_file_path);
        if (SSL_CTX_use_certificate_file(c->ssl_ctx, cert_file_path, 1) == 0) {
            scePrintf(D_0071AB00 /* "cert file import failed\n" */);
            ret = -2003;
            goto closeFail;
        }
    } else if (cert_style == 1 && user_cert_X509 != 0) {
        if (SSL_CTX_use_certificate(c->ssl_ctx, user_cert_X509) == 0) {
            scePrintf(D_0071AB20 /* "user cert importing failed\n" */);
            ret = -2003;
            goto closeFail;
        }
    }

    /* Step 3. And the private key that goes with it. */
    if (cert_style == 2 && key_file_path[0] != 0) {
        scePrintf(D_0071AB40 /* "key file = %s\n" */, key_file_path);
        if (SSL_CTX_use_PrivateKey_file(c->ssl_ctx, key_file_path, 1) == 0) {
            scePrintf(D_0071AB50 /* "key file import failed\n" */);
            ret = -2003;
            goto closeFail;
        }
    } else if (cert_style == 1 && user_pkey != 0) {
        if (SSL_CTX_use_PrivateKey(c->ssl_ctx, user_pkey) == 0) {
            scePrintf(D_0071AB68 /* "user private key importing failed\n" */);
            ret = -2003;
            goto closeFail;
        }
    }

    /* Step 4. Decide whether the server's certificate is checked. When it is, the library's own checking function is
       used. */
    if (c->ssl_flags & 1) {
        /* 5: the SSL library's flags for "check the server's certificate" (1) and "only once" (4). */
        SSL_CTX_set_verify(c->ssl_ctx, 5, 0);
        SSL_CTX_set_app_verify_cb(c->ssl_ctx, ssl_verify_cb, (char *)c);
    } else {
        SSL_CTX_set_verify(c->ssl_ctx, 0, 0);
    }
    /* One more SSL library option, 0x40000; what it does is not known yet. */
    SSL_CTX_ctrl(c->ssl_ctx, SSL_CTRL_OPTIONS, 0x40000, NULL);

    /* Step 5. Make the SSL record for this connection, register the trace functions, and set it to act as the client. */
    c->ssl = SSL_new(c->ssl_ctx);
    if (c->ssl == 0) {
        scePrintf(D_0071AB90 /* "SSL_new() failed\n" */);
        ret = -2003;
        goto closeFail;
    }
    SSL_set_info_cb(c->ssl, ssl_info_cb);
    SSL_set_alert_info_cb(c->ssl, ssl_alert_cb, 0);
    SSL_set_connect_state(c->ssl);

    /* Step 6. Tie it to the network connection (the socket: the network library's handle for one connection),
       through a BIO (the SSL library's reader and writer). */
    bio = BIO_new_socket(c->sock, 0);
    if (bio == 0) {
        scePrintf(D_0071ABA8 /* "BIO_new_socket() failed.\n" */);
        ret = -2003;
        goto closeFail;
    }
    BIO_set_cb(bio, (long (*)())bio_dump_cb);
    SSL_set_bio(c->ssl, bio, bio);

    if (c->ssl_flags & 0x40) {
        scePrintf(D_0071ABC8 /* "SSL Handshake Start!!\n" */);
    }
    /* Step 7. The opening exchange, repeated until it completes. SSL_get_error's answers: 0 done; 1 the exchange
       failed; 5 a fault in a system call; 6 the server closed the connection, which is only printed, and the exchange
       is tried again; anything else (2-4 and 7: the library waiting on something) ends with -2003. */
    c->ssl_errnum = -2001;

    do {
        switch (SSL_get_error(c->ssl, SSL_do_handshake(c->ssl))) {
        case 0:
            done = 1;
            break;
        case 1:
            scePrintf(D_0071ABE0 /* "SSL Handshake failure. err = 0x%x\n" */, ERR_get_error());
            if (c->ssl_flags & 1) {
                ret = c->ssl_errnum;
            } else {
                ret = -2001;
            }
            goto closeFail;
        case 5:
            scePrintf(D_0071AC08 /* "System call error\n" */);
            ret = -2003;
            goto closeFail;
        case 6:
            scePrintf(D_0071AC20 /* "socket closed\n" */);
            break;
        case 2:
        case 3:
        case 4:
        case 7:
        default:
            ret = -2003;
            goto closeFail;
        }
    } while (done == 0);

    /* Step 8. Done: clear the error. */
    c->ssl_errnum = 0;
    if (c->ssl_flags & 0x40) {
        scePrintf(D_0071AC30 /* "SSL Handshake Completed!!\n" */);
    }
    return 0;

/* A failure closes the secure layer and stores the error number. */
closeFail:
    sceHTTPSClose(c);
    c->ssl_errnum = ret;
    return -1;
}
