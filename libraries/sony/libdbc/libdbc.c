// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libdbc > libdbc.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them; for File 2, two
   #define lines give two messages File 2's names for them. Everything else of the file is a declaration here.
   libdbc is the layer under the controller, rumble and memory card libraries. The controller ports are worked by a
   driver (dbcman.irx), a program on the PlayStation 2's second processor (the IOP). Each function here sends the
   driver a request (a message with a number saying what is wanted) and waits for the answer, which comes back in the
   same memory. A "connection" (Sony's word: socket) is one open line to one device in one port.
   The request numbers and records are in include/sdk/libdbc/libdbc_rpc.h. The words these comments use are explained
   in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#ifdef VERSION_F2
#define D_00223600 D_0022A148
#define D_00223620 D_0022A168
#endif
#include "sdk/libdbc/ee_kernel_types.h"
#include "sdk/libdbc/sif_rpc_types.h"
#include "sdk/libdbc/libdbc_rpc.h"

/* 1 once sceDbcInit has started the layer, 0 before (and after sceDbcEnd). */
int dbc_started = 0;

extern SifRpcClientData cd_base;

extern SifRpcClientData cd_send_data2;

extern SifRpcClientData cd_send_data3;

extern int sif_buffer[];

extern DbcSendData2Request sif_buffer2;

extern DbcSendData3Request sif_buffer3;

extern DbcLinkState sif_dma_buf;

extern DbcLinkState link_state_table;

extern int sema_id;

extern int DIntr(void);

extern int EIntr(void);

extern void SyncDCache(void *, void *);

extern int sceSifCallRpc(void *cd, unsigned int fno, int mode, void *send, int ssize, void *recv, int rsize, void *endf, void *endp);

extern int sceSifCheckStatRpc(void *);

int sceDbcGetModVersion(void);

int sceDbcSetWorkAddr(int addr);

void DPRINT(const char *fmt, ...);

/* Asks the driver (the controller program on the second processor, dbcman.irx) for its version; sceDbcInit checks it
   once at start-up. Out: the version as main number times 256
   plus the minor number. A failed request is not checked.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcGetModVersion
int sceDbcGetModVersion(void)  {
    sceSifCallRpc(&cd_base, DBC_RPC_GET_MOD_VERSION, 0, sif_buffer, DBC_RPC_SIZE, sif_buffer, DBC_RPC_SIZE, 0, 0);
    return sif_buffer[0];
}

/* Shuts libdbc down: the layer of code under the controller, rumble and memory card libraries. The game's controller
   code calls it when it closes the controllers (PADDeviceDestroy). Out: 1 when shut down, 0 when it was not started.
   Name: Sony's, from Syphon Filter's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcEnd
int sceDbcEnd(void)  {
    if (dbc_started == 0) return 0;
    dbc_started = 0;
    /* Throw away the lock that keeps sends one at a time (sceDbcInit made it). */
    if (sema_id >= 0) DeleteSema(sema_id);
    return 1;
}

const char D_00223580[] = "sceDbcSetWorkAddr: rpc error\n";

/* Tells the driver where the shared "what is plugged in" state is; the driver keeps it up to date there. sceDbcInit
   calls it once. In: `addr`, the memory. Out: the driver's answer, or 0 when the request failed.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcSetWorkAddr
int sceDbcSetWorkAddr(int addr)  {
    /* The request is a row of numbers; its second number is where the memory is. */
    sif_buffer[1] = addr;
    if (sceSifCallRpc(&cd_base, DBC_RPC_SET_WORK_ADDR, 0, sif_buffer, DBC_RPC_SIZE, sif_buffer, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_00223580 /* "sceDbcSetWorkAddr: rpc error\n" */);
        return 0;
    }
    return sif_buffer[0];
}

const char D_002235A0[] = "sceDbcCreateSocket: rpc error\n";

