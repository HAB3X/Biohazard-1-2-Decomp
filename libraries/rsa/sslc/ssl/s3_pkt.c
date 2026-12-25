// cc: ee-gcc2.9-991111+as210 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ssl > s3_pkt.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_pkt.c).
   The SSL 3 and TLS record layer: reading, checking and decrypting records, building and sending them, applying a
   change of cipher, and sending alerts.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* ssl/s3_pkt.c */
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
#include "nethttp/sslc-2.1.0/crypto/evp/evp.h"
#include "ssl/crypto/buffer/buffer.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#ifndef NOPROTO

int ssl3_write_pending(SSL *s, int type, char *buf, unsigned int len);

int do_change_cipher_spec(SSL *ssl);

#else

int ssl3_write_pending();

int do_change_cipher_spec();

#endif

// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c ssl3_read_n
#line 99

/* SSL 3: makes sure at least `n` bytes of the record being read are in the read area, reading more from the channel
   as needed (up to `max` when reading ahead is on). Out: `n`; the channel's answer when they are not all in yet.
   @bug: both branches of the final test add n to packet_length, where a read that does not extend should set it;
   harmless while the caller clears it.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ssl3_get_record.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c ssl3_read_n
int ssl3_read_n(s, n, max, extend)
SSL *s;
int n;
int max;
int extend;
{
    int i, off, newb;

    /* Step 1: enough already in the read area from an earlier read: take `n` bytes of it. */
    if (s->s3->rbuf.left >= (int)n) {
        if (extend) {
            s->packet_length += n;
        } else {
            s->packet = &(s->s3->rbuf.buf[s->s3->rbuf.offset]);
            s->packet_length = n;
        }
        s->s3->rbuf.left -= n;
        s->s3->rbuf.offset += n;
        return (n);
    }

    /* Step 2: read more. Without reading ahead, ask only for what is needed; never more than the area holds. */
    if (!s->read_ahead) {
        max = n;
    }
    /* RCOM: clamp on the size actually allocated (ssl3_alloc_read_buf) */
    if (max > s->s3->rbuf.alloc_size) {
        max = s->s3->rbuf.alloc_size;
    }

    /* Step 3: move what is left (or the record so far, when extending it) to the front of the area. */
    off = 0;
    if ((s->s3->rbuf.left != 0) || ((s->packet_length != 0) && extend)) {
        newb = s->s3->rbuf.left;
        if (extend) {
            /* Copy bytes back to the front of the buffer
             * Take the bytes already pointed to by 'packet'
             * and take the extra ones on the end. */
            off = s->packet_length;
            if (s->packet != s->s3->rbuf.buf) {
                memcpy(s->s3->rbuf.buf, s->packet, newb + off);
            }
        } else if (s->s3->rbuf.offset != 0) { /* so the data is not at the start of the buffer */
            memcpy(s->s3->rbuf.buf, &(s->s3->rbuf.buf[s->s3->rbuf.offset]), newb);
            s->s3->rbuf.offset = 0;
        }

        s->s3->rbuf.left = 0;
    } else {
        newb = 0;
    }

    /* Step 4: read from the channel until `n` bytes are in; stop and give the channel's answer if it has no more. */
    s->packet = s->s3->rbuf.buf;

    while (newb < n) {
        clear_sys_error();
        if (s->rbio != NULL) {
            s->rwstate = SSL_READING;
            i = BIO_read(s->rbio, (char *)&(s->s3->rbuf.buf[off + newb]), max - newb);
        } else {
#line 149 /* the line number is part of the binary */
            SSLerr(150, 211); /* error note: ssl3_read_n, "read bio not set" */
            i = -1;
        }

        if (i <= 0) {
            s->s3->rbuf.left += newb;
            return (i);
        }
        newb += i;
    }

    /* Step 5: note how much extra was read beyond `n`, for next time. */
    if (newb > n) {
        s->s3->rbuf.offset = n + off;
        s->s3->rbuf.left = newb - n;
    } else {
        s->s3->rbuf.offset = 0;
        s->s3->rbuf.left = 0;
    }

    if (extend) {
        s->packet_length += n;
    } else {
        s->packet_length += n;
    }
    s->rwstate = SSL_NOTHING;
    return (n);
}

