// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxb_scan.c */
/* CRI ADX decoder (ADXB): starting the library, freeing a handle, reading an ADX header and the server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a channel is one track of a sound,
   such as the left or the right; a header is the short description at the front of a sound file (its rate, channels,
   loop points and so on); the decoder (unpacker) turns packed sound data back into sound values; AHX and AC-3 are two
   other ways of packing sound (AHX mostly for speech, AC-3 for surround sound); a loop is a stretch of a sound that
   plays again and again, as music does.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define adxb_ahx_setextfunc ahxsetextfunc
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/adxdcd.h"
#include "cri/adxerrs.h"
#include "cri/skg.h"
#include "cri/string_2.h"

extern void (*adxb_ahx_setextfunc)(void *ahx, unsigned short *keys);
AdxbObj adxb_obj[16] = {0};
/* Error messages: each D_ number is the place in the program's data where one message sits (no name given yet); the
   message itself is quoted where it is used. */
extern char D_0021B7E8[];
extern char D_0021B808[];

int adxb_get_key(AdxbObj *adx, unsigned char ver, unsigned char type, int nsmpl, unsigned short *k0,
                 unsigned short *k1, unsigned short *k2);

/* Starts the unpackers: the expanding workers, the key maker, and all 16 unpacker records cleared.
   The source tag below names ADXB_Finish, whose code has the same shape: the two differ only in which parts they
   call (the Init parts here, the Finish parts there).
   ADXSJD_Init calls it when the sound library starts (ADXT_Init, at start-up).
   Name: from Digimon World 4's decomp (CRI's own name).
   How the games differ: File 2 also has its own copy in adxb_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_Finish (the same bytes as this function, under the donor's name)
void ADXB_Init(void) {
    ADXPD_Init();
    SKG_Init();
    memset(adxb_obj, 0, sizeof(adxb_obj));
}

/* Frees an unpacker and its expanding worker.
   ADXSJD_Destroy calls it when a sound player is freed, and ADXB_Create to undo a half-made unpacker.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_Destroy
void ADXB_Destroy(AdxbObj *rec) {
    if (rec != 0) {
        AdxPdObj *handle = rec->xpd;
        rec->xpd = 0;
        ADXPD_Destroy(handle);
        memset(rec, 0, sizeof(*rec));
        rec->used = 0;
    }
}

/* Reads the header of an ADX sound (or of AHX, CRI's other way of packing speech) and sets the unpacker up for it. In:
   `obj`, the unpacker; `hdr`, `size`, the data. Out: the header's length; 0 when more data is needed; -1 when the sound
   cannot be played by this unpacker or no key for it can be found. ADXB_DecodeHeader calls it at the start of every ADX
   or AHX sound.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_DecodeHeaderAdx
int ADXB_DecodeHeaderAdx(AdxbObj *obj, unsigned char *hdr, int size) {
    unsigned short dly1[2];
    unsigned short dly2[2];
    unsigned short keys[4];
    short hdrlen;
    unsigned char ver;
    unsigned char flag;
    short k0;
    short k1;
    short k2;

    /* Step 1. Read the basic values: bits, block size, channels, sampling rate, length. */
    obj->hdcdflag = 1;
    if (ADX_DecodeInfo(hdr, size, &hdrlen, &obj->code, &obj->bps, &obj->blklen, &obj->nch, &obj->sfreq,
                       &obj->total_nsmpl, &obj->blknsmpl) < 0) {
        return 0;
    }
    /* Step 2 (AHX speech). The unpacker must have an AHX part. Set the fixed AHX layout, find the key, and hand it
       to the AHX part. */
    if (obj->code >= 5) {
        if (obj->ahx == 0) {
            ADXERR_CallErrFunc2(D_0021B7E8 /* "E1060101 ADXB_DecodeHeaderAdx: " */,
                                D_0021B808 /* "can't play AHX data by this handle" */);
            return -1;
        }
        obj->bps = 8;
        obj->blklen = obj->nch * 192;
        obj->blknsmpl = 96;
        obj->fmttype = ADXB_FORMAT_AHX;
        obj->cof = 0;
        obj->nloop = 0;
        obj->lp_type = 0;
        obj->lp_ins_nsmpl = 0;
        obj->lp_spos = 0;
        obj->lp_sofst = 0;
        obj->lp_epos = 0;
        obj->lp_eofst = 0;
        obj->total_ndecsmpl = 0;
        if (ADX_DecodeInfoExVer(hdr, size, &ver, &flag) < 0) {
            return 0;
        }
        keys[0] = 0;
        if (adxb_get_key(obj, ver, flag, obj->total_nsmpl, &keys[1], &keys[2], &keys[3]) < 0) {
            return -1;
        }
        if (adxb_ahx_setextfunc != 0) {
            adxb_ahx_setextfunc(obj->ahx, keys);
        }
    /* Step 2 (ADX). Find the key and give it to the worker; read the frequency setting and the starting values and
       give the worker its formula; read the loop points and the extra information block. */
    } else {
        if (ADX_DecodeInfoExVer(hdr, size, &ver, &flag) < 0) {
            return 0;
        }
        if (adxb_get_key(obj, ver, flag, obj->total_nsmpl, &k0, &k1, &k2) < 0) {
            return -1;
        }
        ADXPD_SetExtPrm(obj->xpd, k0, k1, k2);
        if (ADX_DecodeInfoExADPCM2(hdr, size, &obj->cof) < 0) {
            return 0;
        }
        if (ADX_DecodeInfoExIdly(hdr, size, dly1, dly2) < 0) {
            return 0;
        }
        ADXPD_SetCoef(obj->xpd, obj->sfreq, obj->cof);
        ADXPD_SetDly(obj->xpd, dly1, dly2);
        ADX_DecodeInfoExLoop(hdr, size, &obj->lp_ins_nsmpl, &obj->nloop, &obj->lp_type, &obj->lp_spos,
                             &obj->lp_sofst, &obj->lp_epos, &obj->lp_eofst);
        ADX_DecodeInfoAinf(hdr, size, &obj->ainf_len, obj->dataid, &obj->def_outvol, obj->def_pan);
        obj->fmttype = ADXB_FORMAT_ADX;
    }
    /* Step 3. Pass the layout on to the working record and start from the beginning. */
    obj->dp.nch = obj->nch;
    obj->dp.blksize = obj->blklen;
    obj->dp.blknsmpl = obj->blknsmpl;
    obj->dp.pcmbuf = obj->pcmbuf;
    obj->dp.pcmbsize = obj->pcmbsize;
    obj->dp.pcmbdist = obj->pcmbdist;
    obj->curwpos = 0;
    return hdrlen;
}

/* Does one round of work for every unpacker in use.
   No code in either game calls it.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_ExecServer
void ADXB_ExecServer(void) {
    AdxbObj *slot = adxb_obj;
    int remaining = 15;

    do {
        if (slot->used == 1) {
            ADXB_ExecHndl(slot);
        }
        remaining--;
        slot++;
    } while (remaining >= 0);
}
