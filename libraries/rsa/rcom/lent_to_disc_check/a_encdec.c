// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > a_encdec.c */
/* NETDNAS.BIN and NETHTTP.BIN: the packing engine of RSA's scrambling library (BSAFE). Packing (BER or DER, the
   standard way) writes each value as a header (a kind number, then its length in bytes) and then its bytes; unpacking
   reads them back. A container is a value that holds others (a list, kind 48, or a set, kind 49); an open-ended
   container gives no length and ends with two 0 bytes instead.
   A packing template is a list of entries, one per value a message holds, in order. Each entry has marks (the kind
   number in its low 9 bits, plus: 0x20 container, 0x200 may be left out, 0x400 a list of any length of one entry, 0x800
   and 0x8000 may arrive from the input in pieces), its own unpack and pack routines, the place of its value in the
   caller's list of values, and its name for error reports. Entry 259 (0x103) ends a container's entries in a template;
   258 takes a value of any kind. The routines here walk a template and unpack or pack each value; a routine that
   handles a container calls itself for each value inside it.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/a_encdec.c
#include "rcom/bsafe.h"
#include "rcom/asn.h"
#include "rcom/umempool.h"


/* The two 0 bytes that end an open-ended container. */
extern unsigned char a_encdec__A_EndOfContents[2];

static int _A_DecodeRecover(unsigned int *elemLen, AsnTemplateEntry *e,
                            AsnElement **items, unsigned char *buf,
                            unsigned int len, AsnStream *st, unsigned int tag,
                            ITEM *ber, char **name);
static int _A_DecodePrepare(AsnTemplateEntry *e);
static int _A_EmitHeader(AsnEncodeCtx *ctx, int tag, AsnTemplateEntry *e);
static int _A_CloseConstructed(AsnEncodeCtx *ctx);
static int _A_FinishEncode(AsnEncodeCtx *ctx);


/* Unpacks bytes by a packing template, putting each value in its place in the caller's list of values. When the caller
   asks, it also gives the number of bytes used. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_Decode(AsnTemplateEntry *e, void *info, unsigned char *data, unsigned int len, void *outVal,
               void *values)
{
    unsigned int elemLen;
    char *name;
    int status;

    name = 0;
    status = _A_DecodeElement(e, info, data, len, 0, &elemLen, values, &name);
    if (name != 0)
        T_free(name);
    if (status != 0)
        return status;
    if (outVal != 0)
        *(unsigned int *)outVal = elemLen;
    return 0;
}

/* Unpacks bytes by a packing template, like ASN_Decode, and on failure also gives the name of the value that failed,
   for the error report. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_DecodeX(AsnTemplateEntry *e, void *info, unsigned char *data, unsigned int len, void *outVal,
                void *values, char **out)
{
    unsigned int elemLen;
    int status;

    status = _A_DecodeElement(e, info, data, len, 0, &elemLen, values, out);
    if (status != 0)
        return status;
    if (outVal != 0)
        *(unsigned int *)outVal = elemLen;
    return 0;
}

/* Unpacks one value from the bytes given and checks its kind number is the one the caller expects. Out: 0, with the
   value's bytes (their place and length) in the caller's space; or the wrong-data error when the kind differs or is not
   known; or the header reader's error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_DecodeAny(unsigned int type, unsigned char *data, unsigned int len, ITEM *out)
{
    unsigned int recognized;
    unsigned int decodedType;
    unsigned int extraCount;
    int status;

    status = _A_DecodeType(&recognized, &decodedType, &extraCount, out, data, len);
    if (status != 0)
        return status;
    if (decodedType != type)
        goto bad;
    if (recognized == 0) {
bad:
        return BER_ERR_INPUT_DATA;
    }
    return 0;
}

/* Unpacks the value for one template entry, and when it is a container every value inside it, calling itself for each.
   Bytes come from the memory given or, when they run out, from the input source. A value the caller marked as not in
   the message, or an optional value of another kind, is skipped. On failure it builds the failing value's name (outer
   names first) for the caller. Out: 0 when it worked, else an error number (2053: a required value is missing; 2054: a
   container's values do not fill its length; 2055: a value of an unexpected kind).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int _A_DecodeElement(AsnTemplateEntry *e, void *info, unsigned char *buf,
                     unsigned int len, AsnStream *st, unsigned int *elemLen,
                     AsnElement **items, char **out)
{
    ITEM ber;
    BER_ELEMENT args;
    unsigned int tag;
    unsigned int hdrLen;
    char *fieldName;
    unsigned int sublen;
    int count;
    int indefinite;
    unsigned int hdrSize;
    unsigned int idx;
    unsigned int flags;
    unsigned int off;
    unsigned int total;
    unsigned int j;
    unsigned int k;
    int prepared;
    int status;

    /* Start: no failing name yet; the marks without "may be left out"; and whether an entry inside may arrive in
       pieces. */
    fieldName = 0;
    hdrSize = 0;
    idx = (unsigned int)-1;
    *out = 0;
    flags = e->flags & ~0x200;
    prepared = _A_DecodePrepare(e);

    /* From an input source: fetch bytes when none are in hand or the entry may arrive in pieces; for 0x8000, make
       sure the whole value is in hand. */
    if (st != 0 && (buf == 0 || (e->flags & 0x8800) != 0)) {
        status = st->vtbl->refill(st, &buf, &len);
        if (status != 0)
            return _A_ConstructFieldName(status, e, fieldName,
                                         (unsigned int)-1, out);
        if (_A_DecodeType(elemLen, &tag, &hdrLen, &ber, buf, len) != 0
            && (e->flags & 0x8000) != 0) {
            status = _A_FlushStreamFlushExtended(st, &buf, &len, *elemLen);
            if (status != 0)
                return _A_ConstructFieldName(status, e,
                                             fieldName, (unsigned int)-1, out);
        }
        goto skipHeader;
    }

    /* A value the caller marked as not in this message (ASN_NoEncoding) is skipped. */