/* SSL 3: reads one record off the line: the 5-byte head (kind, version, length), then the body; unscrambles it,
   checks its fingerprint and strips it. Out: 1 with the record ready; 0 or less while more data is needed or on an
   error (an alert is sent).
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ssl3_read_bytes.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c ssl3_get_record
#line 190

int ssl3_get_record(s)
SSL *s;
{
    int ssl_major, ssl_minor, al;
    int n, i, ret = -1;
    SSL3_BUFFER *rb;
    SSL3_RECORD *rr;
    SSL_SESSION *sess;
    unsigned char *p;
    unsigned char md[EVP_MAX_MD_SIZE];
    short version;
    unsigned int mac_size;
    int clear = 0, extra;

    rr = &(s->s3->rrec);
    rb = &(s->s3->rbuf);
    sess = s->session;

    /* A program option allows records a little larger than the rules say (for old Microsoft servers). */
    if (s->options & SSL_OP_MICROSOFT_BIG_SSLV3_BUFFER) {
        extra = SSL3_RT_MAX_EXTRA;
    } else {
        extra = 0;
    }

again:
    /* Step 1: read the 5-byte head and check the version and the length (making the read area larger if needed). */
    if ((s->rstate != SSL_ST_READ_BODY) || (s->packet_length < SSL3_RT_HEADER_LENGTH)) {
        n = ssl3_read_n(s, SSL3_RT_HEADER_LENGTH, SSL3_RT_MAX_PACKET_SIZE, 0);
        if (n <= 0) {
            return (n); /* error or non-blocking */
        }
        s->rstate = SSL_ST_READ_BODY;

        p = s->packet;

        /* Pull apart the header into the SSL3_RECORD */
        rr->type = *(p++);
        ssl_major = *(p++);
        ssl_minor = *(p++);
        version = (ssl_major << 8) | ssl_minor;
        rr->length = (((unsigned int)p[0]) << 8) | ((unsigned int)p[1]);
        p += 2;

        /* Lets check version */
        if (s->first_packet) {
            s->first_packet = 0;
        } else {
            if (version != s->version) {
#line 243 /* the line number is part of the binary */
                SSLerr(143, 267); /* error note: ssl3_get_record, "wrong version number" */
                /* Send back error using their
                 * version number :-) */
                s->version = version;
                al = SSL_AD_PROTOCOL_VERSION;
                goto f_err;
            }
        }

        if ((version >> 8) != SSL3_VERSION_MAJOR) {
            SSLerr(143, 267); /* error note: ssl3_get_record, "wrong version number" */
            goto err;
        }

        if (rr->length > (unsigned int)SSL3_RT_MAX_ENCRYPTED_LENGTH + extra) {
            al = SSL_AD_RECORD_OVERFLOW;
            SSLerr(143, 198); /* error note: ssl3_get_record, "packet length too long" */
            goto f_err;
        }

        if (rr->length > (unsigned int)(s->s3->rbuf.alloc_size - SSL3_RT_HEADER_LENGTH)) {
            if (!ssl3_alloc_read_buf(s, rr->length + SSL3_RT_HEADER_LENGTH)) {
                SSLerr(143, 33); /* error note: ssl3_get_record, "out of memory" */
                al = SSL_AD_INTERNAL_ERROR;
                goto f_err;
            }
        }

        s->rstate = SSL_ST_READ_BODY;
    }

    /* Step 2: read the body. */
    if (s->rstate == SSL_ST_READ_BODY) {
        if (rr->length > (s->packet_length - SSL3_RT_HEADER_LENGTH)) {
            i = rr->length;
            /*-(s->packet_length-SSL3_RT_HEADER_LENGTH); */
            n = ssl3_read_n(s, i, i, 1);
            if (n <= 0) {
                return (n); /* error or non-blocking io */
            }
        }
        s->rstate = SSL_ST_READ_HEADER;
    }

    /* At this point, we have the data in s->packet and there should be
     * s->packet_length bytes, we must not 'overrun' this buffer :-)
     * One of the following functions will copy the data from the
     * s->packet buffer */

    rr->input = &(s->packet[SSL3_RT_HEADER_LENGTH]);

    /* ok, we can now read from 's->packet' data into 'rr'
     * rr->input points at rr->length bytes, which
     * need to be copied into rr->data by either
     * the decryption or by the decompression
     * When the data is 'copied' into the rr->data buffer,
     * rr->input will be pointed at the new buffer */

    /* Set the state for the following operations */
    s->rstate = SSL_ST_READ_HEADER;

    /* We now have - encrypted [ MAC [ compressed [ plain ] ] ]
     * rr->length bytes of encrypted compressed stuff. */

    /* check is not needed I belive */
    if (rr->length > (unsigned int)SSL3_RT_MAX_ENCRYPTED_LENGTH + extra) {
        al = SSL_AD_RECORD_OVERFLOW;
        SSLerr(143, 150); /* error note: ssl3_get_record, "encrypted length too long" */
        goto f_err;
    }

    /* Step 3: unscramble it in place. */
    rr->data = rr->input;

    if (!s->method->ssl3_enc->enc(s, 0)) {
        al = SSL_AD_DECRYPT_ERROR;
        goto f_err;
    }
