// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ssl > s2_pkt.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s2_pkt.c).
   The SSL 2 record layer: reading and decrypting records, building and sending them, and the protocol's error
   message.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* ssl/s2_pkt.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 *
 * This package is an SSL implementation written
 * by Eric Young (eay@cryptsoft.com).
 * The implementation was written so as to conform with Netscapes SSL.
 *
 * This library is free for commercial and non-commercial use as long as
 * the following conditions are aheared to.  The following conditions
 * apply to all code found in this distribution, be it the RC4, RSA,
 * lhash, DES, etc., code; not just the SSL code.  The SSL documentation
 * included with this distribution is covered by the same copyright terms
 * except that the holder is Tim Hudson (tjh@cryptsoft.com).
 *
 * Copyright remains Eric Young's, and as such any Copyright notices in
 * the code are not to be removed.
 * If this package is used in a product, Eric Young should be given attribution
 * as the author of the parts of the library used.
 * This can be in the form of a textual message at program startup or
 * in documentation (online or textual) provided with the package.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *    "This product includes cryptographic software written by
 *     Eric Young (eay@cryptsoft.com)"
 *    The word 'cryptographic' can be left out if the rouines from the library
 *    being used are not cryptographic related :-).
 * 4. If you include any Windows specific code (or a derivative thereof) from
 *    the apps directory (application code) you must include an acknowledgement:
 *    "This product includes software written by Tim Hudson (tjh@cryptsoft.com)"
 *
 * THIS SOFTWARE IS PROVIDED BY ERIC YOUNG ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 * The licence and distribution terms for any publically available version or
 * derivative of this code cannot be changed.  i.e. this code cannot simply be
 * copied and put under another distribution licence
 * [including the GNU Public Licence.]
 */
#include <stdio.h>
#include <errno.h>
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#ifndef NOPROTO

int read_n(SSL *s, unsigned int n, unsigned int max, unsigned int extend);

int do_ssl_write(SSL *s, char *buf, unsigned int len);

int write_pending(SSL *s, char *buf, unsigned int len);

#else

int read_n();

int do_ssl_write();

int write_pending();

#endif

/* SSL 2: looks at waiting data without taking it. Out: the bytes copied.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); the library reaches it through a
   table of functions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/s2_pkt.c ssl2_peek
int ssl2_peek(s, buf, len)
SSL *s;
char *buf;
int len;
{
    int ret;

    /* Read as usual, then step back so the same bytes are handed out again next time. */
    ret = ssl2_read(s, buf, len);
    if (ret > 0) {
        s->s2->ract_data_length += ret;
        s->s2->ract_data -= ret;
    }
    return (ret);
}