skipHeader:
    if (items[e->valueIndex] == (AsnElement *)&ASN_NoEncoding) {
        *elemLen = 0;
        return 0;
    }

    /* Read the value's header. A value cut short that may arrive in pieces goes to _A_DecodeRecover; other errors
       fail, unless an entry inside may arrive in pieces. A length of 0 is an open-ended container. */
    status = _A_DecodeType(elemLen, &tag, &hdrLen, &ber, buf, len);
    if (status != 0) {
        if (status == BER_ERR_INPUT_LEN && (flags & 0x800) != 0) {
            status = _A_DecodeRecover(elemLen, e, items, buf, len, st, tag,
                                      &ber, &fieldName);
            return _A_ConstructFieldName(status, e, fieldName,
                                         (unsigned int)-1, out);
        }
        if (prepared == 0)
            return _A_ConstructFieldName(status, e, fieldName,
                                         (unsigned int)-1, out);
    }
    if (*elemLen == 0)
        hdrSize = hdrLen + 4;
    off = (unsigned int)(ber.data - buf);

    /* An entry that takes any kind (258) skips the kind check. */
    if ((flags & 0x1ff) == 258)
        goto anyTag;

    /* The wrong kind: an entry wrapped one level (marks 0x4420) may hold the value in its next entry; an optional
       entry is skipped (length 0); anything else fails with 2055. */
    if (tag != (flags & 0xff)) {
        if ((flags & 0x4420) == 0x4420 && (e[1].flags & 0x20) == 0
            && tag == (flags & 0xdf)) {
            status = _A_DecodeElement(e + 1, info, buf, *elemLen, st, &sublen, items,
                                      &fieldName);
            if (status != 0)
                return _A_ConstructFieldName(status, e, fieldName,
                                             (unsigned int)-1, out);
            goto constructed;
        }
        if (e->flags & 0x200) {
            *elemLen = 0;
            return 0;
        }
        return _A_ConstructFieldName(2055, e, fieldName, (unsigned int)-1, out);
    }

    /* A container: find the first entry inside that the caller wants. With none, only its length is needed (from
       its end mark, when open-ended). */
constructed:
    if ((tag & 0x20) == 0)
        goto emit;

    _A_GetElementEntryCount(&count, e);
    k = 1;
    while (k < (unsigned int)count
           && (e[k].flags == 259 || items[e[k].valueIndex] == 0))
        k++;
    if (k < (unsigned int)count)
        goto haveEntry;
    if (*elemLen == 0) {
        status = _A_GetIndefiniteElementLen(elemLen, buf, len);
        if (status != 0)
            return _A_ConstructFieldName(status, e, fieldName,
                                         (unsigned int)-1, out);
        ber.len = *elemLen - hdrSize;
    }
    goto emit;

    /* Read the values inside, one entry at a time, calling this routine for each. A list of any length (0x400)
       repeats its one entry and counts places for error names; an entry of another class (0xC0) without 0x1000
       wraps a single value, so only one is read. The loop ends at the end mark (open-ended), when the container's
       length is used up, or at the end of its entries in the template (259). */
