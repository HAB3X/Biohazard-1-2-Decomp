// cc: ee-gcc2.96 -O2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/ZNG8x): ZNG8x.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define PS2RNA_SetOutPan func_0013ED98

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
typedef unsigned char			Uint8;
#endif

#ifndef _TYPEDEF_Sint8
#define _TYPEDEF_Sint8
typedef signed char				Sint8;
#endif

#ifndef _TYPEDEF_Uint16
#define _TYPEDEF_Uint16
typedef unsigned short			Uint16;
#endif

#ifndef _TYPEDEF_Sint16
#define _TYPEDEF_Sint16
typedef signed short			Sint16;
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
typedef unsigned long			Uint64;
#endif

#ifndef _TYPEDEF_Sint64
#define _TYPEDEF_Sint64
typedef signed long				Sint64;
#endif

#ifndef _TYPEDEF_Uint128
#define _TYPEDEF_Uint128					/* 符号なし16バイト整数 */
typedef unsigned int			Uint128 __attribute__ ((mode (TI)));
#endif

#ifndef _TYPEDEF_Sint128
#define _TYPEDEF_Sint128					/* 符号つき16バイト整数 */
typedef int						Sint128 __attribute__ ((mode (TI)));
#endif

#ifndef _TYPEDEF_Uint64
#define _TYPEDEF_Uint64
typedef unsigned long long		Uint64;
#endif

#ifndef _TYPEDEF_Sint64
#define _TYPEDEF_Sint64
typedef signed long long		Sint64;
#endif

#ifndef _TYPEDEF_Uint128
#define _TYPEDEF_Uint128
typedef struct {							/* 符号なし16バイト整数 */
	Uint64	h;								/* 上位64ビット */
	Uint64	l;								/* 下位64ビット */
} Uint128;
#endif

#ifndef _TYPEDEF_Sint128
#define _TYPEDEF_Sint128
typedef struct {							/* 符号つき16バイト整数 */
	Uint64	h;								/* 上位64ビット */
	Uint64	l;								/* 下位64ビット */
} Sint128;
#endif

#ifndef _TYPEDEF_Uint64
#define _TYPEDEF_Uint64
typedef unsigned __int64		Uint64;
#endif

#ifndef _TYPEDEF_Sint64
#define _TYPEDEF_Sint64
typedef signed __int64			Sint64;
#endif

#ifndef _TYPEDEF_Uint128
#define _TYPEDEF_Uint128
typedef struct {							/* 符号なし16バイト整数 */
	Uint64	h;								/* 上位64ビット */
	Uint64	l;								/* 下位64ビット */
} Uint128;
#endif

#ifndef _TYPEDEF_Sint128
#define _TYPEDEF_Sint128
typedef struct {							/* 符号つき16バイト整数 */
	Sint64	h;								/* 上位64ビット */
	Uint64	l;								/* 下位64ビット */
} Sint128;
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
typedef signed short			Float16;
#endif

#ifndef _TYPEDEF_Float32
#define _TYPEDEF_Float32
typedef float					Float32;
#endif

#ifndef _TYPEDEF_Float64
#define _TYPEDEF_Float64
typedef double					Float64;
#endif

#ifndef _TYPEDEF_Fixed32
#define _TYPEDEF_Fixed32
typedef signed long				Fixed32;
#endif

#ifndef _TYPEDEF_Bool
#define _TYPEDEF_Bool
typedef Sint32					Bool;
#endif

#ifndef _TYPEDEF_Char8
#define _TYPEDEF_Char8
typedef char					Char8;
#endif

#define SJ_VOID_PTR(adr)	((void *)(adr))

#define SJ_OFF_LSB(val, n)	((((Uint32)(val)) >> (n)) << (n))
#define SJ_OFF_LSB1(val)	((((Uint32)(val)) >> (1)) << (1))
#define SJ_OFF_LSB2(val)	((((Uint32)(val)) >> (2)) << (2))
#define SJ_OFF_LSB3(val)	(((Uint32)(val)) & (0xfffffff8))
#define SJ_OFF_LSB4(val)	(((Uint32)(val)) & (0xfffffff0))
#define SJ_OFF_LSB5(val)	(((Uint32)(val)) & (0xffffffe0))
#define SJ_OFF_LSB6(val)	(((Uint32)(val)) & (0xffffffc0))
#define SJ_OFF_LSB7(val)	(((Uint32)(val)) & (0xffffff80))
#define SJ_OFF_LSB8(val)	((((Uint32)(val)) >> (8)) << (8))
#define SJ_OFF_LSB16(val)	((((Uint32)(val)) >> (16)) << (16))

