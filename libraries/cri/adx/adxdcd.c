// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxdcd.c */
/* CRI ADX: reading headers and decoding 4-bit blocks.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxdcd.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a sound value (a sample) is one
   measurement of the sound wave (tens of thousands make a second); a channel is one track of a sound, such as the left
   or the right; a header is the short description at the front of a sound file (its rate, channels, loop points and so
   on); the decoder (unpacker) turns packed sound data back into sound values; a loop is a stretch of a sound that plays
   again and again, as music does; a scrambled sound needs its key text to unpack, a guard against copying.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxdcd.h"
#include "cri/string_2.h"

/* match: the test of both limits first; with a plain if and else if the block decoders come out shorter. */
#define ADX_CLAMP16(v) \
    if ((v) > 32767 || (v) < -32768) { \
        if ((v) < -32768) { \
            (v) = -32768; \
        } else if ((v) > 32767) { \
            (v) = 32767; \
        } \
    }

/* ADX files store each number highest byte first; the console reads two or four bytes lowest byte first. These
   turn the bytes round (SWAP16, SWAP32) or read a number at byte `o` the file's way round (RD16, RD32). */
#define SWAP16(x) (((x) >> 8) | (((x) << 8) & 0xFF00))
#define RD16(b, o) (((*(short *)((b) + (o)) >> 8) & 0xFF) | ((*(short *)((b) + (o)) << 8) & 0xFF00))
#define SWAP32(x) (((unsigned int)(x) >> 24) | ((x) << 24) | ((((x) << 8) & 0xFF0000) | (((x) >> 8) & 0xFF00)))
#define RD32(b, o) SWAP32(*(int *)((b) + (o)))

extern const int adx_nibble_tbl[16];      /* a 4-bit value with its sign */
extern int adx_decode_output_mono_flag;
extern char D_0021B860[];

/* Looks through data for the two-byte mark that starts an ADX header (0x80 then 0x00), on even positions only. In:
   `buf`, `size`, the data and its length in bytes; `pos`, where to put the mark's position. Out: 0 when found, -1 when
   not. The sound player calls it in "end to end" mode to find the next file's header (adxt_nlp_trap_entry).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdcd.c ADX_ScanInfoCode
int ADX_ScanInfoCode(unsigned char *buf, int size, short *pos) {
    int i;
    int found;
    int code;

    found = 0x7FFFFFFF;
    /* The mark's two bytes, 0x80 then 0x00, read lowest byte first, are the number 0x0080.
       match: the mark is compared through a local; with the constant in the loop registers differ */
    code = 0x80;
    for (i = 0; i < size - 1; i += 2) {
        if (*(short *)(buf + i) == code) {
            if (i < found) {
                found = i;
            }
            break;
        }
    }
    if (found != 0x7FFFFFFF) {
        *pos = found;
        return 0;
    }
    *pos = 0;
    return -1;
}

/* Says whether data is a real ADX sound: it must start with the ADX mark (0x80 then 0x00) and its header must end with
   the text "(c)CRI". The code also asks for at least 32,768 bytes in hand. In: `hdr`, `size`; `ofst`, where to put
   where the sound data starts, in bytes. Out: 1 when it is ADX. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdcd.c ADX_IsAdxFmt
int ADX_IsAdxFmt(unsigned char *hdr, int size, short *ofst) {
    int hdrlen;
    int copyright;

    if (size < 16) {
        return 0;
    }
    if ((hdr[1] | (hdr[0] << 8)) != 0x8000) {
        return 0;
    }
    hdrlen = ((hdr[2] << 8) | hdr[3]) + 4;
    /* the six copyright bytes end the header, just before the data */
    copyright = hdrlen - 6;
    if (size < 0x8000) {
        return 0;
    }
    if (memcmp(hdr + copyright, D_0021B860 /* "(c)CRI" */, 6) != 0) {
        return 0;
    }
    if (ofst != 0) {
        *ofst = hdrlen;
    }
    return 1;
}