haveEntry:
    if (*elemLen == 0)
        ber.len = len - hdrSize;
    indefinite = 0;
    if ((flags & 0xc0) != 0) {
        unsigned int t = flags & 0x1000;
        indefinite = (t == 0);
    }
    k = 0;
    if (st != 0) {
        ber.data = st->buffer;
        st->pos = st->pos + off;
        k = st->pos;
    }
    total = 0;
    j = 1;
    for (;;) {
        unsigned int room;
        if (indefinite == 0) {
            if ((flags & 0x400) != 0)
                idx = idx + 1;
            else if (e[j].flags == 259)
                break;
            if (*elemLen == 0) {
                if (ber.data[k] == 0 && ber.data[k + 1] == 0)
                    break;
            } else if (total >= ber.len)
                break;
        }
        if (st != 0)
            room = st->used - st->pos;
        else
            room = ber.len - k;
        status = _A_DecodeElement(&e[j], info, ber.data + k, room, st, &sublen,
                                  items, &fieldName);
        if (status != 0)
            return _A_ConstructFieldName(status, e, fieldName, idx, out);
        if (st != 0) {
            ber.data = st->buffer;
            k = st->pos;
        } else {
            k = k + sublen;
        }
        total = total + sublen;
        if (indefinite != 0)
            break;
        if ((flags & 0x400) == 0) {
            _A_GetElementEntryCount(&count, &e[j]);
            j = j + count;
        }
    }
    /* An open-ended container's length is what was read plus its 2-byte end mark; any other must be filled exactly,
       else 2054. */
    if (*elemLen == 0) {
        if (st != 0) {
            hdrSize = 2;
            st->pos = st->pos + 2;
        }
        ber.len = k;
        *elemLen = k + hdrSize;
    } else if (total != ber.len) {
        return _A_ConstructFieldName(2054, e, fieldName, idx, out);
    }
    /* Entries left over after the bytes ran out: a required one is missing (2053, with its name). */
    if (indefinite == 0 && (flags & 0x400) == 0 && e[j].flags != 259) {
        for (;;) {
            if ((e[j].flags & 0x200) == 0
                && items[e[j].valueIndex] != (AsnElement *)&ASN_NoEncoding) {
                if (e[j].name != 0) {
                    fieldName = T_malloc(T_strlen(e[j].name) + 1);
                    if (fieldName != 0)
                        T_strcpy(fieldName, e[j].name);
                }
                return _A_ConstructFieldName(2053, e, fieldName, idx, out);
            }
            _A_GetElementEntryCount(&count, &e[j]);
            j = j + count;
            if (e[j].flags == 259)
                break;
        }
    }

    goto emit;

    /* Any kind: an open-ended value's length comes from its end mark. */
anyTag:
    if (*elemLen == 0) {
        status = _A_GetIndefiniteElementLen(elemLen, buf, len);
        if (status != 0)
            return _A_ConstructFieldName(status, e, fieldName,
                                         (unsigned int)-1, out);
        ber.len = *elemLen - hdrSize;
    }

    /* Hand the value to the entry's own unpack routine (with its kind, bytes and length); with none, note where the
       whole packed value is and its size. The input source moves on past it. */
emit:
    {
        if (items[e->valueIndex] != 0) {
            if (e->decodeFn != 0) {
                args.tag = tag;
                args.next = buf + 1;
                args.info = info;
                args.buf = buf;
                args.elemLen = *elemLen;
                args.data = ber.data;
                args.len = ber.len;
                args.decodeFieldName = 0;
                status = e->decodeFn(&args, items[e->valueIndex]);
                fieldName = args.decodeFieldName;
                _A_StripFirstField(&fieldName);
                if (status != 0)
                    return _A_ConstructFieldName(status, e, fieldName, idx,
                                                 out);
                if (st != 0
                    && ((e->flags & 0x20) == 0 || e[1].flags == 259))
                    st->pos = st->pos + *elemLen;
            } else {
                items[e->valueIndex]->data = buf;
                items[e->valueIndex]->size = *elemLen;
                if (st != 0)
                    st->pos = st->pos + *elemLen;
            }
        }
    }
    /* When asked (0x8000), fetch bytes for the next value. */
    if (e->flags & 0x8000) {
        buf = buf + *elemLen;
        status = st->vtbl->refill(st, &buf, &len);
        if (status != 0)
            return status;
    }
    return 0;
}


