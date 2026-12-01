// cc: ee-gcc2.96 -O2 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/w9tY9): w9tY9.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define ADXPD_EntryMono func_00134CE0
#define NULL ((void *)0)

typedef enum bool {
    false,
    true,
} bool;

typedef signed char    s8;
typedef signed short   s16;
typedef signed int     s32;
typedef signed long    s64;
typedef signed long    s128 __attribute__((mode(TI)));

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;
typedef unsigned long  u64;
typedef unsigned long  u128 __attribute__((mode(TI)));

typedef float  f32;
typedef double f64;

typedef volatile s8   vs8;
typedef volatile s16  vs16;
typedef volatile s32  vs32;
typedef volatile s64  vs64;
typedef volatile s128 vs128;

typedef volatile u8   vu8;
typedef volatile u16  vu16;
typedef volatile u32  vu32;
typedef volatile u64  vu64;
typedef volatile u128 vu128;

typedef volatile u128 u_long128;

typedef volatile float  vf32;
typedef volatile double vf64;

typedef void *__builtin_va_list;
typedef int __int32_t;
typedef unsigned int __uint32_t;
typedef unsigned int size_t;
typedef void *__gnuc_va_list;
typedef long unsigned int clock_t;
typedef long int time_t;

extern struct tm {  
	  int tm_sec;
	  int tm_min;
	  int tm_hour;
	  int tm_mday;
	  int tm_mon;
	  int tm_year;
	  int tm_wday;
	  int tm_yday;
	  int tm_isdst;
};

typedef __uint32_t __ULong;

extern struct _glue {  
	  struct _glue *_next;
	  int _niobs;
	  struct __sFILE *_iobs;
};

extern struct _Bigint {  
	  struct _Bigint *_next;
	  int _k;
	  int _maxwds;
	  int _sign;
	  int _wds;
	  __ULong _x[1];
};

extern struct _atexit {  
	  struct _atexit *_next;
	  int _ind;
	  void (*_fns[32])( );
};

extern struct __sbuf {  
	  unsigned char *_base;
	  int _size;
};

typedef long int _fpos_t;

extern struct __sFILE {  
	  unsigned char *_p;
	  int _r;
	  int _w;
	  short int _flags;
	  short int _file;
	  struct __sbuf _bf;
	  int _lbfsize;
	  void *_cookie;
	  int (*_read)( );
	  int (*_write)( );
	  _fpos_t (*_seek)( );
	  int (*_close)( );
	  struct __sbuf _ub;
	  unsigned char *_up;
	  int _ur;
	  unsigned char _ubuf[3];
	  unsigned char _nbuf[1];
	  struct __sbuf _lb;
	  int _blksize;
	  int _offset;
	  struct _reent *_data;
};

extern struct _reent {  
	  int _errno;
	  struct __sFILE *_stdin;
	  struct __sFILE *_stdout;
	  struct __sFILE *_stderr;
	  int _inc;
	  char _emergency[25];
	  int _current_category;
	  char *_current_locale;
	  int __sdidinit;
	  void (*__cleanup)( );
	  struct _Bigint *_result;
	  int _result_k;
	  struct _Bigint *_p5s;
	  struct _Bigint **_freelist;
	  int _cvtlen;
	  char *_cvtbuf;
	  union {  
		  struct {  
			  unsigned int _unused_rand;
			  char *_strtok_last;
			  char _asctime_buf[26];
			  struct tm _localtime_buf;
			  int _gamma_signgam;
			  long long unsigned int _rand_next;
		} _reent;
		  struct {  
			  unsigned char *_nextf[30];
			  unsigned int _nmalloc[30];
		} _unused;
	} _new;
	  struct _atexit *_atexit;
	  struct _atexit _atexit0;
	  void (**_sig_func)( );
	  struct _glue __sglue;
	  struct __sFILE __sf[3];
};

typedef _fpos_t fpos_t;
typedef struct __sFILE FILE;
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef short unsigned int Uint16;
typedef short int Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef long unsigned int Uint64;
typedef long int Sint64;
typedef short int Float16;
typedef float Float32;
typedef double Float64;
typedef long int Fixed32;
typedef Sint32 Bool;
typedef char Char8;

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

void ADXPD_Init();
void ADXPD_Finish();
ADXPD ADXPD_Create();
void ADXPD_SetCoef(/* v0 2 */ ADXPD xpd, /* a1 5 */ Sint32 sfreq, /* a2 6 */ Sint32 cof);
void ADXPD_SetDly(/* a0 4 */ ADXPD xpd, /* a1 5 */ Sint16 *dly0, /* a2 6 */ Sint16 *dly1);
void ADXPD_SetExtPrm(/* a0 4 */ ADXPD xpd, /* a1 5 */ Sint16 key, /* a2 6 */ Sint16 km, /* a3 7 */ Sint16 ka);
void ADXPD_Destroy(/* v0 2 */ ADXPD xpd);
void ADXPD_SetMode(/* a0 4 */ ADXPD xpd, /* a1 5 */ Sint32 mode);
Sint32 ADXPD_GetStat(/* a0 4 */ ADXPD xpd);
Sint32 ADXPD_EntryMono(/* a0 4 */ ADXPD xpd, /* a1 5 */ Sint8 *ibuf, /* a2 6 */ Sint32 nblk, /* a3 7 */ Sint16 *obuf_l);
Sint32 ADXPD_EntrySte(/* a0 4 */ ADXPD xpd, /* a1 5 */ Sint8 *ibuf, /* a2 6 */ Sint32 nblk, /* a3 7 */ Sint16 *obuf_l, /* t0 8 */ Sint16 *obuf_r);
void ADXPD_Start(/* a0 4 */ ADXPD xpd);
void ADXPD_Stop(/* a0 4 */ ADXPD xpd);
void ADXPD_Reset(/* a0 4 */ ADXPD xpd);
Sint32 ADXPD_GetNumBlk(/* a0 4 */ ADXPD xpd);
void adxpd_error();
void ADXPD_ExecHndl(/* s0 16 */ ADXPD xpd);
void ADXPD_ExecServer();

