// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > ps2_rna_scan.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/ps2_rna.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   channel is one track of a sound, such as the left or the right; a pipe is CRI's queue of data (SJ) between two parts
   of the library, with two lanes: free room (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the decoder (unpacker) turns
   packed sound data back into sound values; a loop is a stretch of a sound that plays again and again, as music does;
   the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define RNACRS_Lock SJCRS_BeginSvr
#define RNACRS_Unlock SJCRS_EndSvr
#include "cri/structs_ob.h" /* Outbreak's layout */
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
#define PS2RNA_MAX_OBJ 16

ADXRNA_OBJ ps2rna_obj[PS2RNA_MAX_OBJ] = {0};

extern ;

/* Switches the flow of sound across to the second processor on or off for a sound output. Switching off stops every
   channel's transfer. PS2RNA_Stop and ADXRNA_SetTransSw call it when a sound player starts or stops sending sound.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetTransSw
void PS2RNA_SetTransSw(ADXRNA rna, Sint32 sw)  {
    Sint32 i;
    Sint32 v1;

    rna->trans_sw = sw;
    v1 = rna->num_chan;

    if (sw == 1) {
        return;
    }

    for (i = 0; i < v1; i++) {
        DTR_Stop(rna->dtr[i]);
        rna->trans_stopped = 1;
        rna->trans_sw = 0;
    }
}

/* Switches a sound output's playing on or off; the change is sent to the second processor with the next message.
   ADXRNA_SetPlaySw and PS2RNA_Stop call it when a sound player starts, pauses or stops.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetPlaySw
void PS2RNA_SetPlaySw(ADXRNA rna, Sint32 sw)  {
    rna->play_sw = sw;
}

/* Sets a sound output's "throw the waiting sound away" switch; sent to the second processor with the next message. Only
   code not yet turned into C calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetDiscardSw
void PS2RNA_SetDiscardSw(ADXRNA rna, Sint32 sw)  {
    rna->discard_sw = sw;
}

/* Does one pass of work for a sound output whose flow is switched on. Once every channel's transfer is idle and its
   pipe across (the near pipe, `unk8`, which holds the sound waiting to cross) is completely empty, each pipe's free
   room is joined back into one piece (a ring's free room can lie in two pieces, at its end and its start) and the
   transfers are started again. `var_s2` counts the channels that are idle and empty. PS2RNA_ExecServer runs it for each
   sound output in use, each time the sound server runs.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_ExecHndl
void PS2RNA_ExecHndl(ADXRNA rna)  {
    SJCK chunk;
    Sint32 var_s2;
    Sint32 i;

    if (rna->trans_sw != 1) {
        return;
    }

    var_s2 = 0;

    /* Step 1. Count the channels that are idle and empty; all of them must be. */
    for (i = 0; i < rna->num_chan; i++) {
        if (DTR_GetStat(rna->dtr[i]) == 1) {
            continue;
        }

        if (SJ_GetNumData(rna->psj[i]->unk8, 0) != rna->iop_buf_size) {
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

    /* Step 2. For each channel: join the pipe's free room back into one piece (it must then be the pipe's full size,
       or the game freezes in an endless wait), clear the "throw away" switch, and start the transfer. */
    for (i = 0; i < rna->num_chan; i++) {
        SJ_GetChunk(rna->psj[i]->unk8, 0, SJCK_LEN_MAX, &chunk);
        SJ_PutChunk(rna->psj[i]->unk8, 0, &chunk);
        SJ_GetChunk(rna->psj[i]->unk8, 0, SJCK_LEN_MAX, &chunk);

        if (chunk.len != rna->iop_buf_size) {
            while (1) {}
        }

        SJ_PutChunk(rna->psj[i]->unk8, 0, &chunk);
        rna->discard_sw = 0;
        DTR_Start(rna->dtr[i]);
    }
}

/* Does one pass of work for the sound output part: every output in use, then the transfers and the pipes to the second
   processor (the sound chip's processor). ADXRNA_ExecServer runs it each time the sound library's server runs.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_ExecServer
void PS2RNA_ExecServer()  {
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

/* Sets how many channels a sound output plays.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetNumChan
void PS2RNA_SetNumChan(ADXRNA rna, Sint32 num_chan)  {
    rna->num_chan = num_chan;
}

extern char D_0021F540[];

/* Sets a sound output's rate in sound values (samples) a second. Only 48,000, or a rate that 48,000 divides by an even
   number (24,000, 12,000, 8,000 and so on), is accepted; any other rate prints the rate and freezes the game (an
   endless wait). ADXRNA_SetSfreq calls it when a sound's header has been read.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetSfreq
void PS2RNA_SetSfreq(ADXRNA rna, Sint32 sfreq)  {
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

extern char D_0021F518[];
extern char D_0021F590[];
void scePrintf(const char *fmt, ...);

/* Would set where in the sound a sound output starts; not provided here, it only prints a note for developers.
   ADXRNA_SetStartSmpl calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void PS2RNA_SetStartSmpl(void) {
    scePrintf(D_0021F518);
}

/* Would give where in the sound a sound output starts; not provided here, it prints a note for developers. Out: 0. No
   code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
int PS2RNA_GetStartSmpl(void) {
    scePrintf(D_0021F590);
    return 0;
}

/* Sets a sound output's volume (`out_vol`), kept within -999 (silent) to 0 (full), in tenths of a decibel; the next
   message to the second processor carries it. ADXRNA_SetOutVol passes it on whenever a sound player's volume changes.
   Name: from Monster Hunter's and Auto Modellista's symbol tables (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void PS2RNA_SetOutVol(ADXRNA rna, Sint32 vol) {
    if (vol > 0) {
        vol = 0;
    }
    if (vol < -999) {
        vol = -999;
    }
    rna->out_vol = vol;
}

/* Gives the left-right position of one channel of a sound output (`pan`, from -15, far left, to 15, far right). In:
   `rna`, the sound output; `n`, the channel (0 left, 1 right). No code in either game calls it by name.
   Name: from Monster Hunter's and Auto Modellista's symbol tables (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
int PS2RNA_GetOutPan(ADXRNA rna, Sint32 n) {
    return rna->pan[n];
}

/* Gives how many bits (the 0s and 1s a number is stored as) each sound value has in the sound output: always 16.
   ADXRNA_GetBitPerSmpl calls it.
   Name: from a Capcom game's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
int PS2RNA_GetBitPerSmpl(void) {
    return 16;
}

/* Gives the near pipe of one channel: the pipe on this side that holds that channel's sound before it goes across to
   the second processor (the sound chip's processor). The sound output keeps one channel link per channel, and the near
   pipe is one of the link's parts. In: `rna`, the sound output; `n`, the channel. Out: the pipe. adxt_disp_rna_stat
   runs it to print the pipe's fill for developers.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
int PS2RNA_GetSjtmp(char *rna, int n) {
    int **sj = (int **)(rna + n * 4);

    return sj[2][2];
}

/* Gives the record of one channel's far pipe: the pipe on the second processor's side (the sound chip's processor),
   another part of the channel link (see PS2RNA_GetSjtmp). In: `rna`, the sound output; `n`, the channel. Out: the
   record. adxt_disp_rna_stat runs it to print the pipe's fill for developers.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
int PS2RNA_GetSjiop(char *rna, int n) {
    int **sj = (int **)(rna + n * 4);

    return sj[2][1];
}

#define PS2RNA_MAX_OBJ 16

extern char D_0021F430[], D_0021F458[], D_0021F480[]; /* the three error messages */

/* Makes a sound output: the part that carries a sound player's unpacked sound across to the second processor (the
   console's smaller chip), which plays it. ADXRNA_Create runs it when a sound player is made, for music, voices and
   movie sound. In: `sjo`, the sound player's output pipes (CRI's queues that pass data from one part to the next), one
   for each channel; `maxnch`, the most channels. Out: the output, or 0 when no record is free or a part could not be
   made. Its three error texts, printed when a channel link is missing (D_0021F430), when the second processor cannot
   make its side (D_0021F458) and when a transfer cannot be made (D_0021F480), go to the debug console, a developer's
   screen no player sees. Each channel link has two ends: `unk4`, the far pipe on the second processor, and `unk8`, the
   near pipe on this side.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_Create
ADXRNA PS2RNA_Create(SJ* sjo, Sint32 maxnch) {
    intptr_t snd_buf[4];
    intptr_t rcv_buf[1];
    PS2PSJ psj;
    Sint32 i;
    Sint32 j;
    Sint32 k;
    ADXRNA rna;

    /* Step 1. Find a free record. */
    for (i = 0; i < PS2RNA_MAX_OBJ; i++) {
        rna = &ps2rna_obj[i];

        if (rna->used == 0) {
            break;
        }
    }

    if (i == PS2RNA_MAX_OBJ) {
        return NULL;
    }

    memset(rna, 0, sizeof(ADXRNA_OBJ));
    rna->maxnch = maxnch;

    /* Step 2. Take a channel link for each channel; if one is missing, give them all back. */
    for (i = 0; i < maxnch; i++) {
        psj = ps2rna_get_psj();
        rna->psj[i] = psj;

        if (psj == NULL) {
            scePrintf(D_0021F430);

            for (j = 0; j < maxnch; j++) {
                psj = rna->psj[j];

                if (psj != NULL) {
                    ps2rna_release_psj(psj);
                }
            }

            return NULL;
        }
    }

    /* Step 3. Ask the second processor to make its side of the output (request 8), giving it its ends of the links;
       it answers with its side's number, kept in rna->iop_id. */
    snd_buf[0] = maxnch;
    snd_buf[1] = 0;

    for (i = 0; i < maxnch; i++) {
        snd_buf[2 + i] = rna->psj[i]->unk4;
    }

    rna->iop_id = DTX_CallUrpc(PS2RNA_RPC_CREATE, snd_buf, 4, rcv_buf, 1);

    if (rna->iop_id == 0) {
        scePrintf(D_0021F458);
        return NULL;
    }

    /* Step 4. Make a transfer for each channel, from the sound player's pipe to the link. On failure undo everything:
       request 9 frees the second processor's side. That request sits inside the loop over the channels, so it is
       sent once for each channel. */
    for (i = 0; i < maxnch; i++) {
        rna->dtr[i] = DTR_Create(sjo[i], rna->psj[i]->unk8);

        if (rna->dtr[i] == 0) {
            scePrintf(D_0021F480);

            for (k = 0; k < maxnch; k++) {
                if (rna->dtr[k] != 0) {
                    DTR_Destroy(rna->dtr[k]);
                }

                if (rna->iop_id != 0) {
                    snd_buf[0] = rna->iop_id;
                    DTX_CallUrpc(PS2RNA_RPC_DESTROY, snd_buf, 1, NULL, 0);
                }

                if (rna->psj[k] != NULL) {
                    ps2rna_release_psj(rna->psj[k]);
                }
            }

            return NULL;
        }
    }

    /* Step 5. Set the starting values: not playing, full volume, centre positions, flow off. */
    for (i = 0; i < maxnch; i++) {
        rna->sjo[i] = sjo[i];
    }

    rna->play_sw = 0;
    rna->sent_play_sw = 0;
    rna->num_chan = maxnch;
    rna->sent_num_chan = maxnch;
    rna->out_vol = 0;
    rna->sent_out_vol = 0;
    rna->cmd10_value = 0;
    rna->sent_cmd10_value = 0;
    rna->discard_sw = 0;
    rna->sent_discard_sw = 0;

    for (i = 0; i < maxnch; i++) {
        rna->pan[i] = 0;
        rna->sent_pan[i] = 0;
    }

    rna->trans_sw = 0;
    rna->trans_stopped = 1;
    rna->unk24 = 0;
    rna->sjo_size = SJ_GetNumData(sjo[0], 1) + SJ_GetNumData(sjo[0], 0);
    rna->iop_buf_size = 0x4000;
    rna->used = 1;
    return rna;
}

/* One command in the regular message to the second processor. */
typedef struct {
    Sint16 cmd;             /* which setting: the PS2RNA_CMD_ numbers below */
    void* iop_id;           /* the sound output, by the second processor's number for it */
    Sint32 value;           /* the new value (for left-right positions, the channel) */
    Sint32 value2;          /* volume and left-right position: the value itself */
} PS2RNA_Cmd;

/* The message: how many commands, then the commands. */
typedef struct {
    Sint32 count;
    char pad4[0xC];
    PS2RNA_Cmd items[0];
} PS2RNA_CmdList;

/* The command numbers, as ps2rna_sndcbf uses them. */
#define PS2RNA_CMD_PLAY 2       /* start (1) or stop (0) playing */
#define PS2RNA_CMD_NUM_CHAN 3   /* the number of channels */
#define PS2RNA_CMD_SFREQ 4      /* the sampling rate (sound values a second) */
#define PS2RNA_CMD_VOLUME 5     /* the volume, in the sound chip's scale */
#define PS2RNA_CMD_DISCARD 8    /* throw the waiting sound away */
#define PS2RNA_CMD_PAN 9        /* one channel's left-right position */
#define PS2RNA_CMD_10 10        /* not known yet (taken to be the extra Dolby output) */
#define PS2RNA_MAX_CMDS 0x80    /* a message holds 128 commands at most */

extern Sint32 D_00202A18[];             /* ps2rna_dbtbl: the IOP volume for each attenuation */

/* Fills in the regular message to the second processor. For every sound output in use it adds one command for each
   setting that has changed since the last message: throw away, stop playing, extra output, channels, sampling rate,
   volume, left-right positions, and start playing. A message holds 128 commands at most. Stopping is sent before the
   other changes and starting after them, so the changes never take effect mid-sound. The message link calls it each
   time it sends its regular message; no code calls it by name.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c ps2rna_sndcbf
void ps2rna_sndcbf(void* object, void* arg1, Sint32 arg2) {
    ADXRNA rna;
    Sint32 i;
    Sint32 j;
    Sint32 k;
    PS2RNA_CmdList* head = (PS2RNA_CmdList*)arg1;
    PS2RNA_Cmd* items = head->items;

    j = 0;

    for (i = 0; i < 16; i++) {
        rna = &ps2rna_obj[i];

        if (rna->used != 1) {
            continue;
        }

        if (j == PS2RNA_MAX_CMDS) {
            goto end;
        }

        /* Throw the waiting sound away. */
        if (rna->discard_sw != rna->sent_discard_sw) {
            items[j].cmd = PS2RNA_CMD_DISCARD;
            items[j].iop_id = rna->iop_id;
            items[j].value = rna->discard_sw;
            rna->sent_discard_sw = rna->discard_sw;
            j += 1;
        }

        if (j == PS2RNA_MAX_CMDS) {
            goto end;
        }

        /* Stop playing. */
        if (rna->play_sw == 0 && rna->sent_play_sw == 1) {
            items[j].cmd = PS2RNA_CMD_PLAY;
            items[j].iop_id = rna->iop_id;
            items[j].value = rna->play_sw;
            rna->sent_play_sw = rna->play_sw;
            j += 1;
        }

        if (j == PS2RNA_MAX_CMDS) {
            goto end;
        }

        /* Command 10 (taken to be the extra Dolby output; its value only ever changes in PS2RNA_Create). */
        if (rna->cmd10_value != rna->sent_cmd10_value) {
            items[j].cmd = PS2RNA_CMD_10;
            items[j].iop_id = rna->iop_id;
            items[j].value = rna->cmd10_value;
            rna->sent_cmd10_value = rna->cmd10_value;
            j += 1;
        }

        if (j == PS2RNA_MAX_CMDS) {
            goto end;
        }

        /* Number of channels. */
        if (rna->num_chan != rna->sent_num_chan) {
            items[j].cmd = PS2RNA_CMD_NUM_CHAN;
            items[j].iop_id = rna->iop_id;
            items[j].value = rna->num_chan;
            rna->sent_num_chan = rna->num_chan;
            j += 1;
        }

        if (j == PS2RNA_MAX_CMDS) {
            goto end;
        }

        /* Sampling rate. */
        if (rna->sfreq != rna->sent_sfreq) {
            items[j].cmd = PS2RNA_CMD_SFREQ;
            items[j].value = rna->sfreq;
            rna->sent_sfreq = rna->sfreq;
            items[j].iop_id = rna->iop_id;
            j += 1;
        }

        if (j == PS2RNA_MAX_CMDS) {
            goto end;
        }

        /* Volume, turned from tenths of a decibel (the usual measure of loudness) into the sound chip's own scale by
           a table (D_00202A18, the sound chip's volume for each step of quietness). */
        if (rna->out_vol != rna->sent_out_vol) {
            int y = D_00202A18[-rna->out_vol];
            items[j].cmd = PS2RNA_CMD_VOLUME;
            items[j].iop_id = rna->iop_id;
            items[j].value = 0;
            items[j].value2 = y;
            rna->sent_out_vol = rna->out_vol;
            j += 1;
        }

        if (j == PS2RNA_MAX_CMDS) {
            goto end;
        }

        if (j == 0x7F) {
            goto end;
        }

        /* Left-right position of each channel. The list holds 128 commands (0x80); the stop at 127 above leaves room
           for one, but this loop adds one for each channel without checking.
           A mistake in CRI's code: with more than one channel changed when the list is nearly full, the loop writes
           past the 128 commands. */
        for (k = 0; k < rna->num_chan; k++) {
            if (rna->pan[k] != rna->sent_pan[k]) {
                items[j].cmd = PS2RNA_CMD_PAN;
                items[j].iop_id = rna->iop_id;
                items[j].value = k;
                items[j].value2 = rna->pan[k];
                rna->sent_pan[k] = rna->pan[k];
                j += 1;
            }
        }

        if (j == PS2RNA_MAX_CMDS) {
            goto end;
        }

        /* Start playing. */
        if (rna->play_sw == 1 && rna->sent_play_sw == 0) {
            items[j].cmd = PS2RNA_CMD_PLAY;
            items[j].iop_id = rna->iop_id;
            items[j].value = rna->play_sw;
            rna->sent_play_sw = rna->play_sw;
            j += 1;
        }

        if (j == PS2RNA_MAX_CMDS) {
            goto end;
        }
    }

/* Note how many commands the message holds. */
end:
    head->count = j;
}
