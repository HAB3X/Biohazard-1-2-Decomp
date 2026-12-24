// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxsjd.c */
/* CRI ADX stream decoder (ADXSJD): decoding from one stream joint into others, and what the handle knows.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxsjd.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a sound value (a sample) is one
   measurement of the sound wave (tens of thousands make a second); a channel is one track of a sound, such as the left
   or the right; a header is the short description at the front of a sound file (its rate, channels, loop points and so
   on); a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room (SJ_LIN_FREE) and
   waiting data (SJ_LIN_DATA); the decoder (unpacker) turns packed sound data back into sound values; AHX and AC-3 are
   two other ways of packing sound (AHX mostly for speech, AC-3 for surround sound); a loop is a stretch of a sound that
   plays again and again, as music does; the sound player (ADXT) plays one sound from its start to its end; a scrambled
   sound needs its key text to unpack, a guard against copying.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/adxdcd.h"

void adxsjd_clear(AdxSjdObj *sjd);

/* Tells a sound decoder's AHX and AC-3 parts that no more data is coming.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_TermSupply
void ADXSJD_TermSupply(AdxSjdObj *sjd) {
    ADXB_AhxTermSupply(sjd->adxb);
    ADXB_Ac3TermSupply(sjd->adxb);
}

/* Starts a sound decoder: its counts are cleared and the next thing it does is read the sound's header.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_Start
void ADXSJD_Start(AdxSjdObj *sjd) {
    adxsjd_clear(sjd);
    sjd->stat = ADXSJD_STAT_DECHDR;
}

/* Stops a sound decoder and its unpacker.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_Stop
void ADXSJD_Stop(AdxSjdObj *sjd) {
    ADXB_Stop(sjd->adxb);
    sjd->stat = ADXSJD_STAT_STOP;
}

/* Answers the unpacker's question "where does the next sound go": takes a stretch of free room from each channel's
   output pipe, and gives its place in the sound memory, how much room there is (up to a set limit), and how many
   sound values are left before the "reached this point" mark.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c adxsjd_get_wr
short *adxsjd_get_wr(void *obj, int *offset, int *room, int *until_trap) {
    AdxSjdObj *sjd = obj;
    SfdSj *sjo = sjd->sjo[0];
    int ch;
    int n;

    /* Take up to 0x4000 bytes (16 KB) of free room from each channel's output pipe. */
    for (ch = 0; ch < ADXB_GetNumChan(sjd->adxb); ch++) {
        sjd->sjo[ch]->vtbl->getChunk(sjd->sjo[ch], SJ_LIN_FREE, 0x4000, &sjd->cko[ch]);
    }
    /* The place and the room, counted in sound values (2 bytes each, so / 2), the room no more than the decoder's
       limit. */
    *offset = (sjd->cko[0].data - (char *)SJRBF_GetBufPtr(sjo)) / 2;
    n = sjd->cko[0].len / 2;
    *room = n < sjd->maxdecsmpl ? n : sjd->maxdecsmpl;
    /* Values left before the mark; with no mark set, a count too big to reach (0x1FFFFFFF). */
    if (sjd->dtrpsmpl >= 0) {
        *until_trap = sjd->dtrpsmpl - sjd->dtrpcnt;
    } else {
        *until_trap = 0x1fffffff;
    }
    return ADXB_GetPcmBuf(sjd->adxb);
}

