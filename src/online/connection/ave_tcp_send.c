// cc: mwcps2-3.0b52-030722 -O3,p -str readonly
/* BOTH GAMES | online > connection > ave_tcp_send.c */
/* Sending data to another computer over the internet. The sending is done by "AVE", the network program that runs on
   the console's second processor; the game hands it the data in a shared block of memory (SifRpcWork) and asks it
   to send (a "remote call", RPC). "TCP" is the internet's way of sending that makes sure everything arrives, in
   order. A "socket" is one open connection, known by its number.

   Versions: Japanese.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet01.c. */
#include "capcom/common_9.h"
#include "collection_f2.h"
#include "ave_tcp_send_decls.h"

#if !(defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL))   /* in regional/network for the US and PAL builds */


/* A tiny pause: seven "do nothing" instructions (nop) for the processor.
   match: the original has seven nops in the loop body; plain C has no way to ask for them. */
#define AVE_WAIT() __asm__ volatile ("nop\n nop\n nop\n nop\n nop\n nop\n nop")

/* Ave_TcpSend: sends a run of bytes over one internet connection (Ave: AVE TCP network module).

   What the player sees: nothing; this is how everything the game says to the server and the other players leaves
   the console.
   When the game runs it: whenever the online code has data to send.
   How it works: the shared block holds 970 bytes of data at most (AVE_TCP_CHUNK_MAX), so longer data goes in
   pieces, with a short pause between two pieces.
   In: sock, the connection's number; buf, where the bytes are; len, how many.
   Out: the answer to the last piece sent; below 0 is a failure, and the rest is then not sent.

   Between two pieces it also counts to 10,000, doing nothing else, as a pause.
   match: the count is kept in memory (volatile), or the compiler would leave the empty count out.
   Name: from Monster Hunter 1's symbols.

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH1 0x00234180
int Ave_TcpSend(s16 sock, u8 *buf, s16 len) {
    int r;
    AvePayload *p;
    s16 n;
    volatile int wait;

    /* Only one part of the game may use the shared block at a time: wait for our turn (a "semaphore" is the
       take-a-number system for that). */
    Ave_SifCallRpcSemaWait();
    p = &SifRpcWork_payload;
    r = 0;
    p->tcpIo.sock = sock;
    while (0 < len) {
        if (len > AVE_TCP_CHUNK_MAX) {
            n = AVE_TCP_CHUNK_MAX;
        } else {
            n = len;
        }
        /* Put this piece (n bytes) in the shared block and ask the network program to send it. The 38 is the size
           of the block's fixed front part, sent along with the data. SifRpcWork_arg1 is the second of the call's
           settings (SifRpcWork.arg[1]) under a name of its own; what it holds is not known yet. */
        p->tcpIo.len = n;
        memcpy(p->tcpIo.data, buf, n);
        SifRpcWork.arg[0] = 0;
        SifRpcWork_arg1[0] = 0;
        r = Ave_SifCallRpc(AVE_FN_TCP_SEND, n + 38, n + 38);
        /* Failed: give up our turn and report it. */
        if (r < 0) {
            Ave_SifCallRpcSemaSignal();
            return r;
        }
        /* Move on past the piece just sent. */
        len -= n;
        buf += n;
        if (len <= 0) {
            break;
        }
        /* More to send: a short pause first (count to 10000), to give the network program time. */
        wait = 0;
        while (wait < 10000) {
            wait++;
            AVE_WAIT();
        }
    }
    Ave_SifCallRpcSemaSignal();
    return r;
}
#endif
