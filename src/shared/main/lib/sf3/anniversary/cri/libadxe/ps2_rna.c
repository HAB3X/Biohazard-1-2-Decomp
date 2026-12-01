// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/ps2_rna.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "sf3/common.h"
#include "sf3/private/libadxe/dtr.h"
#include "sf3/private/libadxe/dtx.h"
#include "sf3/private/libadxe/ps2_rna.h"
#include "sf3/private/libadxe/rna_crs.h"
#include "sf3/private/libadxe/sjr_clt.h"
#include "sf3/private/libadxe/sjx.h"
#include "sf3/private/libadxe/structs.h"

#include "sf3/cri_adxt.h"

#include "sf3/eekernel.h"
#include "sf3/sifdev.h"

#include "sf3/string.h"

#define PS2PSJ_MAX_OBJ 32
#define PS2RNA_WORK_SIZE 0x8D0
#define PS2RNA_MAX_OBJ 16
#define PS2RNA_MAX_VOICE 32

extern Char8* volatile ps2rna_build;

extern Sint32 ps2rna_dbtbl[1000];

extern Sint32 ps2rna_max_voice;
extern Sint32 ps2psj_iop_wksize;
extern Sint32 ps2rna_setupvoice_flag;
extern void* ps2psj_iop_work0;
extern void* ps2psj_iop_work;
extern Sint8 ps2psj_alloc_flag;
extern Sint32 ps2rna_psm_wksize;
extern void* ps2rna_psm_wk0;
extern uintptr_t ps2rna_psm_wk;
extern Sint32 ps2rna_psm_max_voice;
extern Sint32 ps2rna_max_nste;
extern Sint32 ps2rna_max_nmono;
extern Sint32 ps2rna_dolby_flg;
extern Sint32 ps2rna_ee_allpause;
extern Sint32 ps2rna_iop_allpause;
extern Sint32 ps2rna_init_cnt;
extern void* ps2rna_eewk;
extern void* ps2rna_iopwk0;
extern void* ps2rna_iopwk;
extern PS2PSJ_OBJ ps2psj_obj[PS2PSJ_MAX_OBJ];
extern Sint8 ps2psj_sjuni_eewk[PS2PSJ_MAX_OBJ][256];
extern Sint8 ps2psj_sjiop_wk[0x80];
extern Sint8 ps2psj_sjiop_buf[0x80];
extern ADXRNA_OBJ ps2rna_obj[PS2RNA_MAX_OBJ];
extern DTX ps2rna_dtx;
extern Sint32 ps2rna_wklen;
extern Sint8 ps2rna_ee_work[PS2RNA_WORK_SIZE];

void PS2RNA_InitIopSnd();

void PS2RNA_SetupVoice(Sint32 nste, Sint32 nmono);

void ps2rna_init_psj();

void ps2rna_finish_psj();


// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c ps2rna_get_psj
PS2PSJ ps2rna_get_psj() {
    PS2PSJ psj = NULL;
    Sint32 i;

    for (i = 0; i < ps2rna_max_voice; i++) {
        psj = &ps2psj_obj[i];

        if (psj->used == 0) {
            break;
        }
    }

    if (i == ps2rna_max_voice) {
        return NULL;
    }

    psj->used = 1;
    return psj;
}


// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c ps2rna_release_psj
void ps2rna_release_psj(PS2PSJ psj) {
    psj->used = 0;
}
extern ;


// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c ps2rna_rcvcbf
void ps2rna_rcvcbf(void* object, void* arg1, Sint32 arg2) {
    Sint32 i;
    Sint32 ticks;

    if (arg1 == NULL) {
        while (1) {}
    }

    ticks = ((Sint32*)arg1)[0];

    for (i = 0; i < ticks; i++) {
        // Do nothing
    }
}

typedef struct {
    Sint16 unk0;
    void* unk4;
    Sint32 unk8;
    Sint32 unkC;
} PS2RNA_UNK_Item;

typedef struct {
    Sint32 count;
    char pad4[0xC];
    PS2RNA_UNK_Item items[0];
} PS2RNA_UNK_Header;

void ps2rna_sndcbf(void* object, void* arg1, Sint32 arg2);

void PS2RNA_Init();


void PS2RNA_InitIopSnd();


// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_FinishIopSnd
void PS2RNA_FinishIopSnd() {
    DTX_CallUrpc(13, NULL, 0, NULL, 0);
}





// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_Finish
void PS2RNA_Finish() {
    if (--ps2rna_init_cnt == 0) {
        sceSifFreeIopHeap(ps2rna_psm_wk0);
        ps2rna_psm_wk0 = NULL;
        DTX_Destroy(ps2rna_dtx);
        ps2rna_dtx = NULL;
        sceSifFreeIopHeap(ps2rna_iopwk0);
        ps2rna_iopwk0 = NULL;
        ps2rna_finish_psj();
        PS2RNA_FinishIopSnd();
        DTX_Finish();
        SJX_Finish();
        SJRMT_Finish();
    }
}

ADXRNA PS2RNA_Create(SJ* sjo, Sint32 maxnch);


// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_Destroy
void PS2RNA_Destroy(ADXRNA rna) {
    intptr_t snd_buf[1];
    Sint32 i;

    for (i = 0; i < rna->maxnch; i++) {
        if (rna->dtr[i] != 0) {
            DTR_Destroy(rna->dtr[i]);
        }
    }

    snd_buf[0] = rna->unk20;
    DTX_CallUrpc(9, snd_buf, 1, NULL, 0);

    for (i = 0; i < rna->maxnch; i++) {
        if (rna->psj[i] != NULL) {
            ps2rna_release_psj(rna->psj[i]);
        }
    }

    rna->used = 0;
}



void PS2RNA_SetTransSw(ADXRNA rna, Sint32 sw);

void PS2RNA_SetPlaySw(ADXRNA rna, Sint32 sw);



void PS2RNA_SetDiscardSw(ADXRNA rna, Sint32 sw);





// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_GetNumData
Sint32 PS2RNA_GetNumData(ADXRNA rna) {
    return (0x4000 - SJ_GetNumData(rna->psj[0]->unk8, 0)) / 2;
}


// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_GetNumRoom
Sint32 PS2RNA_GetNumRoom(ADXRNA rna) {
    return SJ_GetNumData(rna->psj[0]->unk8, 0) / 2;
}

void PS2RNA_ExecHndl(ADXRNA rna);

void PS2RNA_ExecServer();


void PS2RNA_SetNumChan(ADXRNA rna, Sint32 num_chan);

void PS2RNA_SetSfreq(ADXRNA rna, Sint32 sfreq);

void PS2RNA_SetOutVol(ADXRNA rna, Sint32 vol);

void PS2RNA_SetOutPan(ADXRNA rna, Sint32 channel, Sint32 pan);


void PS2RNA_SetBitPerSmpl(ADXRNA rna, Sint32 bps);









void PS2RNA_Flush();





