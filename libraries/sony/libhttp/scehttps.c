// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttps.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttps.c).
   HTTPS debug traces: the SSL state and alert callbacks, which print one character per step, the BIO byte capture
   and the layer's shutdown.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "http/scehttp_2.h"
#include "rcom/r_com.h"
#include "ssl/crypto/err/err_2.h"
#include "ssl/crypto/pem/pem_2.h"
#include "rcom/sslcert_2.h"

extern int Read_dump_buf_len;

extern int Write_dump_buf_len;

extern int alert_buf_len;

extern int htnocert;

extern int Out_buf_len;

extern int debug;

extern int ssl_version;

extern char Read_dump_buf[256];

extern char Write_dump_buf[256];

extern int htsslstate;

extern char alert_buf[50];

extern char Out_buf[256];

void flowpoint_output(int c);

void signal_output(void);

void ssl_info_cb(SSL *ssl, int where, int ret);

void ssl_alert_cb(SSL *ssl, int where, int ret);

int bio_dump_cb(void *unused1, int type, const char *src, int len, int unused5, int ret);

extern char D_0071AC90[];

extern char D_0071AC98[];

extern char D_0071ACA0[];

/* A developers' trace (a running record of what happened, for finding faults) of a secure (SSL) connection being set
   up. sceHTTPSOpen hands it to the SSL library, which calls it at each stage of the opening exchange with the server.
   It passes one character for each stage to flowpoint_output, which does nothing in the released game, so a player
   never sees any of it. In: `ssl`, the connection; `where`, `ret`, the SSL library's details of the event.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttps.c https_info_cb
void ssl_info_cb(SSL *ssl, int where, int ret) {
    int state;

    /* Step 1. Note which version of the protocol (the rules both sides follow) is in use: SSL 2, SSL 3 or TLS 1. */
    if (strcmp(SSL_get_version(ssl), D_0071AC90 /* "SSLv2" */) == 0) {
        ssl_version = 2;
    } else if (strcmp(SSL_get_version(ssl), D_0071AC98 /* "SSLv3" */) == 0) {
        ssl_version = 3;
    } else if (strcmp(SSL_get_version(ssl), D_0071ACA0 /* "TLSv1" */) == 0) {
        ssl_version = 1;
    } else {
        ssl_version = -1;
    }

    /* Step 2. Only at the most detailed trace setting (debug 3), and only when a message is waiting: pause for it
       (signal_output), then clear it. At any other setting nothing here runs. */
    if (alert_buf_len > 0 && debug == 3) {
        signal_output();
        memset(alert_buf, 0, 50);
        alert_buf_len = 0;
    }

    /* Step 3. When the stage has not changed, only clear the received-bytes trace area. */
    state = SSL_state(ssl);
    if (htsslstate == state) {
        if (Read_dump_buf_len != 0) {
            memset(Read_dump_buf, 0, 256);
            Read_dump_buf_len = 0;
        }
        return;
    }
    htsslstate = state;

    /* Step 4. Pass one character for the new stage. The numbers (0x1110 and so on) are the SSL library's own stage
       numbers, two for each stage; the comment beside each gives the library's name. In order the stages are: the
       game's greeting, the server's greeting, the server's certificate (its signed proof of who it is), the exchange
       of keys, and the "finished" messages that close the exchange. */
    switch (state) {
    case 0x1110:
    case 0x1111: /* SSL3_ST_CW_CLNT_HELLO_A/B */
    case 0x1210:
    case 0x1211: /* SSL23_ST_CW_CLNT_HELLO_A/B */
        flowpoint_output(' ');
        break;
    case 0x1120:
    case 0x1121: /* SSL3_ST_CR_SRVR_HELLO_A/B */
        flowpoint_output('!');
        break;
    case 0x1130:
    case 0x1131: /* SSL3_ST_CR_CERT_A/B */
        flowpoint_output('"');
        break;
    case 0x1150:
    case 0x1151: /* SSL3_ST_CR_CERT_REQ_A/B */
        flowpoint_output('#');
        break;
    case 0x1140:
    case 0x1141: /* SSL3_ST_CR_KEY_EXCH_A/B */
        flowpoint_output('%');
        break;
    case 0x1160:
    case 0x1161: /* SSL3_ST_CR_SRVR_DONE_A/B */
        flowpoint_output('$');
        break;
    case 0x1170:
    case 0x1171:
    case 0x1172: /* SSL3_ST_CW_CERT_A/B/C */
        break;
    case 0x1180:
    case 0x1181: /* SSL3_ST_CW_KEY_EXCH_A/B */
        flowpoint_output('&');
        break;
    case 0x1190:
    case 0x1191: /* SSL3_ST_CW_CERT_VRFY_A/B */
        flowpoint_output('\'');
        break;
    case 0x11a0:
    case 0x11a1: /* SSL3_ST_CW_CHANGE_A/B */
        flowpoint_output(0x10);
        break;
    case 0x11b0:
    case 0x11b1: /* SSL3_ST_CW_FINISHED_A/B */
        flowpoint_output('(');
        break;
    case 0x11c0:
    case 0x11c1: /* SSL3_ST_CR_CHANGE_A/B */
        flowpoint_output(0x11);
        break;
    case 0x11d0:
    case 0x11d1: /* SSL3_ST_CR_FINISHED_A/B */
        flowpoint_output(')');
        break;
    case 0x1010:
    case 0x1011: /* SSL2_ST_SEND_CLIENT_HELLO_A/B */
        flowpoint_output('0');
        break;
    case 0x1020:
    case 0x1021: /* SSL2_ST_GET_SERVER_HELLO_A/B */
        flowpoint_output('1');
        break;
    case 0x1030:
    case 0x1031: /* SSL2_ST_SEND_CLIENT_MASTER_KEY_A/B */
        flowpoint_output('2');
        break;
    case 0x1040:
    case 0x1041: /* SSL2_ST_SEND_CLIENT_FINISHED_A/B */
        flowpoint_output('3');
        break;
    case 0x1050:
    case 0x1051:
    case 0x1052:
    case 0x1053:
        /* SSL2_ST_SEND_CLIENT_CERTIFICATE_A..D */
        break;
    case 0x1060:
    case 0x1061: /* SSL2_ST_GET_SERVER_VERIFY_A/B */
        flowpoint_output('4');
        break;
    case 0x1090:   /* SSL2_ST_X509_GET_CLIENT_CERTIFICATE */
        break;
    case 0x1091:
        flowpoint_output('6');
        break;
    case 0x1070:
    case 0x1071: /* SSL2_ST_GET_SERVER_FINISHED_A/B */
        flowpoint_output('5');
        break;
    }

    /* Step 5. Clear the three trace areas (the output, received-bytes and sent-bytes ones), after a call to
       signal_output at the most detailed setting (it does nothing now). */
    if (Read_dump_buf_len > 0) {
        if (debug == 3) {
            signal_output();
        }
        if (Read_dump_buf_len != 0) {
            memset(Out_buf, 0, 256);
            Out_buf_len = 0;
            memset(Read_dump_buf, 0, 256);
            Read_dump_buf_len = 0;
        }
    }
    if (Write_dump_buf_len > 0) {
        if (debug == 3) {
            signal_output();
        }
        if (Write_dump_buf_len != 0) {
            memset(Write_dump_buf, 0, 256);
            Write_dump_buf_len = 0;
        }
    }
}