/* SSL 2: reads application data. It finishes the opening exchange when that is still under way, hands out bytes left
   from the last record, or reads the next record: its 2 or 3 byte head, then the body, unscrambles it and checks its
   fingerprint. Out: the bytes read; 0 or less when nothing came or on an error.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by client_certificate,
   get_server_finished, get_server_hello and others; the library reaches it through a table of functions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/s2_pkt.c ssl2_read
#line 103

int ssl2_read(s, buf, len)
SSL *s;
char *buf;
int len;
{
    int n;
    unsigned char mac[MAX_MAC_SIZE];
    unsigned char *p;
    int i;
    unsigned int mac_size = 0;
    void (*cb)() = NULL;
    void *cbarg = NULL;

    /* Make the read area the first time. */
    if ((s->s2->rbuf == NULL) && !ssl2_setup_buffers(s)) {
        return (-1);
    }

    /* The opening exchange is not finished: run it first (unless it is what called us). */
    if (SSL_state(s) & SSL_ST_INIT) {
        if (!s->in_handshake) {
            if (s->handshake_func == NULL) {
#line 74 /* the line number is part of the binary */
                SSLerr(125, 1101); /* error note: ssl2_read, "ssl mode not set" */
                return (-1);
            }
            n = s->handshake_func(s);
            if (n < 0) {
                return (n);
            }
            if (n == 0) {
                SSLerr(125, 229); /* error note: ssl2_read, "ssl handshake failure" */
                return (-1);
            }
        }
    }
    /* Asked for nothing: done. */
    clear_sys_error();
    s->rwstate = SSL_NOTHING;
    if (len <= 0) {
        return (len);
    }
    /* Bytes are left from the last record: hand out up to `len` of them; once none are left, the next call
       reads a new record's head. */
    if (s->s2->ract_data_length != 0) /* read from buffer */
    {
        if (len > s->s2->ract_data_length) {
            n = s->s2->ract_data_length;
        } else {
            n = len;
        }
        memcpy(buf, s->s2->ract_data, (unsigned int)n);
        s->s2->ract_data_length -= n;
        s->s2->ract_data += n;
        if (s->s2->ract_data_length == 0) {
            s->rstate = SSL_ST_READ_HEADER;
        }
        return (n);
    }
    /* Read a record's head. The very first record is read 5 bytes at a time and must be an SSL 2 greeting (top bit
       set and a hello type); later records read their 2-byte head. */
    if (s->rstate == SSL_ST_READ_HEADER) {
        if (s->first_packet) {
            if ((s->s2->rbuf == NULL) && !ssl2_alloc_read_buf(s, s->rbuf_size)) {
                return (-1);
            }
            n = read_n(s, 5, s->rbuf_size, 0);
            if (n <= 0) {
                return (n); /* error or non-blocking */
            }
            s->first_packet = 0;
            p = s->packet;
            if (!((p[0] & 0x80) && ((p[2] == SSL2_MT_CLIENT_HELLO) || (p[2] == SSL2_MT_SERVER_HELLO)))) {
                SSLerr(125, 175); /* error note: ssl2_read, "non sslv2 initial packet" */
                return (-1);
            }
        } else {
            n = read_n(s, 2, s->rbuf_size, 0);
            if (n <= 0) {
                return (n); /* error or non-blocking */
            }
        }
        /* The head is in; read the body next. */

        s->rstate = SSL_ST_READ_BODY;

        p = s->packet;
        /* Take the length from the head. With the top bit set the head is 2 bytes and the length 15 bits; else
           it is 3 bytes, the length is 14 bits and the next bit marks an "escape" record. */
        /*s->s2->padding=0;*/
        s->s2->escape = 0;
        s->s2->rlength = (((unsigned int)p[0]) << 8) | ((unsigned int)p[1]);
        if ((p[0] & TWO_BYTE_BIT))      /* Two byte header? */
        {
            s->s2->three_byte_header = 0;
            s->s2->rlength &= TWO_BYTE_MASK;
        } else {
            s->s2->three_byte_header = 1;
            s->s2->rlength &= THREE_BYTE_MASK;
            /* security >s2->escape */
            s->s2->escape = ((p[0] & SEC_ESC_BIT)) ? 1 : 0;
        }
    }
    /* Read the body: grow the read area if the whole record does not fit, then read until all of it is in. */
    if (s->rstate == SSL_ST_READ_BODY) {
        n = s->s2->rlength + 2 + s->s2->three_byte_header;
        if (s->rbuf_size < n) {
            if (!ssl2_alloc_read_buf(s, n)) {
                return (-1);
            }
        }
        if (n > (int)s->packet_length) {
            n -= s->packet_length;
            i = read_n(s, (unsigned int)n, (unsigned int)n, 1);
            if (i <= 0) {
                return (i); /* ERROR */
            }
        }
        /* A 3-byte head's third byte is the count of filling bytes at the end. */
        p = &(s->packet[2]);
        s->rstate = SSL_ST_READ_HEADER;
        if (s->s2->three_byte_header) {
            s->s2->padding = *(p++);
        } else {
            s->s2->padding = 0;
        }
        /* Before scrambling starts the body is all data. After, it is: fingerprint (MAC, a checksum made with a
           secret key), data, filling. */
        if (s->s2->clear_text) {
            s->s2->mac_data = p;
            s->s2->ract_data = p;
            s->s2->pad_data = NULL;
        } else {
            mac_size = s->read_hash_size;
            s->s2->mac_data = p;
            s->s2->ract_data = &p[mac_size];
            s->s2->pad_data = &p[mac_size + s->s2->rlength - s->s2->padding];
        }
        s->s2->ract_data_length = s->s2->rlength;
        /* Scrambled: unscramble the body, work out its fingerprint and compare. A wrong fingerprint, or a length
         * that is not a whole number of cipher blocks, is an error ("bad mac decode"). The length test keeps a
         * too-short record out. */
        if ((!s->s2->clear_text) && (s->s2->rlength >= mac_size)) {
            ssl2_enc(s, 0);
            s->s2->ract_data_length -= mac_size;
            ssl2_mac(s, mac, 0);
            s->s2->ract_data_length -= s->s2->padding;
            if ((memcmp(mac, s->s2->mac_data, (unsigned int)mac_size) != 0) ||
                (s->s2->rlength % EVP_CIPHER_CTX_block_size(s->enc_read_ctx) != 0)) {
                SSLerr(125, 113); /* error note: ssl2_read, "bad mac decode" */
                return (-1);
            }
        }
        INC32(s->s2->read_sequence); /* expect next number */
        /* The record's data is now ready to hand out. */

        /* An empty record gives 0.
         * Else hand out its data by calling this function again (it now takes the "bytes left" path),
         * and tell the program's data watcher (4: data arrived) when not in the opening exchange.
         * (Original note: returning 0 for an empty record keeps programs that wait on the channel working.) */
        if (s->s2->ract_data_length == 0) {
            return (0);
        }
        n = ssl2_read(s, buf, len);
        if (!s->in_handshake) {
            if (s->app_data_cb != NULL) {
                cb = s->app_data_cb;
                cbarg = s->app_data_cb_arg;
            } else if (s->ctx->ctx_app_data_cb != NULL) {
                cb = s->ctx->ctx_app_data_cb;
                cbarg = s->ctx->ctx_app_data_cb_arg;
            }
            if (cb != NULL) {
                cb(s, 4, cbarg);
            }
        }
        return (n);
    } else { /* neither reading a head nor a body */
        SSLerr(125, 126); /* error note: ssl2_read, "bad state" */
        return (-1);
    }
}