/* Opens a connection to the device in one port: a controller (libpad2) or a memory card (libmc2). Those libraries call
   it when the game starts using a controller or a card.
   In: `param`, which port, slot and kind of device, and a name; `buf0`, `buf1`, the two halves of memory where the
   driver puts the device's readings. Out: the connection's number, or 0 when the layer is not started or the request
   failed.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcCreateSocket
int sceDbcCreateSocket(const DbcSocketParam *param, void *buf0, void *buf1)  {
    int i;
    DbcCreateSocketRequest *p;
    /* Step 1. The layer must be started. */
    if (dbc_started == 0) return 0;
    /* Step 2. Copy the choices, the two memory halves and the 16-letter name into the request. */
    p = (DbcCreateSocketRequest *)sif_buffer;
    p->param.flag = param->flag;
    p->buf0 = buf0;
    p->param.type = param->type;
    p->buf1 = buf1;
    p->param.port = param->port;
    p->param.slot = param->slot;
    p->param.number = param->number;
    for (i = 0; i < 16; i++) p->param.name.c[i] = param->name.c[i];
    /* Step 3. Send it and wait for the connection's number. */
    if (sceSifCallRpc(&cd_base, DBC_RPC_CREATE_SOCKET, 0, sif_buffer, DBC_RPC_SIZE, sif_buffer, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_002235A0 /* "sceDbcCreateSocket: rpc error\n" */);
        return 0;
    }
    return p->socket;
}

const char D_002235C0[] = "sceDbcDeleteSocket: rpc error\n";

/* Closes a connection. The controller and memory card libraries call it when the game stops using a controller or a
   card. In: `socket`, the connection's number. Out: the driver's answer, or 0 when the layer is not started or the
   request failed.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcDeleteSocket
int sceDbcDeleteSocket(int socket)  {
    if (dbc_started == 0) return 0;
    /* The request is a row of numbers: the first is the connection; the answer comes back in the second. */
    sif_buffer[0] = socket;
    if (sceSifCallRpc(&cd_base, DBC_RPC_DELETE_SOCKET, 0, sif_buffer, DBC_RPC_SIZE, sif_buffer, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_002235C0 /* "sceDbcDeleteSocket: rpc error\n" */);
        return 0;
    }
    return sif_buffer[1];
}

const char D_002235E0[] = "sceDbcGetDepNumber: rpc error\n";

/* Asks which kind of device is on a connection (the driver's own number for it). The controller library calls it when
   it sets up a controller (scePad2LinkDriver). In: `sock`, the connection. Out: the number; -12 (the library's own
   number for "nothing plugged in") when the port is empty; 0 when the request failed.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcGetDepNumber
int sceDbcGetDepNumber(int sock)  {
    /* Step 1. Take a fresh copy of the shared "what is plugged in" state. First the processor's private fast copy of
       those 128 bytes (its cache) is written out, so it sees the driver's newest writes. Then hardware signals are
       held back (interruptions off) while the copy is taken, so nothing changes it half way. */
    SyncDCache(&sif_dma_buf, (char *)&sif_dma_buf + 0x80);
    DIntr();
    link_state_table = sif_dma_buf;
    EIntr();
    /* Step 2. Nothing plugged in: say so without asking the driver. */
    if (link_state_table.linked[sock] != DBC_LINK_CONNECTED) return -12;
    /* Step 3. Ask the driver and wait. */
    sif_buffer[0] = sock;
    if (sceSifCallRpc(&cd_base, DBC_RPC_GET_DEP_NUMBER, 0, sif_buffer, DBC_RPC_SIZE, sif_buffer, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_002235E0 /* "sceDbcGetDepNumber: rpc error\n" */);
        return 0;
    }
    return sif_buffer[1];
}

/* Says whether something is plugged in on a connection, from the shared state alone (no request). The memory card
   library calls it before each card job. In: `sock`, the connection. Out: 1 when plugged in, 3 when not (the
   library's own two numbers for these).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcGetConnection
int sceDbcGetConnection(int sock)  {
    /* Take a fresh copy of the shared state, as sceDbcGetDepNumber does. */
    SyncDCache(&sif_dma_buf, (char *)&sif_dma_buf + 0x80);
    DIntr();
    link_state_table = sif_dma_buf;
    EIntr();
    return link_state_table.linked[sock] == DBC_LINK_CONNECTED ? 1 : 3;
}

