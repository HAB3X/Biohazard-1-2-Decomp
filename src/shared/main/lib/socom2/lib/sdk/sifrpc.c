// cc: ee-gcc2.9-991111 -O2 -G0
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef unsigned int u_int;
typedef unsigned short u_short;
typedef unsigned char u_char;

typedef struct {
	u_int psize:8;
	u_int dsize:24;
	u_int dest;
	u_int fno;
	u_int opt;
} sceSifCmdHdr;

typedef struct _sif_rpc_data {
	void *paddr;
	u_int pid;
	int tid;
	u_int mode;
} sceSifRpcData;

typedef void (*sceSifEndFunc)(void *);
typedef void *(*sceSifRpcFunc)(u_int, void *, int);

typedef struct _sif_client_data {
	struct _sif_rpc_data rpcd;	/* 0x00 */
	u_int command;			/* 0x10 */
	void *buff;			/* 0x14 */
	void *cbuff;			/* 0x18 */
	sceSifEndFunc func;		/* 0x1C */
	void *para;			/* 0x20 */
	void *serve;			/* 0x24 */
} sceSifClientData;

typedef struct _sif_receive_data {
	struct _sif_rpc_data rpcd;
	void *src;
	void *dest;
	int size;
} sceSifReceiveData;

typedef struct _sif_serve_data {
	u_int command;			/* 0x00 */
	sceSifRpcFunc func;		/* 0x04 */
	void *buff;			/* 0x08 */
	int size;			/* 0x0C */
	sceSifRpcFunc cfunc;		/* 0x10 */
	void *cbuff;			/* 0x14 */
	int csize;			/* 0x18 */
	sceSifClientData *client;	/* 0x1C */
	u_int paddr;			/* 0x20 */
	u_int fno;			/* 0x24 */
	u_int receive;			/* 0x28 */
	int rsize;			/* 0x2C */
	int rmode;			/* 0x30 */
	u_int rid;			/* 0x34 */
	struct _sif_serve_data *link;	/* 0x38 */
	struct _sif_serve_data *next;	/* 0x3C */
	struct _sif_queue_data *base;	/* 0x40 */
} sceSifServeData;

typedef struct _sif_queue_data {
	int key;			/* 0x00: the server thread */
	int active;			/* 0x04 */
	struct _sif_serve_data *link;	/* 0x08 */
	struct _sif_serve_data *start;	/* 0x0C */
	void *end;			/* 0x10 */
	struct _sif_queue_data *next;	/* 0x14 */
} sceSifQueueData;

typedef struct {
	sceSifCmdHdr hdr;
	u_int rec_id;			/* 0x10: the slot << 16, bit 2 a client packet, bit 0 in use */
	void *pkt_addr;			/* 0x14 */
	u_int rpc_id;			/* 0x18 */
} sceSifRpcPkt;

typedef struct {
	sceSifCmdHdr hdr;
	u_int rec_id;
	u_int pkt_addr;
	u_int rpc_id;
	u_int client;			/* 0x1C */
	u_int cid;			/* 0x20: the command answered */
	void *serve;			/* 0x24 */
	void *buff;			/* 0x28 */
	void *cbuff;			/* 0x2C */
} sceSifRpcRendPkt;

typedef struct {
	sceSifCmdHdr hdr;
	u_int rec_id;
	void *pkt_addr;
	u_int rpc_id;
	sceSifReceiveData *receive;	/* 0x1C */
	u_int src;			/* 0x20 */
	u_int dest;			/* 0x24 */
	int size;			/* 0x28 */
} sceSifRpcOtherDataPkt;

typedef struct {
	sceSifCmdHdr hdr;
	u_int rec_id;
	void *pkt_addr;
	u_int rpc_id;
	sceSifClientData *client;	/* 0x1C */
	u_int sid;			/* 0x20 */
} sceSifRpcBindPkt;

typedef struct {
	sceSifCmdHdr hdr;
	u_int rec_id;
	u_int pkt_addr;
	u_int rpc_id;
	u_int receive;			/* 0x1C */
	u_int cid;			/* 0x20 */
	u_int src;			/* 0x24 */
	u_int dest;			/* 0x28 */
	int size;			/* 0x2C */
} sceSifRpcRdataRendPkt;

typedef struct {
	sceSifCmdHdr hdr;
	u_int rec_id;
	void *pkt_addr;
	u_int rpc_id;
	void *client;			/* 0x1C */
	u_int fno;			/* 0x20 */
	int size;			/* 0x24 */
	u_int receive;			/* 0x28 */
	int rsize;			/* 0x2C */
	int rmode;			/* 0x30 */
	sceSifServeData *serve;		/* 0x34 */
} sceSifRpcCallPkt;