/* Reads one packed value's header: its kind number (the first byte; when its low 5 bits are all 1, the kind number goes
   on in more bytes, each with its top bit set except the last) and its length. A length byte under 128 is the length
   itself; 128 (0x80) starts an open-ended container; 129 to 132 (0x81 to 0x84) say the length follows in 1 to 4 bytes,
   high byte first. Out: 0, with the total size of header and bytes (0 for an open-ended container), the kind, how many
   extra kind bytes there were, and where the value's bytes start; or the too-short error when the bytes stop early, or
   the wrong-data error for a length form it does not know.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int _A_DecodeType(unsigned int *recognized, unsigned int *decodedType, unsigned int *extraCount,
                   ITEM *out, unsigned char *data, unsigned int maxlen)
{
    if (maxlen == 0)
        return BER_ERR_INPUT_LEN;

    /* The kind: one byte, or more when its low 5 bits are all 1 (each extra byte has its top bit set but the last). */
    *decodedType = data[0];
    *extraCount = 0;

    if ((*decodedType & 0x1f) == 0x1f) {
        do {
            if (maxlen < *extraCount + 2)
                return BER_ERR_INPUT_LEN;
        } while (data[(*extraCount)++ + 1] & 0x80);
    }

    if (maxlen < *extraCount + 2)
        return BER_ERR_INPUT_LEN;

    data += *extraCount + 1; /* now at the length byte */

    /* The length: under 128, the byte itself; 0x80, an open-ended container (only a container may be); 0x81 to 0x84,
       the length in the next 1 to 4 bytes, high byte first; anything else is wrong data. */
    if ((signed char)data[0] >= 0) {
        unsigned int len = data[0];
        unsigned int hdrLen;
        out->len = len;
        hdrLen = *extraCount + 2;
        *recognized = len + hdrLen;
        out->data = data + 1;
    } else if (data[0] == 0x80) {
        if ((*decodedType & 0x20) == 0)
            return BER_ERR_INPUT_DATA;
        out->data = data + 1;
        out->len = 0;
        *recognized = 0;
    } else if (data[0] == 0x81) {
        unsigned int len;
        unsigned int hdrLen;
        if (maxlen < *extraCount + 3)
            return BER_ERR_INPUT_LEN;
        len = data[1];
        out->len = len;
        hdrLen = *extraCount + 3;
        *recognized = len + hdrLen;
        out->data = data + 2;
    } else if (data[0] == 0x82) {
        unsigned int len;
        unsigned int hdrLen;
        if (maxlen < *extraCount + 4)
            return BER_ERR_INPUT_LEN;
        len = (data[1] << 8) | data[2];
        out->len = len;
        hdrLen = *extraCount + 4;
        *recognized = len + hdrLen;
        out->data = data + 3;
    } else if (data[0] == 0x83) {
        unsigned int len;
        unsigned int hdrLen;
        if (maxlen < *extraCount + 5)
            return BER_ERR_INPUT_LEN;
        len = (data[1] << 16) | (data[2] << 8) | data[3];
        out->len = len;
        hdrLen = *extraCount + 5;
        *recognized = len + hdrLen;
        out->data = data + 4;
    } else if (data[0] == 0x84) {
        unsigned int len;
        unsigned int hdrLen;
        if (maxlen < *extraCount + 6)
            return BER_ERR_INPUT_LEN;
        len = (data[1] << 24) | (data[2] << 16) | (data[3] << 8) | data[4];
        out->len = len;
        hdrLen = *extraCount + 6;
        *recognized = len + hdrLen;
        out->data = data + 5;
    } else {
        return BER_ERR_INPUT_DATA;
    }

    /* The whole value must be in hand. */
    if (maxlen < *recognized)
        return BER_ERR_INPUT_LEN;
    return 0;
}