#define SJ_BACK_BND2(ptr)	SJ_VOID_PTR(SJ_OFF_LSB1(ptr))
#define SJ_BACK_BND4(ptr)	SJ_VOID_PTR(SJ_OFF_LSB2(ptr))
#define SJ_BACK_BND8(ptr)	SJ_VOID_PTR(SJ_OFF_LSB3(ptr))
#define SJ_BACK_BND16(ptr)	SJ_VOID_PTR(SJ_OFF_LSB4(ptr))
#define SJ_BACK_BND32(ptr)	SJ_VOID_PTR(SJ_OFF_LSB5(ptr))

#define SJ_FORE_BND2(ptr)	SJ_BACK_BND2( ((Uint32)(ptr)) +  1)
#define SJ_FORE_BND4(ptr)	SJ_BACK_BND4( ((Uint32)(ptr)) +  3)
#define SJ_FORE_BND8(ptr)	SJ_BACK_BND8( ((Uint32)(ptr)) +  7)
#define SJ_FORE_BND16(ptr)	SJ_BACK_BND16(((Uint32)(ptr)) + 15)
#define SJ_FORE_BND32(ptr)	SJ_BACK_BND32(((Uint32)(ptr)) + 31)

#define SJ_SIZ_BND32(siz)	((siz) + 32)

#define	SJ_ADR_BND32(adr)	SJ_FORE_BND32(adr)

#define SJ_GET_ENDPOS(bgn, num)		((bgn) + (num) - 1)

#define SJ_INNER_NUM(bgn, end)		((end) - (bgn) + 1)

#define SJ_IS_INNER(x, bgn, end) ( ((x) >= (bgn)) && ((x) <= (end)) )

#define	SJ_LIN_FREE	(0)			/*	フリーチャンクライン				*/

#define	SJ_LIN_DATA	(1)			/*	データチャンクライン				*/

#define SJ_ERR_FATAL		(-1)
#define SJ_ERR_INTERNAL		(-2)
#define SJ_ERR_PRM			(-3)

#define	SJCK_LEN_MAX		(0x7fffffff)

#ifndef UUID_DEFINED
#define UUID_DEFINED
typedef struct _UUID {
    Uint32 Data1;
    Uint16 Data2;
    Uint16 Data3;
    Uint8 Data4[8];
} UUID;
#define uuid_t UUID
#endif

#ifndef SJCK_DEFINED
#define SJCK_DEFINED
typedef struct {
	Sint8 *data;				/*	開始アドレス						*/
								/*	Begin address						*/
	Sint32 len;					/*	バイト数							*/
								/*	Size of chunk length				*/
} SJCK;
#endif

typedef struct {
	struct _sj_vtbl *vtbl;		/*	インタフェース						*/
								/*	Interfaces							*/
} SJ_OBJ;
#ifndef SJ_DEFINED
#define SJ_DEFINED
typedef SJ_OBJ *SJ;
#endif

typedef struct _sj_vtbl {
	void (*QueryInterface)();		/*		for COM compatibility			*/
	void (*AddRef)();				/*		for COM compatibility			*/
	void (*Release)();				/*		for COM compatibility			*/
	void (*Destroy)(SJ sj);			/*		ハンドルの消去					*/
									/*		Destroys specified SJ handle	*/
	UUID *(*GetUuid)(SJ sj);		/*		UUIDの取得						*/
									/*		Get a UUID						*/
	void (*Reset)(SJ sj);			/*		リセット						*/
									/*		Resets SJ						*/
	/*	チャンクの取得	(FIFOの先頭から取得)								*/
	/*	Get a chunk	(Get chunk from top of FIFO)							*/
	void (*GetChunk)(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck);
	/*	チャンクを戻す　(FIFOの先頭に挿入)									*/
	/*	Unget a chunk	(Insert chunk in top of FIFO)						*/
	void (*UngetChunk)(SJ sj, Sint32 id, SJCK *ck);
	/*	チャンクを挿入	(FIFOの最後に挿入)									*/
	/*	Put a chunk	(Insert chunk in last of FIFO)							*/
	void (*PutChunk)(SJ sj, Sint32 id, SJCK *ck);
	/*	取得できるデータのバイト数の取得									*/
	/*	Get the data number which can be got								*/
	Sint32 (*GetNumData)(SJ sj, Sint32 id);
	/*	チャンクの取得可能の判定											*/
	/*	Check whether can get chunk											*/
	Sint32 (*IsGetChunk)(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte);
	/*	エラー発生時に起動する関数の登録									*/
	/*	Entry error callback function										*/
	void (*EntryErrFunc)(SJ sj,
					void (*func)(void *obj, Sint32 ecode), void *obj);
} SJ_IF;
typedef SJ_IF *SJIF;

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

typedef unsigned int		u_int;

typedef struct {
	unsigned int	data;
	unsigned int	addr;
	unsigned int	size;
	unsigned int	mode;
} sceSifDmaData;