#ifdef TLS_DEBUG
    printf("dec %d\n", rr->length);
    {
        int z;
        for (z = 0; z < rr->length; z++) {
            printf("%02X%c", rr->data[z], ((z + 1) % 16) ? ' ' : '\n');
        }
    }
    printf("\n");
#endif
    /* Step 4: once keys are in use, check the fingerprint (MAC) at its end and strip it. */
    if ((sess == NULL) || (s->enc_read_ctx == NULL) || (s->read_hash == NULL)) {
        clear = 1;
    }

    if (!clear) {
        mac_size = s->read_hash_size;

        if (rr->length > SSL3_RT_MAX_COMPRESSED_LENGTH + extra + mac_size) {
            al = SSL_AD_RECORD_OVERFLOW;
            SSLerr(143, 205); /* error note: ssl3_get_record, "pre mac length too long" */
            goto f_err;
        }
        /* check MAC for rr->input' */
        if (rr->length < mac_size) {
            al = SSL_AD_DECODE_ERROR;
            SSLerr(143, 160); /* error note: ssl3_get_record, "length too short" */
            goto f_err;
        }
        rr->length -= mac_size;
        i = s->method->ssl3_enc->mac(s, md, 0);
        if (memcmp(md, &(rr->data[rr->length]), mac_size) != 0) {
            al = SSL_AD_BAD_RECORD_MAC;
            SSLerr(143, 113); /* error note: ssl3_get_record, "bad mac decode" */
            ret = -1;
            goto f_err;
        }
    }

    /* Step 5: check the plain length; an empty record is skipped and the next one read. */

    if (rr->length > (unsigned int)SSL3_RT_MAX_PLAIN_LENGTH + extra) {
        al = SSL_AD_RECORD_OVERFLOW;
        SSLerr(143, 146); /* error note: ssl3_get_record, "data length too long" */
        goto f_err;
    }

    rr->off = 0;
    /* So at this point the following is true
     * ssl->s3->rrec.type   is the type of record
     * ssl->s3->rrec.length == number of bytes in record
     * ssl->s3->rrec.off    == offset to first valid byte
     * ssl->s3->rrec.data   == where to take bytes from, increment
     *             after use :-).
     */

    /* we have pulled in a full packet so zero things */
    s->packet_length = 0;

    /* just read a 0 length packet */
    if (rr->length == 0) {
        goto again;
    }

    return (1);
f_err:
    ssl3_send_alert(s, SSL3_AL_FATAL, al);
err:
    return (ret);
}

