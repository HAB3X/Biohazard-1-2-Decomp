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

#define PS2RNA_MAX_OBJ 16
#define PS2RNA_MAX_PSJ 32
#define PS2RNA_DEF_NVOICE 16
#define PS2RNA_DEF_IOP_WKSIZE 0x41000
#define PS2RNA_VOICE_IOP_WKSIZE 0x4100 /* PS2RNA_RMT_WKSIZE + PS2RNA_PSJ_BUFSIZE */
#define PS2RNA_RMT_WKSIZE 256           /* IOP work per SJRMT */
#define PS2RNA_UNI_WKSIZE 256           /* EE work per SJUNI */
#define PS2RNA_PSJ_BUFSIZE 0x4000       /* IOP buffer per voice */
#define PS2RNA_DEF_SFREQ 48000
#define PS2RNA_BIT_PER_SMPL 16
#define PS2RNA_MIN_OUTVOL (-999)
#define PS2RNA_MAX_OUTPAN 15

extern enum {
    PS2RNA_RPC_CREATE = 8,
    PS2RNA_RPC_DESTROY = 9,
    PS2RNA_RPC_OUTMODE = 11,
    PS2RNA_RPC_INIT_PORT = 12,
    PS2RNA_RPC_FINISH_PORT = 13,
    PS2RNA_RPC_START_AUX = 14,
    PS2RNA_RPC_STOP_AUX = 15,
    PS2RNA_RPC_OPEN_PORT = 16,
    PS2RNA_RPC_CLOSE_PORT = 17
};

extern enum { PS2RNA_PORT_BOTH = 2 };

extern int ps2rna_nvoice;
extern int ps2rna_iop_wksize;
extern int ps2rna_setup_voice;
extern void *ps2rna_iop_heap;
extern int ps2rna_iop_work;
extern signed char ps2rna_iop_alloced;
extern void *ps2rna_rna_heap;
extern int ps2rna_nste;
extern int ps2rna_nmono;
extern int ps2rna_aux_on;
extern int ps2rna_outmode;
extern int ps2rna_vol_tbl[];
extern int ps2rna_sent_outmode;
extern int ps2rna_port_on[2];
extern int ps2rna_port_mode;
extern int ps2rna_init_cnt;
extern void *ps2rna_dtx_heap;
extern Ps2RnaPsj ps2rna_psj[PS2RNA_MAX_PSJ];
extern char ps2rna_psj_buf[PS2RNA_MAX_PSJ][PS2RNA_UNI_WKSIZE];
extern Ps2Rna ps2rna_obj[PS2RNA_MAX_OBJ];
extern DtxObj *ps2rna_dtx;
extern char *volatile ps2rna_ver_ptr;
extern int ps2rna_rna_heap_size;
extern int ps2rna_rna_work;
extern int ps2rna_rna_nvoice;
extern int ps2rna_dtx_eewk;
extern int ps2rna_dtx_iopwk;
extern int ps2rna_dtx_bsize;
extern char ps2rna_dtx_eebuf[];
extern char PS2RNA_E01112902_Failed_sceSifAllocIopHeap_d_in_PS2RNA_Init[];
extern char E0100302_PS2RNA_Init_can_t_create_DTX[];
extern char E02041101_Failed_sceSifAllocIopHeap_d_in_PS2RNA_Init[];
void ps2rna_sndcbf(void *obj, void *buf, int size);
void ps2rna_init_port(void);
extern char E1072601_not_enough_PSJ_handle[];
extern char E0100401_can_t_create_PS2RNA_of_IOP[];
extern char E1072602_can_t_create_DTR_handle[];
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
extern char BASE_SFREQ[];
extern char PS2RNA_Start_not_implemented[];
extern char PS2RNA_ClearBuf_not_implemented[];
extern char PS2RNA_SetPcmType_not_implemented[];
extern char PS2RNA_SetStartSmpl_not_implemented[];
extern char PS2RNA_SetBitPerSmpl_not_support_d_bps[];
extern char PS2RNA_GetStartSmpl_not_implemented[];
extern char PS2RNA_IsOverflow_not_implemented[];
extern char PS2RNA_ClearOverflow_not_implemented[];
extern char PS2RNA_DiscardData_not_implemented[];
extern char PS2RNA_SetTotalNumSmpl_not_implemented[];
extern char PS2RNA_SetStmHdInfo_not_implemented[];

#define PS2RNA_IS_OFF() (ps2rna_setup_voice == 1 && ps2rna_nvoice <= 0)

void ps2rna_exec_one(Ps2Rna *rna);