/* SSL 2: makes sure at least `n` bytes of the record being read are in the read area, reading more from the channel
   as needed. Out: `n`; the channel's answer when they are not all in yet.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ssl2_read.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
#line 234 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s2_pkt.c read_n
#line 235

int read_n(s, n, max, extend)
SSL *s;
unsigned int n;
unsigned int max;
unsigned int extend;
{
    int i, off, newb;

    /* Enough bytes already wait in the read area from an earlier read: take `n` of them (added to the record
     * when `extend` is set, else as a new record). */
    if (s->s2->rbuf_left >= (int)n) {
        if (extend) {
            s->packet_length += n;
        } else {
            s->packet = &(s->s2->rbuf[s->s2->rbuf_offs]);
            s->packet_length = n;
        }
        s->s2->rbuf_left -= n;
        s->s2->rbuf_offs += n;
        return (n);
    }

    /* Read at most `max` bytes: only `n` unless reading ahead is on, */
    if (!s->read_ahead) {
        max = n;
    }
    /* and never more than the read area holds (SSL-C: its set size, not the protocol's fixed limit). */

    if (max > (unsigned int)s->rbuf_size) {
        max = s->rbuf_size;
    }

    /* Not enough yet: first move what is left (and, with `extend`, the record so far) to the start of the read
     * area. */
    off = 0;
    if ((s->s2->rbuf_left != 0) || ((s->packet_length != 0) && extend)) {
        newb = s->s2->rbuf_left;
        if (extend) {
            off = s->packet_length;
            if (s->packet != s->s2->rbuf) {
                memcpy(s->s2->rbuf, s->packet, (unsigned int)newb + off);
            }
        } else if (s->s2->rbuf_offs != 0) {
            memcpy(s->s2->rbuf, &(s->s2->rbuf[s->s2->rbuf_offs]), (unsigned int)newb);
            s->s2->rbuf_offs = 0;
        }
        s->s2->rbuf_left = 0;
    } else {
        newb = 0;
    }

    /* Read from the channel (`rbio`) until `n` bytes are in. `off` is where new bytes go, `newb` counts them.
     * A part read returns the channel's answer and keeps the bytes for next time.
     */
    s->packet = s->s2->rbuf;
    while (newb < (int)n) {
        clear_sys_error();
        if (s->rbio != NULL) {
            s->rwstate = SSL_READING;
            i = BIO_read(s->rbio, (char *)&(s->s2->rbuf[off + newb]), max - newb);
        } else {
            SSLerr(SSL_F_READ_N, 211); /* error note: read_n, "read bio not set" */
            i = -1;
        }
#ifdef PKT_DEBUG
        if (s->debug & 0x01) {
            sleep(1);
        }
#endif
        if (i <= 0) {
            s->s2->rbuf_left += newb;
            return (i);
        }
        newb += i;
    }

    /* Note any bytes read beyond `n` as waiting for the next call, and the record's new length. */
    if (newb > (int)n) {
        s->s2->rbuf_offs = n + off;
        s->s2->rbuf_left = newb - n;
    } else {
        s->s2->rbuf_offs = 0;
        s->s2->rbuf_left = 0;
    }
    if (extend) {
        s->packet_length += n;
    } else {
        s->packet_length = n;
    }
    s->rwstate = SSL_NOTHING;
    return (n);
}