void ssl_alert_cb(SSL *ssl, int where, int ret);

/* A developers' trace of the warnings and errors ("alerts") on a secure (SSL) connection. sceHTTPSOpen hands it to
   the SSL library, which calls it for every event; only alerts are traced, each as one character passed to
   flowpoint_output (which does nothing in the released game).
   In: `ssl`, the connection; `where`, what kind of event; `ret`, the alert's number.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttps.c ssl_alert_cb
void ssl_alert_cb(SSL *ssl, int where, int ret) {
    /* Not an alert (the SSL library sets the value 0x4000 in `where` for an alert): nothing to trace. */
    if (!(where & 0x4000)) {
        return;
    }
    /* Only alerts this side is sending are traced here (the SSL library sets the value 8 in `where` for those). Each
       alert number has its own trace character, given as a number: 64 is "@", 65 "A", and so on. Two of them (41, "no
       certificate", and the old protocol's 2) also raise a mark the library checks later; a received alert never
       raises it. */
    if (where & 8) {
        switch (ret & 0xff) {
        case 0:
            flowpoint_output(64);
            break;
        case 10:
            flowpoint_output(65);
            break;
        case 20:
            flowpoint_output(66);
            break;
        case 30:
            flowpoint_output(67);
            break;
        case 40:
            flowpoint_output(68);
            break;
        case 41:
            flowpoint_output(69);
            htnocert = 1;
            break;
        case 42:
            flowpoint_output(70);
            break;
        case 43:
            flowpoint_output(71);
            break;
        case 44:
            flowpoint_output(72);
            break;
        case 45:
            flowpoint_output(73);
            break;
        case 46:
            flowpoint_output(74);
            break;
        case 47:
            flowpoint_output(75);
            break;
        case 21:
            flowpoint_output(128);
            break;
        case 22:
            flowpoint_output(129);
            break;
        case 48:
            flowpoint_output(130);
            break;
        case 49:
            flowpoint_output(131);
            break;
        case 50:
            flowpoint_output(132);
            break;
        case 51:
            flowpoint_output(133);
            break;
        case 60:
            flowpoint_output(134);
            break;
        case 70:
            flowpoint_output(135);
            break;
        case 71:
            flowpoint_output(136);
            break;
        case 80:
            flowpoint_output(137);
            break;
        case 90:
            flowpoint_output(138);
            break;
        case 100:
            flowpoint_output(139);
            break;
        case 1:
            flowpoint_output(96);
            break;
        case 2:
            flowpoint_output(97);
            htnocert = 1;
            break;
        case 4:
            flowpoint_output(98);
            break;
        case 6:
            flowpoint_output(99);
            break;
        }
    }
    /* An alert that was received (4 in `where`, SSL_CB_READ): the same numbers, with trace characters 16 higher. */
    if (where & 4) {
        switch (ret & 0xff) {
        case 0:
            flowpoint_output(80);
            break;
        case 10:
            flowpoint_output(81);
            break;
        case 20:
            flowpoint_output(82);
            break;
        case 30:
            flowpoint_output(83);
            break;
        case 40:
            flowpoint_output(84);
            break;
        case 41:
            flowpoint_output(85);
            break;
        case 42:
            flowpoint_output(86);
            break;
        case 43:
            flowpoint_output(87);
            break;
        case 44:
            flowpoint_output(88);
            break;
        case 45:
            flowpoint_output(89);
            break;
        case 46:
            flowpoint_output(90);
            break;
        case 47:
            flowpoint_output(91);
            break;
        case 21:
            flowpoint_output(144);
            break;
        case 22:
            flowpoint_output(145);
            break;
        case 48:
            flowpoint_output(146);
            break;
        case 49:
            flowpoint_output(147);
            break;
        case 50:
            flowpoint_output(148);
            break;
        case 51:
            flowpoint_output(149);
            break;
        case 60:
            flowpoint_output(150);
            break;
        case 70:
            flowpoint_output(151);
            break;
        case 71:
            flowpoint_output(152);
            break;
        case 80:
            flowpoint_output(153);
            break;
        case 90:
            flowpoint_output(154);
            break;
        case 100:
            flowpoint_output(155);
            break;
        case 1:
            flowpoint_output(112);
            break;
        case 2:
            flowpoint_output(113);
            break;
        case 4:
            flowpoint_output(114);
            break;
        case 6:
            flowpoint_output(115);
            break;
        }
    }
    /* Clear the trace areas, after a pause at the most detailed setting. SSL 2 keeps its messages in one area; the
       newer versions keep received and sent ones apart. */
    if (ssl_version == 2) {
        if (alert_buf_len > 0) {
            if (debug == 3) {
                signal_output();
            }
            memset(alert_buf, 0, 50);
            alert_buf_len = 0;
        }
        return;
    }
    if (Read_dump_buf_len > 0 && (where & 4)) {
        if (debug == 3) {
            signal_output();
        }
        memset(Read_dump_buf, 0, 256);
        Read_dump_buf_len = 0;
        return;
    }
    if (Write_dump_buf_len > 0 && (where & 8)) {
        if (debug == 3) {
            signal_output();
        }
        memset(Write_dump_buf, 0, 256);
        Write_dump_buf_len = 0;
    }
}

