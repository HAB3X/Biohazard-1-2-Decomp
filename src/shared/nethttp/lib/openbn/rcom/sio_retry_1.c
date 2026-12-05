// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0 (sio_retry.c). */
/*
 * SIO_sock_should_retry and SIO_sock_non_fatal_error: RCOM fork of the
 * socket BIO helpers (no ENOTCONN case).
 */

#include <errno.h>
#include "openbn/rcom/sio.h"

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
