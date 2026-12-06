// cc: ee-gcc2.96 -O2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/ZNG8x): ZNG8x.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define PS2RNA_SetOutPan set_PS2RNA_channel_pan_clamped_minus_fifteen_to_fifteen_candidate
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

typedef struct _UUID {
    Uint32 Data1;
    Uint16 Data2;
    Uint16 Data3;
    Uint8 Data4[8];
} UUID;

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

typedef struct {
	unsigned int	data;
	unsigned int	addr;
	unsigned int	size;
	unsigned int	mode;
} sceSifDmaData;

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

typedef struct ioprna_obj { // 0x14
	/* 0x00 */ Sint8 used;
	/* 0x01 */ Sint8 thru_flag;
	/* 0x02 */ Sint16 rsv2;
	/* 0x04 */ Sint32 nch;
	/* 0x08 */ SJ sj[2];
	/* 0x10 */ PSM psm;
} IOPRNA_OBJ;

typedef IOPRNA_OBJ *IOPRNA;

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
void PS2RNA_SetOutPan(PS2RNA rna, Sint32 chno, Sint32 pan)  {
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
