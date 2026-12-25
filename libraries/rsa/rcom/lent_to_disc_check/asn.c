// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > asn.c */
/* NETDNAS.BIN and NETHTTP.BIN: the packing job's queue and the template helpers, from RSA's scrambling library (BSAFE).
   Packing (DER, the strict standard way) writes each value as a header (a kind number, then its length in bytes) and
   then its bytes. A packing job first queues the values (each with its kind, its bytes and their length), then measures
   them and writes them out; a container (a value that holds others: a list, kind 48, or a set, kind 49) is queued as a
   start mark, its values, and a closing mark (0x103). A packing template is a list of entries, one per value a message
   holds. On failure the routines build the failing value's name, such as "certificate[2].serial", for the error report.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/asn.c
#include "rcom/bsafe.h"
#include "rcom/asn.h"
#include "rcom/berder.h"
#include "rcom/umempool.h"


struct MemPool;


/* Queued values: kind mark 0x800 says the value goes on in the next one; 0x103 closes a container; kind 0x100 (in
   the low 9 bits) is bytes that are already packed, header and all. */

/* Fixed values: the packed "nothing" value (the bytes 05 00) that RSA public keys give as their settings, and the
   empty value the caller puts in a value's place to say "not in this message" (unpacking checks for it by its place
   in memory). */

extern unsigned char asn_nullEncoding[];
extern ITEM ASN_NullEncoding;
extern ITEM ASN_NoEncoding;

extern char _A_BeginConstructed;
extern char _A_EndConstructedSet;


