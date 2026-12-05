// cc: ee-gcc2.96 -O2 -G0
/* From Crash Bandicoot: The Wrath of Cortex's decomp (denzi-gh/crashwoc-decomp-ps2, GPL-3.0, used with the owner's permission; its licence is in LICENSE beside this file): src/sdk/sce/devvu1.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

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

Vu1RegData sceVu0MemReadQ(u_short addr);

#define CTC2(value, reg) __asm__ volatile ("ctc2 %0, " reg : : "r" (value))

// src: CRASHWOC src/sdk/sce/devvu1.c sceVu0MemReadQ
Vu1RegData sceVu0MemReadQ(u_short addr)  {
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