/* Unpacks a value that arrives from the input source in several pieces: hands each piece to the entry's own unpack
   routine, marked "more follows" (0x800) until the last, fetching more input in between, until the pieces add up to the
   stated length. Out: 0; 2056 when there is no input source; or the wrong-data error when the entry cannot take pieces,
   the pieces do not add up, or the unpack routine fails.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int _A_DecodeRecover(unsigned int *elemLen, AsnTemplateEntry *e,
                            AsnElement **items, unsigned char *buf,
                            unsigned int len, AsnStream *st, unsigned int tag,
                            ITEM *ber, char **name)
{
    BER_ELEMENT args;
    unsigned int want;
    unsigned int total;
    unsigned int rest;
    int status;

    /* Only an entry with an unpack routine that takes pieces (0x800, not a container) can do this. */
    total = 0;
    want = *elemLen;
    *name = 0;
    if (st == 0)
        return 2056;
    len = st->used - st->pos;
    if ((e->flags & 0x820) != 0x800)
        return BER_ERR_DATA;
    if (items[e->valueIndex] == 0)
        return BER_ERR_DATA;
    if (e->decodeFn == 0)
        return BER_ERR_DATA;
    if (len < *elemLen)
        *elemLen = len;
    args.tag = tag | 0x800;
    args.buf = buf;
    args.next = buf + 1;
    args.data = ber->data;
    args.elemLen = *elemLen;
    args.len = *elemLen - (ber->data - buf);
    args.decodeFieldName = 0;
    /* Hand over the piece in hand, fetch the next, and mark the last piece by clearing "more follows". */
    for (;;) {
        status = e->decodeFn(&args, items[e->valueIndex]);
        if (status != 0) {
            if (args.decodeFieldName != 0) {
                *name = args.decodeFieldName;
                _A_StripFirstField(name);
            }
            return status;
        }
        st->pos = st->pos + *elemLen;
        total = total + *elemLen;
        buf = buf + *elemLen;
        status = st->vtbl->refill(st, &buf, &len);
        if (status != 0)
            return status;
        if ((args.tag & 0x800) != 0) {
            rest = want - total;
            if (len < rest) {
                *elemLen = len;
            } else {
                *elemLen = rest;
                args.tag = args.tag & ~0x800;
            }
            args.buf = buf;
            args.data = buf;
            args.elemLen = *elemLen;
            args.len = *elemLen;
        } else
            break;
    }
    if (total != want)
        return BER_ERR_DATA;
    *elemLen = want;
    return 0;
}

/* Looks ahead through a packing template, from one entry to the end of the container that starts there, to see whether
   any entry inside may arrive from the input in pieces (marks 0x800 or 0x8000). Out: 1 when one may, 0 when not.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int _A_DecodePrepare(AsnTemplateEntry *e)
{
    unsigned int entryFlags;
    unsigned int flags;
    int depth;

    /* Walk the entries, counting containers in and out; stop at the first that may arrive in pieces, or when the
       container that started here closes. */
    depth = 0;
    for (;;) {
        entryFlags = e->flags;
        flags = entryFlags & ~0x200;
        if (entryFlags & 0x8800)
            return 1;
        e++;
        if (entryFlags & 0x20) {
            if (flags - 48 >= 2 && (entryFlags & 0x1400) != 0x1000)
                continue;
            depth++;
        } else if (flags == 0x103) {
            depth--;
        }
        if (depth <= 0)
            return 0;
    }
}

