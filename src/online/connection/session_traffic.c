/* BOTH GAMES | online > connection > session_traffic.c */
/* Online session: the traffic level and sending a message while the session runs.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cng04.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "cngnet.h"
#include "online_connection_decls.h"




/* CngGetTrafficLevel: says whether the online game can send more data right now (Cng: Capcom's online library). Out: a
   level, low for free: 1 when the session is running, is not still starting (the session's "starting" mark is not 1),
   and has room for 700 more bytes; 3 when not (the game then holds its data back). In: s, the link's notes. Runs each
   time the online game sends its packet (CngNetAQPacketSend).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E5F0
int CngGetTrafficLevel(CNGP2P *s) {
    if (s->state == 3 && mcsls_get_execute_state() != 1 && mcsls_app_push_is_ready(700) != 0) {
        return 1;
    }
    return 3;
}

/* CngSendMsg: Cng stands for in-game network library.
   CngSendMsg: puts a message in the line of data waiting to be sent to the other players (Cng: Capcom's online
   library). Runs each time the online game sends its packet. In: s, the link's notes; a1, not used; msg, the message.
   Out: 1 when taken; 0 when the session is not running.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E650
int CngSendMsg(CNGP2P *s, int a1, CNGMSG *msg) {
    if (s->state != 3) {
        return 0;
    }
    mcsls_app_push(msg->base, msg->wr);
    return 1;
}

/* CngRecvMsg: takes the next message that has arrived from the other players. Runs each frame of an online game, as the
   queue receives (CngNetAQPacketReceive).

   In: s, the link's notes; id, where to put who sent it; out, the message to add the data to. Out: 0 nothing waiting; 1
   game data was added to the message; 4 a player has left (that player is taken out of the order of play, and this
   console becomes the host if it is now first); 32 the session has ended with an error.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E690
int CngRecvMsg(CNGP2P *s, u8 *id, CNGMSG *out) {
    u8 *buf;
    int kind;
    int ret = 0;
    int n;
    int i;
    int j;

    /* Not running (state 3): answer 32 (0x20) if the session ended with an error (state 5), else 0. */
    if (s->state != 3) {
        if (s->state == 5) {
            return 0x20;
        }
        return 0;
    }
    /* Take the next message waiting, if any (n is its length; kind is who sent it, or 15 for the session itself). */
    if ((n = mcsls_app_pull(&buf, &kind)) != 0) {
        /* Kind 15 (0xF): a message from the session itself, not from a player. Its first byte says what. */
        if (kind == 0xF) {
            switch (buf[0]) {
            /* 1: a player has left; the second byte is who. Find them in the order of play and close the gap. */
            case 1:
                *id = buf[1];
                for (i = 0; i < s->num; i++) {
                    if (s->order[i] == *id) {
                        break;
                    }
                }
                for (j = i + 1; j < s->num; j++, i++) {
                    s->order[i] = s->order[j];
                }
                /* One player fewer; whoever is first in the order now is the host. */
                s->num = s->num - 1;
                s->isHost = (s->order[0] == s->me) ? CNG_TRUE : CNG_FALSE;
                ret = 4;
                break;
            }
        } else {
            /* Game data from a player: note who (the kind) and add the bytes to the message, emptying it first if
               everything in it has been read. */
            if (out->wr - out->rd == 0) {
                CngNet_MSG_Clear(out);
            }
            *id = kind;
            CngNet_MSG_Write(out, buf, n);
            ret = 1;
        }
        /* The message has been taken: drop it from the queue. */
        mcsls_app_purge();
    }
    return ret;
}
