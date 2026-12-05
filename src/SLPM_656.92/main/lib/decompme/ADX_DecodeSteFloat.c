// cc: ee-gcc2.96 -O2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/F2byP): F2byP.c.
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
#ifndef ADXSJD_DEFINED
#define ADXSJD_DEFINED
#endif

Sint32 ADX_DecodeSteFloatAsMono(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r, Sint16 *dly_r, Sint16 k0, Sint16 k1);

Sint32 ADX_DecodeSteFloatAsSte(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r, Sint16 *dly_r, Sint16 k0, Sint16 k1);

extern Sint32 adx_decode_output_mono_flag;

// src: DECOMPME F2byP.c ADX_DecodeSteFloat
Sint32 ADX_DecodeSteFloat(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r, Sint16 *dly_r, Sint16 k0, Sint16 k1)  {
    if (adx_decode_output_mono_flag == 0)
    {
        return ADX_DecodeSteFloatAsSte(ibuf, nblk, obuf_l, dly_l, obuf_r, dly_r, k0, k1);
    }
    
    return ADX_DecodeSteFloatAsMono(ibuf, nblk, obuf_l, dly_l, obuf_r, dly_r, k0, k1);
}