/* Reads the fixed first 16 bytes of an ADX header: where the sound data starts (in bytes), the kind of packing
   (`type`), the block size in bytes, the bits (the smallest units of data: 8 make a byte) for each sound value, the
   channels, the rate (sound values a second) and the total length in sound values. How many sound values a block holds
   is worked out from these. Out: 0; -1 when more of the header is needed; -2 when the data does not start with the ADX
   mark. The unpacker calls it when a sound starts (ADXB_DecodeHeaderAdx); the movie player's sound part asks it too
   (ADXT_IsHeader).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeInfo
int ADX_DecodeInfo(unsigned char *hdr, int len, short *ofst, signed char *type, signed char *bps,
                   signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl) {
    if (len < 16) {
        return -1;
    }
    if ((hdr[1] | (hdr[0] << 8)) != 0x8000) {
        return -2;
    }
    *ofst = ((hdr[2] << 8) | hdr[3]) + 4;
    *type = hdr[4];
    *blklen = hdr[5];
    *bps = hdr[6];
    *nch = hdr[7];
    *sfreq = (hdr[8] << 24) | (hdr[9] << 16) | (hdr[10] << 8) | hdr[11];
    *nsmpl = (hdr[12] << 24) | (hdr[13] << 16) | (hdr[14] << 8) | hdr[15];
    if (*bps == 0) {
        *blksmpl = 0;
    } else {
        *blksmpl = (*blklen * 8 - 16) / *bps;
    }
    return 0;
}

/* Reads the sound's cutoff frequency from an ADX header (bytes 16 and 17), from which the unpacker's two guess weights
   are worked out (see convjobs.c). The header's length (bytes 2 and 3: the bytes after the first 4) must be at least
   14, so the header reaches that far. Out: 0; -1 when more of the header is needed; -2 when the data does not start
   with the ADX mark. The unpacker calls it when it reads an ADX header (ADXB_DecodeHeaderAdx).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeInfoExADPCM2
int ADX_DecodeInfoExADPCM2(unsigned char *hdr, int size, short *cof) {
    const unsigned short *words = (const unsigned short *)hdr;
    if (size < 18) {
        return -1;
    }
    if ((unsigned short)SWAP16(words[0]) != 0x8000) {
        return -2;
    }
    if ((short)((words[1] << 8) & 0xFF00 | hdr[3]) < 14) {
        return -1;
    }
    *cof = SWAP16(words[8]);
    return 0;
}

/* Reads an ADX header's version number (byte 18) and its flags byte (byte 19: a byte of yes/no settings, one of which
   says whether the sound is scrambled with a key). Out: 0; -1 when more of the header is needed; -2 when the data does
   not start with the ADX mark. The unpacker calls it when it reads an ADX header; the other header readers here call it
   first.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeInfoExVer
int ADX_DecodeInfoExVer(unsigned char *hdr, int size, unsigned char *ver, unsigned char *flag) {
    const unsigned short *words = (const unsigned short *)hdr;
    if (size < 20) {
        return -1;
    }
    if ((unsigned short)SWAP16(words[0]) != 0x8000) {
        return -2;
    }
    if ((short)((words[1] << 8) & 0xFF00 | hdr[3]) < 16) {
        return -1;
    }
    *ver = hdr[18];
    *flag = hdr[19];
    return 0;
}

/* Reads the two starting sound values of each channel from an ADX header (bytes 24 to 31), which the unpacking formula
   begins from. Headers before version 4 do not carry them; they are then 0. Out: 0; -1 on any failure. (A failure of
   the version reader, even its -2 for "not ADX", is turned into -1 here, so the -2 written further down can never be
   given.) The unpacker calls it when it reads an ADX header.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeInfoExIdly
int ADX_DecodeInfoExIdly(unsigned char *hdr, int size, unsigned short *dly1, unsigned short *dly2) {
    const unsigned short *words = (const unsigned short *)hdr;
    unsigned char ver;
    unsigned char flag;

    if (ADX_DecodeInfoExVer(hdr, size, &ver, &flag) != 0) {
        return -1;
    }
    if (ver >= 4) {
        if (size < 32) {
            return -1;
        }
        if ((unsigned short)SWAP16(words[0]) != 0x8000) {
            return -2;
        }
        if ((short)((words[1] << 8) & 0xFF00 | hdr[3]) < 28) {
            return -1;
        }
        dly1[0] = SWAP16(words[12]);
        dly2[0] = SWAP16(words[13]);
        dly1[1] = SWAP16(words[14]);
        dly2[1] = SWAP16(words[15]);
    } else {
        dly2[1] = 0;
        dly1[1] = 0;
        dly2[0] = 0;
        dly1[0] = 0;
    }
    return 0;
}

/* Reads the loop details from an ADX header: where the loop starts and ends, in sound values and in bytes, and how many
   values were added in front. Version 4 headers keep them 12 bytes further on (from byte 32, so the header must be 60
   bytes long); every other version from byte 20 (a header of 48 bytes). Out: 0; -1 when more of the header is needed;
   -2 when the data is not ADX or the sound has no single loop. The unpacker calls it when it reads an ADX header.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeInfoExLoop
int ADX_DecodeInfoExLoop(unsigned char *hdr, int size, int *ins_nsmpl, short *nloop, short *type, int *spos, int *sofst,
                         int *epos, int *eofst) {
    const unsigned short *words = (const unsigned short *)hdr;
    unsigned char ver;
    unsigned char flag;
    int ret;
    int need;
    int pos;

    /* Step 1. Read the version, which decides where the loop details sit and how long the header must be. */
    *nloop = 0;
    ret = ADX_DecodeInfoExVer(hdr, size, &ver, &flag);
    if (ret != 0) {
        return ret;
    }
    need = 48;
    if (ver == 4) {
        need = 60;
    }
    if (size < need) {
        return -1;
    }
    if ((unsigned short)SWAP16(words[0]) != 0x8000) {
        return -2;
    }
    if ((short)((words[1] << 8) & 0xFF00 | hdr[3]) < need - 4) {
        return -1;
    }
    /* Step 2. Read the details, stored highest byte first. Only a sound with exactly one loop is accepted. */
    pos = 20;
    if (ver == 4) {
        pos = 32;
    }
    *ins_nsmpl = (short)RD16(hdr, pos);
    pos += 2;
    *nloop = RD16(hdr, pos);
    pos += 2;
    if (*nloop != 1) {
        return -2;
    }
    pos += 2;
    *type = RD16(hdr, pos);
    pos += 2;
    *spos = RD32(hdr, pos);
    pos += 4;
    *sofst = RD32(hdr, pos);
    pos += 4;
    *epos = RD32(hdr, pos);
    pos += 4;
    *eofst = RD32(hdr, pos);
    return 0;
}

