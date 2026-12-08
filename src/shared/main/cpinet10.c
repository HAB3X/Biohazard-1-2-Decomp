/* CpInet: TCP receive.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cpinet10.c. */
#include "mh1/types.h"

int Ave_TcpRecv();

int common_error(int);

/* Receives data from a TCP socket and converts any error code. */
// src: MH1 0x00235850
int CpInetTcpRecv(int sock, int buf, int len) {
    return common_error((s16)Ave_TcpRecv((s16)sock, buf, len));
}