/* A developers' trace: keeps a copy of the first 255 bytes moving through a secure connection, received bytes in one
   area and sent bytes in another. The SSL library calls it on every read and write. In: `type`, 130 for a read and 131
   for a write; `src`, `len`, the bytes; `ret`, the read or write's result. Out: `ret`, unchanged.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttps.c https_accum
int bio_dump_cb(void *unused1, int type, const char *src, int len, int unused5, int ret) {
    int n;

    /* A failed read or write: nothing to keep. */
    if (ret < 0) {
        return ret;
    }

    /* A read (130): add the bytes to the received area until it holds 255. */
    if (type == 130) {
        n = Read_dump_buf_len;
        if (n >= 255) {
            return ret;
        }
        if (n + len < 255) {
            memcpy(Read_dump_buf + n, src, len);
            Read_dump_buf_len = Read_dump_buf_len + len;
        } else {
            memcpy(Read_dump_buf + n, src, 255 - n);
            Read_dump_buf_len = 255;
        }
    /* A write (131): the same, for the sent area. */
    } else if (type == 131) {
        n = Write_dump_buf_len;
        if (n >= 255) {
            return ret;
        }
        if (n + len < 255) {
            memcpy(Write_dump_buf + n, src, len);
            Write_dump_buf_len = Write_dump_buf_len + len;
        } else {
            memcpy(Write_dump_buf + n, src, 255 - n);
            Write_dump_buf_len = 255;
        }
    }
    return ret;
}

