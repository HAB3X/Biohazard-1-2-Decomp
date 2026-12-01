// cc: ee-gcc2.9-991111 -O2 -G0
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/iopheap.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define sceSifQueryBlockSize func_0011B9B8

typedef unsigned int u_int;

typedef struct _sif_rpc_data {
	void *paddr;
	u_int pid;
	int tid;
	u_int mode;
} sceSifRpcData;

typedef void (*sceSifEndFunc)(void *);

typedef struct _sif_client_data {
	struct _sif_rpc_data rpcd;
	u_int command;
	void *buff;
	void *cbuff;
	sceSifEndFunc func;
	void *para;
	struct _sif_serve_data *serve;
} sceSifClientData;

extern int sceSifBindRpc(sceSifClientData *, u_int, u_int);
extern int sceSifCallRpc(sceSifClientData *, u_int, u_int, void *, int, void *, int,
			 sceSifEndFunc, void *);

#define	SIF_IOPHEAP	0x80000003

extern int _bind;
extern sceSifClientData cd;
extern u_int rdata[16];
extern u_int sdata[16];
extern struct {
	void *addr;
	char name[252];
} _lih_data;

int sceSifInitIopHeap(void);

void *sceSifAllocIopHeap(int size);

void *sceSifAllocSysMemory(int type, int size, void *addr);

int sceSifFreeSysMemory(void *addr);

int sceSifFreeIopHeap(void *addr);

int sceSifLoadIopHeap(const char *path, void *addr);

u_int sceSifQueryMemSize(void);

u_int sceSifQueryMaxFreeMemSize(void);

u_int sceSifQueryTotalFreeMemSize(void);

void *sceSifQueryBlockTopAddress(void *addr);

// src: SOCOM2 src/lib/sdk/iopheap.c sceSifQueryBlockSize
u_int sceSifQueryBlockSize(void *addr) {
	if (_bind < 0)
		return 0;
	sdata[0] = (u_int)addr;
	if (sceSifCallRpc(&cd, 9, 0, sdata, 4, rdata, 4, 0, 0) < 0)
		return -1;
	return rdata[0];
}