typedef enum 
{
	SJX_DTXFNO_CREATE = 0,
	SJX_DTXFNO_DESTROY = 1,
	SJX_DTXFNO_RESET = 2,
	SJX_DTXFNO_REINIT = 3
} SJX_DTXFNO;

typedef enum
{
	SJX_CMD_PUT_CHUNK = 0
} SJX_CMDNO;

typedef struct 
{ 
	Sint8 no;
	Sint8 lin;
	Sint16 xid;
	SJ sj;
	SJCK ck;
} SJX_DTXCMD;

typedef struct 
{ 
	Sint32 ncmd;
	Sint32 rsv;
	Sint32 rsv2;
	Sint32 rsv3;
	SJX_DTXCMD cmd[128];
} SJX_DTXFMT;

typedef struct sjx_obj
{ 
	Sint8 used;
	Sint8 rsv;
	Sint16 xid;
	SJ sjsrc;
	SJ sjdst;
	Sint32 lin;
	void *iopsjx;
} SJX_OBJ;
typedef SJX_OBJ *SJX;

typedef enum 
{
	DTR_DTXFNO_CREATE = 0,
	DTR_DTXFNO_DESTROY = 1
} DTR_DTXFNO;

typedef enum 
{
	DTR_STAT_STOP = 0,
	DTR_STAT_EXEC = 1
} DTR_STAT;

typedef struct dtr_obj
{ 
	Sint8 used;
	Sint8 stat;
	Sint8 trnflg;
	Sint8 rsv;
	SJ sjsrc;
	SJ sjdst;
	SJCK cks;
	SJCK ckd;
	sceSifDmaData dma;
	Sint32 dma_id;
	Sint32 srclin;
	Sint32 dstlin;
	Sint32 blklen;
	Sint32 total_tbyte;
} DTR_OBJ;
typedef DTR_OBJ *DTR;

typedef void (*PSMOUT_TRANSFN)(/* parameters unknown */);

typedef struct _psmout_obj { // 0xa4
	/* 0x00 */ Sint8 used;
	/* 0x01 */ Sint8 stat;
	/* 0x02 */ Sint8 core_no;
	/* 0x03 */ Sint8 rsv;
	/* 0x04 */ SJ sj[2];
	/* 0x0c */ Sint8 *buf;
	/* 0x10 */ Sint32 bsize;
	/* 0x14 */ Sint32 nblk;
	/* 0x18 */ Sint32 bank;
	/* 0x1c */ PSMOUT_TRANSFN transfn;
	/* 0x20 */ void *transobj;
	/* 0x24 */ Sint8 sjwk[2][64];
} PSMOUT_OBJ;
typedef PSMOUT_OBJ *PSMOUT;

typedef struct _rcv_obj { // 0x44
	/* 0x00 */ Sint32 used;
	/* 0x04 */ Sint32 stat;
	/* 0x08 */ SJ sj_in;
	/* 0x0c */ SJ sj_out;
	/* 0x10 */ Sint32 pitch;
	/* 0x14 */ Sint32 gap;
	/* 0x18 */ Sint32 last;
	/* 0x1c */ Sint16 cache[4];
	/* 0x24 */ Sint32 max_smpl;
	/* 0x28 */ Sint32 min_smpl;
	/* 0x2c */ Sint32 total_in;
	/* 0x30 */ Sint32 total_out;
	/* 0x34 */ Sint32 sfreq_in;
	/* 0x38 */ Sint32 sfreq_out;
	/* 0x3c */ Sint32 cnv_rate;
	/* 0x40 */ void (*cnv_func)(/* parameters unknown */);
} RCV_OBJ;
typedef RCV_OBJ *RCV;

typedef struct _psmmix_obj { // 0xd8
	/* 0x00 */ Sint8 used;
	/* 0x01 */ Sint8 stat;
	/* 0x02 */ Sint16 rsv;
	/* 0x04 */ Sint32 nch;
	/* 0x08 */ Sint32 ntpi;
	/* 0x0c */ Sint32 bsize;
	/* 0x10 */ SJ sji[16];
	/* 0x50 */ SJ sjo[2];
	/* 0x58 */ Sint32 vol[16][2];
} PSMMIX_OBJ;
typedef PSMMIX_OBJ *PSMMIX;

typedef struct _psmslt_obj { // 0x24
	/* 0x00 */ Sint8 used;
	/* 0x01 */ Sint8 stat;
	/* 0x02 */ Sint16 rsv;
	/* 0x04 */ SJ sji;
	/* 0x08 */ SJ sjo;
	/* 0x0c */ Sint32 sfreq;
	/* 0x10 */ Sint32 tssmpl;
	/* 0x14 */ Sint32 tdsmpl;
	/* 0x18 */ Sint32 rdsmpl;
	/* 0x1c */ Sint32 wrsmpl;
	/* 0x20 */ RCV rcv;
} PSMSLT_OBJ;
typedef PSMSLT_OBJ *PSMSLT;