void signal_output(void);

void flowpoint_output(int c);

/* certificates loaded from files (ca_num entries in x509_list), the one given from memory, and the user's key */
extern X509 **x509_list;

extern int ca_num;

extern X509 *user_cert_X509;

extern EVP_PKEY *user_pkey;

extern void (*free_func)(void *);

/* Shuts down the secure ("https") side of the web library and frees the certificates it loaded. (A certificate is a
   signed statement of who a server is; the library holds those of the authorities it trusts.) The lobby's web browser
   calls it when the game leaves the online lobby (HttpTaskCleanup, lb_z07.c); the start-up functions call it to undo
   a failed start. Out: 0.
   Name: from Monster Hunter's decomp.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttps.c sceHTTPSTerminate
int sceHTTPSTerminate(void) {
    int i;

    /* Free each trusted authority's certificate and the list. */
    if (x509_list != 0) {
        for (i = 0; i < ca_num; i++) {
            if (x509_list[i] != 0) {
                X509_free(x509_list[i]);
            }
        }
        free_func(x509_list);
        x509_list = 0;
    }
    /* Free the game's own certificate and private key (the secret half of its key pair, which proves the certificate
       is its own), if it has them. */
    if (user_cert_X509 != 0) {
        X509_free(user_cert_X509);
        user_cert_X509 = 0;
    }
    if (user_pkey != 0) {
        EVP_PKEY_free(user_pkey);
        user_pkey = 0;
    }
    /* Shut the SSL library down. */
    SSL_library_cleanup();
    return 0;
}
