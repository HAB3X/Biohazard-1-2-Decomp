// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > ps2_rna.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/ps2_rna.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   channel is one track of a sound, such as the left or the right; a pipe is CRI's queue of data (SJ) between two parts
   of the library, with two lanes: free room (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/dtr_2.h"
#include "cri/dtx_2.h"
#include "cri/ps2_rna.h"
#include "cri/rna_crs.h"
#include "cri/sjr_clt.h"
#include "cri/sjx.h"
#include "cri/structs_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/eekernel_7.h"
#include "cri/sifdev_2.h"
#include "cri/string_5.h"
#define PS2PSJ_MAX_OBJ 32

extern Sint32 ps2rna_max_voice;

extern void* ps2rna_psm_wk0;

extern Sint32 ps2rna_init_cnt;

extern void* ps2rna_iopwk0;

extern PS2PSJ_OBJ ps2psj_obj[PS2PSJ_MAX_OBJ];

extern DTX ps2rna_dtx;

void ps2rna_finish_psj();

/* Takes a free channel link: the pair of pipes that carries one channel's sound across to the second processor. Out:
   the link, marked in use, or 0 when all are taken. PS2RNA_Create takes one for each channel of a new sound output.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c ps2rna_get_psj
PS2PSJ ps2rna_get_psj()  {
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

/* Gives a channel link back. PS2RNA_Destroy calls it when a sound output is freed, and PS2RNA_Create when it fails part
   way.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c ps2rna_release_psj
void ps2rna_release_psj(PS2PSJ psj)  {
    psj->used = 0;
}

extern ;

/* Runs when a reply message from the second processor (the sound chip's processor, which plays the sound) arrives. It
   walks over the reply's items and does nothing with them. In: `object`, not used; `arg1`, the reply, whose first
   number is its count of items; `arg2`, not used. With no reply the game freezes (an endless wait). The message link
   calls it; no code calls it by name.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c ps2rna_rcvcbf
void ps2rna_rcvcbf(void* object, void* arg1, Sint32 arg2)  {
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

/* Tells the second processor's sound program (the console's smaller chip, which plays the sound) to shut down: request
   13. PS2RNA_Finish runs it when the last user of the sound output stops; PS2RNA_InitIopSnd (ps2_rna_scan2.c) sends 12
   at start-up.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_FinishIopSnd
void PS2RNA_FinishIopSnd()  {
    DTX_CallUrpc(PS2RNA_RPC_FINISH_SND, NULL, 0, NULL, 0);
}

/* Counts one user of the sound output part out. The last one frees the memory on the second processor (the sound chip's
   processor), closes the message link to it (DTX), gives the channel links back, and shuts down the parts it started:
   the link, the pipe movers (SJX) and the far pipes (SJRMT). ADXRNA_Finish calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_Finish
void PS2RNA_Finish()  {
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

/* Frees a sound output: its data movers (DTR, one per channel), its record on the second processor (the sound chip's
   processor), and its channel links. ADXRNA_Destroy calls it when a sound player is freed.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_Destroy
void PS2RNA_Destroy(ADXRNA rna)  {
    intptr_t snd_buf[1];
    Sint32 i;

    for (i = 0; i < rna->maxnch; i++) {
        if (rna->dtr[i] != 0) {
            DTR_Destroy(rna->dtr[i]);
        }
    }

    snd_buf[0] = rna->iop_id;
    DTX_CallUrpc(PS2RNA_RPC_DESTROY, snd_buf, 1, NULL, 0);

    for (i = 0; i < rna->maxnch; i++) {
        if (rna->psj[i] != NULL) {
            ps2rna_release_psj(rna->psj[i]);
        }
    }

    rna->used = 0;
}

/* Says how many sound values are waiting in a sound output's first channel to be sent across. `unk8` is that
   channel link's near pipe (16,384 bytes); its free room (side 0) taken from 16,384 is the waiting data, and each
   sound value is 2 bytes. ADXRNA_GetNumData calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_GetNumData
Sint32 PS2RNA_GetNumData(ADXRNA rna)  {
    return (0x4000 - SJ_GetNumData(rna->psj[0]->unk8, 0)) / 2;
}

/* Says how many more sound values a sound output's first channel has room for: the free room (side 0) of `unk8`,
   that channel link's near pipe, at 2 bytes a sound value. ADXRNA_GetNumRoom calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_GetNumRoom
Sint32 PS2RNA_GetNumRoom(ADXRNA rna)  {
    return SJ_GetNumData(rna->psj[0]->unk8, 0) / 2;
}

extern char D_0021F4A8[];
void scePrintf(const char *fmt, ...);

/* Would start a sound output; this console's output starts another way (PS2RNA_SetPlaySw), so it only prints a note for
   developers. ADXRNA_Start calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void PS2RNA_Start(void) {
    scePrintf(D_0021F4A8);
}

extern int ps2rna_dolby_flg;

/* Tells the second processor to switch the extra (Dolby) sound output on, once. ADXPS2_StartAux calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void PS2RNA_SetupDolby(void) {
    if (ps2rna_dolby_flg != 1) {
        DTX_CallUrpc(PS2RNA_RPC_DOLBY_ON, 0, 0, 0, 0);
        ps2rna_dolby_flg = 1;
    }
}

extern int ps2rna_dolby_flg;

/* Tells the second processor to switch the extra (Dolby) sound output off, if it is on. ADXPS2_StopAux calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void PS2RNA_ShutdownDolby(void) {
    if (ps2rna_dolby_flg != 0) {
        DTX_CallUrpc(PS2RNA_RPC_DOLBY_OFF, 0, 0, 0, 0);
        ps2rna_dolby_flg = 0;
    }
}

/* Sets whether a sound output's sound goes to the extra (Dolby) output. `rna + 0x48` is the sound output's extra-output
   switch. Switching it on is refused while that output is off. ADXPS2_SetStmType calls it.
   Name: worked out from what it does (it sets the extra, "aux", output's switch; CRI names that output's other
   functions ADXPS2_StartAux and ADXPS2_StopAux).
   Games: Both games.
   Versions: Japanese. */
void PS2RNA_SetAuxSw(char *rna, int sw) {
    if (*(int *)(rna + 0x48) != sw) {
        if (ps2rna_dolby_flg != 0 || sw != 1) {
            *(int *)(rna + 0x48) = (signed char)sw;
        }
    }
}