/* Sets up a packing job (the record of one write of packed values to an output): clears its counts, gives it a memory
   pool (the list of memory blocks it takes, so all of them can be given back together) and notes the output. Out: 0, or
   an error number when the pool cannot be made.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_EncodeCtxConstructor(AsnEncodeCtx *ctx, AsnOutStream *stream)
{
    int status;

    T_memset(&ctx->count, 0, 24);
    status = U_MemPoolCreate(&ctx->pool);
    if (status != 0)
        return status;
    ctx->stream = stream;
    return 0;
}

/* Frees a packing job: wipes its working memory to zeros and gives it back, gives back each of its queued values'
   records and the list of them (without wiping them), and frees its memory pool.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void ASN_EncodeCtxDestructor(AsnEncodeCtx *ctx)
{
    unsigned int i;

    if (ctx->buffer != 0) {
        T_memset(ctx->buffer, 0, ctx->elemSize);
        T_free(ctx->buffer);
    }
    for (i = 0; i < ctx->capacity; i++) {
        T_free(ctx->elements[i]);
    }
    T_free(ctx->elements);
    if (ctx->pool != 0)
        U_MemPoolDestroy(&ctx->pool);
}

/* Packs one value into newly taken memory, in two passes: the first only works out the size in bytes, the second writes
   the header and bytes. Out: 0, with the memory and its length; or an error number (out of memory, say).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_EncodeAnyAlloc(unsigned int type, void *data, unsigned int len, unsigned char **out,
                       unsigned int *outLen)
{
    unsigned char *buf;
    int status;

    status = _A_EncodeType(0, outLen, 0, type, 0, data, len);
    if (status != 0)
        return status;
    buf = T_malloc(*outLen);
    *out = buf;
    if (buf == 0)
        return BER_ERR_ALLOC;
    status = _A_EncodeType(buf, outLen, *outLen, type, 0, data, len);
    return status;
}

/* Packs one value whose kind number needs extra kind bytes (a kind of 31 or more) into newly taken memory, in two
   passes: size first, then the bytes. Out: 0, with the memory and its length; or an error number (out of memory, say).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_EncodeAnyExtendedAlloc(unsigned int type, unsigned char *contBytes, void *data, unsigned int len,
                               unsigned char **out, unsigned int *outLen)
{
    unsigned char *buf;
    int status;

    status = _A_EncodeType(0, outLen, 0, type, contBytes, data, len);
    if (status != 0)
        return status;
    buf = T_malloc(*outLen);
    *out = buf;
    if (buf == 0)
        return BER_ERR_ALLOC;
    status = _A_EncodeType(buf, outLen, *outLen, type, contBytes, data, len);
    return status;
}

/* Packs the value for one template entry, and when it is a container every value inside it, calling itself for each.
   Values are queued in the packing job; the outermost call then closes an open-ended container and writes everything to
   the output. On failure it builds the failing value's name for the caller. Out: 0 when it worked, else an error number
   (2057: a required value has nothing to pack).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int _A_EncodeElement(AsnEncodeCtx *ctx, AsnTemplateEntry *e, AsnElement **items,
                     char **out)
{
    unsigned int savedCount;
    unsigned int flags;
    unsigned int inner;
    int status;
    unsigned int i;
    unsigned int j;
    int count;
    char *fieldName;
    AsnElement *item;
    AsnElement *last;
    void *marker;

    /* Note how many values were queued before, to tell the outermost call (none before) from the inner ones. */
    i = (unsigned int)-1;
    fieldName = 0;
    *out = 0;
    savedCount = ctx->count;

    for (;;) {
    /* An entry with its own pack routine runs it. When that queued a container's closing mark, the container is
       re-opened here with a header, and closed again after. */
    flags = e->flags & ~0x200;
    if (e->encodeFn == 0)
        goto plain;
    status = e->encodeFn(ctx, flags & 0x1ff, 0, items[e->valueIndex]);
    if (status != 0) {
        fieldName = ctx->encodeFieldName;
        _A_StripFirstField(&fieldName);
        return _A_ConstructFieldName(status, e, fieldName, (unsigned int)-1, out);
    }
    if (savedCount < ctx->count) {
        if (ctx->elements[ctx->count - 1]->tag != 0x103)
            goto done;
        ctx->count = ctx->count - 1;
        status = _A_EmitHeader(ctx, flags & 0x1ff, e);
        if (status != 0)
            return _A_ConstructFieldName(status, e, fieldName, (unsigned int)-1, out);
        status = ASN_AddElementPointer(ctx, 0x103, 0, 0, 0);
        if (status != 0)
            return _A_ConstructFieldName(status, e, fieldName, (unsigned int)-1, out);
        break;
    }
    goto dispatch;
    /* No pack routine: a value the caller gives already packed is queued as it is. */
plain:
    item = items[e->valueIndex];
    if (item != 0) {
        status = ASN_AddElementPointer(ctx, 0x100, 0, item->data, item->size);
        if (status != 0)
            return _A_ConstructFieldName(status, e, fieldName, (unsigned int)-1, out);
        goto done;
    }

    /* Nothing was queued: a plain value is missing (optional: fine; required: 2057). */
dispatch:
    if ((flags & 0x20) == 0) {
        if (e->flags & 0x200)
            return 0;
        return _A_ConstructFieldName(2057, e, fieldName, (unsigned int)-1, out);
    }
    /* A wrapper of another class (0xC0) around one value: header, the inner value, closing mark. */
    if ((flags & 0xc0) != 0 && (flags & 0x1000) == 0) {
        status = _A_EmitHeader(ctx, flags & 0x1ff, e);
        if (status != 0)
            return _A_ConstructFieldName(status, e, fieldName, (unsigned int)-1, out);
        status = _A_EncodeElement(ctx, e + 1, items, &fieldName);
        if (status != 0)
            return _A_ConstructFieldName(status, e, fieldName, (unsigned int)-1, out);
        status = ASN_AddElementPointer(ctx, 0x103, 0, 0, 0);
        if (status != 0)
            return _A_ConstructFieldName(status, e, fieldName, (unsigned int)-1, out);
        goto done;
    }
    /* A container with no entries inside has nothing to pack. */
    if (e[1].flags == 0x103) {
        if (e->flags & 0x200)
            return 0;
        return _A_ConstructFieldName(2057, e, fieldName, (unsigned int)-1, out);
    }
    /* A list of any length: pack its one entry again and again, asking the pack routine each time for the next
       value, until it queues the closing mark. A set (kind 49) is marked to be sorted as the strict rules want. */
    if (flags & 0x400) {
        if (e->encodeFn == 0)
            return _A_ConstructFieldName(BER_ERR_DATA, e, fieldName, (unsigned int)-1, out);
        status = _A_EmitHeader(ctx, flags & 0x1ff, e);
        if (status != 0)
            return _A_ConstructFieldName(status, e, fieldName, (unsigned int)-1, out);
        for (;;) {
            i = i + 1;
            status = _A_EncodeElement(ctx, e + 1, items, &fieldName);
            if (status != 0)
                return _A_ConstructFieldName(status, e, fieldName, i, out);
            inner = ctx->count;
            status = e->encodeFn(ctx, flags & 0x1ff, 0, items[e->valueIndex]);
            if (status != 0) {
                fieldName = ctx->encodeFieldName;
                _A_StripFirstField(&fieldName);
                return _A_ConstructFieldName(status, e, fieldName, i, out);
            }
            if (inner < ctx->count
                && ctx->elements[ctx->count - 1]->tag == 0x103)
                break;
        }
        last = ctx->elements[ctx->count - 1];
        last->data = (flags == 0x431 || (flags & 0x3020) == 0x3020)
            ? &_A_EndConstructedSet : 0;
        goto done;
    }
    if (flags - 48 >= 2 && (flags & 0x1000) == 0)
        goto done;
    /* A list or set (kind 48 or 49, or marked 0x1000): header, then each entry inside in turn, then the closing
       mark (a set's marked to be sorted). */
    status = _A_EmitHeader(ctx, flags & 0x1ff, e);
    if (status != 0)
        return _A_ConstructFieldName(status, e, fieldName, (unsigned int)-1, out);
    j = 1;
    while (e[j].flags != 0x103) {
        status = _A_EncodeElement(ctx, &e[j], items, &fieldName);
        if (status != 0)
            return _A_ConstructFieldName(status, e, fieldName, (unsigned int)-1, out);
        _A_GetElementEntryCount(&count, &e[j]);
        j = j + count;
    }
    if (flags == 49 || (flags & 0x3020) == 0x3020)
        marker = &_A_EndConstructedSet;
    else
        marker = 0;
    status = ASN_AddElementPointer(ctx, 0x103, 0, marker, 0);
    if (status != 0)
        return _A_ConstructFieldName(status, e, fieldName, (unsigned int)-1, out);
    goto done;
    }

    /* The outermost call writes everything out: an open-ended container's end, then the queued values. */