const char D_00223600[] = "sceDbcInitSocket: rpc error\n";

/* Asks the driver to start a connection's device afresh. No code in the game calls it; it comes with the library. In:
   `socket`, the connection. Out: the driver's answer, or 0 when the request failed.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in libdbc_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcInitSocket
int sceDbcInitSocket(int socket)  {
    /* The request is a row of numbers: the first is the connection; the answer comes back in the second. */
    sif_buffer[0] = socket;
    if (sceSifCallRpc(&cd_base, DBC_RPC_INIT_SOCKET, 0, sif_buffer, DBC_RPC_SIZE, sif_buffer, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_00223600 /* "sceDbcInitSocket: rpc error\n" */);
        return 0;
    }
    return sif_buffer[1];
}

const char D_00223620[] = "sceDbcResetSocket: rpc error\n";

/* Asks the driver to reset a connection, as after a device is pulled out and put back. No code in the game calls it;
   it comes with the library. In: `socket`, the connection. Out: the driver's answer, or 0 when the request failed.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in libdbc_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcResetSocket
int sceDbcResetSocket(int socket)  {
    /* The request is a row of numbers: the first is the connection; the answer comes back in the second. */
    sif_buffer[0] = socket;
    if (sceSifCallRpc(&cd_base, DBC_RPC_RESET_SOCKET, 0, sif_buffer, DBC_RPC_SIZE, sif_buffer, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_00223620 /* "sceDbcResetSocket: rpc error\n" */);
        return 0;
    }
    return sif_buffer[1];
}

const char D_00223640[] = "sceDbcGetDeviceStatus: rpc error\n";

/* Asks the driver for the state of the device on a connection (the driver's own number for it). No code in the game
   calls it; it comes with the library. In: `socket`, the connection. Out: the state, or 0 when the request failed.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in libdbc_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcGetDeviceStatus
int sceDbcGetDeviceStatus(int socket)  {
    /* The request is a row of numbers: the first is the connection; the answer comes back in the second. */
    sif_buffer[0] = socket;
    if (sceSifCallRpc(&cd_base, DBC_RPC_GET_DEV_STATUS, 0, sif_buffer, DBC_RPC_SIZE, sif_buffer, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_00223640 /* "sceDbcGetDeviceStatus: rpc error\n" */);
        return 0;
    }
    return sif_buffer[1];
}

/* Asks the driver for the connection already open on a given port and slot. The memory card library uses it
   (sceMc2SearchSocket) to share a port the controller library opened. In: `p`, only its port and slot are read. Out:
   the connection's number, or -1
   when the request failed (the failure message is sceDbcGetDeviceStatus's, shared).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcSearchPortSpecific
int sceDbcSearchPortSpecific(const DbcSocketParam *p)  {
    /* The request is a row of numbers. The third is 2, the same number as the memory card kind (DBC_TYPE_MEMCARD);
       what the driver does with it is not known yet, as its code is not decompiled. The fifth and sixth are the port
       and slot. */
    sif_buffer[2] = 2;
    sif_buffer[4] = p->port;
    sif_buffer[5] = p->slot;
    if (sceSifCallRpc(&cd_base, DBC_RPC_SEARCH_PORT, 0, sif_buffer, DBC_RPC_SIZE, sif_buffer, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_00223640 /* "sceDbcGetDeviceStatus: rpc error\n" */);
        return -1;
    }
    return sif_buffer[1];
}

const char D_00223668[] = "sceDbcSRData: rpc error\n";

