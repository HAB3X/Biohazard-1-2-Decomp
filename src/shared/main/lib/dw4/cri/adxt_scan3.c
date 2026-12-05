// cc: ee-gcc2.96 -O2 -G0
/* CRI ADXT player functions. */
#include "dw4/cri/cri_adxt.h"
#include "dw4/string.h"
#include "dw4/sony/libkernl.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/adxrna.h"
#include "dw4/cri/adxsjd.h"
#include "dw4/cri/adxstm.h"
#include "dw4/cri/adxamp.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/ps2rna.h"

#define ADXT_OBUF_SIZE 8192         /* bytes of output per channel */
#define ADXT_OBUF_DIST 8288         /* stride between channel buffers, ADXT_OBUF_SIZE plus the extra area */
#define ADXT_CH_WORK 16576          /* output work per channel: two ADXT_OBUF_DIST halves */
#define ADXT_IBUF_XLEN 36
#define ADXT_FNBUF_LEN 292          /* file name buffer, plus the extra area, after ibuf */
#define ADXT_PL2_WORK 1024          /* Pro Logic II work ahead of a handle's own work */
#define ADXT_TIME_RESYNC_MS 60.0f
#define ADXT_MEM_SIZE 0x40000000    /* an in-memory stream of unknown length */

#define BSWAP32(x) ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | ((x) << 24))

extern enum AdxtTmode {
    ADXT_TMODE_STD = 0,
    ADXT_TMODE_NTSC = 1,
    ADXT_TMODE_PAL = 2
};

/* Mono output centres every channel and drops the balance; the handles' settings are reapplied. */
#ifndef VERSION_F2    /* File 2 builds it from its own file */
// src: DW4 src/cri/adxt.c ADXT_InsertSilence
int ADXT_InsertSilence(AdxtObj *adxt, int nch, int nsmpl) {
    SfdSj *sj;
    SfdSjChunk ck;
    SfdSjChunk rest;
    int flen;
    int total;
    int done;
    int n;
    int nblk;

    sj = adxt->sji;
    if (sj == 0) {
        return 0;
    }
    nblk = nsmpl / 32;
    flen = nch * 18;
    total = nblk * flen;
    done = 0;
    sj->vtbl->getChunk(sj, 0, total, &ck);
    n = ck.len / flen * flen;
    memset(ck.data, 0, n);
    SJ_SplitChunk(&ck, n, &ck, &rest);
    sj->vtbl->putChunk(sj, 1, &ck);
    sj->vtbl->ungetChunk(sj, 0, &rest);
    done += n;
    sj->vtbl->getChunk(sj, 0, total - done, &ck);
    n = ck.len / flen * flen;
    memset(ck.data, 0, n);
    SJ_SplitChunk(&ck, n, &ck, &rest);
    sj->vtbl->putChunk(sj, 1, &ck);
    sj->vtbl->ungetChunk(sj, 0, &rest);
    done += n;
    return done / flen * 32;
}
#endif