/* SSL 3: writes data of a given kind as one record after another. It finishes the opening exchange first when that
   is still under way. Out: the total written, or the failing step's answer.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ssl3_do_write and
   ssl3_write.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c ssl3_write_bytes
#line 425

int ssl3_write_bytes(s, type, buf, len)
SSL *s;
int type;
char *buf;
int len;
{
    unsigned int tot, n, nw;
    int i;
    void (*cb)() = NULL;
    void *cbarg = NULL;

    /* Step 1: carry on from a write that stopped part way (`wnum`), and finish the opening exchange first. */
    s->rwstate = SSL_NOTHING;
    tot = s->s3->wnum;
    s->s3->wnum = 0;

    if (SSL_state(s) & SSL_ST_INIT) {
        if (!s->in_handshake) {
            if (s->handshake_func == NULL) {
#line 478 /* the line number is part of the binary */
                SSLerr(159, 1101); /* error note: ssl3_write_bytes, "ssl mode not set" */
                return (-1);
            }
            i = s->handshake_func(s);
            if (i < 0) {
                return (i);
            }
            if (i == 0) {
                SSLerr(159, 229); /* error note: ssl3_write_bytes, "ssl handshake failure" */
                return (-1);
            }
        }
    }

    /* Step 2: send the rest as records of at most `wbuf_size` bytes each; tell the data watcher (event 8: data
       written) after each. Opening-exchange bytes also go into the running fingerprint. */
    n = (len - tot);
    for (;;) {
        if (n > s->wbuf_size) {
            nw = s->wbuf_size;
        } else {
            nw = n;
        }

        i = ssl3_lwrite(s, type, &(buf[tot]), nw);
        if (!s->in_handshake) {
            if (s->app_data_cb != NULL) {
                cb = s->app_data_cb;
                cbarg = s->app_data_cb_arg;
            } else if (s->ctx->ctx_app_data_cb != NULL) {
                cb = s->ctx->ctx_app_data_cb;
                cbarg = s->ctx->ctx_app_data_cb_arg;
            }
            if (cb != NULL) {
                cb(s, 8, cbarg);
            }
        }
        if (i <= 0) {
            s->s3->wnum = tot;
            return (i);
        }

        if (type == SSL3_RT_HANDSHAKE) {
            ssl3_finish_mac(s, (unsigned char *)&(buf[tot]), i);
        }

        if (i == (int)n) {
            return (tot + i);
        }

        n -= i;
        tot += i;
    }
}

/* SSL 3: sends what it is given as one record (ssl3_write_bytes has already cut the data to fit). It finishes a
   record left half-sent first, sends any waiting alert, then builds the record: the 5-byte head (kind, 2-byte
   version, 2-byte length), the data, its fingerprint (MAC, which proves it was not changed on the way) once keys are
   in use, all scrambled, and sends it. Out: the bytes of the caller's data taken, or -1.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ssl3_dispatch_alert and
   ssl3_write_bytes.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c ssl3_lwrite
int ssl3_lwrite(s, type, buf, len)
SSL *s;
int type;
char *buf;
int len;
{
    unsigned char *p, *plen;
    int i, mac_size, clear = 0;
    SSL3_RECORD *wr;
    SSL3_BUFFER *wb;
    SSL_SESSION *sess;

    /* A record still half-sent goes first; then any alert waiting. */
    if (s->s3->wbuf.left != 0) {
        return (ssl3_write_pending(s, type, buf, len));
    }

    if (s->s3->alert_dispatch) {
        i = ssl3_dispatch_alert(s);
        if (i <= 0) {
            return (i);
        }
    }

    if (len == 0) {
        return (len);
    }

    wr = &(s->s3->wrec);
    wb = &(s->s3->wbuf);
    sess = s->session;

    /* Before keys are agreed the record goes plain, with no fingerprint. */
    if ((sess == NULL) || (s->enc_write_ctx == NULL) || (s->write_hash == NULL)) {
        clear = 1;
    }

    if (clear) {
        mac_size = 0;
    } else {
        mac_size = s->write_hash_size;
    }

    /* The head: kind, then version; the 2-byte length is filled in after scrambling. */
    p = wb->buf;

    *(p++) = type & 0xff;
    wr->type = type;

    *(p++) = (s->version >> 8);
    *(p++) = s->version & 0xff;

    plen = p;
    p += 2;

    wr->data = p;
    wr->length = (int)len;
    wr->input = (unsigned char *)buf;

    /* Copy the data in, add its fingerprint, scramble it all in place. */
    memcpy(wr->data, wr->input, wr->length);
    wr->input = wr->data;

    if (mac_size != 0) {
        if (s->method->ssl3_enc->mac(s, &(p[wr->length]), 1) <= 0) {
            goto err;
        }
        wr->length += mac_size;
        wr->input = p;
        wr->data = p;
    }

    s->method->ssl3_enc->enc(s, 1);

    /* SSL-C: the fork's s2n is the indexed form */
    plen[0] = (unsigned char)(((wr->length) >> 8) & 0xff);
    plen[1] = (unsigned char)((wr->length) & 0xff);
    plen += 2;

    wr->type = type;
    wr->length += SSL3_RT_HEADER_LENGTH;

    wb->left = wr->length;
    wb->offset = 0;

    /* Note what is being sent, so a retry can be checked, and send. */
    s->s3->wpend_tot = len;
    s->s3->wpend_buf = buf;
    s->s3->wpend_type = type;
    s->s3->wpend_ret = len;

    return (ssl3_write_pending(s, type, buf, len));
