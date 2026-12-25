// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > dnas > dnasnet.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* netdnas: the DNAS library's socket layer: a timer that aborts a stalled request, and send and receive loops over the
   EE network glue or over the SSL channel. */

#include "dnas2.h"

#ifdef VERSION_F2
/* File 2's lists name its copies of the library's SSL_read and SSL_write after File 2's addresses. */
#define func_006FDCB8 func_006ED3F0
#define func_006FDCF8 func_006ED430
#endif

typedef struct DnasSemaParam {
    s32 count;       /* 0x00 */
    s32 maxCount;    /* 0x04 */
    s32 initCount;   /* 0x08 */
    s32 waitThreads; /* 0x0C */
    u32 attr;        /* 0x10 */
    u32 option;      /* 0x14 */
} DnasSemaParam;     /* size 0x18 */

extern s32 D_00754808; /* semaphore the timer signals */
extern s32 D_007548F4; /* socket, -1 when none */
extern s32 D_00754904; /* timer alarm id, -1 when none */
extern s32 D_00754908; /* nonzero while the connection runs over SSL */
extern s32 D_00754910; /* the SSL channel */
extern s32 D_007548F0; /* set to 1 by dnasnet_SetServer */
extern char D_007EA3D0[];
extern u16 D_007EA5D0;

s32 iSignalSema(s32 id);
s32 CreateSema(DnasSemaParam *param);
s32 SetTimerAlarm(u64 time, void *handler, void *arg);
s32 ReleaseTimerAlarm(s32 id);
char *strcpy(char *dst, const char *src);
s32 *__sceNetGlueErrnoLoc(void);
long sceNetGlueSend(s32 fd, void *buf, s32 len, s32 flags);
long sceNetGlueRecv(s32 fd, void *buf, s32 len, s32 flags);
s32 func_006CB868(s32 err);
s32 func_006FDCB8(s32 fd, void *buf, s32 len);
s32 func_006FDCF8(s32 fd, void *buf, s32 len, s32 flags);

/* Runs when the disc check's network time limit runs out. Wakes the job that handles the stall, and notes that the
   alarm is used up. Out: 0, so the alarm does not ring again.
   Name: worked out from what it does. The console's timer runs it (dnasnet_StartTimeout sets it).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 dnasnet_TimeoutAlarm(void) {
    iSignalSema(D_00754808);
    D_00754904 = -1;
    return 0;
}

/* Starts the time limit on a disc check network call, if a limit is set, none is running and the request has not been
   cancelled. Out: the alarm's ticket, or -1 when none was started.
   Name: worked out from what it does. The send and receive calls run it first.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 dnasnet_StartTimeout(void) {
    DnasWork *w = &_sce_dnas2_symbol110;

    if (w->timeoutTicks != 0) {
        if (D_00754904 < 0 && w->abortedFromOutside == 0) {
            return D_00754904 = SetTimerAlarm(w->timeoutTicks, dnasnet_TimeoutAlarm, 0);
        }
    }
    return -1;
}

/* Cancels the time limit on a disc check network call, if one is running.
   Name: worked out from what it does. The send and receive calls run it last.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void dnasnet_StopTimeout(void) {
    s32 *timer = &D_00754904;
    s32 id = *timer;

    if (id >= 0) {
        ReleaseTimerAlarm(id);
        *timer = -1;
    }
}

/* Makes a lock with a given starting count and highest count. In: `initCount`, `maxCount`. Out: the lock's number, or
   a negative error.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 dnasnet_CreateSema(s32 initCount, s32 maxCount) {
    DnasSemaParam param;
    u8 *p = (u8 *)&param;
    u32 i;

    /* Clear the description first, so every unused setting is zero. */
    for (i = 0; i < 0x18; i++) {
        p[i] = 0;
    }
    param.initCount = initCount;
    param.maxCount = maxCount;
    return CreateSema(&param);
}

