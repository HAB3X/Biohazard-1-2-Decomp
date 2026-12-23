/* BOTH GAMES | include > lb_dr2_decls.h */
#ifndef LB_DR2_DECLS_H
#define LB_DR2_DECLS_H

#include "common.h"
#include "nethttp/cp_http.h"

int is_sjis(CpHttp *http, unsigned char *s, int n);
int CpInetInterfaceProblemEnable(int on);

#endif
