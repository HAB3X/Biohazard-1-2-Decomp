// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > iopheap_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/iopheap.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a
   declaration here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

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

extern int sceSifCallRpc(sceSifClientData *, u_int, u_int, void *, int, void *, int,
			 sceSifEndFunc, void *);

extern int _bind;

extern sceSifClientData cd;

extern u_int rdata[16];

extern u_int sdata[16];

/* Asks how big the block of the second processor's memory at a given address is. In: `addr`. Out: the size in bytes; 0
   when not connected; the largest number (0xFFFFFFFF), as an error, when the request could not be sent. It sends the
   memory service its request 9 (Sony's number for "block size").
   No code in File 2 calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/iopheap.c sceSifQueryBlockSize
u_int sceSifQueryBlockSize(void *addr)  {
	if (_bind < 0)
		return 0;
	sdata[0] = (u_int)addr;
	if (sceSifCallRpc(&cd, 9, 0, sdata, 4, rdata, 4, 0, 0) < 0)
		return -1;
	return rdata[0];
}
