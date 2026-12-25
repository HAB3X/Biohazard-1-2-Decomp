// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_2.c */
/* CRI ADX encoder (ADXSJE): encoding blocks, the header and the server step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a sound value (a sample) is one
   measurement of the sound wave (tens of thousands make a second); a channel is one track of a sound, such as the left
   or the right; a header is the short description at the front of a sound file (its rate, channels, loop points and so
   on); a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room (SJ_LIN_FREE) and
   waiting data (SJ_LIN_DATA); a loop is a stretch of a sound that plays again and again, as music does; the sound
   player (ADXT) plays one sound from its start to its end; a scrambled sound needs its key text to unpack, a guard
   against copying.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/string_2.h"
#include "cri/adxenc.h"

#define ADXSJE_PUT(p, size, n)                                    \
    if (adxsje_write68((p), (size), (n), sj) != (n)) {            \
        goto err;                                                 \
    }                                                             \
    len += (size) * (n)

typedef struct IirFilt {
    signed char used;   /* 0x00 */
    char rsv1;          /* 0x01 */
    short rsv2;         /* 0x02 */
    short k0;           /* 0x04 */
    short k1;           /* 0x06 */
    short d0;           /* 0x08 */
    short d1;           /* 0x0a */
} IirFilt;

typedef struct PredictFilt {
    char used;                  /* 0x00 */
    char rsv1;                  /* 0x01 */
    short rsv2;                 /* 0x02 */
    short k0;                   /* 0x04 */
    short k1;                   /* 0x06 */
    short d0;                   /* 0x08 */
    short d1;                   /* 0x0a */
    short d0_0;                 /* 0x0c */
    short d1_0;                 /* 0x0e */
    short d0_1;                 /* 0x10 */
    short d1_1;                 /* 0x12 */
    int nsmpl;                  /* 0x14 */
    short rsig[32];             /* 0x18 */
    signed char rsig_q[32];     /* 0x58 */
    int max;                    /* 0x78 */
    short gain;                 /* 0x7c */
    char pad126[2];
    double dgain;               /* 0x80 */
    IirFilt *iflt;              /* 0x88 */
    char pad140[4];
} PredictFilt;

/* An encoder, as far as Outbreak's goes (DW4's has three more members for a comment block). */
struct AdxEnc {
    signed char used;       /* 0x00 */
    signed char stat;       /* 0x01 */
    signed char maxnch;     /* 0x02 */
    signed char endflag;    /* 0x03 */
    SfdSj *sji[2];          /* 0x04 */
    SfdSj *sjo;             /* 0x0C */
    SfdSjChunk cki[2];      /* 0x10 */
    SfdSjChunk cko;         /* 0x20 */
    int total_encsmpl;      /* 0x28 */
    int total_encdtlen;     /* 0x2C */
    int encpos;             /* 0x30 */
    int maxencsmpl;         /* 0x34 */
    int org_nsmpl;          /* 0x38 */
    int total_nsmpl;        /* 0x3C */
    int strm_nsmpl;         /* 0x40 */
    int nsmpl_blk;          /* 0x44 */
    int hdinfo_size;        /* 0x48 */
    int code;               /* 0x4C */
    int blklen;             /* 0x50 */
    int bps;                /* 0x54 */
    int nch;                /* 0x58 */
    int sfreq;              /* 0x5C */
    int encd_nsmpl;         /* 0x60 */
    int cof;                /* 0x64 */
    int ins_nsmpl;          /* 0x68 */
    int nloop;              /* 0x6C */
    int lp_spos;            /* 0x70 */
    int lp_sofst;           /* 0x74 */
    int lp_epos;            /* 0x78 */
    int lp_eofst;           /* 0x7C */
    PredictFilt *pflt[2];   /* 0x80 */
    short preblk_d0[2];     /* 0x88 */
    short preblk_d1[2];     /* 0x8C */
    short osig[2][32];      /* 0x90 */
    short rsig[2][32];      /* 0x110 */
    short rsig_g[2][32];    /* 0x190 */
    short rsig_q[2][32];    /* 0x210 */
    short gain[2];          /* 0x290 */
    char pad294[4];
    double dgain[2];        /* 0x298 */
    int sdata[2][4];        /* 0x2A8 */
    short idly0[2];         /* 0x2C8 */
    short idly1[2];         /* 0x2CC */
    unsigned short key;     /* 0x2D0 */
    unsigned short km;      /* 0x2D2 */
    unsigned short ka;      /* 0x2D4 */
    signed char ainf_flg;   /* 0x2D6 */
    char dataid[16];        /* 0x2D7 */
    char pad2E7;
    short outvol;           /* 0x2E8 */
    short outpan[2];        /* 0x2EA */
}; /* size 0x2F0 */

