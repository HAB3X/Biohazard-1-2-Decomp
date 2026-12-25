// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libvu0 > devvu1.c */
/* Sony's device library (libdev): reading VU0's data memory.
   From Crash Bandicoot: The Wrath of Cortex's decomp (denzi-gh/crashwoc-decomp-ps2, GPL-3.0, used with the owner's
   permission; its licence is in LICENSE beside this file): src/sdk/sce/devvu1.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define sceVu0MemReadQ func_001023C0

typedef unsigned int u_int;
typedef unsigned short u_short;
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef union {
    u_long128 qword;
    u_long dword[2];
    u_int word[4];
    u_short hword[8];
} Vu1RegData;

#define CTC2(value, reg) __asm__ volatile ("ctc2 %0, " reg : : "r" (value))

/* Reads 16 bytes from the memory of the first vector unit (VU0, one of the console's two maths co-processors). Only
   VU0's own instructions reach that memory, so the read borrows two of VU0's slots (one small whole-number slot and
   one 16-byte number slot), which are saved first and put back after. In: `addr`, which 16-byte slot. Out: the 16
   bytes.
   Steps: save the two borrowed slots; put the place in one; have VU0 load the 16 bytes from that place into the
   other; copy them out; put the two slots back.
   Name: from Sony's library names (Crash Bandicoot: The Wrath of Cortex's decomp); the game's symbol list calls it
   func_001023C0 (the #define above).
   Called by read_VU_resume_address (which resume_VU1_on_status_1_to_3 uses) and sceDevVu1GetCnd.
   Games: Both games.
   Versions: Japanese. */
// src: CRASHWOC src/sdk/sce/devvu1.c sceVu0MemReadQ
Vu1RegData sceVu0MemReadQ(u_short addr) {
    Vu1RegData data;
    u_int saved_vi1;
    u_long128 saved_vf1;
    u_long128 value;

    __asm__ ("cfc2 %0, $vi1" : "=r" (saved_vi1));
    __asm__ ("qmfc2 %0, $vf1" : "=r" (saved_vf1));
    CTC2(addr, "$vi1");
    __asm__ volatile ("vlqi.xyzw $vf1, ($vi1++)");
    __asm__ volatile ("qmfc2 %0, $vf1" : "=r" (value));
    CTC2(saved_vi1, "$vi1");
    __asm__ volatile ("qmtc2 %0, $vf1" : : "r" (saved_vf1));
    data.qword = value;
    return data;
}
