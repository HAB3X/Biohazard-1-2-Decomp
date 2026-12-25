// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdma > libdma_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libdma.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define data_001D0870 ststbl

typedef unsigned int u_int;

typedef unsigned short u_short;

typedef unsigned char u_char;

typedef struct {
	unsigned DIR: 1;	/* direction */
	unsigned p0: 1;
	unsigned MOD: 2;	/* mode */
	unsigned ASP: 2;	/* address stack pointer */
	unsigned TTE: 1;	/* tag transfer enable */
	unsigned TIE: 1;	/* tag interrupt enable */
	unsigned STR: 1;	/* start */
	unsigned p1: 7;
	unsigned TAG: 16;
} tD_CHCR;

typedef struct {
	tD_CHCR chcr;	u_int p0[3];		/* channel control */
	void *madr;	u_int p1[3];		/* memory address */
	u_int qwc;	u_int p2[3];		/* transfer count */
	void *tadr;	u_int p3[3];		/* tag address */
	void *as0;	u_int p4[3];		/* address stack */
	void *as1;	u_int p5[3];
	u_int p6[4];
	u_int p7[4];
	void *sadr;	u_int p8[3];		/* scratchpad address */
} sceDmaChan;

typedef struct {
	u_char sts;		/* stall source */
	u_char std;		/* stall drain */
	u_char mfd;		/* MFIFO drain */
	u_char rcycle;		/* release cycle */
	u_short express;	/* express channel */
	u_short notify;		/* notify channel */
	u_short sqwc;		/* tag skip quad word count */
	u_short tqwc;		/* tag transfer quad word count */
	void *rbadr;		/* ring buffer address */
	u_int rbmsk;		/* ring buffer mask */
} sceDmaEnv;

#define D_CTRL		((volatile u_int *)0x1000E000)
#define D_PCR		((volatile u_int *)0x1000E020)
#define D_SQWC		((volatile u_int *)0x1000E030)
#define D_RBSR		((volatile u_int *)0x1000E040)
#define D_RBOR		((volatile u_int *)0x1000E050)
#define D_ENABLER	((volatile u_int *)0x1000F520)
#define D_ENABLEW	((volatile u_int *)0x1000F590)

extern int scePrintf(const char *fmt, ...);

extern int DIntr(void);

extern int EIntr(void);

u_int sceDmaPause(sceDmaChan *d);

extern u_char data_001D0870[10];

extern u_char stdtbl[10];

extern u_char mfdtbl[10];

extern sceDmaEnv sceDmaCurrentEnv;

void WaitDma(sceDmaChan *d);

extern char D_00219378[];

/* Waits until a channel's copy has moved past a given address. Once the count of looks runs out, it prints a message
   for developers and pauses the channel on every later look; it still waits. In: `d`, the channel; `addr`, the
   address; `n`, how many looks before the message (0 is about 16 million).
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libdma.c WatchDma
void WatchDma(sceDmaChan *d, void *addr, int n)  {
	int i = n ? n : 0x1000000;

	while (*(volatile u_int *)&d->madr < (u_int)addr) {
		if (--i < 0) {
			scePrintf(D_00219378 /* "libdma: sync timeout\n" */);
			sceDmaPause(d);
		}
	}
}

/* Turns a memory address into the form the fast memory copiers want. Addresses in the processor's fast scratch memory
   get a mark so the hardware knows to look there. In: `addr`. Out: the address for the hardware.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libdma.c CheckAddress
void *CheckAddress(void *addr)  {
	u_int a = (u_int)addr;

	if ((a >> 28) == 7) {
		/* match: in two statements; one expression uses other registers. */
		a &= 0x0FFFFFFF;
		a |= 0x80000000;
	}
	return (void *)a;
}