/* Sends bytes to a device and gets its reply in one go, such as a command to a controller and its answer. No code in
   the game calls it; it comes with the library.
   In: `socket`, `cmd`, the connection and the command; `slen`, `sdata`, how many bytes to send and the bytes; `rlen`,
   `rdata`, how many to expect and where to put them. Out: the driver's result (negative is an error, and then nothing
   is copied back), or 0 when the request failed.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcSRData
int sceDbcSRData(int socket, int cmd, int *slen, unsigned char *sdata, int *rlen, unsigned char *rdata)  {
    DbcSRDataRequest *p = (DbcSRDataRequest *)sif_buffer;
    int i;
    /* Step 1. Build the request and copy in the bytes to send. */
    p->socket = socket;
    p->cmd = cmd;
    p->sendLen = *slen;
    p->recvLen = *rlen;
    for (i = 0; i < *slen; i++) p->sendData[i] = sdata[i];
    /* Step 2. Send it and wait. */
    if (sceSifCallRpc(&cd_base, DBC_RPC_SR_DATA, 0, sif_buffer, DBC_RPC_SIZE, sif_buffer, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_00223668 /* "sceDbcSRData: rpc error\n" */);
        return 0;
    }
    /* Step 3. On success copy back the true lengths and the reply. */
    if (p->result >= 0) {
        *slen = p->sendLen;
        *rlen = p->recvLen;
        for (i = 0; i < p->recvLen; i++) rdata[i] = p->recvData[i];
    }
    return p->result;
}

const char D_00223688[] = "sceDbcSendData: rpc error\n";

/* Sends bytes to a device and waits until the driver has them. No code in the game calls it; it comes with the
   library. In: `socket`, `cmd`, the connection and the command;
   `len`, how many bytes (changed to how many went); `in`, the bytes. Out: the driver's result, or 0 when the request
   failed.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcSendData
int sceDbcSendData(int socket, int cmd, int *len, unsigned char *in)  {
    DbcDataRequest *p;
    int i;
    /* Step 1. Take the layer's lock (a marker only one job can hold at a time), so sends go one at a time. */
    WaitSema(sema_id);
    /* Step 2. Build the request and copy in the bytes. */
    p = (DbcDataRequest *)sif_buffer;
    p->socket = socket;
    p->cmd = cmd;
    p->len = *len;
    for (i = 0; i < *len; i++) p->data[i] = in[i];
    /* Step 3. Send it and wait. On failure let go of the lock. */
    if (sceSifCallRpc(&cd_base, DBC_RPC_SEND_DATA, 0, sif_buffer, DBC_RPC_SIZE, sif_buffer, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_00223688 /* "sceDbcSendData: rpc error\n" */);
        SignalSema(sema_id);
        return 0;
    }
    /* Step 4. Report how many went and let go of the lock. */
    if (p->result >= 0) *len = p->len;
    SignalSema(sema_id);
    return p->result;
}

const char D_002236A8[] = "libdbc: SendData2 data length too long [%d]\n";

const char D_002236D8[] = "dbcman : SendData2 BUSY\n";

const char D_002236F8[] = "sceDbcSendData2: rpc error\n";

/* Sends a larger block of bytes (up to 4,224) to a device without waiting for it to finish. The rumble library
   (libvib, sceVibSetActParam) sends its motor settings this way when the controller shakes. In: as sceDbcSendData. Out:
   1 when the send was started; 0 when
   the block is too long, an earlier send of this kind is still going, or the request failed.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcSendData2
int sceDbcSendData2(int socket, int cmd, int *len, unsigned char *in)  {
    DbcSendData2Request *p;
    int i;
    /* Step 1. Refuse a block that is too long. */
    if (*len > DBC_SEND2_MAX) {
        DPRINT(D_002236A8 /* "libdbc: SendData2 data length too long [%d]\n" */, *len);
        return 0;
    }
    /* Step 2. Take the lock and build the request in this kind's own memory. */
    WaitSema(sema_id);
    p = &sif_buffer2;
    p->socket = socket;
    p->cmd = cmd;
    p->len = *len;
    for (i = 0; i < *len; i++) p->data[i] = in[i];
    /* Step 3. An earlier send of this kind still going: give up. */
    if (sceSifCheckStatRpc(&cd_send_data2) == 1) {
        DPRINT(D_002236D8 /* "dbcman : SendData2 BUSY\n" */);
        SignalSema(sema_id);
        return 0;
    }
    /* Step 4. Send the whole request (mode 1: without waiting), and let go of the lock. */
    if (sceSifCallRpc(&cd_send_data2, DBC_RPC_SEND_DATA2, 1, &sif_buffer2, sizeof(sif_buffer2), &sif_buffer2, sizeof(sif_buffer2), 0, 0) < 0) {
        DPRINT(D_002236F8 /* "sceDbcSendData2: rpc error\n" */);
        SignalSema(sema_id);
        return 0;
    }
    SignalSema(sema_id);
    return 1;
}

