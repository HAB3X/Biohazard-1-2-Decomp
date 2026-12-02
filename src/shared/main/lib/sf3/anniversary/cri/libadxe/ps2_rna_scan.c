// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/ps2_rna.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define RNACRS_Lock SJCRS_BeginSvr
#define RNACRS_Unlock SJCRS_EndSvr
#include "sf3/private/libadxe/structs_ob.h" /* Outbreak's layout */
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

PS2PSJ ps2rna_get_psj();

void ps2rna_release_psj(PS2PSJ psj);
extern ;

void ps2rna_rcvcbf(void* object, void* arg1, Sint32 arg2);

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

void PS2RNA_FinishIopSnd();




void PS2RNA_Finish();

ADXRNA PS2RNA_Create(SJ* sjo, Sint32 maxnch);

void PS2RNA_Destroy(ADXRNA rna);




// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetTransSw
void PS2RNA_SetTransSw(ADXRNA rna, Sint32 sw) {
    Sint32 i;
    Sint32 v1;

    rna->unk5C = sw;
    v1 = rna->num_chan;

    if (sw == 1) {
        return;
    }

    for (i = 0; i < v1; i++) {
        DTR_Stop(rna->dtr[i]);
        rna->unk5D = 1;
        rna->unk5C = 0;
    }
}


// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetPlaySw
void PS2RNA_SetPlaySw(ADXRNA rna, Sint32 sw) {
    rna->unk30 = sw;
}




// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetDiscardSw
void PS2RNA_SetDiscardSw(ADXRNA rna, Sint32 sw) {
    rna->unk5F = sw;
}




Sint32 PS2RNA_GetNumData(ADXRNA rna);

Sint32 PS2RNA_GetNumRoom(ADXRNA rna);

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_ExecHndl
void PS2RNA_ExecHndl(ADXRNA rna) {
    SJCK chunk;
    Sint32 var_s2;
    Sint32 i;

    if (rna->unk5C != 1) {
        return;
    }

    var_s2 = 0;

    for (i = 0; i < rna->num_chan; i++) {
        if (DTR_GetStat(rna->dtr[i]) == 1) {
            continue;
        }

        if (SJ_GetNumData(rna->psj[i]->unk8, 0) != rna->unk2C) {
            continue;
        }

        var_s2 += 1;
    }

    if (var_s2 != rna->num_chan) {
        return;
    }

    i = 0;

    if (var_s2 <= 0) {
        return;
    }

    for (i = 0; i < rna->num_chan; i++) {
        SJ_GetChunk(rna->psj[i]->unk8, 0, SJCK_LEN_MAX, &chunk);
        SJ_PutChunk(rna->psj[i]->unk8, 0, &chunk);
        SJ_GetChunk(rna->psj[i]->unk8, 0, SJCK_LEN_MAX, &chunk);

        if (chunk.len != rna->unk2C) {
            while (1) {}
        }

        SJ_PutChunk(rna->psj[i]->unk8, 0, &chunk);
        rna->unk5F = 0;
        DTR_Start(rna->dtr[i]);
    }
}


// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_ExecServer
void PS2RNA_ExecServer() {
    ADXRNA rna;
    Sint32 i;

    RNACRS_Lock();

    for (i = 0; i < PS2RNA_MAX_OBJ; i++) {
        rna = &ps2rna_obj[i];

        if (rna->used == 1) {
            PS2RNA_ExecHndl(rna);
        }
    }

    RNACRS_Unlock();
    DTR_ExecServer();
    SJX_ExecServer();
}



// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetNumChan
void PS2RNA_SetNumChan(ADXRNA rna, Sint32 num_chan) {
    rna->num_chan = num_chan;
}


extern char D_0021F540[];
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetSfreq
void PS2RNA_SetSfreq(ADXRNA rna, Sint32 sfreq) {
    if ((ADXT_MAX_SFREQ % sfreq) != 0) {
        scePrintf(D_0021F540 /* "sampling frequency=%d[Hz]\n" */, sfreq);
        while (1) {}
    }

    if ((sfreq != ADXT_MAX_SFREQ) && ((ADXT_MAX_SFREQ / sfreq) % 2) != 0) {
        scePrintf(D_0021F540 /* "sampling frequency=%d[Hz]\n" */, sfreq);
        while (1) {}
    }

    rna->sfreq = sfreq;
}

void PS2RNA_SetOutVol(ADXRNA rna, Sint32 vol);

void PS2RNA_SetOutPan(ADXRNA rna, Sint32 channel, Sint32 pan);


void PS2RNA_SetBitPerSmpl(ADXRNA rna, Sint32 bps);









void PS2RNA_Flush();





