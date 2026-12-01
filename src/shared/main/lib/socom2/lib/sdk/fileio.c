// cc: ee-gcc2.9-991111 -O2 -G0
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/fileio.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define data_001CCD48 ee_retbuf_sel
#define data_001DBF88 D_0023EF08

#include "socom2/stdarg.h"

typedef unsigned int u_int;

extern struct SemaParam {
	int currentCount;
	int maxCount;
	int initCount;
	int numWaitThreads;
	u_int attr;
	u_int option;
};

extern int CreateSema(struct SemaParam *);
extern int DeleteSema(int);
extern int SignalSema(int);
extern int WaitSema(int);
extern int DIntr(void);
extern int EIntr(void);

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
extern int memcmp(const void *, const void *, unsigned int);
extern void *memset(void *, int, unsigned int);

#define	UNCACHED(p)	((u_int)(p) | 0x20000000)

extern char __ps2_klibinfo__[];
#define	LIBVERSION	(__ps2_klibinfo__ + 12)

extern struct _sceFsIob {
	int i_fd;		 
	int i_flag;		 
	int pad[2];
};

extern struct _sceFsCall {
	int sema;
	int *result;
	int rsize;
	union {
		char name[1024];
		int arg[256];
		void *ptr[256];
	} u;
};

extern struct _sceFsMode {
	int sema;
	int *result;
	int rsize;
	int mode;
	char name[1024];
};

extern struct _sceFsSync {
	int sema;
	int *result;
	int rsize;
	int pad;
	int flag;
	char name[1024];
};

extern struct _sceFsStat {
	int sema;
	int *result;
	int rsize;
	void *buf;
	unsigned char name[1024];
};

extern struct _sceFsRename {
	int sema;
	int *result;
	int rsize;
	char oldname[1024];
	char newname[1024];
};

extern struct _sceFsOpen {
	int sema;
	int *result;
	int rsize;
	int flag;
	int mode;
	char name[1024];
	int iob;
};

extern struct _sceFsIoctl2 {
	int sema;
	int *result;
	int rsize;
	int fd;
	int request;
	char arg[1024];
	void *bufp;
	u_int buflen;
	u_int arglen;
};

extern struct _sceFsFormat {
	int sema;
	int *result;
	int rsize;
	char dev[1024];
	char blockdev[1024];
	char arg[1024];
	int arglen;
};

extern struct _sceFsMount {
	int sema;
	int *result;
	int rsize;
	char fsname[1024];
	char devname[1024];
	char arg[1024];
	int flag;
	int arglen;
};

extern struct _sceFsChstat {
	int sema;
	int *result;
	int rsize;
	u_int cbit;
	char stat[64];
	unsigned char name[1024];
};

extern struct _sceFsDevctl {
	int sema;
	int *result;
	int rsize;
	char name[1024];
	char arg[1024];
	int cmd;
	u_int arglen;
	void *bufp;
	u_int buflen;
};

extern struct _sceFsReadlink {
	int sema;
	int *result;
	int rsize;
	u_int bufsize;
	char *buf;
	char name[1024];
};

extern struct _sceFsLseek64 {
	int sema;
	int *result;
	int rsize;
	int fd;
	long offset;
	int whence;
	int iob;
};

extern void sceSifWriteBackDCache(void *, int);
extern void *memcpy(void *, const void *, unsigned int);

extern volatile int _sceFs_q[32];
extern int _fs_init;
extern int _fs_semid;
extern int _fs_iob_semid;
extern int _fs_fsq_semid;
extern char *_fswildcard;

extern struct _sceFsCall _send_data;
extern int _rcv_data_rpc[];
extern struct _sceFsIob _iob[32];
extern sceSifClientData _cd;
extern char _fsversion[4];
extern struct _sceFsPoff {
	void (*func)(void *);
	void *addr;
};
extern struct _sceFsPoff _sif_FsPoff_Data;

extern int _sif_FsRcv_Data[16];
extern char D_0023FBD0[];  /* the game's label is 16 bytes into _rcv_data_cmd */
#define _rcv_data_cmd (D_0023FBD0 - 16)
extern int data_001CCD50;
extern void _sceFs_Rcv_Intr(void *, void *);
extern int sceSifAddCmdHandler(u_int, void (*)(void *, void *), void *);
extern int sceSifInitRpc(u_int);
extern int sceSifBindRpc(sceSifClientData *, u_int, u_int);

int sceFsInit(void);

void _sceFsIobSemaMK(void);

struct _sceFsIob *new_iob(void);

struct _sceFsIob *get_iob(int fd);

extern struct _sceFsRdata {
	int size1;
	int size2;
	char *dest1;
	char *dest2;
	char buf1[64];
	char buf2[64];
};

extern int data_001CCD48;
extern int iSignalSema(int);

void _sceFs_Rcv_Intr(void *pkt, void *arg);