done:
    if (savedCount == 0) {
        if (ctx->count != 0) {
            if (ctx->elements[ctx->count - 1]->tag == 0x103) {
                status = _A_CloseConstructed(ctx);
                if (status != 0)
                    return _A_ConstructFieldName(status, e, fieldName, (unsigned int)-1, out);
            }
        }
        status = _A_FinishEncode(ctx);
        if (status != 0)
            return _A_ConstructFieldName(status, e, fieldName, (unsigned int)-1, out);
    }
    return 0;
}

/* Packs one value: the kind number (and extra kind bytes, when it needs them), then the length in the shortest form (1
   byte under 128; else a byte 0x81 to 0x84 and the length in 1 to 4 bytes, high byte first), then, when given, the
   value's bytes. With no memory given it only works out the size in bytes. Out: 0, with the size; or the no-room error
   when the memory given is too small.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int _A_EncodeType(unsigned char *buf, unsigned int *outLen, unsigned int size,
                   unsigned int type, unsigned char *contBytes, void *data, unsigned int len)
{
    unsigned int i;
    int lenBytes;
    int shortForm;

    i = 0;
    if ((type & 0x1f) == 0x1f) {
        while (contBytes[i] & 0x80)
            i++;
        i++;
    }

    shortForm = (len < 128);
    if (shortForm)
        lenBytes = 1;
    else if (len < 256)
        lenBytes = 2;
    else if (len <= 0xffff)
        lenBytes = 3;
    else if (len <= 0xffffff)
        lenBytes = 4;
    else
        lenBytes = 5;

    /* The size: the kind byte and its extra bytes, the length bytes, and the value's bytes when given. */
    *outLen = i + lenBytes + 1;
    if (data != 0)
        *outLen += len;

    if (buf == 0)
        return 0;
    if (size < *outLen)
        return BER_ERR_OUTPUT_LEN;

    *buf++ = (unsigned char)type;

    if ((type & 0x1f) == 0x1f) {
        T_memcpy(buf, contBytes, i);
        buf += i;
    }

    if (shortForm) {
        *buf++ = (unsigned char)len;
    } else if (len < 256) {
        *buf++ = 0x81;
        *buf++ = (unsigned char)len;
    } else if (len <= 0xffff) {
        *buf++ = 0x82;
        *buf++ = (unsigned char)(len >> 8);
        *buf++ = (unsigned char)len;
    } else if (len <= 0xffffff) {
        *buf++ = 0x83;
        *buf++ = (unsigned char)(len >> 16);
        *buf++ = (unsigned char)(len >> 8);
        *buf++ = (unsigned char)len;
    } else {
        *buf++ = 0x84;
        *buf++ = (unsigned char)(len >> 24);
        *buf++ = (unsigned char)(len >> 16);
        *buf++ = (unsigned char)(len >> 8);
        *buf++ = (unsigned char)len;
    }

    if (data != 0)
        T_memcpy(buf, data, len);
    return 0;
}

