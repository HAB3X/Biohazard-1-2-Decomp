// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > deci2.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/deci2.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"
#define DECI2_OPEN 1
#define DECI2_CLOSE 2
#define DECI2_REQ_SEND 3
#define DECI2_POLL 4
#define DECI2_GRP_OPEN 32
#define DECI2_GRP_CLOSE 33
#define DECI2_EX_RECV -5
#define DECI2_EX_SEND -6
/* Adding 0x20000000 to an address reads the same memory without the processor's cache (its fast copy of recent
   memory), so the debugging cable's writes are seen at once. */
#define UNCACHED 0x20000000

int Deci2Call(int call, int *args);

extern char userarea[64];

/* Opens a channel on the developer's debugging cable (DECI2). Only development consoles have one; on a player's
   console nothing answers. The text-output library opens its channel with it at start-up (sceTtyInit).
   In: `protocol`, the channel's kind; `opt`, a value handed back on events; `handler`, the function to call on events.
   Out: the channel's number, or below 0.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/deci2.c sceDeci2Open
int sceDeci2Open(unsigned short protocol, void *opt, void (*handler)(int event, int param, void *opt))  {
    int args[4];
    /* Pack the values, with the library's work area, and make the request to the console's built-in program. */
    args[0] = protocol;
    args[1] = (int)opt;
    args[2] = (int)handler;
    args[3] = (int)userarea | UNCACHED;
    return Deci2Call(DECI2_OPEN, args);
}

/* Closes a channel on the developer's debugging cable. In: `socket`, the channel's number. Out: the request's result.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games; File 2 also has its own copy in deci2_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/deci2.c sceDeci2Close
int sceDeci2Close(int socket)  {
    int args[4];
    args[0] = socket;
    return Deci2Call(DECI2_CLOSE, args);
}

/* Asks the developer's debugging cable for leave to send on a channel. In: `socket`, the channel; `dest`, who the data
   is for. Out: the request's result.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/deci2.c sceDeci2ReqSend
int sceDeci2ReqSend(int socket, char dest)  {
    int args[4];
    args[0] = socket;
    args[1] = dest;
    return Deci2Call(DECI2_REQ_SEND, args);
}

/* Lets the developer's debugging cable do its pending work for a channel. In: `socket`, the channel.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/deci2.c sceDeci2Poll
void sceDeci2Poll(int socket)  {
    int args[4];
    args[0] = socket;
    Deci2Call(DECI2_POLL, args);
}

/* Opens a group of channels on the developer's debugging cable. In: `group`, the group; `opt`, a value handed back on
   events; `handler`, the function to call on events. Out: the group's number, or below 0.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/deci2.c sceDeci2GrpOpen
int sceDeci2GrpOpen(unsigned char group, void *opt, void (*handler)(int event, int param, void *opt))  {
    int args[8];
    args[0] = group;
    args[1] = (int)opt;
    args[2] = (int)handler;
    return Deci2Call(DECI2_GRP_OPEN, args);
}

/* Closes a group of channels on the developer's debugging cable. In: `socket`, the group's number. Out: the request's
   result.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games; File 2 also has its own copy in deci2_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/deci2.c sceDeci2GrpClose
int sceDeci2GrpClose(int socket)  {
    int args[4];
    args[0] = socket;
    return Deci2Call(DECI2_GRP_CLOSE, args);
}

/* Receives bytes from the developer's debugging cable. In: `socket`, the channel; `buf`, `size`, where to put them and
   how many at most. Out: how many came.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/deci2.c sceDeci2ExRecv
int sceDeci2ExRecv(int socket, void *buf, unsigned short size)  {
    int args[4];
    args[0] = socket;
    args[1] = (int)buf;
    args[2] = size;
    return Deci2Call(DECI2_EX_RECV, args);
}

/* Sends bytes over the developer's debugging cable. In: `socket`, the channel; `buf`, `size`, the bytes. Out: how many
   went.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/deci2.c sceDeci2ExSend
int sceDeci2ExSend(int socket, void *buf, unsigned short size)  {
    int args[4];
    args[0] = socket;
    args[1] = (int)buf;
    args[2] = size;
    return Deci2Call(DECI2_EX_SEND, args);
}