/* Reads the length of the block that ends an ADX sound (it starts with the mark 0x8001: the bytes 0x80 then 0x01). Out:
   0; -1 when there is too little data; -2 when the mark is not there. The decoder and the sound player call it when
   they meet that block (adxsjd_decexec_start, adxt_nlp_trap_entry).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeFooter
int ADX_DecodeFooter(unsigned char *hdr, int size, short *ofst) {
    const unsigned short *words = (const unsigned short *)hdr;
    if (size < 16) {
        return -1;
    }
    if ((unsigned short)SWAP16(words[0]) != 0x8001) {
        return -2;
    }
    *ofst = ((words[1] << 8) & 0xFF00 | hdr[3]) + 4;
    return 0;
}

/* Works out how long an ADX header must be made so that the sound data after it starts on a whole unit of `blk` bytes.
   In: `type`, 0 for the shorter kind of header; `len`, extra length in bytes; `ofst`, the bytes that come before the
   header; `blk`, the unit. The code adds 33 bytes for the shorter kind and 57 for the other before it rounds up to the
   unit. The ADX packer (used to make ADX files, not to play them) calls it (ADXSJE_Create, ADXSJE_CalcLpInfo).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdcd.c ADX_CalcHdrInfoLen
int ADX_CalcHdrInfoLen(int type, int len, int ofst, unsigned int blk) {
    if (type == 0) {
        return ((len + (ofst + blk) + 33) / blk) * blk - ofst;
    }
    return ((len + (ofst + blk) + 57) / blk) * blk - ofst;
}

/* Unpacks blocks of one-channel ADX sound into 16-bit sound values (2 bytes each, from -32,768 to 32,767), in
   whole-number arithmetic. Each block is 18 bytes: a 2-byte scale and 32 values of 4 bits. Every value is a guess from
   the two values before, plus the stored 4 bits times the scale. The scale may be scrambled with a key that changes
   from block to block. In: `ibuf`, `nblk`, the blocks; `obuf`, where the sound goes; `dly`, the two carried-over
   values, updated; `k0`, `k1`, the guess's weights; `seed`, `mul`, `add`, the key and how it steps. Out: the blocks
   done; fewer when the end-of-data mark is met. The expanding worker calls it for one-channel sound (ADXPD_ExecHndl).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeMono4
int ADX_DecodeMono4(unsigned char *ibuf, int nblk, short *obuf, short *dly, short k0, short k1,
                    unsigned short *seed, short mul, short add) {
    unsigned char *p;
    int i;
    int j;
    int hdr;
    int scale;
    int key;
    int b;
    int nib;
    int v;
    int d1;
    int d2;

    p = ibuf;
    /* Step 1. Take up the two carried-over values. */
    d1 = dly[0];
    d2 = dly[1];
    for (i = 0; i < nblk; i++) {
        /* Step 2. For each block: read the scale, its two bytes turned round (see SWAP16); a set top bit marks the
           end. Unscramble it and step the key (times `mul`, plus `add`, kept to 15 bits). */
        hdr = (short)(((*(short *)p & 0xFF00) >> 8) | ((*(short *)p << 8) & 0xFF00));
        if (hdr & 0x8000) {
            return i;
        }
        scale = ((hdr ^ *seed) & 0x1FFF) + 1;
        key = *seed * mul + add;
        *seed = key & 0x7FFF;
        p += 2;
        /* Step 3. For each byte, two values: the guess plus the 4 bits times the scale, kept within the 16-bit
           range. The weights are in 4,096ths, so `>> 12` divides the guess by 4,096. The first value is the byte's
           top 4 bits (shifted down, keeping the sign); the second its low 4 bits, given their sign by
           adx_nibble_tbl. */
        for (j = 0; j < 32; j += 2) {
            b = (signed char)*p;
            nib = b >> 4;
            p++;
            v = ((k0 * d1 + k1 * d2) >> 12) + nib * scale;
            ADX_CLAMP16(v);
            d2 = d1;
            d1 = v;
            *obuf++ = d1;
            b = adx_nibble_tbl[b & 0xF];
            v = ((k0 * d1 + k1 * d2) >> 12) + b * scale;
            ADX_CLAMP16(v);
            d2 = d1;
            d1 = v;
            *obuf++ = d1;
        }
    }
    /* Step 4. Keep the last two values for the next block. */
    dly[0] = d1;
    dly[1] = d2;
    return nblk;
}