/* Starts a container in a packing job. When an entry inside it is marked to be written as it comes (0x4000), its length
   cannot be known ahead, so the header is written to the output at once, open-ended (kind, then 0x80); otherwise a
   start mark is queued and the header is written once everything inside has been measured. Out: 0, or the write's error
   number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int _A_EmitHeader(AsnEncodeCtx *ctx, int tag, AsnTemplateEntry *e)
{
    unsigned char hdr[2];
    int count;
    unsigned int i;
    AsnOutStream *stream;

    _A_GetElementEntryCount(&count, e);
    for (i = 0; i < count; i++) {
        if (e[i].flags & 0x4000)
            break;
    }
    if (i < count) {
        hdr[0] = tag;
        hdr[1] = 0x80;
        stream = ctx->stream;
        return stream->vtbl->write(stream, hdr, 2);
    }
    return ASN_AddElementPointer(ctx, tag, 0, &_A_BeginConstructed, 0);
}

/* Ends an open-ended container by writing the two 0 bytes that close it, once only its closing mark is left in the
   packing job's queue. Out: 0, or the write's error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int _A_CloseConstructed(AsnEncodeCtx *ctx)
{
    AsnOutStream *stream;

    if (ctx->count == 1) {
        stream = ctx->stream;
        ctx->count = 0;
        return stream->vtbl->write(stream, a_encdec__A_EndOfContents, 2);
    }
    return 0;
}

/* Finishes a packing job: measures the queued values, makes the working memory bigger when they need more room (wiping
   the old memory first), writes them all into it and to the output, and empties the job for its next use. Out: 0, or an
   error number (out of memory, say).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int _A_FinishEncode(AsnEncodeCtx *ctx)
{
    unsigned int len;
    unsigned int idx;
    int status;
    AsnOutStream *stream;

    if (ctx->count == 0)
        return 0;
    status = _A_GetElementLen(&len, &idx, ctx->elements);
    if (status != 0)
        return status;
    if (len > ctx->elemSize) {
        if (ctx->buffer != 0)
            T_memset(ctx->buffer, 0, ctx->elemSize);
        ctx->buffer = T_realloc(ctx->buffer, len);
        if (ctx->buffer == 0)
            return BER_ERR_ALLOC;
        ctx->elemSize = len;
    }
    _A_ConstructElement(ctx->buffer, &len, len, &idx, ctx->elements,
                        ctx->count - 1);
    U_MemPoolReset(ctx->pool, 1);
    ctx->count = 0;
    stream = ctx->stream;
    return stream->vtbl->write(stream, ctx->buffer, len);
}
