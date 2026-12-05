// cc: ee-gcc2.96 -O2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/TeW2R): TeW2R.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#ifndef NULL
#ifdef __cplusplus
#define NULL	(0)
#else
#define NULL	((void *)0)
#endif
#endif
#ifndef FALSE
#define FALSE	(0)
#endif
#ifndef TRUE
#define TRUE	(1)
#endif
#ifndef OFF
#define OFF		(0)
#endif
#ifndef ON
#define ON		(1)
#endif
#ifndef OK
#define OK		(0)			/* 成功 */
#endif
#ifndef NG
#define NG		(-1)		/* 失敗 */
#endif
#ifndef _TYPEDEF_Uint8
#define _TYPEDEF_Uint8
#endif
#ifndef _TYPEDEF_Sint8
#define _TYPEDEF_Sint8

typedef signed char				Sint8;

#endif
#ifndef _TYPEDEF_Uint16
#define _TYPEDEF_Uint16
#endif
#ifndef _TYPEDEF_Sint16
#define _TYPEDEF_Sint16

typedef signed short			Sint16;

#endif
#ifndef _TYPEDEF_Uint32
#define _TYPEDEF_Uint32
#endif
#ifndef _TYPEDEF_Sint32
#define _TYPEDEF_Sint32

typedef signed int				Sint32;

#endif
#ifndef _TYPEDEF_Uint64
#define _TYPEDEF_Uint64
#endif
#ifndef _TYPEDEF_Sint64
#define _TYPEDEF_Sint64
#endif
#ifndef _TYPEDEF_Uint128
#define _TYPEDEF_Uint128					/* 符号なし16バイト整数 */
#endif
#ifndef _TYPEDEF_Sint128
#define _TYPEDEF_Sint128					/* 符号つき16バイト整数 */
#endif
#ifndef _TYPEDEF_Uint64
#define _TYPEDEF_Uint64
#endif
#ifndef _TYPEDEF_Sint64
#define _TYPEDEF_Sint64
#endif
#ifndef _TYPEDEF_Uint128
#define _TYPEDEF_Uint128
#endif
#ifndef _TYPEDEF_Sint128
#define _TYPEDEF_Sint128
#endif
#ifndef _TYPEDEF_Uint64
#define _TYPEDEF_Uint64
#endif
#ifndef _TYPEDEF_Sint64
#define _TYPEDEF_Sint64
#endif
#ifndef _TYPEDEF_Uint128
#define _TYPEDEF_Uint128
#endif
#ifndef _TYPEDEF_Sint128
#define _TYPEDEF_Sint128
#endif
#ifndef _TYPEDEF_Uint32
#define _TYPEDEF_Uint32
#endif
#ifndef _TYPEDEF_Sint32
#define _TYPEDEF_Sint32

typedef signed int				Sint32;

#endif
#ifndef _TYPEDEF_Uint32
#define _TYPEDEF_Uint32
#endif
#ifndef _TYPEDEF_Sint32
#define _TYPEDEF_Sint32

typedef signed long				Sint32;

#endif
#ifndef _TYPEDEF_Float16
#define _TYPEDEF_Float16
#endif
#ifndef _TYPEDEF_Float32
#define _TYPEDEF_Float32
#endif
#ifndef _TYPEDEF_Float64
#define _TYPEDEF_Float64
#endif
#ifndef _TYPEDEF_Fixed32
#define _TYPEDEF_Fixed32
#endif
#ifndef _TYPEDEF_Bool
#define _TYPEDEF_Bool
#endif
#ifndef _TYPEDEF_Char8
#define _TYPEDEF_Char8
#endif
#ifndef UUID_DEFINED
#define UUID_DEFINED
#endif
#ifndef SJCK_DEFINED
#define SJCK_DEFINED
#endif
#ifndef SJ_DEFINED
#define SJ_DEFINED
#endif

