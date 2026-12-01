// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/deci2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define sceDeci2Close func_00115478
#define sceDeci2ExReqSend func_001155C0
#define sceDeci2GrpClose func_00115528
#include "dw4/sony/libkernl.h"

#define DECI2_OPEN 1
#define DECI2_CLOSE 2
#define DECI2_REQ_SEND 3
#define DECI2_POLL 4
#define DECI2_KPUTS 16
#define DECI2_GRP_OPEN 32
#define DECI2_GRP_CLOSE 33
#define DECI2_EX_RECV -5
#define DECI2_EX_SEND -6
#define DECI2_EX_REQ_SEND -7
#define DECI2_EX_LOCK -8
#define DECI2_EX_UNLOCK -9

#define UNCACHED 0x20000000

int Deci2Call(int call, int *args);

extern char userarea[64];


int sceDeci2Open(unsigned short protocol, void *opt, void (*handler)(int event, int param, void *opt));


// src: DW4 src/sony/libkernl/deci2.c sceDeci2Close
int sceDeci2Close(int socket) {
    int args[4];
    args[0] = socket;
    return Deci2Call(DECI2_CLOSE, args);
}


int sceDeci2ReqSend(int socket, char dest);


void sceDeci2Poll(int socket);


int sceDeci2GrpOpen(unsigned char group, void *opt, void (*handler)(int event, int param, void *opt));


// src: DW4 src/sony/libkernl/deci2.c sceDeci2GrpClose
int sceDeci2GrpClose(int socket) {
    int args[4];
    args[0] = socket;
    return Deci2Call(DECI2_GRP_CLOSE, args);
}


int sceDeci2ExRecv(int socket, void *buf, unsigned short size);


int sceDeci2ExSend(int socket, void *buf, unsigned short size);


// src: DW4 src/sony/libkernl/deci2.c sceDeci2ExReqSend
int sceDeci2ExReqSend(int socket, char dest) {
    int args[4];
    args[0] = socket;
    args[1] = dest;
    return Deci2Call(DECI2_EX_REQ_SEND, args);
}

int sceDeci2ExLock(int socket);

int sceDeci2ExUnLock(int socket);

int kputs(char *s);
