// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttps_https_ssl_setup.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttps.c).
   HTTPS set-up and diagnostics: installing the allocator hooks and client method, converting certificate times and
   printing a certificate and its names.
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

extern int Read_dump_buf_len;

extern int Write_dump_buf_len;

extern SSL_METHOD *meth;

extern void *(*malloc_func)(unsigned int size);

extern void *(*realloc_func)(void *p, unsigned int size);

extern void (*free_func)(void *p);

void signal_output(void);

extern char D_0071A9A0[];

extern char D_0071A9C8[];

/* Starts the SSL library for secure connections. sceHTTPSInit and sceHTTPSInitCertFromMemory call it first, when the
   lobby's web browser starts. It gives the SSL library the memory functions to use, loads its error messages, and
   picks the protocol version. In: `mode`, 0 for "any version the server accepts", 1 for SSL 2, 2 for SSL 3, 3 for TLS
   1. Out: 0, or a negative number on failure or an unknown mode.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttps.c https_ssl_setup
#line 68

int https_init_common(int mode) {
    int ret;

    /* Step 1. The memory functions: the game's if it supplied them, otherwise the library's own. */
    malloc_func = sceHTTPLibMallocFunction ? sceHTTPLibMallocFunction : xmalloc;
    realloc_func = sceHTTPLibReallocFunction ? sceHTTPLibReallocFunction : xrealloc;
    free_func = sceHTTPLibFreeFunction ? sceHTTPLibFreeFunction : xfree;
    /* The RSA library (the maths library under the SSL code) takes the same three. */
    R_set_mem_functions((R_MallocFunc)malloc_func, (R_ReallocFunc)realloc_func, free_func);
    /* Step 2. Start the SSL library. */
    SSL_load_error_strings();
    ret = SSL_library_init();
    if (ret < 0) {
        scePrintf(D_0071A9A0 /* "SSL_library_init() failed. err = 0x%x\n" */, ERR_get_error());
        return ret;
    }
    /* Step 3. Pick the protocol version (which edition of the secure-connection rules to speak). */
    switch (mode) {
    case 0:
        meth = SSLv23_client_method();
        break;
    case 1:
        meth = SSLv2_client_method();
        break;
    case 2:
        meth = SSLv3_client_method();
        break;
    case 3:
        meth = TLSv1_client_method();
        break;
    default:
        scePrintf(D_0071A9C8 /* "invalid SSL version\n" */);
        ret = -1;
        goto done;
    }
    ret = 0;
done:
    return ret;
}

void print_cert_info(X509 *x);

extern char D_0071B008[];

extern char D_0071B028[];

/* Writes a certificate's date out in full, as fourteen digits: year, month, day, hour, minute, second. Certificates
   store dates with a two-digit year or with four. A two-digit year of 50 or more is read as 19xx, and under 50 as
   20xx. In: `out`, where to write; `type`, 23 for the two-digit form; `data`, `len`, the stored date. Out: 0, or -1
   when the stored date has the wrong length.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttps.c https_asn1_time_to_str
int create_cert_time(char *out, int type, const char *data, long len) {
    /* Type 23 (UTCTime): 13 characters, YYMMDDHHMMSS and a closing "Z". The other form (GeneralizedTime): 15,
       YYYYMMDDHHMMSS and "Z". */
    if (type == 23) {
        if (len != 13) {
            scePrintf(D_0071B008 /* "invalid UTC time len. len = %d\n" */, (int)len);
            return -1;
        }
        if ((unsigned char)data[0] >= '5') {
            out[0] = '1';
            out[1] = '9';
        } else {
            out[0] = '2';
            out[1] = '0';
        }
        strncpy(out + 2, data, 12);
    } else {
        if (len != 15) {
            scePrintf(D_0071B028 /* "invalid GEN time len. len = %d\n" */, (int)len);
            return -1;
        }
        strncpy(out, data, 14);
    }
    out[14] = 0;
    return 0;
}

/* The PS2 real-time clock (libcdvd), BCD fields. */
typedef struct {
    unsigned char stat, second, minute, hour, pad, day, month, year;
} sceCdCLOCK;
int sceCdReadClock(sceCdCLOCK *rtc);
void sceScfGetGMTfromRTC(sceCdCLOCK *rtc);
int bcd_to_int(unsigned char *p);
extern X509 **x509_list;
extern int ca_num;
extern char D_0071B048[];
extern char D_0071B078[];
extern char D_0071B080[];
extern char D_0071B088[];

