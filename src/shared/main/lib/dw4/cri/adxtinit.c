// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxtinit.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/cri_adxt.h"
#include "dw4/string.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/adxrna.h"
#include "dw4/cri/adxsjd.h"
#include "dw4/cri/adxstm.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/adxenc.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/dtx.h"

typedef struct AdxEnc AdxEnc;

extern int adxt_init_cnt;
extern int adxt_init_reserved;
extern int adxt_svr_id;
extern int adxt_thrd_svr_sw;
extern int adxt_output_mono;
extern int adxt_fssvr_id;
extern int adxt_vsync_cnt;
extern AdxtObj adxt_obj[ADXT_MAX_OBJ];
extern char adxt_enc_ibuf[1024];
extern char adxt_enc_obuf[64];
extern char *volatile adxt_build_ref;

void ADXT_ConfigVsyncSvr(int value);


// src: DW4 src/cri/adxtinit.c adxini_rnaerr_cbfn
void adxini_rnaerr_cbfn(void *unused, char *message) {
    ADXERR_CallErrFunc1(message);
}


// src: DW4 src/cri/adxtinit.c adxini_lscerr_cbfn
void adxini_lscerr_cbfn(void *unused, const char *message) {
    ADXERR_CallErrFunc1(message);
}


// src: DW4 src/cri/adxtinit.c ADXT_VsyncProc
void ADXT_VsyncProc(void) {
    adxt_vsync_cnt += 1;
    ADXT_ExecServer();
}

int adxt_exec_main_thrd(void *arg);

int adxt_exec_tsvr(void *arg);
int adxt_exec_fssvr(void *arg);

int adxt_exec_main_nothrd(void *arg);

int adxt_exec_tsvr(void *arg);

int adxt_exec_fssvr(void *arg);

void ADXT_Init(void);

void ADXT_ResetLibrary(void);

void ADXT_Finish(void);


// src: DW4 src/cri/adxtinit.c ADXT_InsertHdrSfa
void ADXT_InsertHdrSfa(AdxtObj *adxt, int nch, int sfreq, int nsmpl) {
    SfdSj *out[2];
    SfdSjChunk ckIn;
    SfdSjChunk ckOut;
    SfdSj *in;
    SfdSj *dst;
    AdxEnc *enc;
    ADXSJE_Init();
    in = SJRBF_Create(adxt_enc_ibuf, 1024, 0);
    out[0] = SJMEM_Create(adxt_enc_obuf, 32);
    out[1] = SJMEM_Create(adxt_enc_obuf + 32, 32);
    dst = adxt->sji;
    enc = ADXSJE_Create(2, out, in);
    ADXSJE_SetConfigSfa(enc, nch, sfreq, nsmpl);
    ADXSJE_Start(enc);
    ADXSJE_ExecServer();
    in->vtbl->getChunk(in, 1, 1024, &ckIn);
    if (ckIn.len == 0) {
        for (;;) {
        }
    }
    dst->vtbl->getChunk(dst, 0, ckIn.len, &ckOut);
    if (ckOut.len < ckIn.len) {
        for (;;) {
        }
    }
    memcpy(ckOut.data, ckIn.data, ckIn.len);
    in->vtbl->putChunk(in, 0, &ckIn);
    dst->vtbl->putChunk(dst, 1, &ckOut);
    ADXSJE_Stop(enc);
    ADXSJE_Destroy(enc);
    in->vtbl->destroy(in);
    out[1]->vtbl->destroy(out[1]);
    out[0]->vtbl->destroy(out[0]);
    ADXSJE_Finish();
}
