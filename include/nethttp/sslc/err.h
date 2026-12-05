/* NETHTTP.BIN: the error report every part of SSL-C makes: library, function and reason numbers as SSLeay's ERR_put_error
   takes them. */
#ifndef NETHTTP_SSLC_ERR_H
#define NETHTTP_SSLC_ERR_H

extern void ERR_put_error(int lib, int func, int reason, char *file, int line);

#endif