typedef struct _psmtbf_obj { // 0x8
	/* 0x0 */ Sint32 used;
	/* 0x4 */ Sint8 *buf;
} PSMTBF_OBJ;
typedef PSMTBF_OBJ *PSMTBF;

typedef struct _psm_obj { // 0x4c
	/* 0x00 */ Sint8 used;
	/* 0x01 */ Sint8 stat;
	/* 0x02 */ Sint8 maxnch;
	/* 0x03 */ Sint8 nch;
	/* 0x04 */ PSMSLT slt[2];
	/* 0x0c */ SJ sji[2];
	/* 0x14 */ SJ sjtp[2];
	/* 0x1c */ Sint32 tp[2];
	/* 0x24 */ PSMTBF ptbf[2];
	/* 0x2c */ Sint8 *buf[2];
	/* 0x34 */ Sint32 sfreq;
	/* 0x38 */ Sint32 vol[2];
	/* 0x40 */ Sint32 pan[2];
	/* 0x48 */ Sint32 core_no;
} PSM_OBJ;
typedef PSM_OBJ *PSM;

typedef enum {
	IOPRNA_STAT_STOP = 0,
	IOPRNA_STAT_WAIT = 1,
	IOPRNA_STAT_EXEC = 2
} IOPRNA_STAT;

typedef enum {
	IOPRNA_DTXFNO_CREATE = 8,
	IOPRNA_DTXFNO_DESTROY = 9,
	IOPRNA_DTXFNO_REINIT = 10
} IOPRNA_DTXFNO;

typedef enum {
	IOPRNA_CMD_START = 0,
	IOPRNA_CMD_STOP = 1,
	IOPRNA_CMD_SETPSW = 2,
	IOPRNA_CMD_SETNCH = 3,
	IOPRNA_CMD_SETSFREQ = 4,
	IOPRNA_CMD_SETVOL = 5,
	IOPRNA_CMD_SETMIX = 7,
	IOPRNA_CMD_SETTHRU = 8,
	IOPRNA_CMD_SETPAN = 9
} IOPRNA_CMDNO;
typedef IOPRNA_CMDNO PS2RNA_CMDNO;

typedef struct ioprna_obj { // 0x14
	/* 0x00 */ Sint8 used;
	/* 0x01 */ Sint8 thru_flag;
	/* 0x02 */ Sint16 rsv2;
	/* 0x04 */ Sint32 nch;
	/* 0x08 */ SJ sj[2];
	/* 0x10 */ PSM psm;
} IOPRNA_OBJ;
typedef IOPRNA_OBJ *IOPRNA;

typedef struct { // 0x10
	/* 0x0 */ Sint16 no;
	/* 0x2 */ Sint16 rsv;
	/* 0x4 */ IOPRNA rna;
	/* 0x8 */ Sint32 arg1;
	/* 0xc */ Sint32 arg2;
} IOPRNA_DTXCMD;
typedef IOPRNA_DTXCMD PS2RNA_DTXCMD;

typedef struct { // 0x810
	/* 0x000 */ Sint32 ncmd;
	/* 0x004 */ Sint32 rsv;
	/* 0x008 */ Sint32 rsv2;
	/* 0x00c */ Sint32 rsv3;
	/* 0x010 */ IOPRNA_DTXCMD cmd[128];
} IOPRNA_DTXFMT;
typedef IOPRNA_DTXFMT PS2RNA_DTXFMT;

typedef enum {
	PS2RNA_STAT_STOP = 0,
	PS2RNA_STAT_WAIT = 1,
	PS2RNA_STAT_EXEC = 2
} PS2RNA_STAT;

typedef enum {
	PS2RNA_DTXFNO_CREATE = 8,
	PS2RNA_DTXFNO_DESTROY = 9,
	PS2RNA_DTXFNO_REINIT = 10
} PS2RNA_DTXFNO;

typedef struct _ps2psj_obj { // 0x18
	/* 0x00 */ Sint8 used;
	/* 0x01 */ Sint8 rsv;
	/* 0x02 */ Sint16 rsv2;
	/* 0x04 */ SJ sjiop;
	/* 0x08 */ SJ sjtmp;
	/* 0x0c */ SJX sjx;
	/* 0x10 */ SJCK ck;
} PS2PSJ_OBJ;
typedef PS2PSJ_OBJ *PS2PSJ;

typedef struct ps2rna_obj { // 0x54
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

// src: DECOMPME ZNG8x.c PS2RNA_SetOutPan
void PS2RNA_SetOutPan(PS2RNA rna, Sint32 chno, Sint32 pan) {
    Sint32 val;

    val = pan;

    if (val < -15)
    {
        val = -15;
    }

    if (val > 15) 
    {
        val = 15;
    }
    
    rna->ee_pan[chno] = val;
}
