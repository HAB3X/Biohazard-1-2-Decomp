// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > system > dtx_svr_proc_f2.c */
/* CRI DTX (message links): the thread that answers the second processor's calls. A thread is a job the processor
   runs beside the game, switching between them.
   From a matched decomp.me scratch (decomp.me/scratch/wZhJw).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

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
} sceSifQueueData;

extern volatile int dtx_proc_init_flag;
extern int dtx_rpc_id;
extern sceSifServeData dtx_sd;
extern unsigned int dtx_svrbuf[64];

extern int GetThreadId(void);
extern void sceSifRegisterRpc(sceSifServeData *, unsigned int, sceSifRpcFunc, void *, sceSifRpcFunc, void *,
                              sceSifQueueData *);
extern void sceSifRpcLoop(sceSifQueueData *);
extern void sceSifSetRpcQueue( sceSifQueueData *, int);
void *dtx_rpc_func(unsigned int fno, void *data, int size);

/* The whole life of the thread that answers the second processor's calls about message links. It registers the
   service and then answers calls for ever (dtx_rpc_func does each one). It never returns.
   Name: CRI's, from Monster Hunter's symbol list.
   No starter found in the C code (nothing sets it running there).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME wZhJw.c dtx_svr_proc
int dtx_svr_proc(void) {
    sceSifQueueData qd;
    sceSifQueueData qd1;

    /* Step 1. Make this thread's queue of incoming calls (the list where calls wait to be answered, in order). A
       second queue (qd1) is set up too but never used: the library's code does this. */
    sceSifSetRpcQueue(&qd, GetThreadId());
    sceSifSetRpcQueue(&qd1, GetThreadId());
    /* Step 2. Register the service under its number, with dtx_rpc_func to answer and a 256-byte buffer (a block of
       memory set aside) for the calls' values; mark it ready (dtx_proc_init_flag); then answer calls for ever. */
    sceSifRegisterRpc(&dtx_sd, dtx_rpc_id, dtx_rpc_func, dtx_svrbuf, 0, 0, &qd);
    dtx_proc_init_flag = 1;
    sceSifRpcLoop(&qd);
    return 0;
}
