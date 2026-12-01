// cc: ee-gcc2.9-991111 -O2 -G0
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/deci2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef unsigned int u_int;
typedef unsigned short u_short;

extern int Deci2Call(int request, u_int *param);
extern char userarea[];

int sceDeci2Open(u_short protocol, void *opt, void (*handler)(int event, int param, void *opt));

int sceDeci2Close(int s);

int sceDeci2ReqSend(int s, char dest);

int sceDeci2Poll(int s);

int sceDeci2ExRecv(int s, void *buf, u_short len);

int sceDeci2ExSend(int s, void *buf, u_short len);

// src: SOCOM2 src/lib/sdk/deci2.c sceDeci2ExReqSend
int sceDeci2ExReqSend(int s, char dest) {
	u_int arg[2];

	arg[0] = s;
	arg[1] = dest;
	return Deci2Call(-7, arg);
}

int sceDeci2ExLock(int s);

int sceDeci2ExUnLock(int s);

int kputs(char *s);