/* Gets the next stretch of packed sound ready for the unpacker. In: `sjd`, the decoder.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c adxsjd_decexec_start
void adxsjd_decexec_start(AdxSjdObj *sjd) {
    AdxbObj *adxb;
    SfdSj *sji;
    SfdSjChunk rest;
    short ofst;
    int i;
    int len;
    int found;

    adxb = sjd->adxb;
    sji = sjd->sji;
    /* Step 1. If the "reached this point" mark has been passed, call its function (this is how loops are made). */
    if (sjd->dtrpsmpl >= 0 && sjd->dtrpcnt >= sjd->dtrpsmpl && sjd->dtrpfunc != 0) {
        sjd->dtrpfunc(sjd->dtrpobj);
    }
    /* Step 2. When set to finish on empty input and the input is empty: finished. */
    if (sjd->empty_end == 1 && sji->vtbl->getNumData(sji, SJ_LIN_DATA) == 0) {
        sjd->stat = ADXSJD_STAT_DECEND;
        return;
    }
    /* Step 3. Take all the data waiting (0x7FFFFFFF: as much as there is). If it starts with the ADX end block (its
       first two bytes, read high byte first, are 0x8001): finished; use the block up, then every zero byte after it,
       until a byte that is not zero or the end of the data. */
    sji->vtbl->getChunk(sji, SJ_LIN_DATA, 0x7fffffff, &sjd->cki);
    if (ADXB_GetFormat(adxb) == ADXB_FORMAT_ADX && sjd->cki.len >= 4
        && (unsigned short)((*(unsigned short *)sjd->cki.data << 8) | ((unsigned char *)sjd->cki.data)[1]) == 0x8001) {
        sjd->stat = ADXSJD_STAT_DECEND;
        if (ADX_DecodeFooter(sjd->cki.data, sjd->cki.len, &ofst) == 0) {
            if (sjd->cki.len < ofst) {
                sji->vtbl->ungetChunk(sji, SJ_LIN_DATA, &sjd->cki);
                return;
            }
            SJ_SplitChunk(&sjd->cki, ofst, &sjd->cki, &rest);
            sji->vtbl->putChunk(sji, SJ_LIN_FREE, &sjd->cki);
            sji->vtbl->ungetChunk(sji, SJ_LIN_DATA, &rest);
        }
        for (;;) {
            sji->vtbl->getChunk(sji, SJ_LIN_DATA, 0x7fffffff, &sjd->cki);
            len = sjd->cki.len;
            if (len == 0) {
                break;
            }
            for (i = 0; i < sjd->cki.len; i++) {
                if (sjd->cki.data[i] != 0) {
                    break;
                }
            }
            found = i < len;
            SJ_SplitChunk(&sjd->cki, i, &sjd->cki, &rest);
            sji->vtbl->putChunk(sji, SJ_LIN_FREE, &sjd->cki);
            sji->vtbl->ungetChunk(sji, SJ_LIN_DATA, &rest);
            if (found) {
                break;
            }
        }
        return;
    }
    /* Step 4. All the sound values have been unpacked: finished. */
    if (sjd->decpos >= ADXSJD_GetTotalNumSmpl(sjd)) {
        sjd->stat = ADXSJD_STAT_DECEND;
        sji->vtbl->ungetChunk(sji, SJ_LIN_DATA, &sjd->cki);
        return;
    }
    /* Step 5. No room in the output for a whole block: try again later. */
    if (ADXSJD_GetBlkSmpl(sjd) > sjd->sjo[0]->vtbl->getNumData(sjd->sjo[0], SJ_LIN_FREE) / 2) {
        sji->vtbl->ungetChunk(sji, SJ_LIN_DATA, &sjd->cki);
        return;
    }
    /* Step 6. The AHX and AC-3 parts take their data from the pipe themselves, so it goes back. Hand the data to the
       unpacker and start it. */
    if (ADXB_GetFormat(adxb) == ADXB_FORMAT_AHX) {
        sji->vtbl->ungetChunk(sji, SJ_LIN_DATA, &sjd->cki);
    }
    if (ADXB_GetFormat(adxb) == ADXB_FORMAT_AC3) {
        sji->vtbl->ungetChunk(sji, SJ_LIN_DATA, &sjd->cki);
    }
    ADXB_EntryData(adxb, sjd->cki.data, sjd->cki.len);
    ADXB_Start(adxb);
}

