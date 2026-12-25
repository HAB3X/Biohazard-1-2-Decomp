// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > libmc2_00181B18_f2.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
/* The card worker's loop (its own file: the switch's jump table is the function's read-only data). It waits for a
   request, runs the operation named in D_0026AC80.unk4 (2 to 0xF; the numbers up to 0x18 do nothing), stores the
   result in the request's unk8, and signals the caller; the error 0x81019FFF becomes 0x81010002. */

#include "sdk/libmc2.h"

extern s32 D_0026B1A0[];

s32 WaitSema();
s32 SignalSema();
s32 func_001831D8();
s32 func_001856C8();
s32 func_001858D0();
s32 func_00183570();
s32 func_00185138();
s32 func_00185EB0();
s32 func_001860E0();
s32 func_00186208();
s32 func_00186728();
s32 func_001868B0();
s32 func_00183EA0();
s32 func_00185048();
s32 func_00186A30();

/* The whole life of the memory card library's worker job (File 2's copy). It sleeps until the game asks for a card
   job, does it, stores the result and goes back to sleep. Doing the slow card work here is what lets the game keep
   drawing during a save or load. It never returns.
   File 2's sceMc2Init starts it as the worker job.
   Games: File 2 only.
   Versions: Japanese. */
void func_00181B18(void) {
    for (;;) {
        /* Step 1. Sleep until a job is asked for. */
        WaitSema(D_0026B1A0[1]);
        /* Step 2. Do the job by its number. 2: look at the card. 3: format. 4: wipe the formatting. 5: read a file. 6:
           write a file. 7 and 11: create a file or a folder. 8: delete. 9: rename. 10: list a folder. 12: change
           folder. 13: change a folder's mode (its on-off settings). 14: read one entry's details. 15: count a
           folder's free entry places. 16 to 24 do nothing. */
        switch (D_0026AC80.unk4) {
        case 2:
            D_0026AC80.unk8 = func_001831D8(D_0026AC80.unk0, D_0026AC80.unkC);
            break;
        case 5:
            D_0026AC80.unk8 = func_001856C8(D_0026AC80.unk0, D_0026AC80.unk41C, D_0026AC80.unkC,
                D_0026AC80.unk10, D_0026AC80.unk14);
            break;
        case 6:
            D_0026AC80.unk8 = func_001858D0(D_0026AC80.unk0, D_0026AC80.unk41C, D_0026AC80.unkC,
                D_0026AC80.unk10, D_0026AC80.unk14);
            break;
        case 3:
            D_0026AC80.unk8 = func_00183570(D_0026AC80.unk0);
            break;
        case 7:
            D_0026AC80.unk8 = func_00185138(D_0026AC80.unk0, D_0026AC80.unk41C, D_0026AC80.unkC);
            break;
        case 8:
            D_0026AC80.unk8 = func_00185EB0(D_0026AC80.unk0, D_0026AC80.unk41C);
            break;
        case 11:
            D_0026AC80.unk8 = func_00185138(D_0026AC80.unk0, D_0026AC80.unk41C, D_0026AC80.unkC);
            break;
        case 12:
            D_0026AC80.unk8 = func_001860E0(D_0026AC80.unk0, D_0026AC80.unk41C, D_0026AC80.unkC);
            break;
        case 10:
            D_0026AC80.unk8 = func_00186208(D_0026AC80.unk0, D_0026AC80.unk41C, D_0026AC80.unkC,
                D_0026AC80.unk10, D_0026AC80.unk14, D_0026AC80.unk18);
            break;
        case 13:
            D_0026AC80.unk8 = func_00186728(D_0026AC80.unk0, D_0026AC80.unk41C, (u16)D_0026AC80.unkC);
            break;
        case 9:
            D_0026AC80.unk8 = func_001868B0(D_0026AC80.unk0, D_0026AC80.unk41C, D_0026AC80.unk49C);
            break;
        case 4:
            D_0026AC80.unk8 = func_00183EA0(D_0026AC80.unk0);
            break;
        case 14:
            D_0026AC80.unk8 = func_00185048(D_0026AC80.unk0, D_0026AC80.unk41C, D_0026AC80.unkC);
            break;
        case 15:
            D_0026AC80.unk8 = func_00186A30(D_0026AC80.unk0, D_0026AC80.unk41C);
            break;
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
            break;
        }
        /* Step 3. Turn the inner "a folder on the way is missing" code into the plain "not found" code. */
        if (D_0026AC80.unk8 == 0x81019FFF) {
            D_0026AC80.unk8 = 0x81010002;
        }
        /* Step 4. Free the "done" lock, which lets the asker collect the result. */
        SignalSema(D_0026B1A0[2]);
    }
}
