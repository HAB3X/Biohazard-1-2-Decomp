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

/* Tells a sound decoder's AHX and AC-3 parts (the unpackers for those two other packing kinds, see the file top) that
   no more data is coming, so they unpack what they hold and finish. The sound player (ADXT) calls it when the last of a
   sound file has been read (ADXT_TermSupply, ADXT_ExecRdCompChk).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_TermSupply
void ADXSJD_TermSupply(AdxSjdObj *sjd) {
    ADXB_AhxTermSupply(sjd->adxb);
    ADXB_Ac3TermSupply(sjd->adxb);
}

/* Starts a sound decoder: its running totals (bytes and sound values unpacked so far) go back to 0, and the next thing
   it does is read the sound's header (the short description at the front of the file). The sound player calls it when a
   sound starts, and again when a sound that does not loop is played on (adxt_start_sj, adxt_nlp_trap_entry).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_Start
void ADXSJD_Start(AdxSjdObj *sjd) {
    adxsjd_clear(sjd);
    sjd->stat = ADXSJD_STAT_DECHDR;
}

/* Stops a sound decoder. It stops the unpacker (ADXB, the part that does the actual unpacking) first, then marks the
   decoder (ADXSJD, the part that feeds it data and collects its sound) stopped. The sound player calls it when a sound
   is stopped or played again from the start (ADXT_Stop, ADXT_StopWithoutLsc, adxt_RcvrReplay, adxt_nlp_trap_entry).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_Stop
void ADXSJD_Stop(AdxSjdObj *sjd) {
    ADXB_Stop(sjd->adxb);
    sjd->stat = ADXSJD_STAT_STOP;
}

/* Answers the unpacker's question "where does the next sound go". It takes a stretch of free room from each channel's
   output pipe and gives: in `offset`, where that room starts in the output memory, counted in sound values from its
   start; in `room`, how many sound values fit there (no more than the decoder's limit); in `until_trap`, how many sound
   values are left before the "reached this point" mark. Out: the unpacker's own memory for unpacked sound. The decoder
   hands this function to the unpacker when it is made (adxsjd_scan.c), and the unpacker calls it before each block.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Gets the next stretch of packed sound ready for the unpacker, or marks the decoder finished. In: `sjd`, the decoder.
   It runs as the first half of each round of unpacking (adxsjd_decode_exec), which the sound player's server
   (ADXT_ExecServer) runs over and over while a sound plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Collects what the unpacker produced in a round (a round: one pass of adxsjd_decode_exec): the used input goes back to
   the input pipe as free room, and the new sound goes down each channel's output pipe. In: `sjd`, the decoder. It runs
   as the second half of each round of ADX unpacking.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Adds to a decoder's running totals what an AHX or AC-3 part (the unpackers for those packing kinds) did in a round.
   Those parts move the data through the pipes themselves, so only the counts are left to do here. It runs in place of
   adxsjd_decexec_end for AHX and AC-3 sounds.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Gives how many bytes of packed data a sound decoder has unpacked so far (sound files are stored packed, about a
   quarter of their full size). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adx_bsc_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDecDtLen
int ADXSJD_GetDecDtLen(AdxSjdObj *sjd) {
    return sjd->total_decdtlen;
}

/* Gives how many sound values (samples, see the file top) a decoder has unpacked so far. The sound player asks it to
   report how far a sound has got and to check that the sound still moves on (ADXT_GetDecNumSmpl, ADXT_ExecErrChk).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDecNumSmpl
int ADXSJD_GetDecNumSmpl(AdxSjdObj *sjd) {
    return sjd->total_decsmpl;
}

/* Sets the decoder's place in the sound, in sound values from the sound's start. The sound player sets it back to the
   loop's start each time a loop plays again (adxt_trap_entry_lps), so the decoder knows where it is.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_SetDecPos
void ADXSJD_SetDecPos(AdxSjdObj *sjd, int value) {
    sjd->decpos = value;
}

/* Gives the decoder's place in the sound, in sound values from the sound's start. It moves on as sound is unpacked and
   goes back when a loop restarts. No code in either game calls it.
   Name: from Digimon World 4's decomp (CRI's own name).
   How the games differ: File 2 also has its own copy in adx_bsc_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDecPos
int ADXSJD_GetDecPos(AdxSjdObj *sjd) {
    return sjd->decpos;
}

/* Sets the key text used for every scrambled sound whose decoder has no key text of its own. Sound files can be stored
   scrambled so they cannot be copied out of the disc and played; the key text unscrambles them. The sound player passes
   it on from ADXT_SetDefKeyString.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_SetDefExtString
void ADXSJD_SetDefExtString(const char *text) {
    ADXB_SetDefExtString(text);
}

/* Sets one decoder's own key text for scrambled sound (see ADXSJD_SetDefExtString). The sound player passes it on from
   ADXT_SetKeyString. The source tag below names a different function: the donor's function whose code is the same as
   this one's.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_ResetDefFmt (the same bytes as this function, under the donor's name)
void ADXSJD_SetExtString(AdxSjdObj *sjd, const char *text) {
    ADXB_SetExtString(sjd->adxb, text);
}

/* Stores (registers) the game's "filter" function: the decoder shows it each stretch of unpacked sound before it goes
   to the output, so it can watch or change the sound; `context` is a value of the game's own that the decoder hands
   back with each call. The sound player passes it on from ADXT_EntryFltFunc.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_EntryFltFunc
void ADXSJD_EntryFltFunc(AdxSjdObj *sjd, void (*func)(void *context, int ch, char *data, int len), void *context) {
    sjd->dfltfunc = func;
    sjd->dfltobj = context;
}

/* Stores the function a decoder calls when it reaches the "reached this point" mark in the sound, and `context`, a
   value handed back with each call. The sound player uses it to make loops: at the loop's end it jumps back to the
   loop's start (adxt_stat_decinfo, adxt_trap_entry_lps).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_EntryTrapFunc
void ADXSJD_EntryTrapFunc(AdxSjdObj *sjd, void (*func)(void *context), void *context) {
    sjd->dtrpfunc = func;
    sjd->dtrpobj = context;
}

/* Sets after how many sound values the "reached this point" function is called; a negative number for never. The sound
   player sets it to the loop's end, or to the sound's end, when a sound starts or loops.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_SetTrapNumSmpl
void ADXSJD_SetTrapNumSmpl(AdxSjdObj *sjd, int value) {
    sjd->dtrpsmpl = value;
}

/* Gives after how many sound values the "reached this point" function is called (negative: never). No code in either
   game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetTrapNumSmpl
int ADXSJD_GetTrapNumSmpl(AdxSjdObj *sjd) {
    return sjd->dtrpsmpl;
}

/* Sets the count of sound values unpacked towards the "reached this point" mark. The sound player sets it when a sound
   starts or a loop restarts, so the count starts again from the loop's start.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_SetTrapCnt
void ADXSJD_SetTrapCnt(AdxSjdObj *sjd, int value) {
    sjd->dtrpcnt = value;
}

/* Gives the count of sound values unpacked towards the "reached this point" mark. No code in either game calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetTrapCnt
int ADXSJD_GetTrapCnt(AdxSjdObj *sjd) {
    return sjd->dtrpcnt;
}

/* Gives the sound's "cutoff frequency" from its header: the number the unpacker works its guesses
   out from. ADX stores each sound value as a small change from a guess made from the two values before, which is how it
   packs the sound small. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetCof
int ADXSJD_GetCof(AdxSjdObj *sjd) {
    return ADXB_GetCof(sjd->adxb);
}

/* Gives how many loops (stretches that play again and again, as music does) the sound's header lists. The sound player
   asks when it reads a sound's header (adxt_stat_decinfo), to know whether to set up a loop.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetNumLoop
int ADXSJD_GetNumLoop(AdxSjdObj *sjd) {
    return ADXB_GetNumLoop(sjd->adxb);
}

/* Gives how many silent sound values were put in front of the sound when it was packed, so that its loop starts at the
   start of a block (ADX packs sound in blocks of a fixed count of values). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetLpInsNsmpl
int ADXSJD_GetLpInsNsmpl(AdxSjdObj *sjd) {
    return ADXB_GetLpInsNsmpl(sjd->adxb);
}

/* Gives where the loop starts, in sound values from the sound's start. The sound player asks when it sets up a loop and
   each time it loops.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetLpStartPos
int ADXSJD_GetLpStartPos(AdxSjdObj *sjd) {
    return ADXB_GetLpStartPos(sjd->adxb);
}

/* Gives where the loop starts, in bytes from the start of the sound file; 0 when there is no decoder (never a real
   answer: the header fills the file's first bytes). The sound player asks so it can read the file again from there
   when the sound loops.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetLpStartOfst
int ADXSJD_GetLpStartOfst(AdxSjdObj *sjd) {
    if (sjd == 0) {
        return 0;
    }
    return ADXB_GetLpStartOfst(sjd->adxb);
}

/* Gives where the loop ends, in sound values from the sound's start. The sound player asks when it sets up a loop and
   each time it loops.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetLpEndPos
int ADXSJD_GetLpEndPos(AdxSjdObj *sjd) {
    return ADXB_GetLpEndPos(sjd->adxb);
}

/* Gives where the loop ends, in bytes from the start of the sound file. The sound player asks when it sets up a loop.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetLpEndOfst
int ADXSJD_GetLpEndOfst(AdxSjdObj *sjd) {
    return ADXB_GetLpEndOfst(sjd->adxb);
}

/* Gives the length in bytes of the extra block of facts some sound headers carry (an identity text, a volume, a
   left-right position for each channel); 0 when there is none. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetAinfLen
int ADXSJD_GetAinfLen(AdxSjdObj *sjd) {
    return ADXB_GetAinfLen(sjd->adxb);
}

/* Gives the volume the sound's header asks for, in tenths of a decibel (0 is full volume, negative is quieter), added
   to the player's own volume; 0 when the header has none or has not been read yet. The sound player uses it when it
   sets a sound's volume (ADXT_SetOutVol, ADXT_GetDefOutVol).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDefOutVol
short ADXSJD_GetDefOutVol(AdxSjdObj *sjd) {
    if (ADXB_GetAinfLen(sjd->adxb) > 0 && (sjd->stat == ADXSJD_STAT_DECODE || sjd->stat == ADXSJD_STAT_DECEND)) {
        return ADXB_GetDefOutVol(sjd->adxb);
    }
    return 0;
}

/* Gives the left-right position the sound's header asks for one channel (one track, such as left or right), from -15
   (left) to 15 (right), as in ADXT_SetOutPan; -128 ("not set") when the header has none or has not been read yet. The
   sound player uses it when it places a sound left or right (ADXT_SetOutPan).
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Gives the identity text in the sound's header, a name the sound's maker put in to tell sound files apart; 0 when the
   header has none or has not been read yet. The sound player passes it on from ADXT_GetDataId.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDataId
char *ADXSJD_GetDataId(AdxSjdObj *sjd) {
    if (ADXB_GetAinfLen(sjd->adxb) > 0 && (sjd->stat == ADXSJD_STAT_DECODE || sjd->stat == ADXSJD_STAT_DECEND)) {
        return ADXB_GetDataId(sjd->adxb);
    }
    return 0;
}

/* Gives the length of the sound's header (the short description at the front of the sound file), in bytes. The sound
   player passes it on from ADXT_GetHdrLen.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetHdrLen
int ADXSJD_GetHdrLen(AdxSjdObj *sjd) {
    return sjd->hdrlen;
}

/* Gives how many bits (the smallest units of data: 8 make a byte) each packed sound value takes in the file. The sound
   player passes it on from ADXT_GetFmtBps.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adx_sjd_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetFmtBps
int ADXSJD_GetFmtBps(AdxSjdObj *sjd) {
    return ADXB_GetFmtBps(sjd->adxb);
}