void _sceFsSemInit(void);

int _sceFsWaitS(int no);

void _sceFsSigSema(void);

void *scePowerOffHandler(void (*func)(void *), void *addr);

void _sceFs_Poff_Intr(void *pkt, void *arg);

int sceFsInit(void);

int _fs_version(void);

int sceFsReset(void);

int sceOpen(const char *filename, int flag, ...);

int sceClose(int fd);

int sceLseek(int fd, int offset, int whence);

extern struct _sceFsRead {
	int sema;
	int *result;
	int rsize;
	int fd;
	void *buf;
	int nbyte;
	int pad;
	int iob;
};

extern struct _sceFsWrite {
	int sema;
	int *result;
	int rsize;
	int fd;
	const void *buf;
	int nbyte;
	int head;
	char data[16];
	int iob;
};

int sceRead(int fd, void *buf, int nbyte);

int sceWrite(int fd, const void *buf, int nbyte);

extern struct _sceFsIoctl {
	int sema;
	int *result;
	int rsize;
	int fd;
	int request;
	char arg[1024];
	int f1044;
	int f1048;
	int arglen;
};

extern void *data_001DBF88;
extern int data_001CCD48;

// src: SOCOM2 src/lib/sdk/fileio.c sceIoctl
int sceIoctl(int fd, int request, void *arg) {
	struct _sceFsIoctl *p = (struct _sceFsIoctl *)&_send_data;
	struct _sceFsIob *io;
	int i, sema, ret;
	struct SemaParam s;
	int result;
	int one = 1;

	io = get_iob(fd);
	_sceFsWaitS(5);
	data_001DBF88 = arg;
	if (!_fs_init)
		sceFsInit();
	if (io == 0 || io->i_flag == 0) {
		_sceFsSigSema();
		return -9;
	}
	p->f1044 = 0;
	p->f1048 = 0;
	switch (request) {
	case 1:
		one = 1;
		WaitSema(_fs_fsq_semid);
		for (i = 0; i < 32; i++)
			if (_sceFs_q[i] != -1)
				break;
		if (i == 32)
			*(int *)data_001DBF88 = 0;
		else
			*(int *)data_001DBF88 = 1;
		SignalSema(_fs_fsq_semid);
		_sceFsSigSema();
		return 0;
	case 2:
		*(int *)arg = *(int *)UNCACHED(_rcv_data_cmd + 16 + data_001CCD48 * 1088);
		_sceFsSigSema();
		return 0;
	case 3:
		*(long *)arg = *(long *)UNCACHED(_rcv_data_cmd + 16 + data_001CCD48 * 1088);
		_sceFsSigSema();
		return 0;
	}
	p->fd = io->i_fd;
	p->request = request;
	if (arg == 0)
		p->arglen = 0;
	else {
		p->arglen = 1024;
		memcpy(p->arg, arg, 1024);
	}
	s.initCount = 0;
	s.maxCount = 1;
	s.option = 0;
	sema = CreateSema(&s);
	p->sema = sema;
	p->result = &result;
	p->rsize = 4;
	sceSifWriteBackDCache(&_send_data, sizeof(struct _sceFsIoctl));
	if (sceSifCallRpc(&_cd, 5, 0, &_send_data, sizeof(struct _sceFsIoctl), _rcv_data_rpc, 4, 0, 0) < 0) {
		DeleteSema(sema);
		_sceFsSigSema();
		return -11;
	}
	ret = *(int *)UNCACHED(_rcv_data_rpc);
	_sceFsSigSema();
	if (ret == 0) {
		DeleteSema(sema);
		return -11;
	}
	WaitSema(sema);
	DeleteSema(sema);
	return result;
}

int sceIoctl2(int fd, int request, void *argp, u_int arglen, void *bufp, u_int buflen);

int _sceCallCode(const char *name, int code);

int sceRemove(const char *name);

int sceMkdir(const char *name, int mode);

int sceRmdir(const char *name);

int sceFormat(const char *devname, const char *blockdevname, void *arg, int arglen);

int sceAddDrv(void *device);

int sceDelDrv(const char *name);

int sceDopen(const char *dirname);

int sceDclose(int fd);

int sceDread(int fd, void *buf);

int sceGetstat(const char *name, void *buf);

int sceChstat(const char *name, void *buf, u_int cbit);

int sceRename(const char *oldname, const char *newname);

int sceChdir(const char *name);

int sceSync(const char *name, int flag);

int sceMount(const char *fsname, const char *devname, int flag, void *arg, int arglen);

int sceUmount(const char *name);

long sceLseek64(int fd, long offset, int whence);

int sceDevctl(const char *name, int cmd, void *arg, u_int arglen, void *bufp, u_int buflen);

int sceSymlink(const char *existing, const char *newname);

int sceReadlink(const char *name, char *buf, u_int bufsize);