err:
    return (-1);
}

/* SSL 3: goes on sending a record that could not all go last time. The caller must pass the same data again. Out:
   the count first promised when all of it went; the channel's answer when not.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ssl3_lwrite.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
#line 689 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c ssl3_write_pending
#line 690

int ssl3_write_pending(s, type, buf, len)
SSL *s;
int type;
char *buf;
unsigned int len;
{
    int i;

    /* The retry must pass the same data (XXXX is the original's note). */
    if ((s->s3->wpend_tot > (int)len) || (s->s3->wpend_buf != buf) || (s->s3->wpend_type != type)) {
        SSLerr(160, SSL_R_BAD_WRITE_RETRY); /* error note: ssl3_write_pending, "bad write retry" */
        return (-1);
    }

    /* Send what is left of the record until all of it has gone, or the channel cannot take more now. */
    for (;;) {
        clear_sys_error();
        if (s->wbio != NULL) {
            s->rwstate = SSL_WRITING;
            i = BIO_write(s->wbio, (char *)&(s->s3->wbuf.buf[s->s3->wbuf.offset]), (unsigned int)s->s3->wbuf.left);
        } else {
            SSLerr(160, SSL_R_BIO_NOT_SET); /* error note: ssl3_write_pending, "bio not set" */
            i = -1;
        }
        if (i == s->s3->wbuf.left) {
            s->s3->wbuf.left = 0;
            s->rwstate = SSL_NOTHING;
            return (s->s3->wpend_ret);
        } else if (i <= 0) {
            return (i);
        }
        s->s3->wbuf.offset += i;
        s->s3->wbuf.left -= i;
    }
}

/* SSL 3: acts on the other side's "from here on I use the new keys" message: switches reading to the new keys and
   works out the fingerprint the other side's closing message must carry. Out: 1, or 0 on failure.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ssl3_read_bytes.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c do_change_cipher_spec
int do_change_cipher_spec(s)
SSL *s;
{
    int i;
    unsigned char *sender;
    int slen;
    void (*cb)() = NULL;
    int state, new_state;

    /* Which side's reading switches (server or client), and the step to show the watcher function. */
    if (s->state & SSL_ST_ACCEPT) {
        i = SSL3_CHANGE_CIPHER_SERVER_READ;
        new_state = SSL3_ST_CW_CHANGE_A;
    } else {
        i = SSL3_CHANGE_CIPHER_CLIENT_READ;
        new_state = SSL3_ST_CR_CHANGE_A;
    }

    if (s->info_callback != NULL) {
        cb = s->info_callback;
    } else if (s->ctx->info_callback != NULL) {
        cb = s->ctx->info_callback;
    }

    if (cb != NULL) {
        state = s->state;
        s->state = new_state;
        cb(s, SSL_CB_CONNECT_LOOP, 1);
        s->state = state;
    }

    /* Work the keys out if not done yet, then switch reading to them. */
    if (s->s3->tmp.key_block == NULL) {
        s->session->cipher = s->s3->tmp.new_cipher;
        if (!s->method->ssl3_enc->setup_key_block(s)) {
            return (0);
        }
    }

    if (!s->method->ssl3_enc->change_cipher_state(s, i)) {
        return (0);
    }

    /* Work out now the fingerprint the other side's "finished" message must carry, before it arrives (flag 0x10 is
       SSL-C's own early-finish mark). */
    if ((s->state & SSL_ST_CONNECT) || (s->s3->flags & 0x10)) {
        sender = s->method->ssl3_enc->server_finished;
        slen = s->method->ssl3_enc->server_finished_len;
    } else {
        sender = s->method->ssl3_enc->client_finished;
        slen = s->method->ssl3_enc->client_finished_len;
    }

    if (!s->method->ssl3_enc->final_finish_mac(s, (s->s3->finish_dgst1), (s->s3->finish_dgst2), sender, slen,
                                               &(s->s3->tmp.finish_md[0]))) {
        return (0);
    } else {
        return (1);
    }
}