/* Applies a set of general settings to the fast memory copiers: which channels feed which, and how copies share time
   with the processor. In: `env`, the settings. Out: 0 when applied; -1 to -4 naming the first setting that was out of
   range.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libdma.c sceDmaPutEnv
int sceDmaPutEnv(sceDmaEnv *env)  {
	/* Step 1. Read the hardware's current values. */
	u_int ctrl = *D_CTRL;
	u_int pcr = *D_PCR;
	u_int sqwc = *D_SQWC;
	u_int rbor = *D_RBOR;
	u_int rbsr = *D_RBSR;

	/* Step 2. Check the four numbered choices are in range. */
	if (env->sts >= 10)
		return -1;
	if (env->std >= 10)
		return -2;
	if (env->mfd >= 10)
		return -3;
	if (env->rcycle >= 7)
		return -4;
	/* Step 3. Turn each choice into its hardware code and fit it into the control value. */
	ctrl = (ctrl & ~0x30) | (data_001D0870[env->sts] << 4);
	ctrl = (ctrl & ~0xc0) | (stdtbl[env->std] << 6);
	ctrl = (ctrl & ~0x0c) | (mfdtbl[env->mfd] << 2);
	if (env->rcycle) {
		ctrl |= 2;
		ctrl = (ctrl & ~0x300) | ((env->rcycle - 1) << 8);
	} else
		ctrl &= ~2;
	/* Step 4. Build the other four values from the settings. */
	pcr = (env->express << 16) | env->notify;
	sqwc = (env->tqwc << 16) | env->sqwc;
	rbor = (u_int)env->rbadr;
	rbsr = env->rbmsk;
	/* Step 5. Write all five to the hardware and keep a copy of the settings. */
	*D_CTRL = ctrl;
	*D_PCR = pcr;
	*D_SQWC = sqwc;
	*D_RBOR = rbor;
	*D_RBSR = rbsr;
	sceDmaCurrentEnv = *env;
	return 0;
}

/* Starts a fast memory copy from a chip into memory in "chain" form, after waiting for the channel's last copy to end.
   In: `d`, the channel.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libdma.c sceDmaRecv
void sceDmaRecv(sceDmaChan *d)  {
	WaitDma(d);
	d->qwc = 0;
	d->chcr.MOD = 1;
	d->chcr.DIR = 0;
	d->chcr.STR = 1;
}

/* Starts a fast memory copy from a chip into memory in "interleave" form (stripes with gaps between). In: `d`, the
   channel; `addr`, where to put the data; `size`, in 16-byte units.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libdma.c sceDmaRecvI
void sceDmaRecvI(sceDmaChan *d, void *addr, int size)  {
	addr = CheckAddress(addr);
	WaitDma(d);
	if ((u_int)d->madr != 0xffffffff)
		d->madr = addr;
	d->qwc = size;
	d->chcr.MOD = 2;
	d->chcr.DIR = 0;
	d->chcr.STR = 1;
}

/* Waits until a channel's copy has moved past an address, or checks whether it has. In: `d`, the channel; `addr`;
   `mode`, 0 to wait, 1 to check; `timeout`, how many looks before WatchDma's message and pause. Out: when
   checking, 1 while the copy is still before the address; when waiting, 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libdma.c sceDmaWatch
int sceDmaWatch(sceDmaChan *d, void *addr, int mode, int timeout)  {
	if (mode == 1)
		return (u_int)d->madr < (u_int)addr;
	WatchDma(d, addr, timeout);
	return 0;
}

/* Pauses the copy running on one channel. The hardware needs all copying held for a moment while one channel is
   stopped. In: `d`, the channel. Out: the channel's control value from before the pause, for sceDmaRestart.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libdma.c sceDmaPause
u_int sceDmaPause(sceDmaChan *d)  {
	/* Step 1. Interruptions off. */
	int eie = DIntr();
	u_int enabler = *D_ENABLER;
	u_int chcr;

	/* Step 2. Hold all copying, if it is not held already. */
	if (!(enabler & 0x10000))
		*D_ENABLEW = enabler | 0x10000;
	*D_CTRL;
	/* Step 3. Stop this channel. */
	chcr = *(volatile u_int *)&d->chcr;
	*(u_int *)&d->chcr = chcr & ~0x100;
	/* Step 4. Put the "hold" switch back as it was, and allow interruptions again. */
	*D_ENABLEW = enabler;
	if (eie)
		EIntr();
	return chcr;
}
