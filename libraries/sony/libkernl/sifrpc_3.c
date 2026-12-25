// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_3.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef unsigned int u_int;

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

extern int SleepThread(void);

sceSifServeData *sceSifGetNextRequest(sceSifQueueData *qd);

void sceSifExecRequest(sceSifServeData *sd);

/* The whole life of a service's job: carry out every waiting request from the second processor, then sleep until the
   next one arrives. It never returns. In: `qd`, the service's waiting line.
   The film library's server (dtx_svr_proc) and the network settings' callback job run it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/sifrpc.c sceSifRpcLoop
void sceSifRpcLoop(sceSifQueueData *qd)  {
	sceSifServeData *sd;

	for (;;) {
		/* Carry out requests until the line is empty. */
		while ((sd = sceSifGetNextRequest(qd)) != 0)
			sceSifExecRequest(sd);
		/* Sleep. _request_call wakes this job when a request arrives. */
		SleepThread();
	}
}
