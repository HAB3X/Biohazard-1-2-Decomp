// cc: ee-gcc2.9-991111 -O2 -G0
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/thread.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define iRotateThreadReadyQueue func_001152A8

typedef unsigned int u_int;
typedef unsigned char u_char;

extern struct SemaParam {
	int currentCount;
	int maxCount;
	int initCount;
	int numWaitThreads;
	u_int attr;
	u_int option;
};

extern struct ThreadParam {
	int status;
	void *entry;
	void *stack;
	int stackSize;
	void *gpReg;
	int initPriority;
	int currentPriority;
	u_int attr;
	u_int option;
	int waitType;
	int waitId;
	int wakeupCount;
};

extern struct topArg {
	int requestOut;
	int requestIn;
	struct {
		u_char mode;		 
		u_char data;
	} request[512];
};

extern int CreateSema(struct SemaParam *);
extern int DeleteSema(int);
extern int WaitSema(int);
extern int iSignalSema(int);
extern int CreateThread(struct ThreadParam *);
extern int StartThread(int, void *);
extern int GetThreadId(void);
extern int ChangeThreadPriority(int, int);
extern int WakeupThread(int);
extern int RotateThreadReadyQueue(int);
extern int SuspendThread(int);
extern int _iWakeupThread(int);
extern int _iSuspendThread(int);
extern int kprintf(const char *, ...);

extern char _gp[];
extern int topId;
extern int topSema;
extern struct topArg topArg;

__inline__ int _iGetThreadId(void);

void topThread(struct topArg *arg);

int InitThread(void);

int iWakeupThread(int tid);

// src: SOCOM2 src/lib/sdk/thread.c iRotateThreadReadyQueue
int iRotateThreadReadyQueue(int prio) {
	int i;

	if ((u_int)prio >= 128 || topId == 0)
		return -1;
	i = topArg.requestIn & 0x1FF;
	topArg.requestIn = i + 1;
	topArg.request[i].mode = 1;
	topArg.request[i].data = prio;
	iSignalSema(topSema);
	return prio;
}

int iSuspendThread(int tid);
