// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/deci2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define sceDeci2ExLock func_001155F0
#define sceDeci2ExUnLock func_00115618
#include "ico/libkernl_internal.h"

extern char deci2Buffer[36];

int sceDeci2Open(unsigned short protocol, void *opt, void *handler);

void sceDeci2Close(int s);

int sceDeci2ReqSend(int s, signed char a1);

void sceDeci2Poll(int s);

int sceDeci2ExRecv(int s, void *buf, unsigned short len);

int sceDeci2ExSend(int s, void *buf, unsigned short len);

void sceDeci2ExReqSend(int s, signed char a1);


// src: ICO sce/libkernl/deci2.c sceDeci2ExLock
void sceDeci2ExLock(int s) {
    int args[4];
    args[0] = s;
    Deci2Call(-8, args);
}


// src: ICO sce/libkernl/deci2.c sceDeci2ExUnLock
void sceDeci2ExUnLock(int s) {
    int args[4];
    args[0] = s;
    Deci2Call(-9, args);
}

void kputs(char *s);
