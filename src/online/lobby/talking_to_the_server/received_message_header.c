/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > received_message_header.c */
/* NETWK.BIN: a message received from the lobby server: __cnetSub_RecvThreeData takes the code, category, sequence
 * number, size and result out of the header and runs the code's handler.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/lobby_net.c.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "capcom/lbnet.h"
#include "capcom/lobby_net.h"
#include "received_message_header_decls.h"

/* __cnetSub_RecvThreeData: reads the front part (the "header") of a message that has arrived from the lobby server,
   and runs the function that deals with that kind of message.

   The header says what the message is: its command number, its category, a running number that pairs an answer with
   its question, the size of what follows, and a result. Two-byte numbers arrive high byte first, so each is put
   together from its two bytes (the first shifted up by 8). The values are kept in the network notes (CnetSys_w).
   Runs for each message that arrives from the lobby server, once its header is in (cnLBS_RecvData, the lobby
   client's frame).
   Name: from Monster Hunter 1's symbols.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00718AB0
void __cnetSub_RecvThreeData(void) {
    u16 cmd;

    CnetSys_w.rcat = recv_header.flag;
    cmd = recv_header.cmd[0] << 8;
    cmd |= recv_header.cmd[1];
    CnetSys_w.rres = recv_header.err;
    CnetSys_w.rcmd = cmd;
    CnetSys_w.rseq = recv_header.echo[0] << 8;
    CnetSys_w.rseq |= recv_header.echo[1];
    /* The message's size, kept in rseq2 (the field's name, not its use: it holds the size). */
    CnetSys_w.rseq2 = recv_header.size[0] << 8;
    CnetSys_w.rseq2 |= recv_header.size[1];
    /* Hand the message on to its reader, with its kind: the first hex digit of the message's mark byte (its top
       four of eight bits). The test of the answer does nothing: both ways end here. */
    if (__cnet_RecvFromLbs(cmd, recv_header.magic >> 4 & 0xF, recv_header.flag) == 0) {
        return;
    }
}
