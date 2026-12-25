// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_bsc_2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_bsc.c. The functions below compile to the same bytes as Outbreak's. They keep the
   donor's names, which are also Outbreak's names in the game's symbol lists. The donor file's other parts are only
   declared here (named, without their code). Words used here: ADX is CRI's way of packing sound to about a quarter of
   its size; a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a channel
   is one track of a sound, such as the left or the right; a header is the short description at the front of a sound
   file (its rate, channels, loop points and so on); the decoder (unpacker) turns packed sound data back into sound
   values; AHX and AC-3 are two other ways of packing sound (AHX mostly for speech, AC-3 for surround sound); a
   scrambled sound needs its key text to unpack, a guard against copying. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/adx_bahx.h"
#include "cri/adx_baif.h"
#include "cri/adx_bau.h"
#include "cri/adx_bsc.h"
#include "cri/adx_bsps.h"
#include "cri/adx_bwav.h"
#include "cri/adx_dcd.h"
#include "cri/adx_errs.h"
#include "cri/adx_xpnd.h"
#include "cri/structs_2.h"
#include "cri/stdio_4.h"
#include "cri/string_5.h"

extern Sint16 adxb_def_k0;

extern Sint16 adxb_def_km;

extern Sint16 adxb_def_ka;

Sint32 adxb_get_key(ADXB adxb, Uint8 arg1, Uint8 arg2, Sint32 arg3, Sint16* arg4, Sint16* arg5, Sint16* arg6);

#if defined(TARGET_PS2)

void SKG_GenerateKey(void*, Sint32, Sint16*, Sint16*, Sint16*);

#else

void SKG_GenerateKey(void*, Sint32, Sint16*, Sint16*, Sint16*);

#endif
#if defined(TARGET_PS2)
#else
#endif

/* Gives how many bits each unpacked sound value has (a bit is one on-off value). ADX (format 0): 16. SPSD (format 2):
   4 when unk9A, the sound's coding kind, is 2; 8 when it is 1; otherwise 16. WAV (format 1): 4 when unk9A is 2,
   otherwise 16. Every other format: 16. ADXSJD_GetOutBps asks it when a sound starts.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c ADXB_GetOutBps
Sint32 ADXB_GetOutBps(ADXB adxb)  {
    Sint16 format;
    Sint16 temp_v1;
    Sint32 var_v0;

    format = adxb->format;

    if (format == 0) {
        return 16;
    }

    if (format == 2) {
        temp_v1 = adxb->unk9A;

        if (temp_v1 == format) {
            return 4;
        }

        return (temp_v1 == 1) ? 8 : 16;
    }

    if (format == 1) {
        temp_v1 = adxb->unk9A;
        return (temp_v1 == 2) ? 4 : 16;
    }

    return 16;
}

/* Gives the length of the extra information block in the sound's header, kept in unkC8. The decoder asks it when it
   reads the header's volume, position and data number.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c ADXB_GetAinfLen
Sint32 ADXB_GetAinfLen(ADXB adxb)  {
    return adxb->unkC8;
}

/* Gives the volume the sound's header asks for, kept in unkDC. ADXSJD_GetDefOutVol asks it when a sound starts.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c ADXB_GetDefOutVol
Sint16 ADXB_GetDefOutVol(ADXB adxb)  {
    return adxb->unkDC;
}

/* Gives the left-right position the sound's header asks for, for one channel (`arg1`, the channel's number), kept in
   the list unkDE. ADXSJD_GetDefPan asks it when a sound starts.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c ADXB_GetDefPan
Sint16 ADXB_GetDefPan(ADXB adxb, Sint32 arg1)  {
    return adxb->unkDE[arg1];
}

extern char D_0021B830[];

/* Finds the three key numbers for a scrambled ADX sound. In: `adxb`; `arg1`, the header's version; `arg2`, the kind of
   scrambling; `arg3`, a number from the header; `arg4` to `arg6`, where to put the key. Out: 0. ADXB_DecodeHeaderAdx
   runs it when an ADX sound starts.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c adxb_get_key
Sint32 adxb_get_key(ADXB adxb, Uint8 arg1, Uint8 arg2, Sint32 arg3, Sint16* arg4, Sint16* arg5, Sint16* arg6)  {
    Char8 sp[9];

    /* Only version 4 and later can be scrambled; otherwise the key is all zeros. */
    if (arg1 >= 4) {
        /* Kind 16 and up: the key is made from the header's number, written as text. */
        if (arg2 >= 0x10) {
            sprintf(sp, D_0021B830 /* "%08X" */, arg3);
            SKG_GenerateKey(sp, 8, arg4, arg5, arg6);
        /* Kind 8 to 15: the key set by the game (kept in unk9C, unk9E and unkA0), or the library's default key when
           none was set. */
        } else if (arg2 >= 8) {
            if ((adxb->unk9C == 0) && (adxb->unk9E == 0) && (adxb->unkA0 == 0)) {
                adxb->unk9C = adxb_def_k0;
                adxb->unk9E = adxb_def_km;
                adxb->unkA0 = adxb_def_ka;
            }

            *arg4 = adxb->unk9C;
            *arg5 = adxb->unk9E;
            *arg6 = adxb->unkA0;
        } else {
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
        }
    } else {
        *arg4 = 0;
        *arg5 = 0;
        *arg6 = 0;
    }

    return 0;
}

