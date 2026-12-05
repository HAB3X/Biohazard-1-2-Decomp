// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/ps2rna.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define ADXMSG_PrintErr scePrintf
#define ps2rna_nvoice ps2rna_max_voice
#define ps2rna_psj ps2psj_obj
#include "dw4/cri/sj.h"
#include "dw4/cri/ps2rna.h"
#include "dw4/cri/dtx.h"
#include "dw4/cri/dtr.h"
#include "dw4/cri/cricfg.h"
#include "dw4/cri/adxmsg.h"
#include "dw4/string.h"
#include "dw4/sony/sifdev.h"
#define PS2RNA_MAX_PSJ 32
#define PS2RNA_DEF_NVOICE 16
#define PS2RNA_DEF_IOP_WKSIZE 0x41000
#define PS2RNA_VOICE_IOP_WKSIZE 0x4100 /* PS2RNA_RMT_WKSIZE + PS2RNA_PSJ_BUFSIZE */
#define PS2RNA_RMT_WKSIZE 256           /* IOP work per SJRMT */
#define PS2RNA_UNI_WKSIZE 256           /* EE work per SJUNI */
#define PS2RNA_PSJ_BUFSIZE 0x4000       /* IOP buffer per voice */

extern int ps2rna_nvoice;

extern int ps2rna_iop_wksize;

extern int ps2rna_setup_voice;

extern void *ps2rna_iop_heap;

extern int ps2rna_iop_work;

extern signed char ps2rna_iop_alloced;

extern int ps2rna_nste;

extern int ps2rna_nmono;

extern Ps2RnaPsj ps2rna_psj[PS2RNA_MAX_PSJ];

extern char ps2rna_psj_buf[PS2RNA_MAX_PSJ][PS2RNA_UNI_WKSIZE];

extern char PS2RNA_SetupVoice_Illigal_parameter_nste_d[];

extern char PS2RNA_SetupVoice_Illigal_parameter_nmono_d[];

extern char PS2RNA_SetupVoice_The_set_up_value_exceeded_maximum_MAX_d[];

extern char PS2RNA_E01112903_Failed_sceSifAllocIopHeap_in_ps2rna_init_psj[];

extern char PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x[];

extern char E0110101_ps2rna_init_psj_wk_size_error[];

extern char E0110102_ps2rna_init_psj_can_t_creat_SJUNI_CreaetRmt[];

extern char E0110103_ps2rna_init_psj_wk_size_error[];

extern char E0110104_ps2rna_init_psj_can_t_creat_SJUNI_Creaet[];

extern char E0110105_ps2rna_init_psj_can_t_creat_SJX_Create[];

// src: DW4 src/cri/ps2rna.c PS2RNA_SetupVoice
void PS2RNA_SetupVoice(int nste, int nmono)  {
    int nvoice;

    if (nste < 0) {
        ADXMSG_PrintErr(PS2RNA_SetupVoice_Illigal_parameter_nste_d, nste);
        return;
    }
    if (nmono < 0) {
        ADXMSG_PrintErr(PS2RNA_SetupVoice_Illigal_parameter_nmono_d, nmono);
        return;
    }
    nvoice = nste * 2 + nmono;
    if (nvoice > PS2RNA_MAX_PSJ) {
        ADXMSG_PrintErr(PS2RNA_SetupVoice_The_set_up_value_exceeded_maximum_MAX_d, PS2RNA_MAX_PSJ);
        return;
    }
    ps2rna_nvoice = nvoice;
    ps2rna_nste = nste;
    ps2rna_nmono = nmono;
    ps2rna_iop_wksize = nvoice * PS2RNA_VOICE_IOP_WKSIZE;
    ps2rna_setup_voice = 1;
}

/* Allocates the IOP work once and builds one SJRMT/SJUNI/SJX path per voice; any failure hangs. */
// src: DW4 src/cri/ps2rna.c ps2rna_init_psj
void ps2rna_init_psj(void)  {
    Ps2RnaPsj *psj;
    int work;
    int i;

    if (ps2rna_setup_voice == 0) {
        ps2rna_nvoice = PS2RNA_DEF_NVOICE;
        ps2rna_iop_wksize = PS2RNA_DEF_IOP_WKSIZE;
    }
    if (ps2rna_iop_heap == 0) {
        ps2rna_iop_heap = sceSifAllocIopHeap(ps2rna_iop_wksize + 64);
        if (ps2rna_iop_heap == 0) {
            ADXMSG_PrintErr(PS2RNA_E01112903_Failed_sceSifAllocIopHeap_in_ps2rna_init_psj, ps2rna_iop_wksize + 64);
            for (;;) {
            }
        }
        ADXMSG_PrintErr(PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x, ps2rna_iop_wksize + 64, ps2rna_iop_heap);
        ps2rna_iop_work = ((int)ps2rna_iop_heap + 64) & ~63;
        ps2rna_iop_alloced = 1;
    }
    memset(ps2rna_psj, 0, sizeof(ps2rna_psj));
    work = ps2rna_iop_work;
    for (i = 0; i < ps2rna_nvoice; i++) {
        psj = &ps2rna_psj[i];
        psj->used = 0;
        if (work & 63) {
            ADXMSG_PrintErr(E0110101_ps2rna_init_psj_wk_size_error);
            for (;;) {
            }
        }
        psj->sjrmt = SJUNI_CreateRmt(1, work, PS2RNA_RMT_WKSIZE);
        work += PS2RNA_RMT_WKSIZE;
        if (psj->sjrmt == 0) {
            ADXMSG_PrintErr(E0110102_ps2rna_init_psj_can_t_creat_SJUNI_CreaetRmt);
            for (;;) {
            }
        }
        if (work & 63) {
            ADXMSG_PrintErr(E0110103_ps2rna_init_psj_wk_size_error);
            for (;;) {
            }
        }
        psj->sjuni = SJUNI_Create(1, ps2rna_psj_buf[i], PS2RNA_UNI_WKSIZE);
        if (psj->sjuni == 0) {
            ADXMSG_PrintErr(E0110104_ps2rna_init_psj_can_t_creat_SJUNI_Creaet);
            for (;;) {
            }
        }
        psj->ck.len = PS2RNA_PSJ_BUFSIZE;
        psj->ck.data = (char *)work;
        psj->sjuni->vtbl->putChunk(psj->sjuni, SJ_LIN_FREE, &psj->ck);
        work += PS2RNA_PSJ_BUFSIZE;
        psj->sjx = SJX_Create(psj->sjuni, psj->sjrmt, 1);
        if (psj->sjx == 0) {
            ADXMSG_PrintErr(E0110105_ps2rna_init_psj_can_t_creat_SJX_Create);
            for (;;) {
            }
        }
    }
}

// src: DW4 src/cri/ps2rna.c ps2rna_finish_psj
void ps2rna_finish_psj(void)  {
    Ps2RnaPsj *psj;
    int i;

    for (i = 0; i < ps2rna_nvoice; i++) {
        psj = &ps2rna_psj[i];
        if (psj->sjrmt != 0) {
            SJRMT_Destroy(psj->sjrmt);
        }
        if (psj->sjuni != 0) {
            psj->sjuni->vtbl->destroy(psj->sjuni);
        }
        if (psj->sjx != 0) {
            SJX_Destroy(psj->sjx);
        }
        memset(psj, 0, sizeof(*psj));
    }
    if (ps2rna_iop_alloced == 1) {
        sceSifFreeIopHeap(ps2rna_iop_heap);
        ps2rna_iop_heap = 0;
        ps2rna_iop_alloced = 0;
    }
}