/* SSL 2: goes on sending a record that could not all go last time. The caller must pass the same data again. Out:
   the count first promised when all of it went; the channel's answer when not.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by do_ssl_write.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
#line 410 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s2_pkt.c write_pending
#line 411

int write_pending(s, buf, len)
SSL *s;
char *buf;
unsigned int len;
{
    int i;

    /* Only called while part of a record is still waiting to go (wpend_len is not 0). */

    /* The caller must hand back the same data as last time (or more);
     * anything else is a "bad write retry". */
    if ((s->s2->wpend_tot > (int)len) || (s->s2->wpend_buf != buf)) {
        SSLerr(SSL_F_WRITE_PENDING, SSL_R_BAD_WRITE_RETRY); /* error note: write_pending, "bad write retry" */
        return (-1);
    }
    /* Write what is left to the channel (`wbio`) until all of it has gone or the channel takes no more. */
    for (;;) {
        clear_sys_error();
        if (s->wbio != NULL) {
            s->rwstate = SSL_WRITING;
            i = BIO_write(s->wbio, (char *)&(s->s2->write_ptr[s->s2->wpend_off]), (unsigned int)s->s2->wpend_len);
        } else {
            SSLerr(SSL_F_WRITE_PENDING, SSL_R_WRITE_BIO_NOT_SET); /* error note: write_pending, "write bio not set" */
            i = -1;
        }
#ifdef PKT_DEBUG
        if (s->debug & 0x01) {
            sleep(1);
        }
#endif
        if (i == s->s2->wpend_len) {
            s->s2->wpend_len = 0;
            s->rwstate = SSL_NOTHING;
            return (s->s2->wpend_ret);
        } else if (i <= 0) {
            return (i);
        }
        s->s2->wpend_off += i;
        s->s2->wpend_len -= i;
    }
}

/* SSL 2: sends one record: cuts the data to what one record may hold, picks the 2 or 3 byte head, adds filling for
   block ciphers, works out the fingerprint, scrambles and writes. Out: the bytes of the caller's data taken, or the
   channel's answer.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ssl2_write.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/s2_pkt.c do_ssl_write
int do_ssl_write(s, buf, len)
SSL *s;
char *buf;
unsigned int len;
{
    unsigned int j, k, olen, p, mac_size, bs;
    unsigned int hlen;
    register unsigned char *pp;

    olen = len;

    /* A record from last time has not all gone yet: finish sending it first (the other side is waiting for it).
     */
    if (s->s2->wpend_len != 0) {
        return (write_pending(s, buf, len));
    }

    /* Fingerprint size: 0 before scrambling starts. */
    if (s->s2->clear_text) {
        mac_size = 0;
    } else {
        mac_size = s->write_hash_size;
    }

    /* Choose how much data this record carries (`len`), the filling bytes (`p`) and the head size. The limits
     * come from the write area's size (RCOM's change; standard SSL 2 uses fixed limits). Unscrambled: up to the
     * area less a 2-byte head. Scrambled and too big: cut to whole cipher blocks with a 2-byte head. Ciphers
     * without blocks: no filling. Else fill to a whole block, which needs the 3-byte head. */
    if (s->s2->clear_text) {
        if (len > s->wbuf_size - 2) {
            len = s->wbuf_size - 2;
        }
        p = 0;
        s->s2->three_byte_header = 0;
        /* len=len; */
    } else {
        bs = EVP_CIPHER_CTX_block_size(s->enc_read_ctx);
        j = len + mac_size;
        if ((j > s->wbuf_size - 3) && (!s->s2->escape)) {
            if (j > s->wbuf_size - 2) {
                j = s->wbuf_size - 2;
            }
            /* `k`: the most bytes in whole blocks; the data is that less the fingerprint. */
            k = j - (j % bs);
            len = k - mac_size;
            s->s2->three_byte_header = 0;
            p = 0;
        } else if ((bs <= 1) && (!s->s2->escape)) {
            /* len=len; */
            s->s2->three_byte_header = 0;
            p = 0;
        } else /* 3 byte header */
        {
            /*len=len; */
            p = (j % bs);
            p = (p == 0) ? 0 : (bs - p);
            if (s->s2->escape) {
                s->s2->three_byte_header = 1;
            } else {
                s->s2->three_byte_header = (p != 0);
            }
        }
    }
    /* The data start right after the head actually used (RCOM's change). */
    hlen = 2;
    if (s->s2->three_byte_header == 1) {
        hlen = 3;
    }

    s->s2->wlength = len;
    s->s2->padding = p;
    s->s2->mac_data = &(s->s2->wbuf[hlen]);
    s->s2->wact_data = &(s->s2->wbuf[hlen + mac_size]);
    /* Copy the data in after the room for the fingerprint. */
    memcpy(s->s2->wact_data, buf, len);
