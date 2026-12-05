// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/deci2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */

#include "dw4/sony/libkernl.h"
#define DECI2_CLOSE 2
#define DECI2_GRP_CLOSE 33
#define DECI2_EX_REQ_SEND -7

int Deci2Call(int call, int *args);

// src: DW4 src/sony/libkernl/deci2.c sceDeci2Close
int sceDeci2Close(int socket)  {
    int args[4];
    args[0] = socket;
    return Deci2Call(DECI2_CLOSE, args);
}

// src: DW4 src/sony/libkernl/deci2.c sceDeci2GrpClose
int sceDeci2GrpClose(int socket)  {
    int args[4];
    args[0] = socket;
    return Deci2Call(DECI2_GRP_CLOSE, args);
}

// src: DW4 src/sony/libkernl/deci2.c sceDeci2ExReqSend
int sceDeci2ExReqSend(int socket, char dest)  {
    int args[4];
    args[0] = socket;
    args[1] = dest;
    return Deci2Call(DECI2_EX_REQ_SEND, args);
}