extern char *cri_str; /* the copyright text at the end of the header */

int abs(int value);
void adxsje_set_rsig(AdxEnc *e, int ch);
int adxsje_write68(void *src, int size, int n, SfdSj *sj);
short iirflt_put_sig(IirFilt *state, short input);
void iirflt_set_delay(IirFilt *p, short h0, short h1);
void pflt_calc_gain(PredictFilt *f);
short pflt_get_rsig(PredictFilt *f, int i);
void pflt_set_delay(PredictFilt *f, short h0, short h1);
void pflt_set_rsig_q(PredictFilt *f, int i, signed char v);
int adxsje_output_header(AdxEnc *e, SfdSj *sj);
void pflt_calc_coef(PredictFilt *f, int cof, int sfreq);
int adxsje_write_end_code(AdxEnc *e);

/* Gives a rebuild worker's last two values, the newest first. (The rebuild worker keeps the last two sound values
   rebuilt from the packed data; the next guesses start from them.) adxsje_calc_rsig and adxsje_encode_blk ask it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c iirflt_get_delay
void iirflt_get_delay(IirFilt *p, unsigned short *h0, unsigned short *h1) {
    unsigned short t = p->d0;
    *h0 = t;
    *h1 = p->d1;
}

/* Takes one sound value of a block: stores how far it is from the guess made from the last two values, and keeps track
   of the block's largest difference. At the first value of a block the old differences are cleared. In: `f`, the
   worker; `i`, the value's place in the block; `input`, the value. The guess is the two last values times the packer's
   two weights (in 4,096ths: ">> 12" divides by 4,096). It clears the block's old differences before it checks that
   there is a worker (`f` not 0). adxsje_calc_rsig calls it for each value.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c pflt_put_sig
void pflt_put_sig(PredictFilt *f, int i, short input) {
    int j;
    int value;
    short output;
    int level;
    unsigned short prev;

    if (i == 0) {
        for (j = 0; j < f->nsmpl; j++) {
            f->rsig[j] = 0;
        }
        f->max = 0;
    }
    if (f != 0) {
        value = input - ((f->k0 * f->d0) >> 12) - ((f->k1 * f->d1) >> 12);
        f->rsig[i] = output = value > 32767 ? 32767 : (value < -32768 ? -32768 : value);
        level = abs(output);
        if (f->max < level) {
            f->max = level;
        }
        prev = f->d0;
        f->d0 = input;
        f->d1 = prev;
    }
}

/* Takes `n` plain sound values of every channel from the input pipes, in as many pieces as they come. Out: how many
   were taken; 0 when a channel does not yet have that many.
   The pipes are CRI's data queues (see the file top). `pos` is not used. adxsje_encode_blk calls it for each block.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c adxsje_get_pcm_data
int adxsje_get_pcm_data(AdxEnc *x, int pos, int n, short **bufs) {
    SfdSjChunk ck;
    int i;
    int cnt;
    SfdSj **sj;

    sj = x->sji;
    cnt = 0;
    for (i = 0; i < x->nch; i++) {
        cnt = sj[i]->vtbl->getNumData(sj[i], SJ_LIN_DATA) / sizeof(short);
        if (cnt < n) {
            return 0;
        }
    }
    for (i = 0; i < x->nch; i++) {
        for (cnt = 0; cnt < n;) {
            sj[i]->vtbl->getChunk(sj[i], SJ_LIN_DATA, n * 2, &ck);
            memcpy(&bufs[i][cnt], ck.data, ck.len);
            cnt += (short)(ck.len / sizeof(short));
            sj[i]->vtbl->putChunk(sj[i], SJ_LIN_FREE, &ck);
        }
    }
    return cnt;
}

/* Works out the 4-bit values for one block of one channel; adxsje_set_rsig then lays them out as bytes. In: `e`, the
   packer; `ch`, the channel. Out: 0. (4-bit values: each packed value takes 4 bits, half a byte, from -8 to 7.)
   adxsje_encode_blk calls it for each channel.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c adxsje_calc_rsig
int adxsje_calc_rsig(AdxEnc *e, int ch) {
    PredictFilt *f;
    IirFilt *pred;
    unsigned short h0;
    unsigned short h1;
    short sample;
    short decoded;
    int level;
    int i;

    /* Step 1. Run the block through once with the true sound values to find its largest difference, and from that
       the block's scale. */
    f = e->pflt[ch];
    pred = f->iflt;
    pflt_set_delay(f, e->preblk_d0[ch], e->preblk_d1[ch]);
    /* Feed each sound value of the channel's block to the guess worker.
       match: *(e->osig[ch] + i) keeps the row's offset as a loop value of its own; e->osig[ch][i] does not. */
    for (i = 0; i < e->nsmpl_blk; i++) {
        pflt_put_sig(f, i, *(e->osig[ch] + i));
    }
    pflt_calc_gain(f);
    /* Step 2. Run it through again as the sound player will hear it: for each value, guess from the values as
       rebuilt so
       far, cut the difference down to 4 bits (rounded, from -8 to 7), and rebuild the value from those 4 bits so the
       next guess starts from the same place the sound player's will. */
    iirflt_set_delay(f->iflt, e->preblk_d0[ch], e->preblk_d1[ch]);
    for (i = 0; i < e->nsmpl_blk; i++) {
        sample = *(e->osig[ch] + i);
        iirflt_get_delay(pred, &h0, &h1);
        pflt_set_delay(f, h0, h1);
        pflt_put_sig(f, i, sample);
        level = pflt_get_rsig(f, i) * f->dgain;
        level = (short)(level > 32767 ? 32767 : (level < -32768 ? -32768 : level));
        level = (level < 0 ? level - 2340 : level + 2340) / 4681;
        level = level >= 7 ? 7 : (level < -8 ? -8 : level);
        pflt_set_rsig_q(f, i, level);
        level *= f->gain;
        decoded = level > 32767 ? 32767 : (level < -32768 ? -32768 : level);
        iirflt_put_sig(f->iflt, decoded);
    }
    return 0;
}

