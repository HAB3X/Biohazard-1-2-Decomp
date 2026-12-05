// cc: ee-gcc2.96 -O2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/pnKT1): pnKT1.c.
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
#endif
#ifndef _TYPEDEF_Uint32
#define _TYPEDEF_Uint32

typedef unsigned int			Uint32;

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

typedef unsigned int			Uint32;

#endif
#ifndef _TYPEDEF_Sint32
#define _TYPEDEF_Sint32

typedef signed int				Sint32;

#endif
#ifndef _TYPEDEF_Uint32
#define _TYPEDEF_Uint32

typedef unsigned long			Uint32;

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

typedef struct {
	unsigned int	data;
	unsigned int	addr;
	unsigned int	size;
	unsigned int	mode;
} sceSifDmaData;

typedef struct 
{
	Sint32 ftlen;
	Sint32 dtlen;
	Sint32 rsv2;
	Sint32 rsv3;
	Sint32 rsv4;
	Sint32 rsv5;
	Sint32 rsv6;
	Sint32 rsv7;
	Sint32 rsv8;
	Sint32 rsv9;
	Sint32 rsv10;
	Sint32 rsv11;
	Sint32 rsv12;
	Sint32 rsv13;
	Sint32 rsv14;
	Sint32 ticket_no;
} DTX_FOOTER;

typedef void (*DTX_RCVCBF)(void *obj, void *dt, Sint32 dtlen);

typedef void (*DTX_SNDCBF)(void *obj, void *dt, Sint32 dtlen);

typedef struct dtx_obj 
{ 
	Sint8 used;
	Sint8 wait_flag;
	Sint8 send_flag;
	Sint8 rsv;
	struct dtx_obj *dtxsvr;
	Sint32 ticket_no;
	Sint8 *dt;
	Sint32 dtlen;
	DTX_FOOTER *ftr;
	Sint8 *trdt;
	Sint32 trlen;
	DTX_RCVCBF rcvcbf;
	void *rcvcbo;
	DTX_SNDCBF sndcbf;
	void *sndcbo;
	sceSifDmaData dma;
	Sint32 dma_id;
} DTX_OBJ;

typedef DTX_OBJ *DTX;

extern DTX_OBJ dtx_clnt[8];

// src: DECOMPME pnKT1.c DTX_Open
DTX DTX_Open(Sint32 id)  {
    if ((Uint32)id >= 8) 
    {
        return NULL;
    }
    
    return &dtx_clnt[id];
}