/* Collects what the unpacker produced in a round. In: `sjd`, the decoder.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c adxsjd_decexec_end
void adxsjd_decexec_end(AdxSjdObj *sjd) {
    AdxbObj *adxb;
    SfdSj *sji;
    SfdSjChunk ck;
    SfdSjChunk rest;
    int total;
    int bytes;
    int n;
    int ch;

    adxb = sjd->adxb;
    sji = sjd->sji;
    /* Step 1. Take the counts of bytes used and sound values made, never more values than the sound has left. */
    total = ADXB_GetTotalNumSmpl(adxb);
    bytes = ADXB_GetDecDtLen(adxb);
    n = ADXB_GetDecNumSmpl(adxb);
    total -= sjd->decpos;
    if (n >= total) {
        n = total;
    }
    /* Step 2. Hand the used input back to the input pipe as free, and keep the rest. */
    SJ_SplitChunk(&sjd->cki, bytes, &ck, &rest);
    sji->vtbl->putChunk(sji, SJ_LIN_FREE, &ck);
    sji->vtbl->ungetChunk(sji, SJ_LIN_DATA, &rest);
    /* Step 3. For each channel: show the new sound to the game's filter function if one is set, pass it on down the
       output pipe as data, and hand back the unused room. */
    for (ch = 0; ch < ADXB_GetNumChan(sjd->adxb); ch++) {
        SJ_SplitChunk(&sjd->cko[ch], n * 2, &ck, &rest);
        if (sjd->dfltfunc != 0) {
            sjd->dfltfunc(sjd->dfltobj, ch, ck.data, ck.len);
        }
        sjd->sjo[ch]->vtbl->putChunk(sjd->sjo[ch], SJ_LIN_DATA, &ck);
        sjd->sjo[ch]->vtbl->ungetChunk(sjd->sjo[ch], SJ_LIN_FREE, &rest);
    }
    /* Step 4. Add to the running totals and make the unpacker ready for the next stretch. */
    sjd->total_decsmpl += n;
    sjd->total_decdtlen += bytes;
    sjd->decpos += n;
    sjd->dtrpcnt += n;
    sjd->dtrpdtlen += bytes;
    ADXB_Reset(adxb);
}