/* Packs the next block of every channel. In: `e`, the packer. Out: the block's length in sound values, or 0 when the
   input pipes do not yet hold a block.
   adxsje_encode_data calls it for each block.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c adxsje_encode_blk
int adxsje_encode_blk(AdxEnc *e) {
    short *bufs[2];
    unsigned short h0;
    unsigned short h1;
    int n;
    int i;
    int ch;
    PredictFilt *f;
    IirFilt *pred;

    /* Step 1. Take a block of plain sound from each channel; at the end of the sound the block is filled out with
       silence. */
    bufs[0] = e->osig[0];
    bufs[1] = e->osig[1];
    n = e->total_nsmpl - e->encpos;
    if (e->nsmpl_blk < n) {
        n = e->nsmpl_blk;
    }
    if (adxsje_get_pcm_data(e, e->encpos, n, bufs) == 0) {
        return 0;
    }
    if (n < e->nsmpl_blk) {
        for (i = 0; i < e->nch; i++) {
            if (bufs[i] != 0) {
                memset(bufs[i] + n, 0, (e->nsmpl_blk - n) * 2);
            }
        }
    }
    e->encpos += e->nsmpl_blk;
    /* Step 2. For each channel: pack the block, keep its scale, remember the last two rebuilt values for the next
       block, and lay the 4-bit values out as bytes. */
    for (ch = 0; ch < e->nch; ch++) {
        adxsje_calc_rsig(e, ch);
        f = e->pflt[ch];
        pred = f->iflt;
        e->gain[ch] = f->gain;
        e->dgain[ch] = f->dgain;
        iirflt_get_delay(pred, &h0, &h1);
        e->preblk_d0[ch] = h0;
        e->preblk_d1[ch] = h1;
        adxsje_set_rsig(e, ch);
    }
    return e->nsmpl_blk;
}