/* SSL 3: queues an alert (a warning or a fatal error) for the other side and sends it at once when nothing else is
   half-written. A fatal alert also drops the session from the store. Out: the send's answer; 1 for an alert this
   version does not send.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by
   ssl3_check_cert_and_algorithm, ssl3_enc, ssl3_get_certificate_request and others.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c ssl3_send_alert
int ssl3_send_alert(s, level, desc)
SSL *s;
int level;
int desc;
{
    int ret;

    /* Turn the alert number into this version's number (some have none: then send nothing). */
    desc = s->method->ssl3_enc->alert_value(desc);
    if (desc < 0) {
        return (1);
    }
    /* A fatal one (level 2) drops the session from the store. */
    if ((level == 2) && (s->session != NULL)) {
        SSL_CTX_remove_session(s->ctx, s->session);
    }

    /* Queue it; send it now unless a record is still half-sent. */
    s->s3->alert_dispatch = 1;
    s->s3->send_alert[0] = level;
    s->s3->send_alert[1] = desc;
    if (s->s3->wbuf.left == 0) { /* data still being written out */
        ret = ssl3_dispatch_alert(s);
    } else {
        /* data still being written out, we will get written
         * some time in the future */
        ret = -1;
    }
    return (ret);
}

/* SSL 3: sends the queued alert as a record and tells the program's watcher function about it. Out: the write's
   answer.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ssl3_lwrite,
   ssl3_send_alert and ssl3_shutdown.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c ssl3_dispatch_alert
int ssl3_dispatch_alert(s)
SSL *s;
{
    int i, j;
    void (*cb)() = NULL;
    void *arg = NULL;
    int ret = 0;

    /* Send the 2-byte alert (level, description); keep it queued when it could not go. */
    s->s3->alert_dispatch = 0;
    i = ssl3_lwrite(s, SSL3_RT_ALERT, &(s->s3->send_alert[0]), 2);
    if (i <= 0) {
        s->s3->alert_dispatch = 1;
    } else {
        /* If it is important, send it now.  If the message
         * does not get sent due to non-blocking IO, we will
         * not worry too much. */
        if (s->s3->send_alert[0] == SSL3_AL_FATAL) {
            BIO_flush(s->wbio);
        }

        if (s->debug) {
            s->rwstate = SSL_WRITING;
            ret = BIO_flush(s->wbio);
            if (ret < 0) {
                if (BIO_should_write(s->wbio)) {
                    s->s3->alert_dispatch = 1;
                }
                return (-1);
            }
            s->rwstate = SSL_NOTHING;
        }

        /* Tell the watcher functions (level in the high byte, description in the low). */
        if (s->info_callback != NULL) {
            cb = s->info_callback;
        } else if (s->ctx->info_callback != NULL) {
            cb = s->ctx->info_callback;
        }

        if (cb != NULL) {
            j = (s->s3->send_alert[0] << 8) | s->s3->send_alert[1];
            cb(s, SSL_CB_WRITE_ALERT, j);
        }

        cb = NULL;
        if (s->alert_info_cb != NULL) {
            cb = s->alert_info_cb;
            arg = s->alert_info_cb_arg;
        } else if (s->ctx->ctx_alert_info_cb != NULL) {
            cb = s->ctx->ctx_alert_info_cb;
            arg = s->ctx->ctx_alert_info_cb_arg;
        }

        if (cb != NULL) {
            j = (s->s3->send_alert[0] << 8) | s->s3->send_alert[1];
            cb(s, SSL_CB_WRITE_ALERT, j, arg);
        }
    }
    return (i);
}