/* Adds to a decoder's running totals what an AHX or AC-3 part did in a round. Those parts move the data themselves.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c adxsjd_decexec_extra
void adxsjd_decexec_extra(AdxSjdObj *sjd) {
    AdxbObj *adxb = sjd->adxb;
    int total = ADXB_GetTotalNumSmpl(adxb);
    int added = ADXB_GetDecDtLen(adxb);
    int step = ADXB_GetDecNumSmpl(adxb);
    int remaining = total - sjd->decpos;

    if (step < remaining) {
        remaining = step;
    }
    sjd->total_decsmpl += remaining;
    sjd->total_decdtlen += added;
    sjd->decpos += remaining;
}

/* Gives how many bytes of packed data a sound decoder has unpacked so far.
   Games: Both games; File 2 also has its own copy in adx_bsc_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDecDtLen
int ADXSJD_GetDecDtLen(AdxSjdObj *sjd) {
    return sjd->total_decdtlen;
}

/* Gives how many sound values a decoder has unpacked so far.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDecNumSmpl
int ADXSJD_GetDecNumSmpl(AdxSjdObj *sjd) {
    return sjd->total_decsmpl;
}

/* Sets the sound value a decoder is taken to be at.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_SetDecPos
void ADXSJD_SetDecPos(AdxSjdObj *sjd, int value) {
    sjd->decpos = value;
}

/* Gives a sound decoder's current position in the sound. It can be set, and it moves on as sound is unpacked.
   Games: Both games; File 2 also has its own copy in adx_bsc_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDecPos
int ADXSJD_GetDecPos(AdxSjdObj *sjd) {
    return sjd->decpos;
}

/* Sets the key text used for scrambled sounds that have none of their own.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_SetDefExtString
void ADXSJD_SetDefExtString(const char *text) {
    ADXB_SetDefExtString(text);
}

/* Sets one decoder's key text for scrambled sound. The source tag below names a different function: the donor's
   function whose code is the same as this one's.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_ResetDefFmt (the same bytes as this function, under the donor's name)
void ADXSJD_SetExtString(AdxSjdObj *sjd, const char *text) {
    ADXB_SetExtString(sjd->adxb, text);
}

/* Stores the game's function that is shown each stretch of unpacked sound before it goes to the output. A game can
   use it to watch or change the sound.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_EntryFltFunc
void ADXSJD_EntryFltFunc(AdxSjdObj *sjd, void (*func)(void *context, int ch, char *data, int len), void *context) {
    sjd->dfltfunc = func;
    sjd->dfltobj = context;
}

/* Stores the function a decoder calls when it reaches a set point in the sound. The sound player uses it to loop.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_EntryTrapFunc
void ADXSJD_EntryTrapFunc(AdxSjdObj *sjd, void (*func)(void *context), void *context) {
    sjd->dtrpfunc = func;
    sjd->dtrpobj = context;
}

/* Sets after how many sound values the "reached this point" function is called; a negative number for never.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_SetTrapNumSmpl
void ADXSJD_SetTrapNumSmpl(AdxSjdObj *sjd, int value) {
    sjd->dtrpsmpl = value;
}

/* Gives after how many sound values the "reached this point" function is called.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetTrapNumSmpl
int ADXSJD_GetTrapNumSmpl(AdxSjdObj *sjd) {
    return sjd->dtrpsmpl;
}

/* Sets the count of sound values towards the "reached this point" mark.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_SetTrapCnt
void ADXSJD_SetTrapCnt(AdxSjdObj *sjd, int value) {
    sjd->dtrpcnt = value;
}

/* Gives the count of sound values towards the "reached this point" mark.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetTrapCnt
int ADXSJD_GetTrapCnt(AdxSjdObj *sjd) {
    return sjd->dtrpcnt;
}

/* Gives the cutoff frequency in the sound's header: the number the unpacker works its sound prediction out from
   (ADX stores each value as a small change from a guess made from the two values before).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetCof
int ADXSJD_GetCof(AdxSjdObj *sjd) {
    return ADXB_GetCof(sjd->adxb);
}

/* Gives how many loops the sound's header lists.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetNumLoop
int ADXSJD_GetNumLoop(AdxSjdObj *sjd) {
    return ADXB_GetNumLoop(sjd->adxb);
}

/* Gives how many silent sound values were put in front of the sound so its loop starts on a block boundary.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetLpInsNsmpl
int ADXSJD_GetLpInsNsmpl(AdxSjdObj *sjd) {
    return ADXB_GetLpInsNsmpl(sjd->adxb);
}

/* Gives the sound value the loop starts at.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetLpStartPos
int ADXSJD_GetLpStartPos(AdxSjdObj *sjd) {
    return ADXB_GetLpStartPos(sjd->adxb);
}

/* Gives where the loop starts, in bytes; 0 without a decoder.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetLpStartOfst
int ADXSJD_GetLpStartOfst(AdxSjdObj *sjd) {
    if (sjd == 0) {
        return 0;
    }
    return ADXB_GetLpStartOfst(sjd->adxb);
}

/* Gives the sound value the loop ends at.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetLpEndPos
int ADXSJD_GetLpEndPos(AdxSjdObj *sjd) {
    return ADXB_GetLpEndPos(sjd->adxb);
}

/* Gives where the loop ends, in bytes.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetLpEndOfst
int ADXSJD_GetLpEndOfst(AdxSjdObj *sjd) {
    return ADXB_GetLpEndOfst(sjd->adxb);
}

/* Gives the length of the header's extra information block (identity, volume, positions); 0 when there is none.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetAinfLen
int ADXSJD_GetAinfLen(AdxSjdObj *sjd) {
    return ADXB_GetAinfLen(sjd->adxb);
}

/* Gives the volume the sound's header asks for; 0 when the header has none or has not been read yet.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDefOutVol
short ADXSJD_GetDefOutVol(AdxSjdObj *sjd) {
    if (ADXB_GetAinfLen(sjd->adxb) > 0 && (sjd->stat == ADXSJD_STAT_DECODE || sjd->stat == ADXSJD_STAT_DECEND)) {
        return ADXB_GetDefOutVol(sjd->adxb);
    }
    return 0;
}

/* Gives the left-right position the sound's header asks for, for one channel; -128 ("not set") when the header has
   none or has not been read yet.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDefPan
short ADXSJD_GetDefPan(AdxSjdObj *sjd, int ch) {
    if (ADXB_GetAinfLen(sjd->adxb) > 0) {
        if (sjd->stat == ADXSJD_STAT_DECODE || sjd->stat == ADXSJD_STAT_DECEND) {
            return ADXB_GetDefPan(sjd->adxb, ch);
        }
    }
    return -128;
}

/* Gives the identity text in the sound's header; 0 when the header has none or has not been read yet.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDataId
char *ADXSJD_GetDataId(AdxSjdObj *sjd) {
    if (ADXB_GetAinfLen(sjd->adxb) > 0 && (sjd->stat == ADXSJD_STAT_DECODE || sjd->stat == ADXSJD_STAT_DECEND)) {
        return ADXB_GetDataId(sjd->adxb);
    }
    return 0;
}

/* Gives the length of the sound's header in bytes.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetHdrLen
int ADXSJD_GetHdrLen(AdxSjdObj *sjd) {
    return sjd->hdrlen;
}

/* Gives how many bits each sound value has in the packed data a decoder reads.
   Games: Both games; File 2 also has its own copy in adx_sjd_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetFmtBps
int ADXSJD_GetFmtBps(AdxSjdObj *sjd) {
    return ADXB_GetFmtBps(sjd->adxb);
}