typedef struct {
	int pid;			/* 0x00: the next request's id, never 0 */
	void *pkt_table;		/* 0x04: _packet_buffer, uncached */
	int pkt_table_len;		/* 0x08 */
	int unused1;
	int unused2;
	void *rdata_table;		/* 0x14: _free_buffer, a ring */
	int rdata_table_len;		/* 0x18 */
	void *client_table;		/* 0x1C: _free_buffer2, by the client's slot */
	int client_table_len;		/* 0x20 */
	int rdata_table_idx;		/* 0x24 */
	sceSifQueueData *active_queue;	/* 0x28 */
} sceSifRpcState;

extern struct SemaParam {
	int currentCount;
	int maxCount;
	int initCount;
	int numWaitThreads;
	u_int attr;
	u_int option;
};

extern int DIntr(void);
extern int EIntr(void);
extern int CreateSema(struct SemaParam *);
extern int DeleteSema(int);
extern int WaitSema(int);
extern int iSignalSema(int);
extern int iWakeupThread(int);
extern int SleepThread(void);
extern int iSetAlarm(u_short, void (*)(int, u_short, void *), void *);
extern void sceSifInitCmd(void);
extern void sceSifExitCmd(void);
extern void sceSifAddCmdHandler(u_int, void *, void *);
extern u_int sceSifSendCmd(u_int, void *, int, void *, void *, int);
extern u_int isceSifSendCmd(u_int, void *, int, void *, void *, int);

typedef struct {
	u_int data;
	u_int addr;
	int size;
	int mode;
} sceSifDmaData;

extern u_int sceSifSetDma(sceSifDmaData *, int);
extern void sceSifWriteBackDCache(void *, int);
extern int sceSifGetSreg(int);
extern u_int sceSifGetReg(u_int);
extern u_int sceSifSetReg(u_int, u_int);

extern int _sceSifInitCheck;

extern u_char _packet_buffer[2048];
extern u_char _free_buffer[2048];
extern u_char _free_buffer2[2048];
extern sceSifRpcState _data_table;

void _request_end(sceSifRpcRendPkt *rend, void *data);
void _request_rdata(sceSifRpcOtherDataPkt *rdata, void *data);
void _request_bind(sceSifRpcBindPkt *bind, void *data);
void _request_call(sceSifRpcCallPkt *call, void *data);

void sceSifInitRpc(u_int mode);

void sceSifExitRpc(void);

void *_sceRpcGetPacket(sceSifRpcState *d);

void _sceRpcFreePacket(sceSifRpcPkt *p);

void *_sceRpcGetFPacket(sceSifRpcState *d);

void *_sceRpcGetFPacket2(sceSifRpcState *d, int rid);

void _request_end(sceSifRpcRendPkt *rend, void *data);

void func_001A6720(int id, u_short time, void *p);

void _request_rdata(sceSifRpcOtherDataPkt *rdata, void *data);

int sceSifGetOtherData(sceSifReceiveData *rd, void *src, void *dest, int size, u_int mode);

sceSifServeData *_search_svdata(u_int command, sceSifRpcState *d);

void _request_bind(sceSifRpcBindPkt *bind, void *data);

int sceSifBindRpc(sceSifClientData *bd, u_int command, u_int mode);

void _request_call(sceSifRpcCallPkt *call, void *data);

int sceSifCallRpc(sceSifClientData *bd, u_int fno, u_int mode, void *send, int ssize, void *receive,
		  int rsize, sceSifEndFunc end_function, void *end_param);

int sceSifCheckStatRpc(sceSifRpcData *cd);

void sceSifSetRpcQueue(sceSifQueueData *qd, int key);

void sceSifRegisterRpc(sceSifServeData *sd, u_int command, sceSifRpcFunc func, void *buff,
		       sceSifRpcFunc cfunc, void *cbuff, sceSifQueueData *qd);

sceSifServeData *sceSifRemoveRpc(sceSifServeData *sd, sceSifQueueData *qd);

sceSifQueueData *sceSifRemoveRpcQueue(sceSifQueueData *qd);

sceSifServeData *sceSifGetNextRequest(sceSifQueueData *qd);

void sceSifExecRequest(sceSifServeData *sd);

// src: SOCOM2 src/lib/sdk/sifrpc.c sceSifRpcLoop
void sceSifRpcLoop(sceSifQueueData *qd) {
	sceSifServeData *sd;

	for (;;) {
		while ((sd = sceSifGetNextRequest(qd)) != 0)
			sceSifExecRequest(sd);
		SleepThread();
	}
}

