// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdbc > libdbc_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   libdbc.c's top comment says what the driver and its requests are.
   Games: File 2 only. Versions: Japanese. */

#include "sdk/libdbc/sif_rpc_types.h"
#include "sdk/libdbc/libdbc_rpc.h"

extern SifRpcClientData cd_base;

extern int sif_buffer[];

extern int sceSifCallRpc(void *cd, unsigned int fno, int mode, void *send, int ssize, void *recv, int rsize, void *endf, void *endp);

/* Would print a message for the game's makers; empty in the finished library (libdbc.c). */
void DPRINT(const char *fmt, ...);

extern char D_0022A148[];

/* Asks the driver to start a connection's device afresh. No code in the game calls it; it comes with the library. In:
   `socket`, the connection. Out: the driver's answer, or 0 on failure.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcInitSocket
int sceDbcInitSocket(int socket)  {
    /* The request is a row of numbers: the first is the connection; the answer comes back in the second. */
    sif_buffer[0] = socket;
    if (sceSifCallRpc(&cd_base, DBC_RPC_INIT_SOCKET, 0, sif_buffer, DBC_RPC_SIZE, sif_buffer, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_0022A148 /* "sceDbcInitSocket: rpc error\n" */);
        return 0;
    }
    return sif_buffer[1];
}

extern char D_0022A168[];

/* Asks the driver to reset a connection, as after a device is pulled out and put back. No code in the game calls it;
   it comes with the library. In: `socket`, the connection. Out: the driver's answer, or 0 on failure.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcResetSocket
int sceDbcResetSocket(int socket)  {
    /* The request is a row of numbers: the first is the connection; the answer comes back in the second. */
    sif_buffer[0] = socket;
    if (sceSifCallRpc(&cd_base, DBC_RPC_RESET_SOCKET, 0, sif_buffer, DBC_RPC_SIZE, sif_buffer, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_0022A168 /* "sceDbcResetSocket: rpc error\n" */);
        return 0;
    }
    return sif_buffer[1];
}

extern char D_0022A188[];

/* Asks the driver for the state of the device on a connection (the driver's own number for it). No code in the game
   calls it; it comes with the library. In: `socket`, the connection. Out: the state, or 0 on failure.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcGetDeviceStatus
int sceDbcGetDeviceStatus(int socket)  {
    /* The request is a row of numbers: the first is the connection; the answer comes back in the second. */
    sif_buffer[0] = socket;
    if (sceSifCallRpc(&cd_base, DBC_RPC_GET_DEV_STATUS, 0, sif_buffer, DBC_RPC_SIZE, sif_buffer, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_0022A188 /* "sceDbcGetDeviceStatus: rpc error\n" */);
        return 0;
    }
    return sif_buffer[1];
}
