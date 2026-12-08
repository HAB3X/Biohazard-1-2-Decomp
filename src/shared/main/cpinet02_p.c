// cc: mwcps2-3.0b52-030722 -O4,p
/* CpInet: getting and releasing a DNS lookup ticket.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cpinet02.c. */
#include "mh1/types.h"

int Ave_DnsGetTicket();

int Ave_DnsReleaseTicket();

/* Asks the network library for a DNS ticket; any failure is returned as -1. */
// src: MH1 0x00235AD0
s16 CpInetDnsGetTicket(void) {
    s16 r = Ave_DnsGetTicket();

    switch (r) {
    case -33:
    case -1:
        r = -1;
        break;
    }
    return r;
}

/* Gives a DNS ticket back to the network library; any failure is returned as -1. */
// src: MH1 (mh1-xbox cpinet02.c)
s16 CpInetDnsReleaseTicket(void) {
    s16 r = Ave_DnsReleaseTicket();

    switch (r) {
    case -33:
    case -1:
        r = -1;
        break;
    }
    return r;
}
