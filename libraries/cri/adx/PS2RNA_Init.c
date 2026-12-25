// cc: ee-gcc2.96 -O2 -G0 -g2
/* BOTH GAMES | libraries > cri > adx > PS2RNA_Init.c */
/* CRI PS2RNA (the sound output through the IOP): starting the library and choosing the output mode.
   From a matched decomp.me scratch (decomp.me/scratch/RKO0v).
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room (SJ_LIN_FREE) and
   waiting data (SJ_LIN_DATA); the decoder (unpacker) turns packed sound data back into sound values; the error numbers
   and texts are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define PS2RNA_WORK_SIZE 0x8D0
#define NULL 0

typedef int s32;
typedef char Sint8;
typedef signed int Sint32;
typedef char Char8;
typedef void *ADXDTX;

/* What the IOP is told about its sample memory. */
typedef struct {
    Sint32 max_voice;
    Sint32 wk;
    Sint32 wksize;
} PsmPrm;

extern Char8 *volatile ps2rna_build;
extern Sint32 ps2rna_max_voice;
extern s32 ps2rna_psm_wksize;
extern char *ps2rna_psm_wk0;
extern Sint32 ps2rna_psm_wk;
extern Sint32 ps2rna_psm_max_voice;
extern Sint32 ps2rna_init_cnt;
extern Sint32 ps2rna_eewk;
extern char *ps2rna_iopwk0;
extern Sint32 ps2rna_iopwk;
ADXDTX ps2rna_dtx = NULL;
Sint32 ps2rna_wklen = 0;
Sint8 ps2rna_ee_work[2256] = {0};
extern char D_0021F380[];
extern char D_0021F3C8[];
extern char D_0021F3F0[];
extern char PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x[];

void DTX_Init();
ADXDTX DTX_Create(Sint32, Sint32, Sint32, Sint32);
void DTX_SetRcvCbf(ADXDTX, void (*)(), void *);
void DTX_SetSndCbf(ADXDTX, void (*)(), void *);
void DTX_CallUrpc(Sint32, void *, Sint32, Sint32, Sint32);
void SJRMT_Init();
void SJX_Init();
void PS2RNA_InitIopSnd();
void ps2rna_init_psj();
void ps2rna_rcvcbf();
void ps2rna_sndcbf();
void *memset(void *, int, unsigned int);
void scePrintf(const char *fmt, ...);
void *sceSifAllocIopHeap(unsigned int);

/* Starts the sound output part of the library: the part that carries unpacked sound across to the second processor,
   which plays it. If memory on the second processor cannot be had, or the message link to it cannot be made, it
   prints a message and halts. ADXRNA_Init runs it once, when the game starts the sound library (ADXT_Init) at
   start-up.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in PS2RNA_Init_f2.c.
   Versions: Japanese. */
// src: DECOMPME RKO0v.c PS2RNA_Init
void PS2RNA_Init() {
    PsmPrm prm;

    *ps2rna_build;         /* keeps the version text in the program */

    /* Everything below runs only for the first caller. */
    if (ps2rna_init_cnt == 0) {
        /* Step 1. Start the layers underneath (pipes are CRI's holders for data on its way; these three kinds carry
           data between the two processors and send messages across), and the sound hardware on the second
           processor. */
        SJRMT_Init();
        SJX_Init();
        DTX_Init();
        PS2RNA_InitIopSnd();
        ps2rna_init_psj();
        /* Step 2. Clear this side's work memory and move its start up to the next place in memory that is a whole
           number of 64 bytes from 0 (the hardware that copies data across needs that). */
        memset(ps2rna_ee_work, 0, sizeof(ps2rna_ee_work));
        ps2rna_wklen = 0x880;
        ps2rna_eewk = (Sint32) (ps2rna_ee_work + 0x40) & ~0x3F;

        /* Step 3. Get work memory on the second processor. */
        if (ps2rna_iopwk0 == NULL) {
            ps2rna_iopwk0 = sceSifAllocIopHeap(PS2RNA_WORK_SIZE);

            if (ps2rna_iopwk0 == NULL) {
                /* "PS2RNA: E01112902: Failed, sceSifAllocIopHeap(%d) in PS2RNA_Init." */
                scePrintf(D_0021F380, PS2RNA_WORK_SIZE);
                while (1) {}
            }
        }

        /* "PS2RNA: sceSifAllocIopHeap(%d) ret=0x%08x\n" */
        scePrintf(PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x, PS2RNA_WORK_SIZE, ps2rna_iopwk0);
        ps2rna_iopwk = (Sint32) (ps2rna_iopwk0 + 0x40) & ~0x3F;
        /* Step 4. Make the message link the output uses and give it its two functions. */
        ps2rna_dtx = DTX_Create(1, ps2rna_eewk, ps2rna_iopwk, ps2rna_wklen);

        if (ps2rna_dtx == NULL) {
            scePrintf(D_0021F3C8 /* "E0100302: PS2RNA_Init can't create DTX\n" */);
            while (1) {}
        }

        DTX_SetRcvCbf(ps2rna_dtx, ps2rna_rcvcbf, NULL);
        DTX_SetSndCbf(ps2rna_dtx, ps2rna_sndcbf, NULL);

        /* Step 5. Get memory on the second processor for the voices (1,024 bytes each). */
        if (ps2rna_psm_wk0 == NULL) {
            ps2rna_psm_max_voice = ps2rna_max_voice;
            ps2rna_psm_wksize = (ps2rna_max_voice * 1024) + 0x40;
            ps2rna_psm_wk0 = sceSifAllocIopHeap(ps2rna_psm_wksize);

            if (ps2rna_psm_wk0 == NULL) {
                /* "E02041101: Failed, sceSifAllocIopHeap(%d) in PS2RNA_Init." */
                scePrintf(D_0021F3F0, ps2rna_psm_wksize);
                while (1) {}
            }

            scePrintf(PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x, ps2rna_psm_wksize, ps2rna_psm_wk0);
        }

        /* Step 6. Tell the second processor how many voices there are and where their memory is. */
        prm.max_voice = ps2rna_psm_max_voice;
        ps2rna_psm_wk = prm.wk = (Sint32) (ps2rna_psm_wk0 + 0x3F) & ~0x3F;
        prm.wksize = ps2rna_psm_wksize;
        DTX_CallUrpc(10, /* PS2RNA_RPC_SETUP_VOICE (include/cri/dtx_2.h) */ &prm, 3, 0, 0);
    }

    ps2rna_init_cnt += 1;
}

/* Tells the second processor which sound output mode to use (mono, stereo and so on, in CRI's numbering; the code
   only passes the number on). ADXPS2_SendOutMode runs it; no function in the game calls that by name.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
void PS2RNA_RestoreIopSnd(int mode) {
    int buf = mode;

    DTX_CallUrpc(0xB, /* PS2RNA_RPC_OUT_MODE (include/cri/dtx_2.h) */ &buf, 1, 0, 0);
}