#ifdef PURIFY
    if (p) {
        memset(&(s->s2->wact_data[len]), 0, p);
    }
#endif

    /* Scrambled: work out the fingerprint, then scramble fingerprint, data and filling together. */
    if (!s->s2->clear_text) {
        s->s2->wact_data_length = len + p;
        ssl2_mac(s, s->s2->mac_data, 1);
        s->s2->wlength += p + mac_size;
        ssl2_enc(s, 1);
    }

    /* Write the head in front: the length, with the 2-byte form's top bit or the 3-byte form's escape bit and
       filling count. */
    s->s2->wpend_len = s->s2->wlength;
    if (s->s2->three_byte_header) /* 3 byte header */
    {
        pp = s->s2->mac_data;
        pp -= 3;
        pp[0] = (s->s2->wlength >> 8) & (THREE_BYTE_MASK >> 8);
        if (s->s2->escape) {
            pp[0] |= SEC_ESC_BIT;
        }
        pp[1] = s->s2->wlength & 0xff;
        pp[2] = s->s2->padding;
        s->s2->wpend_len += 3;
    } else {
        pp = s->s2->mac_data;
        pp -= 2;
        pp[0] = ((s->s2->wlength >> 8) & (TWO_BYTE_MASK >> 8)) | TWO_BYTE_BIT;
        pp[1] = s->s2->wlength & 0xff;
        s->s2->wpend_len += 2;
    }
    s->s2->write_ptr = pp;

    INC32(s->s2->write_sequence); /* expect next number */

    /* Remember what is being sent (so a part send can be finished later) and send it. */
    s->s2->wpend_tot = olen;
    s->s2->wpend_buf = (char *)buf;

    s->s2->wpend_ret = len;

    s->s2->wpend_off = 0;
    return (write_pending(s, buf, olen));
}

/* SSL 2: notes an error to tell the other side about and tries to send it at once.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by client_certificate,
   client_hello, client_master_key and others.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
#line 589 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s2_pkt.c ssl2_return_error
#line 666

void ssl2_return_error(s, err) SSL *s;
int err;
{
    /* Only when no error is waiting already: note the 3 bytes to send and the error number, and send them. */
    if (!s->error) {
        s->error = 3;
        s->error_code = err;

        ssl2_write_error(s);
    }
}

/* SSL 2: sends the 3-byte error message that is waiting; whatever cannot go yet stays for the next try.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ssl2_write.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/s2_pkt.c ssl2_write_error
void ssl2_write_error(s) SSL *s;
{
    char buf[3];
    int i, error;
    void (*cb)() = NULL;
    char *arg = NULL;

    /* The message: type "error" and the 2-byte error number. */
    buf[0] = SSL2_MT_ERROR;
    buf[1] = (s->error_code >> 8) & 0xff;
    buf[2] = (s->error_code) & 0xff;

/*  state=s->rwstate;*/
    /* Send the part not yet sent (`s->error` counts the bytes still to go). */
    error = s->error;
    s->error = 0;
    i = ssl2_write(s, &(buf[3 - error]), error);
/*  if (i == error) s->rwstate=state; */

    /* Failed: keep it all for next time. Else keep what is left, push the channel when debugging, and tell the
       alert watcher an alert was written. */
    if (i < 0) {
        s->error = error;
    } else if (i != s->error) {
        s->error = error - i;
        if (s->debug) {
            s->rwstate = SSL_WRITING;
            BIO_flush(s->wbio);
            s->rwstate = SSL_NOTHING;
        }
        if (s->alert_info_cb != NULL) {
            cb = s->alert_info_cb;
            arg = s->alert_info_cb_arg;
        } else if (s->ctx->ctx_alert_info_cb != NULL) {
            cb = s->ctx->ctx_alert_info_cb;
            arg = s->ctx->ctx_alert_info_cb_arg;
        }
        if (cb != NULL) {
            cb(s, SSL_CB_ALERT | SSL_CB_WRITE, s->error_code, arg);
        }
    }
    /* else
        s->error=0; */
}
