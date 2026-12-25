// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > adx > PS2RNA_Init_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/RKO0v): RKO0v.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the decoder (unpacker) turns packed sound data back into sound values;
   the error numbers and texts are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define PS2RNA_WORK_SIZE 0x8D0
#define NULL 0

typedef int s32;

typedef char Sint8;

typedef signed int Sint32;

typedef char Char8;

typedef void *ADXDTX;

typedef struct {
    Sint32 unk0;
    Sint32 unk4;
    Sint32 unk8;
} ADXDTX_UNK;

void DTX_Init();

ADXDTX DTX_Create(Sint32, Sint32, Sint32, Sint32);

void DTX_SetRcvCbf(ADXDTX, void (*)(), void *);

void DTX_SetSndCbf(ADXDTX, void (*)(), void *);

void DTX_CallUrpc(Sint32, ADXDTX_UNK *, Sint32, Sint32, Sint32);

void SJRMT_Init();

void SJX_Init();

void scePrintf(const char *fmt, ...);

void *sceSifAllocIopHeap(unsigned int);

extern Char8 *volatile ps2rna_build;

extern Sint32 ps2rna_max_voice;

extern s32 ps2rna_psm_wksize;

extern void *ps2rna_psm_wk0;

extern Sint32 ps2rna_psm_wk;

extern Sint32 ps2rna_psm_max_voice;

extern Sint32 ps2rna_init_cnt;

extern Sint32 ps2rna_eewk;

extern void *ps2rna_iopwk0;

extern Sint32 ps2rna_iopwk;

extern ADXDTX ps2rna_dtx;

extern Sint32 ps2rna_wklen;

extern Sint8 ps2rna_ee_work[0x8D0];

void PS2RNA_InitIopSnd();

void ps2rna_rcvcbf();

void ps2rna_sndcbf();

void ps2rna_init_psj();

void *memset(void *dst, int value, unsigned int size);

extern char PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x[];

extern char D_0021F3F0[];

extern char D_0021F380[];

extern char D_0021F3C8[];

/* Starts the sound output part of the library: the part that carries unpacked sound across to the second processor,
   which plays it. File 2's copy. If memory on the second processor cannot be had, or the message link to
   it cannot be made, it prints a message and halts. ADXRNA_Init runs it once, when the game starts the sound library
   (ADXT_Init) at start-up.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME RKO0v.c PS2RNA_Init
void PS2RNA_Init()  {
    ADXDTX_UNK unk;

    *ps2rna_build; /* reads the library's version text once, which keeps that text in the program */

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
                scePrintf(D_0021F380 /* "PS2RNA: E01112902: Failed, sceSifAllocIopHeap(%d) in PS2RNA_Init." */, PS2RNA_WORK_SIZE);
                while (1) {}
            }
        }

        scePrintf(PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x /* "PS2RNA: sceSifAllocIopHeap(%d) ret=0x%08x\n" */, PS2RNA_WORK_SIZE, ps2rna_iopwk0);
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
                scePrintf(D_0021F3F0 /* "E02041101: Failed, sceSifAllocIopHeap(%d) in PS2RNA_Init." */, ps2rna_psm_wksize);
                while (1) {}
            }

            scePrintf(PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x /* "PS2RNA: sceSifAllocIopHeap(%d) ret=0x%08x\n" */, ps2rna_psm_wksize, ps2rna_psm_wk0);
        }

        /* Step 6. Tell the second processor how many voices there are and where their memory is. */
        /* unk0, unk4, unk8: the voice count, the memory's place and its size (File 1's copy names them max_voice,
           wk, wksize). */
        unk.unk0 = ps2rna_psm_max_voice;
        ps2rna_psm_wk = unk.unk4 = (Sint32) (ps2rna_psm_wk0 + 0x3F) & ~0x3F;
        unk.unk8 = ps2rna_psm_wksize;
        DTX_CallUrpc(10, /* PS2RNA_RPC_SETUP_VOICE (include/cri/dtx_2.h) */ &unk, 3, 0, 0);
    }

    ps2rna_init_cnt += 1;
}
