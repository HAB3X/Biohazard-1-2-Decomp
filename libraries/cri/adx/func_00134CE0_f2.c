// cc: ee-gcc2.96 -O2 -g2
/* FILE 2 ONLY | libraries > cri > adx > func_00134CE0_f2.c */
/* CRI ADX expander: giving it mono data.
   From a matched decomp.me scratch (decomp.me/scratch/w9tY9).
   Words used here: a channel is one track of a sound, such as the left or the right.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define ADXPD_EntryMono configure_idle_ADX_predictor_mono_input_count_and_output_candidate
#define NULL ((void *)0)

typedef signed char Sint8;
typedef short int Sint16;
typedef int Sint32;

struct _adx_xpnd_param {
    Sint32 nch;
    Sint8 *ibuf;
    Sint32 nblk;
    Sint16 *obuf_l;
    Sint16 *obuf_r;
};

typedef struct _adx_xpnd_param ADXPDPRM;

struct _adx_xpdobj {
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

/* Gives an idle expanding worker blocks of one-channel data and the area to expand them into. Out: 1 when taken, 0 when
   the worker is busy. No code in File 2 calls it.
   Name: from Auto Modellista's symbol table (another Capcom game; CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME w9tY9.c ADXPD_EntryMono
Sint32 ADXPD_EntryMono(ADXPD xpd, Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l) {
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
