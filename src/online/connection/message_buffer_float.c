/* BOTH GAMES | online > connection > message_buffer_float.c */
/* Message buffers: writing and reading a float.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsg05.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "cngnet.h"
#include "online_connection_decls.h"



/* A number with a decimal point (a "float") goes over the network with its four bytes in the PS2's own order, so
   the step that would turn the bytes round has nothing to do. (Whole numbers are sent the other way round; their
   reader, CngNet_MSGBOB_ReadU16, turns the bytes round at the same place.) */
#define CNG_FLOAT_BYTE_ORDER(x) (x)

/* CngNet_MSG_WriteFloat32: adds a number with a decimal point (a "float", four bytes) to a network message being built
   (CngNet: in-game network library). In: m, the message; v, the number. Unlike whole numbers, floats are sent with
   their bytes in the PlayStation 2's own order, so nothing is turned round.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   CCnNetMsg_CnWriteNetTime calls it to put the session's clock in a message.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C950
void CngNet_MSG_WriteFloat32(CNGMSG *m, f32 v) {
    /* The byte-order step: changes nothing (see above).
       match: the original writes v to memory twice; this step gives the second write. Without it the function is
       one instruction short. */
    v = CNG_FLOAT_BYTE_ORDER(v);
    CngNet_MSG_Write(m, (u8 *)&v, 4);
}

/* CngNet_MSG_ReadFloat32: reads the next number with a decimal point (four bytes) from a network message (CngNet:
   in-game network library). In: m, the message. Out: the number.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   CCnNetMsg_CnReadNetTime calls it to read the session's clock from a message.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C980
f32 CngNet_MSG_ReadFloat32(CNGMSG *m) {
    f32 r;

    CngNet_MSG_Read(m, (u8 *)&r, 4);
    /* The byte-order step: changes nothing (see above).
       match: the original writes the value back after reading it; this step gives that write. */
    r = CNG_FLOAT_BYTE_ORDER(r);
    return r;
}