/* Unpacks blocks of two-channel ADX sound and mixes the channels into one: each output value is left plus right, times
   0.7, written to both outputs. In: as ADX_DecodeMono4, with output and carried-over values for both channels. Out: the
   blocks done; fewer when the end-of-data mark is met. ADX_DecodeSte4 calls it when the "mono output" switch is on.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeSte4AsMono
int ADX_DecodeSte4AsMono(unsigned char *ibuf, int nblk, short *obufl, short *dlyl, short *obufr, short *dlyr,
                 short k0, short k1, unsigned short *seed, short mul, short add) {
    unsigned char *p;
    int i;
    int j;
    int n;
    int hdr;
    int scale_l;
    int scale_r;
    int key;
    int bl;
    int br;
    int nibl;
    int nibr;
    int v;
    int l1;
    int l2;
    int r1;
    int r2;

    /* Step 1. Take up each channel's two carried-over values. */
    p = ibuf;
    l1 = dlyl[0];
    l2 = dlyl[1];
    r1 = dlyr[0];
    r2 = dlyr[1];
    n = nblk / 2;
    /* Step 2. The channels' blocks alternate, 18 bytes each. Read and unscramble both scales, stepping the key after
       each; a set top bit in either marks the end. */
    for (i = 0; i < n; i++) {
        hdr = (short)(((*(short *)p & 0xFF00) >> 8) | ((*(short *)p << 8) & 0xFF00));
        if (hdr & 0x8000) {
            return i * 2;
        }
        scale_l = ((hdr ^ *seed) & 0x1FFF) + 1;
        key = (*seed * mul + add) & 0x7FFF;
        *seed = key;
        hdr = (short)(((*(short *)(p + 18) & 0xFF00) >> 8) | ((*(short *)(p + 18) << 8) & 0xFF00));
        if (hdr & 0x8000) {
            return i * 2;
        }
        scale_r = ((hdr ^ key) & 0x1FFF) + 1;
        *seed = (mul * key + add) & 0x7FFF;
        p += 2;
        /* Step 3. For each byte of each channel, two values: unpack both, mix, keep within range, and write. */
        for (j = 0; j < 32; j += 2) {
            bl = (signed char)p[0];
            nibl = bl >> 4;
            br = (signed char)p[18];
            nibr = br >> 4;
            p++;
            v = ((k0 * l1 + k1 * l2) >> 12) + nibl * scale_l;
            ADX_CLAMP16(v);
            l2 = l1;
            l1 = v;
            v = ((k0 * r1 + k1 * r2) >> 12) + nibr * scale_r;
            ADX_CLAMP16(v);
            r2 = r1;
            r1 = v;
            v = (l1 + r1) * 7 / 10;
            ADX_CLAMP16(v);
            *obufl++ = *obufr++ = v;
            bl = adx_nibble_tbl[bl & 0xF];
            br = adx_nibble_tbl[br & 0xF];
            v = ((k0 * l1 + k1 * l2) >> 12) + bl * scale_l;
            ADX_CLAMP16(v);
            l2 = l1;
            l1 = v;
            v = ((k0 * r1 + k1 * r2) >> 12) + br * scale_r;
            ADX_CLAMP16(v);
            r2 = r1;
            r1 = v;
            v = (l1 + r1) * 7 / 10;
            ADX_CLAMP16(v);
            *obufl++ = *obufr++ = v;
        }
        p += 18; /* past the right channel's block: the next pair starts after it */
    }
    /* Step 4. Keep each channel's last two values for the next block. */
    dlyl[0] = l1;
    dlyl[1] = l2;
    dlyr[0] = r1;
    dlyr[1] = r2;
    return nblk;
}

