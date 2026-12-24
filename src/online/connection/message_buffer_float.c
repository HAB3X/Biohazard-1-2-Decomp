/* BOTH GAMES | online > connection > message_buffer_float.c */
/* Message buffers: writing and reading a float.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsg05.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "cngnet.h"
#include "online_connection_decls.h"



/* A float goes over the wire in the PS2's own byte order, so the byte-order step of the float reader and writer has
   nothing to do. (The big-endian reader, CngNet_MSGBOB_ReadU16, swaps its value at the same place.) */
#define CNG_FLOAT_BYTE_ORDER(x) (x)

/* CngNet_MSG_WriteFloat32: in-game network library, message write float 32.
   Adds a number with a decimal point (a "float", four bytes) to a network message being
   built. In: m, the message; v, the number. Unlike whole numbers, floats are sent with their bytes in the
   PlayStation 2's own order, so nothing is turned round.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C950
void CngNet_MSG_WriteFloat32(CNGMSG *m, f32 v) {
    /* match: the original stores v to its stack slot twice; the byte-order step, which changes nothing here, gives
       the second store. Without it the function is one instruction short. */
    v = CNG_FLOAT_BYTE_ORDER(v);
    CngNet_MSG_Write(m, (u8 *)&v, 4);
}

/* CngNet_MSG_ReadFloat32: in-game network library, message read float 32.
   Reads the next number with a decimal point (four bytes) from a network message. In: m, the
   message. Out: the number.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C980
f32 CngNet_MSG_ReadFloat32(CNGMSG *m) {
    f32 r;

    CngNet_MSG_Read(m, (u8 *)&r, 4);
    /* match: the original stores the value back after reading it (the byte-order step, as in the writer). */
    r = CNG_FLOAT_BYTE_ORDER(r);
    return r;
}
