// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > sio_retry.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (sio_retry.c).
   SIO_fd_non_fatal_error: the errno values after which a descriptor operation is worth retrying.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <errno.h>
#include "rcom/sio.h"

/* Says whether a file error is one that only asks to try again (would block, interrupted and the like). Its source tag
   names SIO_sock_non_fatal_error, which has the same code (sio_retry_1.c). Out: 1 when it is, else 0.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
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
