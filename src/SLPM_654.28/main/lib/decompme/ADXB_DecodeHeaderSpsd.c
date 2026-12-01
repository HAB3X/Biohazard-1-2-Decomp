// cc: ee-gcc2.96 -O2 -g2 -Wall
/* From a matched decomp.me scratch (decomp.me/scratch/kZjx1): kZjx1.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define NULL ((void *)0)

typedef enum bool {
    false,
    true,
} bool;

typedef signed char    s8;
typedef signed short   s16;
typedef signed int     s32;
typedef signed long    s64;

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;
typedef unsigned long  u64;

typedef float  f32;
typedef double f64;

typedef volatile s8   vs8;
typedef volatile s16  vs16;
typedef volatile s32  vs32;
typedef volatile s64  vs64;

typedef volatile u8   vu8;
typedef volatile u16  vu16;
typedef volatile u32  vu32;
typedef volatile u64  vu64;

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
typedef int wchar_t;

typedef struct { // 0x8
	/* 0x0 */ int quot;
	/* 0x4 */ int rem;
} div_t;

typedef struct { // 0x10
	/* 0x0 */ long int quot;
	/* 0x8 */ long int rem;
} ldiv_t;

#define	ADXT_MAX_NCH		(2)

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

extern enum XpdSign_e {
	XPD_SGN_MINUS = -1,
	XPD_SGN_ZERO = 0,
	XPD_SGN_PLUS = 1,
	XPD_SGN_TYPE_END = 2
};

typedef enum XpdSign_e XpdSign;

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

extern struct _adx_dec_para {  
	  Sint8 *ibuf;
	  Sint32 niblk;
	  Sint32 nch;
	  Sint32 blksize;
	  Sint32 blknsmpl;
	  Sint8 *pcmbuf;
	  Sint32 pcmbsize;
	  Sint32 pcmbdist;
	  Sint32 wpos;
	  Sint32 nroom;
	  Sint32 lp_nsmpl;
	  Sint32 ndecsmpl;
};

typedef struct _adx_dec_para AdxDecPara;
typedef void *AHXSJD;

extern struct _adx_intbuf {  
	  Sint16 used;
	  Sint16 hdcdflag;
	  Sint32 stat;
	  ADXPD xpd;
	  Sint8 code;
	  Sint8 bps;
	  Sint8 nch;
	  Sint8 blklen;
	  Sint32 blknsmpl;
	  Sint32 sfreq;
	  Sint32 total_nsmpl;
	  Sint16 cof;
	  Sint16 rsv1;
	  Sint32 lp_ins_nsmpl;
	  Sint16 nloop;
	  Sint16 lp_type;
	  Sint32 lp_spos;
	  Sint32 lp_sofst;
	  Sint32 lp_epos;
	  Sint32 lp_eofst;
	  Sint32 maxnch;
	  Sint16 *pcmbuf;
	  Sint32 pcmbsize;
	  Sint32 pcmbdist;
	  AdxDecPara dp;
	  void* (*getwrfunc)(void* obj, Sint32* wpos, Sint32* nroom, Sint32* nsmpl);
	  void *getwrobj;
	  void (*addwrfunc)(void* obj, Sint32 declen, Sint32 decsmpl);
	  void *addwrobj;
	  Sint32 total_ndecsmpl;
	  Sint32 curwpos;
	  Sint32 ndecsmpl;
	  Sint32 ndeclen;
	  Sint16 fmttype;
	  Sint16 cdctype;
	  Sint16 k0;
	  Sint16 km;
	  Sint16 ka;
	  AHXSJD sjdh;
	  Sint32 ahxdecsmpl;
	  Sint32 ahxsvrfreq;
};

typedef struct _adx_intbuf ADX_BASIC;
typedef ADX_BASIC *ADXB;

Sint32 ADX_DecodeInfoSpsd(/* t4 12 */ Sint8 *ibuf, /* a1 5 */ Sint32 ibuflen, /* a2 6 */ Sint16 *dlen, /* a3 7 */ Sint8 *code, /* t0 8 */ Sint8 *bps, /* t1 9 */ Sint8 *blksize, /* t2 10 */ Sint8 *nch, /* t3 11 */ Sint32 *sfreq, /* 0x0(sp) */ Sint32 *total_nsmpl, /* 0x8(sp) */ Sint32 *nsmpl_blk, /* 0x10(sp) */ Sint16 *cdc);
Sint32 ADXB_DecodeHeaderSpsd(/* s0 16 */ ADXB adxb, /* a1 5 */ Sint8 *ibuf, /* a2 6 */ Sint32 ibuflen);
void ADXB_ExecOneSpsd(/* s0 16 */ ADXB adxb);
Sint32 ADXB_CheckSpsd(/* a0 4 */ Sint8 *ibuf);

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

