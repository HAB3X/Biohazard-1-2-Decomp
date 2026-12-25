/* Declarations for Sony's controller-port layer (libdbc): the request numbers its driver answers and the records the
   game sends it. libdbc sits under the controller library (libpad2), the rumble library (libvib) and the memory card
   library (libmc2). Its driver, dbcman.irx, runs on the second processor (the IOP, which works the controller ports);
   each request goes there and the answer comes back in the same memory.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SDK_LIBDBC_RPC_H
#define SDK_LIBDBC_RPC_H

/* The driver's three services: the main one, and one each for the two kinds of send that do not wait. */
#define DBC_SERVER       0x80001300
#define DBC_SERVER_SEND2 0x8000131B
#define DBC_SERVER_SEND3 0x8000131C

/* The request numbers of the main service, one per libdbc function (the function's name follows each). */
#define DBC_RPC_CREATE_SOCKET   0x80001301 /* sceDbcCreateSocket */
#define DBC_RPC_DELETE_SOCKET   0x80001302 /* sceDbcDeleteSocket */
#define DBC_RPC_GET_DEP_NUMBER  0x80001303 /* sceDbcGetDepNumber */
#define DBC_RPC_SET_WORK_ADDR   0x80001304 /* sceDbcSetWorkAddr */
#define DBC_RPC_INIT_SOCKET     0x80001315 /* sceDbcInitSocket */
#define DBC_RPC_RESET_SOCKET    0x80001316 /* sceDbcResetSocket */
#define DBC_RPC_GET_DEV_STATUS  0x80001317 /* sceDbcGetDeviceStatus */
#define DBC_RPC_SR_DATA         0x80001318 /* sceDbcSRData */
#define DBC_RPC_SEND_DATA       0x80001319 /* sceDbcSendData */
#define DBC_RPC_RECEIVE_DATA    0x8000131A /* sceDbcReceiveData */
#define DBC_RPC_SEND_DATA2      DBC_SERVER_SEND2 /* sceDbcSendData2, on its own service */
#define DBC_RPC_SEND_DATA3      DBC_SERVER_SEND3 /* sceDbcSendData3, on its own service */
#define DBC_RPC_SEARCH_PORT     0x8000131D /* sceDbcSearchPortSpecific */
#define DBC_RPC_GET_MOD_VERSION 0x80001363 /* sceDbcGetModVersion */

/* The size of a request and its answer on the main service, in bytes. */
#define DBC_RPC_SIZE 0x280

/* The driver keeps one word per connection in the shared "what is plugged in" state: 1 when something is plugged in. */
#define DBC_LINK_CONNECTED 1

/* The device kinds a connection can be opened for (DbcSocketParam.type). */
#define DBC_TYPE_PAD     1 /* a controller (libpad2) */
#define DBC_TYPE_MEMCARD 2 /* a memory card (libmc2) */

/* A connection's 16-letter name, kept as one block so it can be copied whole. */
typedef struct DbcName {
    unsigned char c[16];
} DbcName;

/* What sceDbcCreateSocket is given: which device to open a connection to. The game's own scePad2SocketParam
   (include/sdk/pad2_socket_param.h: flag, port, slot, number, name) is this record without `type`. */
typedef struct DbcSocketParam {
    int flag;     /* +0x00 the caller's options; libdbc's callers always set bit 0 */
    int type;     /* +0x04 DBC_TYPE_PAD or DBC_TYPE_MEMCARD */
    int port;     /* +0x08 which controller port, 0 or 1 */
    int slot;     /* +0x0C which slot of that port */
    int number;   /* +0x10 not known yet; the game's controller code sets 0 */
    DbcName name; /* +0x14 */
} DbcSocketParam;

/* The request sceDbcCreateSocket sends, and the answer that comes back in the same memory. */
typedef struct DbcCreateSocketRequest {
    DbcSocketParam param; /* +0x00 which device */
    int socket;           /* +0x24 the answer: the new connection's number */
    void *buf0;           /* +0x28 the first half of the memory for the device's readings */
    void *buf1;           /* +0x2C the second half */
} DbcCreateSocketRequest;

/* The most bytes one request carries, and the most for the two kinds of send that do not wait. */
#define DBC_DATA_MAX  0x200
#define DBC_SEND2_MAX 0x1080
#define DBC_SEND3_MAX 0x2080

/* The request sceDbcSendData and sceDbcReceiveData send: bytes to a device, or room for bytes from it. */
typedef struct DbcDataRequest {
    int socket;                       /* +0x000 the connection */
    int cmd;                          /* +0x004 the command for the device */
    int len;                          /* +0x008 how many bytes; the answer has how many went or came */
    unsigned char data[DBC_DATA_MAX]; /* +0x00C the bytes */
    int result;                       /* +0x20C the driver's answer; negative is an error */
} DbcDataRequest;

/* The request sceDbcSRData sends: bytes to a device and room for its reply, in one go. */
typedef struct DbcSRDataRequest {
    int socket;                           /* +0x000 the connection */
    int cmd;                              /* +0x004 the command for the device */
    int sendLen;                          /* +0x008 how many bytes to send; the answer has how many went */
    int recvLen;                          /* +0x00C how many to expect; the answer has how many came */
    unsigned char sendData[DBC_DATA_MAX]; /* +0x010 */
    unsigned char recvData[DBC_DATA_MAX]; /* +0x210 */
    int result;                           /* +0x410 the driver's answer; negative is an error */
} DbcSRDataRequest;

/* The requests sceDbcSendData2 and sceDbcSendData3 send: a larger block, sent without waiting. */
typedef struct DbcSendData2Request {
    int socket;                 /* +0x00 */
    int cmd;                    /* +0x04 */
    int len;                    /* +0x08 */
    unsigned char data[0x1084]; /* +0x0C */
} DbcSendData2Request;

typedef struct DbcSendData3Request {
    int socket;                 /* +0x00 */
    int cmd;                    /* +0x04 */
    int len;                    /* +0x08 */
    unsigned char data[0x2084]; /* +0x0C */
} DbcSendData3Request;

/* The shared "what is plugged in" state: one word per connection, DBC_LINK_CONNECTED when something is plugged in.
   The driver writes it into memory the game gives it (sceDbcSetWorkAddr); libdbc reads a copy. */
typedef struct DbcLinkState {
    int linked[16];
} DbcLinkState;
/* The two libdbc calls the controller and memory card libraries make with these records (libdbc.c). */
int sceDbcCreateSocket(const DbcSocketParam *param, void *buf0, void *buf1);
int sceDbcSearchPortSpecific(const DbcSocketParam *p);

#endif