typedef struct _adx_xpnd_param
{ 
	Sint32 nch;
	Sint8 *ibuf;
	Sint32 nblk;
	Sint16 *obuf_l;
	Sint16 *obuf_r;
} ADXPDPRM;

typedef struct _adx_xpdobj
{ 
	Sint32 used;
	Sint32 xno;
	Sint32 mode;
	Sint32 stat;
	Sint32 ndecblk;
	ADXPDPRM xprm;
	Sint16 dly[2][2];
	Sint16 k[2];
} ADX_XPDOBJ;

typedef ADX_XPDOBJ *ADXPD;

typedef struct _adx_dec_para 
{ // 0x30
	/* 0x00 */ Sint8 *ibuf;
	/* 0x04 */ Sint32 niblk;
	/* 0x08 */ Sint32 nch;
	/* 0x0c */ Sint32 blksize;
	/* 0x10 */ Sint32 blknsmpl;
	/* 0x14 */ Sint8 *pcmbuf;
	/* 0x18 */ Sint32 pcmbsize;
	/* 0x1c */ Sint32 pcmbdist;
	/* 0x20 */ Sint32 wpos;
	/* 0x24 */ Sint32 nroom;
	/* 0x28 */ Sint32 lp_nsmpl;
	/* 0x2c */ Sint32 ndecsmpl;
} AdxDecPara;

typedef struct _adx_intbuf 
{ // 0xb0
	/* 0x00 */ Sint16 used;
	/* 0x02 */ Sint16 hdcdflag;
	/* 0x04 */ Sint32 stat;
	/* 0x08 */ ADXPD xpd;
	/* 0x0c */ Sint8 code;
	/* 0x0d */ Sint8 bps;
	/* 0x0e */ Sint8 nch;
	/* 0x0f */ Sint8 blklen;
	/* 0x10 */ Sint32 blknsmpl;
	/* 0x14 */ Sint32 sfreq;
	/* 0x18 */ Sint32 total_nsmpl;
	/* 0x1c */ Sint16 cof;
	/* 0x1e */ Sint16 rsv1;
	/* 0x20 */ Sint32 lp_ins_nsmpl;
	/* 0x24 */ Sint16 nloop;
	/* 0x26 */ Sint16 lp_type;
	/* 0x28 */ Sint32 lp_spos;
	/* 0x2c */ Sint32 lp_sofst;
	/* 0x30 */ Sint32 lp_epos;
	/* 0x34 */ Sint32 lp_eofst;
	/* 0x38 */ Sint32 maxnch;
	/* 0x3c */ Sint16 *pcmbuf;
	/* 0x40 */ Sint32 pcmbsize;
	/* 0x44 */ Sint32 pcmbdist;
	/* 0x48 */ AdxDecPara dp;
	/* 0x78 */ void* (*getwrfunc)(/* parameters unknown */);
	/* 0x7c */ void *getwrobj;
	/* 0x80 */ void (*addwrfunc)(/* parameters unknown */);
	/* 0x84 */ void *addwrobj;
	/* 0x88 */ Sint32 total_ndecsmpl;
	/* 0x8c */ Sint32 curwpos;
	/* 0x90 */ Sint32 ndecsmpl;
	/* 0x94 */ Sint32 ndeclen;
	/* 0x98 */ Sint16 fmttype2;
	/* 0x9a */ Sint16 cdctype2;
	/* 0x9c */ Sint32 k0;
	           Sint32 total_decsmpl;
               Sint32 total_decdtlen;
               Sint16 fmttype;
               Sint16 cdctype;
} ADX_BASIC;

typedef ADX_BASIC *ADXB;

#ifndef ADXSJD_DEFINED
#define ADXSJD_DEFINED
#endif

void ADXPD_Stop(ADXPD xpd);

// src: DECOMPME TeW2R.c ADXB_Stop
void ADXB_Stop(ADXB adxb)  {
    ADXPD_Stop(adxb->xpd);
    
    adxb->stat = 0;
}