#define	_PTR		void *
#define	_AND		,
#define	_NOARGS		void
#define	_CONST		const
#define	_VOLATILE	volatile
#define	_SIGNED		signed
#define	_DOTS		, ...
#define _VOID void
#define	_EXFUN(name, proto)		name proto
#define	_DEFUN(name, arglist, args)	name(args)
#define	_DEFUN_VOID(name)		name(_NOARGS)
#define _CAST_VOID (void)
#ifndef _LONG_DOUBLE
#define _LONG_DOUBLE long double
#endif
#ifndef _PARAMS
#define _PARAMS(paramlist)		paramlist
#endif

_PTR 	 _EXFUN(memchr,(const _PTR, int, size_t));
int 	 _EXFUN(memcmp,(const _PTR, const _PTR, size_t));
_PTR 	 _EXFUN(memcpy,(_PTR, const _PTR, size_t));
_PTR	 _EXFUN(memmove,(_PTR, const _PTR, size_t));
_PTR	 _EXFUN(memset,(_PTR, int, size_t));
char 	*_EXFUN(strcat,(char *, const char *));
char 	*_EXFUN(strchr,(const char *, int));
int	 _EXFUN(strcmp,(const char *, const char *));
int	 _EXFUN(strcoll,(const char *, const char *));
char 	*_EXFUN(strcpy,(char *, const char *));
size_t	 _EXFUN(strcspn,(const char *, const char *));
char 	*_EXFUN(strerror,(int));
size_t	 _EXFUN(strlen,(const char *));
char 	*_EXFUN(strncat,(char *, const char *, size_t));
int	 _EXFUN(strncmp,(const char *, const char *, size_t));
char 	*_EXFUN(strncpy,(char *, const char *, size_t));
char 	*_EXFUN(strpbrk,(const char *, const char *));
char 	*_EXFUN(strrchr,(const char *, int));
size_t	 _EXFUN(strspn,(const char *, const char *));
char 	*_EXFUN(strstr,(const char *, const char *));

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

Sint32 ADX_DecodeInfoSpsd(  Sint8 *ibuf,   Sint32 ibuflen,   Sint16 *dlen,   Sint8 *code,   Sint8 *bps,   Sint8 *blksize,   Sint8 *nch,   Sint32 *sfreq,   Sint32 *total_nsmpl,   Sint32 *nsmpl_blk,   Sint16 *cdc);

#define BSWAP_U16_2(_val) (((((_val) >> 8)) | ((_val << 8))))
#define BSWAP_U16(_val) ((Uint16)((((_val & 0xFF00) >> 8)) | ((_val << 8) & 0xFF00)))
#define BSWAP_S16(_val) (((((_val & 0xFF00) >> 8)) | ((_val << 8) & 0xFF00)))

// src: DECOMPME kZjx1.c ADXB_DecodeHeaderSpsd
Sint32 ADXB_DecodeHeaderSpsd(  ADXB adxb,   Sint8 *ibuf,   Sint32 ibuflen) {
	/* 0x20(sp) */ Sint16 dlen;
    Sint32 v0;

    adxb->hdcdflag = 1;
    v0 = ADX_DecodeInfoSpsd (
        ibuf, ibuflen, 
        &dlen, &adxb->code, 
        &adxb->bps, &adxb->blklen, 
        &adxb->nch, &adxb->sfreq, 
        &adxb->total_nsmpl, 
        &adxb->blknsmpl, &adxb->cdctype
    );

    
    if (v0 < 0) 
        return 0;
    adxb->cof = 0;
    adxb->nloop = adxb->lp_type = 0;
    adxb->lp_ins_nsmpl = 
    adxb->lp_spos = 
    adxb->lp_sofst = 
    adxb->lp_epos = 
    adxb->lp_eofst = 0; // Amazing use of free will
    adxb->dp.nch = adxb->nch;
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    adxb->dp.pcmbuf = (Sint8*)adxb->pcmbuf;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->curwpos = 0;
    adxb->total_ndecsmpl = 0;
    adxb->fmttype = 2;
    
    return dlen;
}

void ADXB_ExecOneSpsd(  ADXB adxb);

Sint32 ADXB_CheckSpsd(  Sint8 *ibuf);
