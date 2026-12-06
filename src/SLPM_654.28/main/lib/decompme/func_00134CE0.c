// cc: ee-gcc2.96 -O2 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/w9tY9): w9tY9.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define ADXPD_EntryMono configure_idle_ADX_predictor_mono_input_count_and_output_candidate
#define NULL ((void *)0)

typedef signed char Sint8;

typedef short int Sint16;

typedef int Sint32;

extern struct _adx_xpnd_param {  
	  Sint32 nch;
	  Sint8 *ibuf;
	  Sint32 nblk;
	  Sint16 *obuf_l;
	  Sint16 *obuf_r;
};

typedef struct _adx_xpnd_param ADXPDPRM;

extern struct _adx_xpdobj {  
	  Sint32 used;
	  Sint32 xno;
	  Sint32 mode;
	  Sint32 stat;
	  Sint32 ndecblk;
	  ADXPDPRM xprm;
	  Sint16 dly[2][2];
	  Sint16 k[2];
	  Sint16 key;
	  Sint16 km;
	  Sint16 ka;
};

typedef struct _adx_xpdobj ADX_XPDOBJ;

typedef ADX_XPDOBJ *ADXPD;

Sint32 ADXPD_EntryMono(/* a0 4 */ ADXPD xpd, /* a1 5 */ Sint8 *ibuf, /* a2 6 */ Sint32 nblk, /* a3 7 */ Sint16 *obuf_l);

// src: DECOMPME w9tY9.c ADXPD_EntryMono
Sint32 ADXPD_EntryMono(  ADXPD xpd,   Sint8 *ibuf,   Sint32 nblk,   Sint16 *obuf_l)  {
    if (xpd->stat == 0) {
        xpd->xprm.nch = 1;
        xpd->xprm.ibuf = ibuf;
        xpd->xprm.nblk = nblk;
        xpd->xprm.obuf_l = obuf_l;
        xpd->xprm.obuf_r = NULL;
        return 1;
    }
    
    return 0;
}