/* Checks that the certificates a server presented are in date, against the console's clock. A player whose console
   clock is badly wrong can fail here.
   In: `certs`, `ncert`, the certificates (a certificate is a server's signed proof of who it is, with the dates it is
   good for); `flags`, which checks to make, one switch each (0x10: not before its start date; 0x08: not after its end
   date; 0x20: use the library's own copy of a certificate when it holds one of the same name); `err`, where to put
   the error number. Out: 0 when all are in date; 10 when one is not (`err` -2005 for not
   yet valid, -2004 for expired); -1 when the clock or a date could not be read (`err` -2003).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttps.c https_check_expiration, with the PS2 clock in place of time()
int verify_cert_expiration(X509 **certs, int ncert, int flags, int *err) {
    sceCdCLOCK clock;
    char now[16];
    char date[16];
    int type;
    char *data;
    long len;
    ASN1_UTCTIME *at;
    X509_NAME *name;
    int i;
    int j = 0;
    int local = 0;
    int ret;

    /* Step 1. Neither date check is asked for: accept. */
    if (!(flags & 0x18)) {

        return 0;

    }
    /* Step 2. Read the console's clock and turn it to world time (GMT). */
    if (sceCdReadClock(&clock) == 0) {
        ret = -1;
        *err = -2003;
        goto out;
    }
    if (clock.stat != 0) {
        ret = -1;
        *err = -2003;
        goto out;
    }
    sceScfGetGMTfromRTC(&clock);
    /* Step 3. Write the time as fourteen digits, the same form as the certificates' dates, so the two can be compared
       as text. The century is always written as "20" (right until the year 2100). */
    now[0] = '2';
    now[1] = '0';
    now[2] = '0' + (bcd_to_int(&clock.year) + 2000) % 100 / 10;
    now[3] = '0' + (bcd_to_int(&clock.year) + 2000) % 100 % 10;
    now[4] = '0' + bcd_to_int(&clock.month) / 10;
    now[5] = '0' + bcd_to_int(&clock.month) % 10;
    now[6] = '0' + bcd_to_int(&clock.day) / 10;
    now[7] = '0' + bcd_to_int(&clock.day) % 10;
    now[8] = '0' + bcd_to_int(&clock.hour) / 10;
    now[9] = '0' + bcd_to_int(&clock.hour) % 10;
    now[10] = '0' + bcd_to_int(&clock.minute) / 10;
    now[11] = '0' + bcd_to_int(&clock.minute) % 10;
    now[12] = '0' + bcd_to_int(&clock.second) / 10;
    now[13] = '0' + bcd_to_int(&clock.second) % 10;
    now[14] = 0;
    /* An empty loop: left where developers' output was taken out; it does nothing. */
    for (i = 0; i < 14; i++) {
    }

    /* Step 4. For each certificate: see whether the library holds its own copy. */
    for (i = 0; i < ncert; i++) {
        if (flags & 0x20) {
            j = 0;
            name = SSLCERT_get_subject_name(certs[i]);
            for (j = 0; j < ca_num; j++) {
                if (X509_NAME_cmp(X509_get_subject_name(x509_list[j]), name) == 0) {
                    break;
                }
            }
            /* Note: `local` is never set back to 0, so once one certificate matched, every later one is checked
               against the library's copy at `j` (an original quirk). */
            if (j != ca_num) {
                local = 1;
            }
        }
        /* The start date, from the library's copy or the server's. Now must not be earlier. */
        if (flags & 0x10) {
            if (local > 0) {
                at = X509_get_notBefore(x509_list[j]);
                if (create_cert_time(date, at->type, (char *)at->data, at->length) < 0) {
                    ret = -1;
                    *err = -2003;
                    goto out;
                }
            } else {
                if (SSLCERT_get_notBefore(certs[i], &type, &data, &len) == 1) {
                    if (create_cert_time(date, type, data, len) < 0) {
                        ret = -1;
                        *err = -2003;
                        goto out;
                    }
                } else {
                    ret = -1;
                    *err = -2003;
                    goto out;
                }
            }
            scePrintf(D_0071B048 /* "current time: %s, %s cert's not_before: %s\n" */, now, local > 0 ? D_0071B078 /* "local" */ : D_0071B080 /* "recved" */, date);
            if (memcmp(now, date, strlen(now)) < 0) {
                ret = 10;
                *err = -2005;
                goto out;
            }
        }
        /* The end date, in the same way. Now must not be later. */
        if (flags & 0x08) {
            if (local > 0) {
                at = X509_get_notAfter(x509_list[j]);
                if (create_cert_time(date, at->type, (char *)at->data, at->length) < 0) {
                    ret = -1;
                    *err = -2003;
                    goto out;
                }
            } else {
                if (SSLCERT_get_notAfter(certs[i], &type, &data, &len) == 1) {
                    if (create_cert_time(date, type, data, len) < 0) {
                        ret = -1;
                        *err = -2003;
                        goto out;
                    }
                } else {
                    ret = -1;
                    *err = -2003;
                    goto out;
                }
            }
            scePrintf(D_0071B088 /* "current time: %s, %s cert's not_after : %s\n" */, now, local > 0 ? D_0071B078 /* "local" */ : D_0071B080 /* "recved" */, date);
            if (memcmp(now, date, strlen(now)) > 0) {
                ret = 10;
                *err = -2004;
                goto out;
            }
        }
    }
    return 0;
