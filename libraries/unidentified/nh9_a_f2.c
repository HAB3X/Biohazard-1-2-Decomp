// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | libraries > unidentified > nh9_a_f2.c */
/* The sound driver (Sdr): asking the sound processor for its state.
   From Marvel vs. Capcom 2's decomp (g-guthrie/mvc2-ps2-decomp, used with the author's permission): src/nh9_a.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
typedef unsigned char u8;
typedef int s32;

extern s32 D_00239F1C;   /* the lock (a "semaphore": a gate one job passes at a time) for sound requests */
extern s32 D_00292FC0[]; /* the 0x10-byte (16-byte) request area; the answer comes back into it */
extern u8 D_002A1100[];  /* the sound driver's connection record */

void WaitSema(s32 sema);
void SignalSema(s32 sema);
s32 sceSifCallRpc(u8 *client, s32 command, s32 mode, void *send, s32 sendSize, void *receive, s32 receiveSize,
                  void (*endFunc)(void), s32 endArg);
void signal_semaphore_from_interrupt(void);

/* Sends a question about the sound's state to the second processor, which runs the sound, and does not wait for the
   answer. The answer arrives later in the same memory, and the lock is freed when it does. In: `command`, the
   question; `arg`, its value. Out: 0 when sent, -9 when it could not be sent. The request goes through
   sceSifCallRpc, Sony's way of asking the second processor to do something ("remote procedure call"), in mode 1:
   without waiting.
   Name: from the game's own text ("SdrGetStateSend: Error: Rpc faild.").
   Games: File 2 only.
   Versions: Japanese. */
// src: MVC2 src/nh9_a.c func_004238A0
s32 SdrGetStateSend(s32 command, s32 arg) {
    /* Wait for the lock (only one request at a time), put the value in the request area and send it; when the answer
       arrives, signal_semaphore_from_interrupt frees the lock. A failed send frees it at once. */
    WaitSema(D_00239F1C);
    D_00292FC0[0] = arg;
    if (sceSifCallRpc(D_002A1100, command, 1, D_00292FC0, 0x10, D_00292FC0, 0x10, signal_semaphore_from_interrupt,
                      D_00239F1C) < 0) {
        SignalSema(D_00239F1C);
        return -9;
    }
    return 0;
}