/* Writes the packed block of every channel to the output pipe: 2 bytes of scale, scrambled with the key, then 16
   bytes of 4-bit values. The key steps on after each block. A block of pure silence is written with a scale of 0.
   Out: the bytes written.
   adxsje_encode_data calls it after each block is packed.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c adxsje_output_sdata
int adxsje_output_sdata(AdxEnc *e) {
    int *blk;
    SfdSj *sj;
    short s;
    char b;
    int total;
    int i;

    total = 0;
    sj = e->sjo;
    for (i = 0; i < e->nch; i++) {
        s = e->key ^ (e->gain[i] - 1);
        blk = e->sdata[i];
        e->key = (e->key * e->km + e->ka) & 0x7fff;
        if (blk[0] == 0 && blk[1] == 0 && blk[2] == 0 && blk[3] == 0) {
            s = 0;
        }
        b = s >> 8;
        adxsje_write68(&b, 1, 1, sj);
        b = s;
        adxsje_write68(&b, 1, 1, sj);
        adxsje_write68(blk, 1, 16, sj);
        total += 18;
    }
    return total;
}

/* Packs blocks for as long as the output pipe has room and sound is left. Out: the bytes written.
   The packer's packing stage calls it each round (adxsje_encode_exec).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c adxsje_encode_data
int adxsje_encode_data(AdxEnc *e) {
    SfdSj *sj;
    int total;

    total = 0;
    sj = e->sjo;
    do {
        if (sj->vtbl->getNumData(sj, SJ_LIN_FREE) / 18 / e->nch <= 0) {
            break;
        }
        if (adxsje_encode_blk(e) == 0) {
            break;
        }
        total += adxsje_output_sdata(e);
    } while (e->encpos < e->total_nsmpl);
    return total;
}

/* A packer's "getting ready" stage. It waits until every input has its first sound value, which becomes the starting
   point of the guesses; then writes the header, works out the guess weights, and moves on to packing. (The guess
   weights say how much each of the last two sound values counts in the guess; they come from the sound's rate and
   cutoff frequency.) ADXSJE_ExecHndl runs it in that stage.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c adxsje_encode_prep
void adxsje_encode_prep(AdxEnc *e) {
    SfdSjChunk ck;
    SfdSj *out;
    int i;
    int n;

    out = e->sjo;
    for (i = 0; i < e->nch; i++) {
        e->sji[i]->vtbl->getChunk(e->sji[i], SJ_LIN_DATA, 2, &ck);
        if (ck.len == 0) {
            break;
        }
        e->idly0[i] = e->idly1[i] = *(short *)ck.data;
        e->sji[i]->vtbl->ungetChunk(e->sji[i], SJ_LIN_DATA, &ck);
    }
    if (i < e->nch) {
        return;
    }
    for (i = 0; i < e->nch; i++) {
        e->preblk_d0[i] = e->idly0[i];
        e->preblk_d1[i] = e->idly1[i];
    }
    n = adxsje_output_header(e, out);
    if (n == 0) {
        return;
    }
    e->total_encdtlen += n;
    for (i = 0; i < e->nch; i++) {
        pflt_calc_coef(e->pflt[i], e->cof, e->sfreq);
    }
    e->stat = 2;
}

/* A packer's packing stage: packs as much as the input and output pipes allow, and once the last sound value is done
   writes the end block and marks the packer finished.
   ADXSJE_ExecHndl runs it in that stage.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c adxsje_encode_exec
void adxsje_encode_exec(AdxEnc *e) {
    int count;

    /* In plain words: pack while there is room and sound; when the input has ended, write the end block once and
       finish. The jump back (goto loop) tests the end mark again after setting it.
       match: the game tests endflag again after setting it; loops without goto put the blocks in another order. */