/* Unpacks blocks of two-channel ADX sound into two channels of 16-bit sound values (2 bytes each), in whole-number
   arithmetic. In: as ADX_DecodeMono4, with output and carried-over values for both channels. Out: the blocks done;
   fewer when the end-of-data mark is met. ADX_DecodeSte4 calls it when the "mono output" switch is off.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeSte4AsSte
int ADX_DecodeSte4AsSte(unsigned char *ibuf, int nblk, short *obufl, short *dlyl, short *obufr, short *dlyr,
                 short k0, short k1, unsigned short *seed, short mul, short add) {
    unsigned char *p;
    int i;
    int j;
    int n;
    int hdr;
    int scale_l;
    int scale_r;
    int key;
    int bl;
    int br;
    int nibl;
    int nibr;
    int v;
    int l1;
    int l2;
    int r1;
    int r2;

    /* Step 1. Take up each channel's two carried-over values. */
    p = ibuf;
    l1 = dlyl[0];
    l2 = dlyl[1];
    r1 = dlyr[0];
    r2 = dlyr[1];
    n = nblk / 2;
    /* Step 2. The channels' blocks alternate, 18 bytes each. Read and unscramble both scales, stepping the key after
       each; a set top bit in either marks the end. */
    for (i = 0; i < n; i++) {
        hdr = (short)(((*(short *)p & 0xFF00) >> 8) | ((*(short *)p << 8) & 0xFF00));
        if (hdr & 0x8000) {
            return i * 2;
        }
        scale_l = ((hdr ^ *seed) & 0x1FFF) + 1;
        key = (*seed * mul + add) & 0x7FFF;
        *seed = key;
        hdr = (short)(((*(short *)(p + 18) & 0xFF00) >> 8) | ((*(short *)(p + 18) << 8) & 0xFF00));
        if (hdr & 0x8000) {
            return i * 2;
        }
        scale_r = ((hdr ^ key) & 0x1FFF) + 1;
        *seed = (mul * key + add) & 0x7FFF;
        p += 2;
        /* Step 3. For each byte of each channel, two values: the guess plus the 4 bits times the scale, kept within
           range. */
        for (j = 0; j < 32; j += 2) {
            bl = (signed char)p[0];
            nibl = bl >> 4;
            br = (signed char)p[18];
            nibr = br >> 4;
            p++;
            v = ((k0 * l1 + k1 * l2) >> 12) + nibl * scale_l;
            ADX_CLAMP16(v);
            l2 = l1;
            l1 = v;
            v = ((k0 * r1 + k1 * r2) >> 12) + nibr * scale_r;
            ADX_CLAMP16(v);
            r2 = r1;
            r1 = v;
            *obufl++ = l1;
            *obufr++ = r1;
            bl = adx_nibble_tbl[bl & 0xF];
            br = adx_nibble_tbl[br & 0xF];
            v = ((k0 * l1 + k1 * l2) >> 12) + bl * scale_l;
            ADX_CLAMP16(v);
            l2 = l1;
            l1 = v;
            v = ((k0 * r1 + k1 * r2) >> 12) + br * scale_r;
            ADX_CLAMP16(v);
            r2 = r1;
            r1 = v;
            *obufl++ = l1;
            *obufr++ = r1;
        }
        p += 18; /* past the right channel's block: the next pair starts after it */
    }
    /* Step 4. Keep each channel's last two values for the next block. */
    dlyl[0] = l1;
    dlyl[1] = l2;
    dlyr[0] = r1;
    dlyr[1] = r2;
    return nblk;
}

/* Unpacks blocks of two-channel ADX sound: to two channels, or mixed down to one when the library's "mono output"
   switch is on. The expanding worker calls it for two-channel sound (ADXPD_ExecHndl).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxdcd.c ADX_DecodeSte4
int ADX_DecodeSte4(unsigned char *ibuf, int nblk, short *obufl, short *dlyl, short *obufr, short *dlyr,
                 short k0, short k1, unsigned short *seed, short mul, short add) {
    if (adx_decode_output_mono_flag == 0) {
        return ADX_DecodeSte4AsSte(ibuf, nblk, obufl, dlyl, obufr, dlyr, k0, k1, seed, mul, add);
    }
    return ADX_DecodeSte4AsMono(ibuf, nblk, obufl, dlyl, obufr, dlyr, k0, k1, seed, mul, add);
}

/* Sets the "mono output" switch (`sw` 1 on): whether two-channel sounds are mixed down to one. The game's options code
   passes it on through ADXT_SetOutputMono (options.c).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void ADX_SetDecodeSteAsMonoSw(int sw) {
    adx_decode_output_mono_flag = sw;
}