// src: DW4 src/cri/ps2rna.c PS2RNA_SetupVoice
void PS2RNA_SetupVoice(int nste, int nmono) {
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
void ps2rna_init_psj(void) {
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
void ps2rna_finish_psj(void) {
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

Ps2RnaPsj *ps2rna_get_psj(void);

void ps2rna_release_psj(Ps2RnaPsj *psj);

void ps2rna_rcvcbf(void *obj, void *buf, int size);

#define PS2RNA_DTX_HEAPSIZE 2256
#define PS2RNA_DTX_BSIZE 2176
#define PS2RNA_RPC_INIT 10

extern enum {
    PS2RNA_CMD_PLAY = 2,
    PS2RNA_CMD_NCH = 3,
    PS2RNA_CMD_SFREQ = 4,
    PS2RNA_CMD_OUTVOL = 5,
    PS2RNA_CMD_STOPFLAG = 8,
    PS2RNA_CMD_OUTPAN = 9,
    PS2RNA_CMD_AUXSW = 10,
    PS2RNA_CMD_OUTMODE = 11,
    PS2RNA_CMD_DUALSW = 12,
    PS2RNA_CMD_OUTBALANCE = 13
};

typedef struct Ps2RnaCmd {
    short op;
    void *id;
    int val;
    int val2;
} Ps2RnaCmd;

void ps2rna_sndcbf(void *obj, void *data, int size);

void PS2RNA_Init(void);

void PS2RNA_SendOutMode(int outmode);

void ps2rna_init_port(void);

int ps2rna_finish_port(void);

void PS2RNA_StartAux(void);

void PS2RNA_StopAux(void);

void PS2RNA_SetAuxSw(Ps2Rna *rna, int sw);

void PS2RNA_SetDualSw(Ps2Rna *rna, int sw);

signed char PS2RNA_GetDualSw(Ps2Rna *rna);

void PS2RNA_OpenPort(unsigned int port);

void PS2RNA_ClosePort(unsigned int port);

int PS2RNA_IsPortOpen(unsigned int port);

int PS2RNA_Finish(void);

Ps2Rna *PS2RNA_Create(SfdSj **sjo, int nch);

void PS2RNA_Destroy(Ps2Rna *rna);

void PS2RNA_Start(void);

void PS2RNA_SetTransSw(Ps2Rna *rna, int sw);
void PS2RNA_SetPlaySw(Ps2Rna *rna, int sw);

void PS2RNA_Stop(Ps2Rna *rna);

void PS2RNA_SetTransSw(Ps2Rna *rna, int sw);

void PS2RNA_SetPlaySw(Ps2Rna *rna, int sw);

void PS2RNA_SetOutMode(int outmode);

int PS2RNA_GetOutMode(void);

void PS2RNA_SetStopFlag(Ps2Rna *rna, int flag);

void PS2RNA_ClearBuf(void);

void PS2RNA_SetPcmType(void);

void PS2RNA_GetTime(Ps2Rna *rna, int *ncount, int *tscale);

int PS2RNA_GetNumData(Ps2Rna *rna);

int PS2RNA_GetNumRoom(Ps2Rna *rna);

void ps2rna_exec_one(Ps2Rna *rna);

void PS2RNA_ExecServer(void);

void PS2RNA_SetStartSmpl(void);

void PS2RNA_SetNumChan(Ps2Rna *rna, int nch);

void PS2RNA_SetSfreq(Ps2Rna *rna, int sfreq);

void PS2RNA_SetOutVol(Ps2Rna *rna, int vol);

void PS2RNA_SetOutPan(Ps2Rna *rna, int ch, int pan);

void PS2RNA_SetOutBalance(Ps2Rna *rna, int balance);

int PS2RNA_SetBitPerSmpl(Ps2Rna *rna, int bps);

int PS2RNA_GetStartSmpl(void);

int PS2RNA_GetSfreq(Ps2Rna *rna);

int PS2RNA_GetOutVol(Ps2Rna *rna);

int PS2RNA_GetOutPan(Ps2Rna *rna, int ch);

int PS2RNA_GetOutBalance(Ps2Rna *rna);

int PS2RNA_GetBitPerSmpl(void);

int PS2RNA_IsOverflow(void);

void PS2RNA_ClearOverflow(void);

void PS2RNA_Flush(void);

int PS2RNA_DiscardData(Ps2Rna *rna, int nsmpl);

void PS2RNA_SetTotalNumSmpl(void);

int PS2RNA_SetStmHdInfo(Ps2Rna *rna, char *info);

SfdSj *PS2RNA_GetSjUni(Ps2Rna *rna, int ch);

void *PS2RNA_GetSjRmt(Ps2Rna *rna, int ch);
