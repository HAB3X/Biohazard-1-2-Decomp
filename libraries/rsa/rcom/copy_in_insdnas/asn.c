// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > asn.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (asn.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/asn.c
/* This overlay's C already defines these under their address names. */
#define T_free func_006C8E58

/*
 * The encoding context of the ASN.1 engine of BSAFE: the element list the encoders fill
 * (ASN_AddElement), its measurement and serialization, the field names of the error messages and the
 * helpers that walk a template.
 */
#include "rcom/bsafe.h"
#include "rcom/asn.h"
#include "rcom/berder.h"
#include "rcom/umempool.h"

/* Elements: tag bit 0x800 says that the element continues in the next one, 0x103 closes a
 * constructed value, (tag & 0x1FF) == 0x100 is an element without header. */

/* Adds one item to a packing job, copying its contents into the job's own memory (or just keeping the address when
   no size is given). Out: 0, or an error when memory runs out.
   Name: RCOM's own name, from its published source (asn.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Adds one item to a packing job's list without copying its contents. The list grows 10 places at a time. Out: 0; an
   error when a large kind number comes without its extra bytes, or memory runs out.
   Name: RCOM's own name, from its published source (asn.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Finds the first entry of a template whose value place (`valueIndex`, where its value goes in the caller's list)
   is the given number, looking at every entry of the template, nested ones included; gives the entry, or 0. (The
   input is named `tag`, but the code compares it with the value place.)
   Name: RCOM's own name, from its published source (asn.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void ASN_GetSubTemplate(AsnTemplateEntry *tmpl, int tag, AsnTemplateEntry **out)
{
    int count;
    unsigned int i;

    _A_GetElementEntryCount(&count, tmpl);
    for (i = 0; i < (unsigned int)count; i++) {
        if (tmpl[i].valueIndex == tag) {
            *out = &tmpl[i];
            return;
        }
    }
    *out = 0;
}

/* Says whether text uses only the characters the "printable string" kind allows: letters, digits, space and a few
   punctuation marks. Out: 1 when it does.
   Name: RCOM's own name, from its published source (asn.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Counts how many template entries make up one top-level item, following containers down to their ends.
   Name: RCOM's own name, from its published source (asn.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Works out the packed length of one top-level item in a packing job, with everything inside it and its header. Out:
   0, or an error when the sum is too large.
   Name: RCOM's own name, from its published source (asn.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Writes one item and everything inside it into memory backwards, from the end, so that each header, whose length is
   only known after its contents, lands in front of them. Inside a "set", each new member is moved to its sorted
   place, as the strict packing rules require.
   Name: RCOM's own name, from its published source (asn.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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
encode:
        _A_EncodeType(0, &sublen, 0, elems[j]->tag, elems[j]->tagBytes, 0, *lenOut);
        _A_EncodeType(base + size - (*lenOut + sublen), &sublen, sublen, elems[j]->tag,
                      elems[j]->tagBytes, 0, *lenOut);
        *lenOut += sublen;
    }
}

/* Finds where a new member belongs in a "set" whose members are kept sorted by their packed bytes. Out: 0 with the
   place, or an error from reading a member.
   Name: RCOM's own name, from its published source (asn.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Works out the whole length of an open-ended item (header, contents and end marker) by reading through its contents
   to the two zero bytes that end it. Out: 0, or an error.
   Name: RCOM's own name, from its published source (asn.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Keeps the name of the item whose packing failed, freeing any earlier one; the job now owns the text.
   Name: RCOM's own name, from its published source (asn.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void ASN_SetEncodeFieldName(AsnEncodeCtx *ctx, char *name)
{
    if (ctx->encodeFieldName != 0)
        T_free(ctx->encodeFieldName);
    ctx->encodeFieldName = name;
}

/* Keeps the name of the item whose unpacking failed, freeing any earlier one.
   Name: RCOM's own name, from its published source (asn.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void ASN_SetDecodeFieldName(BER_ELEMENT *item, char *name)
{
    if (item->decodeFieldName != 0)
        T_free(item->decodeFieldName);
    item->decodeFieldName = name;
}

/* Builds the full name of a failing item for an error report, such as "certificate[2].serial", by putting the
   present level's name (and place number, if any) in front of what the levels below gave. Out: the status it was
   given, passed through.
   Name: RCOM's own name, from its published source (asn.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Removes the first part of a dotted name in place ("a.b.c" becomes "b.c"); a name with no dot is freed.
   Name: RCOM's own name, from its published source (asn.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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
