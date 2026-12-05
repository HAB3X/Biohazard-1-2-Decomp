// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/adxb_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxb.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/skg.h"

extern AdxbObj adxb_obj[16];

void ADXB_Destroy(AdxbObj *p);

short *adxb_DefGetWr(void *adxb, int *wpos, int *room, int *rest);

void adxb_DefAddWr(void *adxb, int a, int b);

/* matching construct: store-order search over the eight stores, 117 of 150 steps */
// src: DW4 src/cri/adxb.c ADXB_Create
AdxbObj *ADXB_Create(int maxnch, short *pcmbuf, int pcmbsize, int pcmbdist)  {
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

void ADXB_Destroy(AdxbObj *rec);

// src: DW4 src/cri/adxb.c ADXB_GetDataId
char *ADXB_GetDataId(AdxbObj *obj)  {
    return obj->dataid;
}

// src: DW4 src/cri/adxb.c ADXB_TakeSnapshot
void ADXB_TakeSnapshot(AdxbObj *obj)  {
    ADXPD_GetDly(obj->xpd, obj->dly1, obj->dly2);
    ADXPD_GetExtPrm(obj->xpd, &obj->xp_key, &obj->xp_km, &obj->xp_ka);
}

// src: DW4 src/cri/adxb.c ADXB_RestoreSnapshot
void ADXB_RestoreSnapshot(AdxbObj *rec)  {
    ADXPD_SetDly(rec->xpd, rec->dly1, rec->dly2);
    ADXPD_SetExtPrm(rec->xpd, rec->xp_key, rec->xp_km, rec->xp_ka);
}

// src: DW4 src/cri/adxb.c ADXB_SetExtString
void ADXB_SetExtString(AdxbObj *block, const char *text)  {
    unsigned short first;
    unsigned short second;
    unsigned short third;
    SKG_GenerateKey(text, strlen(text), &first, &second, &third);
    block->k0 = first;
    block->km = second;
    block->ka = third;
}
