// cc: ee-gcc2.96 -O2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/wZhJw): wZhJw.c.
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
#endif
#ifndef _TYPEDEF_Uint16
#define _TYPEDEF_Uint16
#endif
#ifndef _TYPEDEF_Sint16
#define _TYPEDEF_Sint16
#endif
#ifndef _TYPEDEF_Uint32
#define _TYPEDEF_Uint32
#endif
#ifndef _TYPEDEF_Sint32
#define _TYPEDEF_Sint32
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
#endif
#ifndef _TYPEDEF_Uint32
#define _TYPEDEF_Uint32
#endif
#ifndef _TYPEDEF_Sint32
#define _TYPEDEF_Sint32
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

typedef struct _sif_rpc_data {
	void		*paddr;	/* packet address */
	unsigned int	pid;	/* packet id */
	int		tid;	/* thread id */
	unsigned int	mode;	/* call mode */
} sceSifRpcData;

typedef void (* sceSifEndFunc)(void *);

typedef struct _sif_client_data {
	struct _sif_rpc_data	rpcd;
	unsigned int	command;
	void		*buff;
	void		*cbuff;
	sceSifEndFunc	func;
	void		*para;
	struct _sif_serve_data		*serve;
} sceSifClientData;

typedef void * (* sceSifRpcFunc)(unsigned int,void *,int);

typedef struct _sif_serve_data {
	unsigned int    command;
	sceSifRpcFunc	func;
	void            *buff;
	int		size;	
	sceSifRpcFunc	cfunc;
	void            *cbuff;
	int		csize;	
	sceSifClientData *client;
	void		*paddr;
	unsigned int	fno;
	void		*receive;
	int		rsize;
	int		rmode;
	unsigned int	rid;
	struct _sif_serve_data	*link;
	struct _sif_serve_data	*next;
	struct _sif_queue_data	*base;
} sceSifServeData;

typedef struct _sif_queue_data {
	int             key;
	int             active;
	struct _sif_serve_data	*link;
	struct _sif_serve_data	*start;
	struct _sif_serve_data	*end;
	struct _sif_queue_data	*next;  
}sceSifQueueData;

extern int GetThreadId(void);

extern void sceSifRegisterRpc(sceSifServeData *, unsigned int,sceSifRpcFunc,void *,sceSifRpcFunc,void *,sceSifQueueData *);

extern void sceSifRpcLoop(sceSifQueueData *);

extern void sceSifSetRpcQueue( sceSifQueueData *, int);

extern volatile int dtx_proc_init_flag;

extern void* dtx_rpc_func[];

extern int dtx_rpc_id;

extern sceSifServeData dtx_sd;

extern unsigned int dtx_svrbuf[64];

// src: DECOMPME wZhJw.c dtx_svr_proc
int dtx_svr_proc(void)  {
    sceSifQueueData qd;
    sceSifQueueData qd1;

    sceSifSetRpcQueue(&qd, GetThreadId());
    sceSifSetRpcQueue(&qd1, GetThreadId());
    sceSifRegisterRpc(&dtx_sd, dtx_rpc_id, dtx_rpc_func, dtx_svrbuf, 0, 0, &qd);
    dtx_proc_init_flag = 1;
    sceSifRpcLoop(&qd);
    return 0;
}
