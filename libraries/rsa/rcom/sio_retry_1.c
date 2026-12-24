// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > sio_retry_1.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (sio_retry.c).
   SIO_sock_non_fatal_error: the errno values after which a socket operation is worth retrying.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

#include <errno.h>
#include "rcom/sio.h"

// src: OPENBN src/rcom/sio_retry.c SIO_sock_non_fatal_error
int SIO_sock_non_fatal_error(int err) {
    switch (err) {
    case EWOULDBLOCK:
    case EINTR:
    case EPROTO:
    case EINPROGRESS:
    case EALREADY:
        return 1;
    default:
        break;
    }
    return 0;
}
