// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxb_scan2.c */
/* CRI ADX decoder (ADXB): taking a handle, its data ID, its saved state and its key.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c.
   Words used here: a channel is one track of a sound, such as the left or the right; a header is the short description
   at the front of a sound file (its rate, channels, loop points and so on); the decoder (unpacker) turns packed sound
   data back into sound values; a loop is a stretch of a sound that plays again and again, as music does; a scrambled
   sound needs its key text to unpack, a guard against copying.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/skg.h"
#include "cri/string_2.h"

extern AdxbObj adxb_obj[16];

short *adxb_DefGetWr(void *adxb, int *wpos, int *room, int *rest);
void adxb_DefAddWr(void *adxb, int a, int b);

/* Makes an unpacker (ADXB: the part that turns packed sound back into sound values) with an expanding worker of its own
   (ADXPD, see convjobs.c). It starts with the unpacker's own "where does sound go" functions (adxb_DefGetWr,
   adxb_DefAddWr), no extra header facts, full volume (0) and both channels' left-right position "not set" (-128). In:
   `maxnch`, the most channels; `pcmbuf`, `pcmbsize`, `pcmbdist`, the memory for the unpacked sound, its size in sound
   values, and how far apart the left and right areas are. Out: the unpacker, or 0 when none of the 16 is free or its
   worker cannot be made. The decoder calls it when it is made (ADXSJD_Create).
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_Create
AdxbObj *ADXB_Create(int maxnch, short *pcmbuf, int pcmbsize, int pcmbdist) {
    AdxbObj *p;
    int i;

    for (i = 0; i < 16; i++) {
        if (adxb_obj[i].used == 0) {
            break;
        }
    }
    if (i == 16) {
        return 0;
    }
    p = &adxb_obj[i];
    memset(p, 0, sizeof(*p));
    p->used = 1;
    p->xpd = ADXPD_Create();
    if (p->xpd == 0) {
        ADXB_Destroy(p);
        return 0;
    }
    p->maxnch = maxnch;
    p->pcmbuf = pcmbuf;
    p->pcmbsize = pcmbsize;
    p->pcmbdist = pcmbdist;
    p->getwrfunc = adxb_DefGetWr;
    p->getwrobj = p;
    p->addwrobj = p;
    p->addwrfunc = adxb_DefAddWr;
    p->ainf_len = 0;
    p->def_outvol = 0;
    p->def_pan[0] = -128;
    p->def_pan[1] = -128;
    memset(p->dataid, 0, 16);
    return p;
}

/* Gives the 16-byte identity block from the sound's header: a name the sound's maker put in to tell sound files apart.
   The decoder passes it on (ADXSJD_GetDataId).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetDataId
char *ADXB_GetDataId(AdxbObj *obj) {
    return obj->dataid;
}

/* Saves the worker's carried-over values (the last two sound values of each channel, which the next guesses start from)
   and its key in the unpacker's record, so unpacking can later go back to this point. The decoder calls it at a loop's
   start (ADXSJD_TakeSnapshot), so every pass of the loop sounds the same.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_TakeSnapshot
void ADXB_TakeSnapshot(AdxbObj *obj) {
    ADXPD_GetDly(obj->xpd, obj->dly1, obj->dly2);
    ADXPD_GetExtPrm(obj->xpd, &obj->xp_key, &obj->xp_km, &obj->xp_ka);
}

/* Gives the worker back the carried-over values (the last two sound values of each channel) and key saved by
   ADXB_TakeSnapshot. The decoder calls it each time a loop jumps back (ADXSJD_RestoreSnapshot).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_RestoreSnapshot
void ADXB_RestoreSnapshot(AdxbObj *rec) {
    ADXPD_SetDly(rec->xpd, rec->dly1, rec->dly2);
    ADXPD_SetExtPrm(rec->xpd, rec->xp_key, rec->xp_km, rec->xp_ka);
}

/* Sets one unpacker's key for scrambled sound, made from a text. Sound files can be stored scrambled so they cannot be
   copied out of the disc and played; the key unscrambles them. The decoder passes it on (ADXSJD_SetExtString).
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_SetExtString
void ADXB_SetExtString(AdxbObj *block, const char *text) {
    unsigned short first;
    unsigned short second;
    unsigned short third;

    SKG_GenerateKey(text, strlen(text), &first, &second, &third);
    block->k0 = first;
    block->km = second;
    block->ka = third;
}