out:
    return ret;
}

/* Does nothing useful: two empty loops left where developers' output was taken out. Its name (Sony's) says it sends
   output; only the empty loops are left, so callers use it as a short pause.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttps.c https_busy_wait
void signal_output(void) {
    int i;

    int n;

    n = Write_dump_buf_len;
    if (n > 0) {
        for (i = 0; i < n; i++)
            ;
    }
    if (Read_dump_buf_len > 0) {
        for (i = 0; i < Read_dump_buf_len; i++)
            ;
    }
}

void print_name_info(X509_NAME *name);

extern char D_0071B1B8[];

extern char D_0071B1D8[];

extern char D_0071B1F0[];

extern char D_0071B1F8[];

extern char D_0071B210[];

extern char D_0071B230[];

extern char D_0071B250[];

extern char D_0071B270[];

extern char D_0071B290[];

/* Prints a certificate's details for developers: version, the dates it is valid between, key size (the length of its
   secret-number key, in bits), serial number (the issuer's number for it), who issued it and to whom. A player never
   sees it. In: `x`, the certificate.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttps.c https_dump_cert
void print_cert_info(X509 *x) {
    char buf[64];
    X509_NAME *name;

    scePrintf(D_0071B1B8 /* "      Certificate version: %d\n" */, (int)X509_get_version(x) + 1);
    scePrintf(D_0071B1D8 /* "      Valid from:%s - " */, X509_get_notBefore_str(x));
    if (X509_get_notBefore_buf(x, buf, 64)) {
        scePrintf(D_0071B1F0 /* "%s\n" */, buf);
    }
    scePrintf(D_0071B1F8 /* "      Valid to  :%s - " */, X509_get_notAfter_str(x));
    if (X509_get_notAfter_buf(x, buf, 64)) {
        scePrintf(D_0071B1F0 /* "%s\n" */, buf);
    }
    scePrintf(D_0071B210 /* "      Public key is %d bits\n" */, X509_get_pubkey_bits(x));
    X509_get_serialNumber_buf(x, buf, 64);
    scePrintf(D_0071B230 /* "      The Serial Number is:%s\n" */, buf);
    name = X509_get_issuer_name(x);
    scePrintf(D_0071B250 /* "      The issuer name is\n" */);
    print_name_info(name);
    name = X509_get_subject_name(x);
    scePrintf(D_0071B270 /* "      The subject name is\n" */);
    print_name_info(name);
    scePrintf(D_0071B290 /* "      Extension Count: %d\n" */, X509_get_ext_count(x));
}

extern char D_0071B2B0[];

extern char D_0071B2C0[];

extern char D_0071B2C8[];

extern char D_0071B2D0[];

/* Prints the name in a certificate (its owner's or its issuer's) for developers: first on one line, then part by part
   (country, organisation and so on; each part's kind is printed as its standard code number, its "oid"). In: `name`.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttps.c https_dump_name
void print_name_info(X509_NAME *name) {
    char buf[512];
    char oid[128];
    int n;
    int i;
    X509_NAME_ENTRY *e;
    const char *v;

    X509_NAME_oneline(name, buf, 512);
    scePrintf(D_0071B2B0 /* "      %s\n" */, buf);
    n = X509_NAME_get_entry_count(name);
    for (i = 0; i < n; i++) {
        e = X509_NAME_get_entry(name, i);
        scePrintf(D_0071B2C0 /* "\t" */);
        oid[0] = 0;
        X509_NAME_ENTRY_get_oid_buf(e, oid, 128);
        v = X509_NAME_ENTRY_get_data_ptr(e);
        scePrintf(D_0071B2C8 /* "%s:%s\n" */, oid, v ? v : D_0071B2D0 /* "" */);
    }
}