loop:
    if (e->endflag == 0) {
        while ((count = adxsje_encode_data(e)) != 0) {
            e->total_encdtlen += count;
            if (e->encpos >= e->total_nsmpl) {
                e->endflag = 1;
                goto loop;
            }
        }
        return;
    }
    if (adxsje_write_end_code(e) > 0) {
        e->stat = 3;
    }
}

/* Does one round of work for a sound packer, by its stage: getting ready, or packing. The packers' server runs it for
   every packer (ADXSJE_ExecServer). The only user of the packer in either game is ADXT_InsertHdrSfa (adxtinit.c), which
   uses it to build an ADX header.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c ADXSJE_ExecHndl
void ADXSJE_ExecHndl(AdxEnc *e) {
    if (e->stat == 1) {
        adxsje_encode_prep(e);
    } else if (e->stat == 2) {
        adxsje_encode_exec(e);
    }
}

/* Writes numbers to the packer's output pipe in the byte order ADX files use (highest byte first). In: `src`, the
   numbers; `size`, 1, 2 or 4 bytes each; `n`, how many; `sj`, the pipe. Out: `n`, or 0 when the pipe has no room.
   Any other size stops the program for ever.
   match: this function sits before adxsje_output_header in the file because only that order rebuilds the game's exact
   code (with it later, adxsje_output_header's branches come out differently).
   adxsje_output_header, adxsje_output_sdata and adxsje_write_end_code call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c adxsje_write68
int adxsje_write68(void *src, int size, int n, SfdSj *sj) {
    SfdSjChunk ck;
    int nbyte;
    int i;
    int *s4;
    int *d4;
    short *s2;
    short *d2;
    int w;

    nbyte = size * n;
    sj->vtbl->getChunk(sj, SJ_LIN_FREE, nbyte, &ck);
    if (ck.len < nbyte) {
        sj->vtbl->ungetChunk(sj, SJ_LIN_FREE, &ck);
        return 0;
    }
    if (size == 4) {
        s4 = src;
        d4 = (int *)ck.data;
        for (i = 0; i < n; i++) {
            w = *s4++;
            *d4++ = ((w >> 24) & 0xff) | ((w >> 8) & 0xff00) | ((w << 8) & 0xff0000) | (w << 24);
        }
    } else if (size == 2) {
        s2 = src;
        d2 = (short *)ck.data;
        for (i = 0; i < n; i++) {
            *d2++ = ((*s2 >> 8) & 0xff) | ((*s2 << 8) & 0xff00);
            s2++;
        }
    } else if (size == 1) {
        memcpy(ck.data, src, (unsigned short)n);
    } else {
        for (;;) {
        }
    }
    sj->vtbl->putChunk(sj, SJ_LIN_DATA, &ck);
    return n;
}

/* Writes an ADX header to the output pipe. In: `e`, the packer; `sj`, the pipe. Out: the bytes written, or 0 when
   the pipe has no room for the whole header.
   adxsje_encode_prep calls it when packing starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c adxsje_output_header
int adxsje_output_header(AdxEnc *e, SfdSj *sj) {
    SfdSjChunk ck;
    int i4;
    unsigned short tag;
    short hdr;
    short i2;
    signed char i1;
    int padlen;
    int crilen;
    int room;
    int len;
    int i;

    /* Step 1. The whole header must fit in one go. */
    crilen = strlen(cri_str);
    sj->vtbl->getChunk(sj, SJ_LIN_FREE, 0x7fffffff, &ck);
    room = ck.len;
    sj->vtbl->ungetChunk(sj, SJ_LIN_FREE, &ck);
    if (room < e->hdinfo_size + 4) {
        return 0;
    }
    /* Step 2. The mark 0x8000 and the header's length. */
    tag = 0x8000;
    if (adxsje_write68(&tag, 2, 1, sj) != 1) {
        goto err;
    }
    hdr = e->hdinfo_size;
    if (adxsje_write68(&hdr, 2, 1, sj) != 1) {
        goto err;
    }
    len = 0;
    /* Step 3. The fixed part: kind of packing, block size, bits, channels, sampling rate, length, frequency setting,
       version 4, whether a key is
           used, four zero bytes, and each channel's two starting values. */
    i1 = e->code;
    ADXSJE_PUT(&i1, 1, 1);
    i1 = e->blklen;
    ADXSJE_PUT(&i1, 1, 1);
    i1 = e->bps;
    ADXSJE_PUT(&i1, 1, 1);
    i1 = e->nch;
    ADXSJE_PUT(&i1, 1, 1);
    i4 = e->sfreq;
    ADXSJE_PUT(&i4, 4, 1);
    i4 = e->encd_nsmpl;
    ADXSJE_PUT(&i4, 4, 1);
    i2 = e->cof;
    ADXSJE_PUT(&i2, 2, 1);
    i1 = 4;
    ADXSJE_PUT(&i1, 1, 1);
    if ((short)e->key == 0) { /* match: the game reads the key signed here */
        i1 = 0;
    } else {
        i1 = 8;
    }
    ADXSJE_PUT(&i1, 1, 1);
    i4 = 0;
    ADXSJE_PUT(&i4, 4, 1);
    i2 = e->idly0[0];
    ADXSJE_PUT(&i2, 2, 1);
    i2 = e->idly1[0];
    ADXSJE_PUT(&i2, 2, 1);
    i2 = e->idly0[1];
    ADXSJE_PUT(&i2, 2, 1);
    i2 = e->idly1[1];
    ADXSJE_PUT(&i2, 2, 1);
    /* Step 4. The loop details, when there is a loop. */
    if (e->nloop > 0) {
        i2 = e->ins_nsmpl;
        ADXSJE_PUT(&i2, 2, 1);
        i2 = e->nloop;
        ADXSJE_PUT(&i2, 2, 1);
        for (i = 0; i < e->nloop; i++) {
            i2 = i;
            ADXSJE_PUT(&i2, 2, 1);
            i2 = 1;
            ADXSJE_PUT(&i2, 2, 1);
            i4 = e->lp_spos;
            ADXSJE_PUT(&i4, 4, 1);
            i4 = e->lp_sofst;
            ADXSJE_PUT(&i4, 4, 1);
            i4 = e->lp_epos;
            ADXSJE_PUT(&i4, 4, 1);
            i4 = e->lp_eofst;
            ADXSJE_PUT(&i4, 4, 1);
        }
    }
    /* Step 5. The extra information block ("AINF"), when asked for: identity, volume and positions. */
    if (e->ainf_flg == 1) {
        if (e->nloop == 0) {
            i4 = 0;
            ADXSJE_PUT(&i4, 4, 1);
        }
        i4 = 0x41494e46;  /* "AINF" */
        ADXSJE_PUT(&i4, 4, 1);
        i4 = 24;
        ADXSJE_PUT(&i4, 4, 1);
        ADXSJE_PUT(e->dataid, 1, 16);
        i2 = e->outvol;
        ADXSJE_PUT(&i2, 2, 1);
        i2 = 0;
        ADXSJE_PUT(&i2, 2, 1);
        i2 = e->outpan[0];
        ADXSJE_PUT(&i2, 2, 1);
        i2 = e->outpan[1];
        ADXSJE_PUT(&i2, 2, 1);
    }
    /* Step 6. Zeros up to the end, where the text "(c)CRI" closes the header. */
    i1 = 0;
    padlen = e->hdinfo_size - crilen;
    while (len < padlen) {
        ADXSJE_PUT(&i1, 1, 1);
    }
    ADXSJE_PUT(cri_str, 1, crilen);
    return len + 4;
err:
    return 0;
}
