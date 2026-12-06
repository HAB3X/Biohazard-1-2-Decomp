// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The functions below compile to the same bytes as Outbreak's. */

#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxenc.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/skg.h"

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
int abs(int value);
extern struct AdxEnc {
    signed char used;
    signed char stat;
    signed char maxnch;
    signed char endflag;
    SfdSj *sji[2];
    SfdSj *sjo;
    SfdSjChunk cki[2];
    SfdSjChunk cko;
    int total_encsmpl;
    int total_encdtlen;
    int encpos;
    int maxencsmpl;
    int org_nsmpl;
    int total_nsmpl;
    int strm_nsmpl;
    int nsmpl_blk;
    int hdinfo_size;
    int code;
    int blklen;
    int bps;
    int nch;
    int sfreq;
    int encd_nsmpl;
    int cof;
    int ins_nsmpl;
    int nloop;
    int lp_spos;
    int lp_sofst;
    int lp_epos;
    int lp_eofst;
    PredictFilt *pflt[2];
    short preblk_d0[2];
    short preblk_d1[2];
    short osig[2][32];
    short rsig[2][32];
    short rsig_g[2][32];
    short rsig_q[2][32];
    short gain[2];
    char pad660[4];
    double dgain[2];
    int sdata[2][4];
    short idly0[2];
    short idly1[2];
    unsigned short key;
    unsigned short km;
    unsigned short ka;
    signed char ainf_flg;
    char dataid[16];
    char pad743;
    short outvol;
    short outpan[2];
    signed char cinf_flg;
    char pad751;
    void *cinf;
    int cinf_len;
};
int adxsje_calc_rsig(AdxEnc *e, int ch);
void adxsje_set_rsig(AdxEnc *e, int ch);
int adxsje_output_header(AdxEnc *e, SfdSj *out);
int adxsje_write68(void *src, int size, int n, SfdSj *sj);
short iirflt_put_sig(IirFilt *state, short input);
void iirflt_set_delay(IirFilt *p, short h0, short h1);
void pflt_calc_gain(PredictFilt *f);
short pflt_get_rsig(PredictFilt *f, int i);
void pflt_set_delay(PredictFilt *f, short h0, short h1);
void pflt_set_rsig_q(PredictFilt *f, int i, signed char v);
void iirflt_get_delay(IirFilt *p, unsigned short *h0, unsigned short *h1);
#define ADXSJE_PUT(p, size, n)                                    \
    if (adxsje_write68((p), (size), (n), sj) != (n)) {            \
        goto err;                                                 \
    }                                                             \
    len += (size) * (n)
int adxsje_output_header(AdxEnc *e, SfdSj *sj);
void pflt_calc_coef(PredictFilt *f, int id, int arg);
int adxsje_encode_data(AdxEnc *e);
int adxsje_write_end_code(AdxEnc *e);

void pflt_put_sig(PredictFilt *f, int i, short input);
int adxsje_get_pcm_data(AdxEnc *x, int pos, int n, short **bufs);
int adxsje_encode_blk(AdxEnc *e);
int adxsje_output_sdata(AdxEnc *e);
void adxsje_encode_prep(AdxEnc *e);
void adxsje_encode_exec(AdxEnc *e);
void ADXSJE_ExecHndl(AdxEnc *e);

// src: DW4 src/cri/adxenc.c iirflt_get_delay
void iirflt_get_delay(IirFilt *p, unsigned short *h0, unsigned short *h1)  {
    unsigned short t = p->d0;
    *h0 = t;
    *h1 = p->d1;
}

// src: DW4 src/cri/adxenc.c pflt_put_sig
void pflt_put_sig(PredictFilt *f, int i, short input)  {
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

// src: DW4 src/cri/adxenc.c adxsje_get_pcm_data
int adxsje_get_pcm_data(AdxEnc *x, int pos, int n, short **bufs) {
    SfdSjChunk ck;
    int i;
    int cnt;
    SfdSj **sj;

    sj = x->sji;
    cnt = 0;
    for (i = 0; i < x->nch; i++) {
        cnt = sj[i]->vtbl->getNumData(sj[i], 1) / sizeof(short);
        if (cnt < n) {
            return 0;
        }
    }
    for (i = 0; i < x->nch; i++) {
        for (cnt = 0; cnt < n;) {
            sj[i]->vtbl->getChunk(sj[i], 1, n * 2, &ck);
            memcpy(&bufs[i][cnt], ck.data, ck.len);
            cnt += (short)(ck.len / sizeof(short));
            sj[i]->vtbl->putChunk(sj[i], 0, &ck);
        }
    }
    return cnt;
}

// src: DW4 src/cri/adxenc.c adxsje_calc_rsig

int adxsje_calc_rsig(AdxEnc *e, int ch)
{
    PredictFilt *f;
    IirFilt *pred;
    unsigned short h0;
    unsigned short h1;
    short sample;
    short decoded;
    int level;
    int i;

    f = e->pflt[ch];
    pred = f->iflt;
    pflt_set_delay(f, e->preblk_d0[ch], e->preblk_d1[ch]);
    /* match: the samples are read as *(e->osig[ch] + i), not e->osig[ch][i]; the row offset then stays a loop invariant of its own in both loops */
    for (i = 0; i < e->nsmpl_blk; i++) {
        pflt_put_sig(f, i, *(e->osig[ch] + i));
    }
    pflt_calc_gain(f);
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

// src: DW4 src/cri/adxenc.c adxsje_output_sdata
int adxsje_output_sdata(AdxEnc *e)  {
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

// src: DW4 src/cri/adxenc.c adxsje_encode_data

int adxsje_encode_data(AdxEnc *e)
{
    SfdSj *sj;
    int total;

    total = 0;
    sj = e->sjo;
    do {
        if (sj->vtbl->getNumData(sj, 0) / 18 / e->nch <= 0) {
            break;
        }
        if (adxsje_encode_blk(e) == 0) {
            break;
        }
        total += adxsje_output_sdata(e);
    } while (e->encpos < e->total_nsmpl);
    return total;
}

// src: DW4 src/cri/adxenc.c adxsje_encode_prep
void adxsje_encode_prep(AdxEnc *e)  {
    SfdSjChunk ck;
    SfdSj *out;
    int i;
    int n;

    out = e->sjo;
    for (i = 0; i < e->nch; i++) {
        e->sji[i]->vtbl->getChunk(e->sji[i], 1, 2, &ck);
        if (ck.len == 0) {
            break;
        }
        e->idly0[i] = e->idly1[i] = *(short *)ck.data;
        e->sji[i]->vtbl->ungetChunk(e->sji[i], 1, &ck);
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

// src: DW4 src/cri/adxenc.c adxsje_encode_exec
void adxsje_encode_exec(AdxEnc *e)  {
    int count;

    /* match: goto — retail re-tests the ended flag after setting it; structured loops reorder the blocks */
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

// src: DW4 src/cri/adxenc.c ADXSJE_ExecHndl

void ADXSJE_ExecHndl(AdxEnc *e)
{
    if (e->stat == 1) {
        adxsje_encode_prep(e);
    } else if (e->stat == 2) {
        adxsje_encode_exec(e);
    }
}
