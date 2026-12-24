// cc: mwcps2-3.0b52-030722 -O4,p
/* BOTH GAMES | online > connection > cpinet_dns_ticket.c */
/* CpInet: getting and releasing a DNS lookup ticket.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet02.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/ave.h"
#include "online_connection_decls.h"



/* CpInetDnsGetTicket: network layer, DNS get ticket.
   Starts looking up a server's internet address from its name (a "DNS" lookup) and gives back a
   ticket number to ask for the answer with. In: name, the server's name. Out: the ticket; -1 for any failure (the
   two failure answers of the network program are both turned into -1).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00235AD0
s16 CpInetDnsGetTicket(char *name) {
    s16 r = Ave_DnsGetTicket(name);

    switch (r) {
    case AVE_ERR_RPC:
    case -1:
        r = -1;
        break;
    }
    return r;
}

/* CpInetDnsReleaseTicket: network layer, DNS release ticket.
   Gives a lookup ticket back when the answer has been read or is no longer wanted. In: id,
   the ticket. Out: the network program's answer; -1 for any failure.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00235B20
s16 CpInetDnsReleaseTicket(s16 id) {
    s16 r = Ave_DnsReleaseTicket(id);

    switch (r) {
    case AVE_ERR_RPC:
    case -1:
        r = -1;
        break;
    }
    return r;
}
