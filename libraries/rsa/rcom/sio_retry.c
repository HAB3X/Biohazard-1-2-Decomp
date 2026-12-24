// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > sio_retry.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (sio_retry.c).
   SIO_fd_non_fatal_error: the errno values after which a descriptor operation is worth retrying.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <errno.h>
#include "rcom/sio.h"

/* Says whether a file error is one that only asks to try again (would block, interrupted and the like). Out: 1 when
   it is.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/rcom/sio_retry.c SIO_sock_non_fatal_error
int SIO_fd_non_fatal_error(int err) {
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