/* Receives an exact number of bytes from Sony's server over the secure (SSL) connection, reading again until all have
   come. In: `fd`, the connection; `buf`, where to put them; `len`, how many. Out: how many came (fewer when the server
   closed the connection), or a negative disc check error.
   Name: worked out from what it does. dnasnet_Recv calls it on a secure connection.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 dnasnet_RecvAllSsl(s32 fd, u8 *buf, s32 len) {
    s32 rem = len;
    s32 n;

    /* Keep reading until the count is reached or the connection ends. On a failure, network error 113 (0x71) is
       turned into the disc check's own number by a routine still named by its address (func_006CB868); any other
       failure of the secure layer gives -610 (-0x262). */
    while (rem > 0) {
        n = func_006FDCB8(fd, buf, rem);
        if (n < 0) {
            if (*__sceNetGlueErrnoLoc() == 0x71) {
                return func_006CB868(*__sceNetGlueErrnoLoc());
            }
            return -0x262;
        }
        if (n == 0) {
            break;
        }
        rem -= n;
        buf += n;
    }
    return len - rem;
}

/* Receives an exact number of bytes over a plain (not secure) network connection, reading again until all have come.
   In: `fd`, the connection; `buf`; `len`. Out: how many came, or a negative disc check error.
   Name: worked out from what it does. dnasnet_Recv calls it on a plain connection.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 dnasnet_RecvAll(s32 fd, u8 *buf, s32 len) {
    s32 rem = len;
    s32 n;

    /* Keep reading until the count is reached or the connection ends. */
    while (rem > 0) {
        n = sceNetGlueRecv(fd, buf, rem, 0);
        if (n < 0) {
            return func_006CB868(*__sceNetGlueErrnoLoc());
        }
        if (n == 0) {
            break;
        }
        rem -= n;
        buf += n;
    }
    return len - rem;
}

/* Sends bytes to Sony's server, over the secure connection when one is in use and the plain one otherwise, with a time
   limit running. In: `buf`, `len`, the bytes. Out: how many went, or a negative disc check error.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 dnasnet_Send(u8 *buf, s32 len) {
    /* Start the time limit. */
    s32 timer = dnasnet_StartTimeout();
    s32 result;

    /* Send, and turn any network failure into one of the disc check's own error numbers: as in
       dnasnet_RecvAllSsl, error 113 (0x71) goes through func_006CB868 and any other secure-layer failure gives -610
       (-0x262); a plain connection's failures all go through func_006CB868. */
    if (D_00754908 != 0) {
        result = func_006FDCF8(D_00754910, buf, len, 0);
        if (result < 0) {
            if (*__sceNetGlueErrnoLoc() == 0x71) {
                result = func_006CB868(*__sceNetGlueErrnoLoc());
            } else {
                result = -0x262;
            }
        }
    } else {
        result = sceNetGlueSend(D_007548F4, buf, len, 0);
        if (result < 0) {
            result = func_006CB868(*__sceNetGlueErrnoLoc());
        }
    }
    /* Cancel the time limit. */
    if (timer >= 0) {
        dnasnet_StopTimeout();
    }
    return result;
}

/* Receives an exact number of bytes from Sony's server, over the secure connection when one is in use and the plain
   one otherwise, with a time limit running. In: `buf`, `len`. Out: how many came, or a negative disc check error.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 dnasnet_Recv(u8 *buf, s32 len) {
    s32 timer = dnasnet_StartTimeout();
    s32 result;

    if (D_00754908 != 0) {
        result = dnasnet_RecvAllSsl(D_00754910, buf, len);
    } else {
        result = dnasnet_RecvAll(D_007548F4, buf, len);
    }
    if (timer >= 0) {
        dnasnet_StopTimeout();
    }
    return result;
}

/* Remembers the name and port of the server (or proxy) the disc check should connect to. In: `host`, `port`. Out: 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 dnasnet_SetServer(const char *host, u16 port) {
    D_007548F0 = 1;
    strcpy(D_007EA3D0, host);
    D_007EA5D0 = port;
    return 0;
}
