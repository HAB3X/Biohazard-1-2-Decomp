/* Outbreak's own CpInet helpers (compiled -O3, unlike the MH1 files around them): TCP abort and delete
   after cpinet14's CpInetTcpClose, and the HTTP thread's wait. */
#include "common.h"

s16 Ave_TcpAbort(s16 sock);
s16 Ave_TcpDelete(s16 sock);
s32 common_error(s32 r);

s32 CpInetTcpAbort(s32 sock) {
    return common_error((s16)Ave_TcpAbort((s16)sock));
}

/* Deletes *sock (when open) and marks it closed. */
s32 CpInetTcpDelete(s32 *sock);
#ifdef NON_MATCHING   /* the original leaves the if branch's b delay slot empty (ld ra after it) */
s32 CpInetTcpDelete(s32 *sock) {
    s32 r = 0;
    s32 t;

    t = *sock;
    if (0 <= t) {
        r = (s16)Ave_TcpDelete((s16)t);
        *sock = -1;
        r = common_error(r);
    } else {
        *sock = -1;
    }
    return r;
}
#endif

void CpInetDelayThread(s32 ms);

/* The HTTP thread's pause between polls. */
void http_wait_thread(void) {
    CpInetDelayThread(0x40);
}

// src: MH1 (mh1-xbox cpinet21.c)
void CpInetHttpSignalThread(void) {
    CpInetDelayThread(64);
}