Sint32 ADX_DecodeMono4(/* a0 4 */ Sint8 *ibuf, /* s3 19 */ Sint32 nblk, /* a2 6 */ Sint16 *obuf_l, /* s4 20 */ Sint16 *dly_l, /* s1 17 */ Sint16 k0, /* s0 16 */ Sint16 k1, /* s2 18 */ Sint16 *key, /* s6 22 */ Sint16 km, /* 0x50(sp) */ int ka);
Sint32 ADX_DecodeSte4AsMono(/* a0 4 */ Sint8 *ibuf, /* 0x0(sp) */ Sint32 nblk, /* t1 9 */ Sint16 *obuf_l, /* 0x4(sp) */ Sint16 *dly_l, /* t0 8 */ Sint16 *obuf_r, /* 0x8(sp) */ Sint16 *dly_r, /* s3 19 */ Sint16 k0, /* s2 18 */ Sint16 k1, /* 0x70(sp) */ Sint16 *key, /* 0x78(sp) */ int km, /* 0x80(sp) */ int ka);
Sint32 ADX_DecodeSte4AsSte(/* a0 4 */ Sint8 *ibuf, /* 0x0(sp) */ Sint32 nblk, /* t9 25 */ Sint16 *obuf_l, /* 0x4(sp) */ Sint16 *dly_l, /* t0 8 */ Sint16 *obuf_r, /* 0x8(sp) */ Sint16 *dly_r, /* s3 19 */ Sint16 k0, /* s2 18 */ Sint16 k1, /* 0x70(sp) */ Sint16 *key, /* 0x78(sp) */ int km, /* 0x80(sp) */ int ka);
Sint32 ADX_DecodeSte4(/* a0 4 */ Sint8 *ibuf, /* a1 5 */ Sint32 nblk, /* a2 6 */ Sint16 *obuf_l, /* a3 7 */ Sint16 *dly_l, /* t0 8 */ Sint16 *obuf_r, /* t1 9 */ Sint16 *dly_r, /* t5 13 */ Sint16 k0, /* t4 12 */ Sint16 k1, /* 0x30(sp) */ Sint16 *key, /* 0x38(sp) */ int km, /* 0x40(sp) */ int ka);

#define SJ_Destroy(sj) \
		(*(sj)->vtbl->Destroy)(sj)

#define SJ_Reset(sj) \
		(*(sj)->vtbl->Reset)(sj)

#define SJ_GetChunk(sj, id, nbyte, ck) \
		(*(sj)->vtbl->GetChunk)(sj, id, nbyte, ck)

#define SJ_UngetChunk(sj, id, ck) \
		(*(sj)->vtbl->UngetChunk)(sj, id, ck)

#define SJ_PutChunk(sj, id, ck) \
		(*(sj)->vtbl->PutChunk)(sj, id, ck)

#define SJ_GetNumData(sj, id) \
		(*(sj)->vtbl->GetNumData)(sj, id)

#define SJ_GetUuid(sj) \
		(*(sj)->vtbl->GetUuid)(sj)

#define SJ_EntryErrFunc(sj, f, o) \
		(*(sj)->vtbl->EntryErrFunc)(sj, f, o)

#define SJ_IsGetChunk(sj, id, nbyte, rbyte) \
			(*(sj)->vtbl->IsGetChunk)(sj, id, nbyte, rbyte)

#define TRUE (1)
#define FALSE (0)
extern Sint32 adxpd_internal_error;
#define MAX_ADXPD_OBJ (16)
extern ADX_XPDOBJ adxpd_obj[MAX_ADXPD_OBJ];

void ADXPD_Init();

void ADXPD_Finish();

ADXPD ADXPD_Create();

void ADXPD_SetCoef(  ADXPD xpd,   Sint32 sfreq,   Sint32 cof);

void ADXPD_SetDly(  ADXPD xpd,   Sint16 *dly0,   Sint16 *dly1);

void ADXPD_SetExtPrm(  ADXPD xpd,   Sint16 key,   Sint16 km,   Sint16 ka);

void ADXPD_Destroy(  ADXPD xpd);

void ADXPD_SetMode(  ADXPD xpd,   Sint32 mode);

Sint32 ADXPD_GetStat(  ADXPD xpd);

// src: DECOMPME w9tY9.c ADXPD_EntryMono
Sint32 ADXPD_EntryMono(  ADXPD xpd,   Sint8 *ibuf,   Sint32 nblk,   Sint16 *obuf_l) {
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

Sint32 ADXPD_EntrySte(  ADXPD xpd,   Sint8 *ibuf,   Sint32 nblk,   Sint16 *obuf_l,   Sint16 *obuf_r);

void ADXPD_Start(  ADXPD xpd);

void ADXPD_Stop(  ADXPD xpd);

void ADXPD_Reset(  ADXPD xpd);

Sint32 ADXPD_GetNumBlk(  ADXPD xpd);

void adxpd_error();

void ADXPD_ExecHndl(  ADXPD xpd);

void ADXPD_ExecServer();