/* Queues one value in a packing job, copying its bytes into memory from the job's memory pool (the list of blocks the
   job takes, given back together), or keeping only their place when no size is given. Out: 0, or the out-of-memory
   error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_AddElement(AsnEncodeCtx *ctx, int tag, unsigned char *tagBytes, void *data, unsigned int size)
{
    void *buf;
    int status;

    if (size != 0) {
        status = U_MemPoolMallocAndCopy(ctx->pool, size, data, &buf);
        if (status != 0)
            return BER_ERR_ALLOC;
    } else {
        buf = data;
    }
    return ASN_AddElementPointer(ctx, tag, tagBytes, buf, size);
}


/* Queues one value in a packing job's list without copying its bytes: notes their place, their size, the kind and the
   extra kind bytes. A kind of 31 (one that goes on in extra bytes) must come with them. The list grows 10 places at a
   time. Out: 0; the bad-value error for a kind of 31 with no extra bytes; or the out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_AddElementPointer(AsnEncodeCtx *ctx, int tag, unsigned char *tagBytes, void *data, unsigned int size)
{
    unsigned int newCap;
    unsigned int newBytes;
    AsnElement **newArr;
    AsnElement *p;

    if (tag == 31) {
        if (tagBytes == 0)
            return BER_ERR_DATA;
    }

    if (ctx->count >= ctx->capacity) {
        newCap = ctx->capacity + 10;
        newBytes = newCap << 2;
        if (newBytes < (ctx->capacity << 2))
            return BER_ERR_ALLOC;
        newArr = T_malloc(newBytes);
        if (newArr == 0)
            return BER_ERR_ALLOC;
        T_memset(newArr, 0, newBytes);
        T_memcpy(newArr, ctx->elements, ctx->capacity << 2);
        T_free(ctx->elements);
        ctx->elements = newArr;
        if (ctx->capacity < newCap) {
            do {
                p = T_malloc(sizeof(AsnElement));
                ctx->elements[ctx->capacity] = p;
                if (p == 0)
                    return BER_ERR_ALLOC;
                ctx->capacity = ctx->capacity + 1;
            } while (ctx->capacity < newCap);
        }
    }

    ctx->elements[ctx->count]->data = data;
    ctx->elements[ctx->count]->size = size;
    ctx->elements[ctx->count]->tag = tag;
    ctx->elements[ctx->count]->tagBytes = tagBytes;
    ctx->count = ctx->count + 1;
    return 0;
}

/* Looks through the top level of a packing template (not into its containers) for the first entry whose value place
   (where its value goes in the caller's list) equals the number given; the code calls the number tag. Out: the entry,
   or nothing when there is none.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void ASN_GetSubTemplate(AsnTemplateEntry *tmpl, int tag, AsnTemplateEntry **out)
{
    int count;
    unsigned int i;

    _A_GetElementEntryCount(&count, tmpl);
    i = 0;
    if (count == 0)
        goto notfound;
    do {
        if (tmpl[i].valueIndex == tag) {
            *out = &tmpl[i];
            return;
        }
        i++;
    } while (i < (unsigned int)count);
notfound:
    *out = 0;
}

/* Says whether text uses only the characters the printable-text kind allows: the letters A to Z and a to z, the digits,
   space, and ' ( ) + , - . / : = ? (the code checks the run from ' to : without *). Out: 1 when it does (also for no
   text), 0 when not.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_IsPrintableString(char *data, unsigned int len)
{
    unsigned int i;
    unsigned char c;

    if (len == 0)
        goto valid;
    i = 0;
    do {
        c = data[i];
        if ((unsigned char)(c - 65) < 26) {
            i++;
            continue;
        }
        if ((unsigned char)(c - 97) < 26) {
            i++;
            continue;
        }
        if (c == ' ') {
            i++;
            continue;
        }
        if ((unsigned char)(c - 39) < 20 && c != '*') {
            i++;
            continue;
        }
        if (c == '=') {
            i++;
            continue;
        }
        if (c == '?') {
            i++;
            continue;
        }
        return 0;
    } while (i < len);
valid:
    return 1;
}

/* Counts how many template entries make up one top-level value: one for a plain value, or a container's entry with all
   the entries inside it down to its closing mark. Out (in the caller's place): the count.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void _A_GetElementEntryCount(int *outCount, AsnTemplateEntry *entries)
{
    unsigned int flags;
    unsigned int masked;
    int depth;
    int i;

    *outCount = 0;
    depth = 0;
    for (;;) {
        i = *outCount;
        flags = entries[i].flags;
        *outCount = i + 1;
        masked = flags & 0xffff75ff;
        if (flags & 0x20) {
            if ((masked - 48) < 2)
                depth++;
            else if ((flags & 0x1400) == 0x1000)
                depth++;
            else
                continue;
        } else if (masked == 0x103)
            depth--;
        if (depth <= 0)
            break;
    }
}

/* Works out the packed length in bytes of the first queued value in a packing job, with everything inside it and its
   header: for a container, the lengths of its values added up (calling itself); for a plain value, its bytes (and any
   pieces before it marked "goes on"). Also gives how many queued places it used. Out: 0, or 2050 (0x802) when the sum
   runs past the largest number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int _A_GetElementLen(unsigned int *lenOut, unsigned int *idxOut,
                     AsnElement **elems)
{
    unsigned int i;
    unsigned int sublen;
    unsigned int subcount;
    int rc;

    *lenOut = 0;
    if (elems[0]->data == &_A_BeginConstructed) {
        i = 1;
        while (elems[i]->tag != 0x103) {
            rc = _A_GetElementLen(&sublen, &subcount, &elems[i]);
            if (rc != 0)
                return rc;
            *lenOut += sublen;
            if (*lenOut < sublen)
                return 0x802;
            i += subcount;
        }
        *idxOut = i + 1;
    } else {
        i = 0;
        if (elems[0]->tag & 0x800) {
            do {
                *lenOut += elems[i]->size;
                if (*lenOut < elems[i]->size)
                    return 0x802;
                i++;
            } while (elems[i]->tag & 0x800);
        }
        *lenOut += elems[i]->size;
        if (*lenOut < elems[i]->size)
            return 0x802;
        *idxOut = i + 1;
        if ((elems[i]->tag & 0x1ff) == 0x100)
            return 0;
    }
    _A_EncodeType(0, &sublen, 0, elems[0]->tag, elems[0]->tagBytes, 0, *lenOut);
    *lenOut += sublen;
    if (*lenOut < sublen)
        return 0x802;
    return 0;
}

/* Writes one queued value and everything inside it into memory backwards, from the end, so each header, whose length is
   only known once its contents are written, can go in front of them. Inside a set, each value written is moved to its
   sorted place (sets are sorted by their packed bytes, as the strict rules want). Out (in the caller's places): the
   length written and how many queued places it used.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void _A_ConstructElement(char *base, unsigned int *lenOut, unsigned int size,
                         unsigned int *idxOut, AsnElement **elems, unsigned int i)
{
    unsigned int sublen;
    unsigned int subcount;
    unsigned int pos;
    unsigned int j;
    AsnElement **p;

    pos = 0;
    *lenOut = 0;
    /* A container (its closing mark is at i): write its values from the last back to its start mark, sorting each
       into place inside a set, then its header below. */
    if (elems[i]->tag == 0x103) {
        j = i - 1;
        while (elems[j]->data != &_A_BeginConstructed) {
            _A_ConstructElement(base, &sublen, size - *lenOut, &subcount, elems, j);
            if (elems[i]->data == &_A_EndConstructedSet) {
                _A_FindPositionInSet(&pos, base + size - (*lenOut + sublen), sublen,
                                     base + size - *lenOut, *lenOut);
                if (pos != 0) {
                    T_memmove(base + size - (*lenOut + sublen), base + size - *lenOut, pos);
                    _A_ConstructElement(base + size - (*lenOut + sublen) + pos, &sublen,
                                        sublen, &subcount, elems, j);
                }
            }
            *lenOut += sublen;
            j -= subcount;
        }
        *idxOut = (i - j) + 1;
        goto encode;
    }
    /* A plain value: copy its bytes to the end, then any earlier pieces of it (marked "goes on") in front. */
    j = i;
    T_memcpy(base + size - elems[i]->size, elems[i]->data, elems[i]->size);
    *lenOut += elems[i]->size;
    if (j != 0 && (elems[i-1]->tag & 0x800)) {
        p = &elems[i];
        do {
            p--;
            T_memcpy(base + size - (*lenOut + p[0]->size), p[0]->data, p[0]->size);
            j--;
            *lenOut += p[0]->size;
        } while (j != 0 && (p[-1]->tag & 0x800));
    }
    *idxOut = (i - j) + 1;
    if ((elems[j]->tag & 0x1ff) != 0x100) {
        /* The header (kind and length) goes in front, unless the bytes were already packed (kind 0x100). */
encode:
        _A_EncodeType(0, &sublen, 0, elems[j]->tag, elems[j]->tagBytes, 0, *lenOut);
        _A_EncodeType(base + size - (*lenOut + sublen), &sublen, sublen, elems[j]->tag,
                      elems[j]->tagBytes, 0, *lenOut);
        *lenOut += sublen;
    }
}