const char D_00223718[] = "libdbc: SendData3 data length too long\n";

const char D_00223740[] = "dbcman : SendData3 BUSY\n";

/* Sends a block of up to 8,320 bytes to a device without waiting, and calls a function when it is done. The memory
   card library sends card data this way when the game saves. In: as sceDbcSendData, and `endf`, the function. Out: 1
   when started; 0 when the block is too long, an earlier send of this kind is still going, or the request failed.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcSendData3
int sceDbcSendData3(int socket, int cmd, int *len, unsigned char *in, void *endf)  {
    DbcSendData3Request *p;
    int i;
    /* Step 1. Refuse a block that is too long. */
    if (*len > DBC_SEND3_MAX) {
        DPRINT(D_00223718 /* "libdbc: SendData3 data length too long\n" */);
        return 0;
    }
    /* Step 2. Take the lock and build the request in this kind's own memory. */
    WaitSema(sema_id);
    p = &sif_buffer3;
    p->socket = socket;
    p->cmd = cmd;
    p->len = *len;
    for (i = 0; i < *len; i++) p->data[i] = in[i];
    /* Step 3. An earlier send of this kind still going: give up. */
    if (sceSifCheckStatRpc(&cd_send_data3) == 1) {
        DPRINT(D_00223740 /* "dbcman : SendData3 BUSY\n" */);
        SignalSema(sema_id);
        return 0;
    }
    /* Step 4. Send the whole request without waiting; `endf` runs when it is done. Let go of the lock. */
    if (sceSifCallRpc(&cd_send_data3, DBC_RPC_SEND_DATA3, 1, &sif_buffer3, sizeof(sif_buffer3), &sif_buffer3, sizeof(sif_buffer3), endf, 0) < 0) {
        SignalSema(sema_id);
        return 0;
    }
    SignalSema(sema_id);
    return 1;
}

const char D_00223760[] = "sceDbcReceiveData: rpc error\n";

/* Reads bytes from a device, such as each new controller reading (scePad2GetState) or the rumble motors a controller
   has (sceVibGetProfile). In: `socket`, `cmd`, the
   connection and the command; `len`, how many bytes to ask for (changed to how many came); `out`, where to put them.
   Out: the driver's result (negative is an error), or 0 when the request failed.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcReceiveData
int sceDbcReceiveData(int socket, int cmd, int *len, unsigned char *out)  {
    DbcDataRequest *p = (DbcDataRequest *)sif_buffer;
    int i;
    /* Step 1. Build the request, send it and wait. */
    p->socket = socket;
    p->cmd = cmd;
    p->len = *len;
    if (sceSifCallRpc(&cd_base, DBC_RPC_RECEIVE_DATA, 0, sif_buffer, DBC_RPC_SIZE, sif_buffer, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_00223760 /* "sceDbcReceiveData: rpc error\n" */);
        return 0;
    }
    /* Step 2. On success copy the bytes out. */
    if (p->result >= 0) {
        *len = p->len;
        for (i = 0; i < p->len; i++) out[i] = p->data[i];
    }
    return p->result;
}

/* Would print a message for the game's makers when a request fails. In the finished library it is empty, so it does
   nothing.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc.c DPRINT
void DPRINT(const char *fmt, ...)  {
}