/* Gives a sound unpacker's state: 0 stopped, 1 started (ADXB_Start sets it); the unpacking sets the others.
   adxsjd_decode_exec asks it on each round of the sound library's work.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c ADXB_GetStat
Sint32 ADXB_GetStat(ADXB adxb)  {
    return adxb->stat;
}

/* Hands an unpacker the next stretch of packed data. In: `arg1`, the data; `arg2`, its length in bytes, turned into
   whole blocks (ADX) or whole sound frames (other formats). The data's place and that count go in unk48's first two
   values; the round's counts (unk74 and the two below) start from 0. adxsjd_decexec_start runs it on each round
   that starts unpacking.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c ADXB_EntryData
void ADXB_EntryData(ADXB adxb, Sint32 arg1, Sint32 arg2)  {
    if (adxb->format == 0) {
        adxb->unk48.unk0 = arg1;
        adxb->unk48.unk4 = arg2 / adxb->block_size;
        adxb->unk74 = 0;
        adxb->dec_num_sample = 0;
        adxb->dec_data_len = 0;
    } else {
        adxb->unk48.unk0 = arg1;
        adxb->unk48.unk4 = arg2 / ((adxb->sample_bitdepth / 8) * adxb->channel_count);
        adxb->unk74 = 0;
        adxb->dec_num_sample = 0;
        adxb->dec_data_len = 0;
    }
}

/* Starts a stopped unpacker on the data it was handed.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c ADXB_Start
void ADXB_Start(ADXB adxb)  {
    if (adxb->stat == 0) {
        adxb->stat = 1;
    }
}

#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif

void ADXB_ExecOneAdx(ADXB adxb);

/* Does one round of unpacking, by the sound's format number: 0 ADX, 10 AHX speech, 2 SPSD, 3 AIFF, 4 AU, 1 WAV or 15
   AC-3. It runs on each round of the sound library's work while a sound plays (adxsjd_decode_exec).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c ADXB_ExecHndl
void ADXB_ExecHndl(ADXB adxb)  {
    if (adxb->format == 0) {
        ADXB_ExecOneAdx(adxb);
    } else if (adxb->format == 10) {
        ADXB_ExecOneAhx(adxb);
    } else if (adxb->format == 2) {
        ADXB_ExecOneSpsd(adxb);
    } else if (adxb->format == 3) {
        ADXB_ExecOneAiff(adxb);
    } else if (adxb->format == 4) {
        ADXB_ExecOneAu(adxb);
    } else if (adxb->format == 1) {
        ADXB_ExecOneWav(adxb);
    } else if (adxb->format == 15) {
        ADXB_ExecOneAc3(adxb);
    }
}