/* Finds where a new value belongs among a set's packed values, which are kept sorted by their bytes (a shorter value
   that matches a longer one's start goes first). Out: 0, with the place in bytes (the end when it goes last); or the
   header reader's error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int _A_FindPositionInSet(unsigned int *outPos, void *target, unsigned int targetLen,
                          unsigned char *data, unsigned int totalLen)
{
    unsigned int pos;
    unsigned int recognized;
    unsigned int decodedType;
    unsigned int scratch3;
    ITEM out;
    int status;
    int cmp;
    unsigned int cmpLen;

    pos = 0;
    while (pos < totalLen) {
        status = _A_DecodeType(&recognized, &decodedType, &scratch3, &out,
                                data + pos, totalLen - pos);
        if (status != 0)
            return status;

        cmpLen = (targetLen < recognized) ? targetLen : recognized;
        cmp = T_memcmp(target, data + pos, cmpLen);

        if (cmp < 0 || (cmp == 0 && targetLen < recognized)) {
            *outPos = pos;
            return 0;
        }
        pos += recognized;
    }

    *outPos = totalLen;
    return 0;
}


/* Works out the whole length in bytes of an open-ended value (one that gives no length and ends with two 0 bytes):
   reads its values one by one, calling itself for each, until it reaches the two 0 bytes, and adds its header and the
   end mark. A value that gives a length just has it read. Out: 0, or the header reader's error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int _A_GetIndefiniteElementLen(unsigned int *outLen, unsigned char *data, unsigned int maxlen)
{
    unsigned int tag;
    unsigned int hdrExtra;
    ITEM content;
    unsigned int pos;
    unsigned int step;
    unsigned int subLen;
    int status;

    status = _A_DecodeType(outLen, &tag, &hdrExtra, &content, data, maxlen);
    if (status != 0)
        return status;
    if (*outLen != 0)
        return 0;

    pos = 0;
    step = hdrExtra + 4;

    while (content.data[pos] != 0 || content.data[pos + 1] != 0) {
        status = _A_GetIndefiniteElementLen(&subLen, content.data + pos, maxlen - (pos + step));
        if (status != 0)
            return status;
        pos += subLen;
    }

    *outLen = pos + step;
    return 0;
}

/* Keeps the name of the value whose packing failed, for the error report, freeing any name kept before; the job now
   owns the text and frees it later.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void ASN_SetEncodeFieldName(AsnEncodeCtx *ctx, char *name)
{
    if (ctx->encodeFieldName != 0)
        T_free(ctx->encodeFieldName);
    ctx->encodeFieldName = name;
}

/* Keeps the name of the value whose unpacking failed, for the error report, freeing any name kept before.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void ASN_SetDecodeFieldName(BER_ELEMENT *item, char *name)
{
    if (item->decodeFieldName != 0)
        T_free(item->decodeFieldName);
    item->decodeFieldName = name;
}

/* Builds the full name of a failing value for an error report, such as certificate[2].serial: puts this level's name
   (and its place number in a list, in square brackets, when it has one) in front of the name the levels below gave,
   joined by a dot. An entry with no name passes the name below on as it is. Out: the status it was given, passed
   through (the name goes in the caller's place, or nothing when memory runs out).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int _A_ConstructFieldName(int status, AsnTemplateEntry *ctx, char *name,
                          unsigned int index, char **out)
{
    unsigned int extra;
    unsigned int v;
    unsigned int nlen;
    unsigned int tlen;
    unsigned int pos;
    char *buf;

    if (ctx->name == 0)
        buf = name;
    else {
        if (index == (unsigned int)-1)
            extra = 0;
        else {
            extra = 3;
            v = index;
            while (v >= 11) {
                extra++;
                v = v / 10;
            }
        }
        if (extra != 0)
            _A_StripFirstField(&name);
        tlen = 0;
        if (name != 0)
            tlen = T_strlen(name) + 1;
        nlen = T_strlen(ctx->name);
        pos = nlen + extra;
        buf = T_realloc(name, pos + tlen + 1);
        if (buf == 0) {
            *out = 0;
            return status;
        }
        if (tlen != 0) {
            T_memmove(buf + nlen + extra + 1, buf, tlen + 1);
            buf[pos] = '.';
        } else
            buf[pos] = 0;
        T_memcpy(buf, ctx->name, nlen);
        if (index != (unsigned int)-1) {
            extra--;
            buf[nlen + extra] = ']';
            do {
                extra--;
                buf[nlen + extra] = index % 10 + '0';
                index = index / 10;
            } while (index != 0);
            buf[nlen] = '[';
        }
    }
    *out = buf;
    return status;
}

/* Takes the first part off a dotted name where it lies (a.b.c becomes b.c), because the level that built it adds its
   own; a name with no dot is freed, leaving no name.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void _A_StripFirstField(char **p)
{
    unsigned int i;

    if (*p == 0)
        return;
    for (i = 0; (*p)[i] != '.' && (*p)[i] != '\0'; i++)
        ;
    if ((*p)[i] == '\0') {
        T_free(*p);
        *p = 0;
    } else {
        i++;
        T_memmove(*p, *p + i, T_strlen(*p + i) + 1);
    }
}
