// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > func_0013ED98_f2.c */
/* CRI PS2RNA sound output: the pan.
   From a matched decomp.me scratch (decomp.me/scratch/ZNG8x).
   Words used here: a channel is one track of a sound, such as the left or the right.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define PS2RNA_SetOutPan set_PS2RNA_channel_pan_clamped_minus_fifteen_to_fifteen_candidate

typedef signed char Sint8;
typedef signed short Sint16;
typedef signed int Sint32;
typedef struct SJ_OBJ *SJ;
typedef struct dtr_obj *DTR;
typedef struct ioprna_obj *IOPRNA;
typedef struct _ps2psj_obj *PS2PSJ;

typedef struct ps2rna_obj { /* 0x54 bytes */
	/* 0x00 */ Sint8 used;
	/* 0x01 */ Sint8 rsv;
	/* 0x02 */ Sint16 rsv2;
	/* 0x04 */ Sint32 maxnch;
	/* 0x08 */ PS2PSJ psj[2];
	/* 0x10 */ DTR dtr[2];
	/* 0x18 */ SJ sjo[2];
	/* 0x20 */ IOPRNA ioprna;
	/* 0x24 */ Sint8 ee_plysw;
	/* 0x25 */ Sint8 iop_plysw;
	/* 0x26 */ Sint8 ee_nch;
	/* 0x27 */ Sint8 iop_nch;
	/* 0x28 */ Sint32 ee_sfreq;
	/* 0x2c */ Sint32 iop_sfreq;
	/* 0x30 */ Sint32 ee_vol;
	/* 0x34 */ Sint32 iop_vol;
	/* 0x38 */ Sint32 ee_pan[2];
	/* 0x40 */ Sint32 iop_pan[2];
	/* 0x48 */ Sint8 trnsw;
	/* 0x49 */ Sint8 dtrstop_flg;
	/* 0x4a */ Sint8 iop_thru;
	/* 0x4b */ Sint8 ee_thru;
	/* 0x4c */ Sint32 flsh_size;
	/* 0x50 */ Sint32 obuf_size;
} PS2RNA_OBJ;

typedef PS2RNA_OBJ *PS2RNA;

/* Sets how far left or right one channel of a sound output plays, kept within -15 (left) to 15 (right).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME ZNG8x.c PS2RNA_SetOutPan
void PS2RNA_SetOutPan(PS2RNA rna, Sint32 chno, Sint32 pan) {
    Sint32 val;

    val = pan;

    if (val < -15) {
        val = -15;
    }

    if (val > 15) {
        val = 15;
    }

    rna->ee_pan[chno] = val;
}
