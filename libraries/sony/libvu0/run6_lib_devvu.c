// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libvu0 > run6_lib_devvu.c */
/* Sony's libdev and libvu0 calls that reach the VU and VIF registers. The save, restore, memory and clip-flag
   routines follow Bokura no Kazoku's decomp (conor-sometimes/bokura-no-kazoku-decomp, used with the author's
   permission): src/Dk271AF8.cpp.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/eesdk.h"

#define HWREG(a) (*(volatile u32 *)(a))
#define CFC2(r, vi) __asm__ __volatile__("cfc2.ni %0,$" #vi : "=r"(r))
#define CTC2(r, vi) __asm__ __volatile__("ctc2.ni %0,$" #vi : : "r"(r))

/* VU0's registers as sceDevVu0 saves them. */
typedef struct {
    u128 vf[32];
    u32 status, mac, clip, r, i, q; /* vi16, vi17, vi18, vi20, vi21, vi22 */
    u16 vi[16];
} Vu0Context;

/* A quadword as two doublewords, for the VU memory copies. */
typedef struct {
    u64 lo, hi;
} QuadPair;

typedef union {
    u128 q;
    QuadPair pair;
} Quad;

s32 test_VU0_status_nibble_is_one(void);

/* Says whether the first vector unit (VU0, a maths co-processor) is in the middle of a program. Out: non-zero when it
   is running.
   Games: Both games.
   Versions: Japanese. */
s32 test_VU0_status_nibble_is_one(void) {
    u32 status;

    CFC2(status, vi29);
    return (status & 0xF) == 1;
}

/* Resets the first vector unit (VU0, a maths co-processor), stopping whatever it was doing.
   Games: Both games.
   Versions: Japanese. */
void sceDevVu0Reset(void) {
    u32 fbrst;

    CFC2(fbrst, vi28);
    fbrst |= 0x2;
    CTC2(fbrst, vi28);
}

/* Resets the second vector unit (VU1, the co-processor that prepares 3D shapes for drawing), stopping whatever it was
   doing.
   Games: Both games.
   Versions: Japanese. */
void sceDevVu1Reset(void) {
    u32 fbrst;

    CFC2(fbrst, vi28);
    fbrst |= 0x200;
    CTC2(fbrst, vi28);
}

/* Says whether the first vector unit's "D" debugging stop is switched on. Out: non-zero when on.
   Games: Both games.
   Versions: Japanese. */
u32 read_VU_control_vi28_bit_two(void) {
    u32 fbrst;

    CFC2(fbrst, vi28);
    return (fbrst >> 2) & 1;
}

/* Says whether the first vector unit's "T" debugging stop is switched on. Out: non-zero when on.
   Games: Both games.
   Versions: Japanese. */
u32 read_VU_control_vi28_bit_three(void) {
    u32 fbrst;

    CFC2(fbrst, vi28);
    return (fbrst >> 3) & 1;
}

/* Says whether the second vector unit's "D" debugging stop is switched on. Out: non-zero when on.
   Games: Both games.
   Versions: Japanese. */
u32 sceDevVu1GetDBit(void) {
    u32 fbrst;

    CFC2(fbrst, vi28);
    return (fbrst >> 10) & 1;
}

/* Says whether the second vector unit's "T" debugging stop is switched on. Out: non-zero when on.
   Games: Both games.
   Versions: Japanese. */
u32 sceDevVu1GetTBit(void) {
    u32 fbrst;

    CFC2(fbrst, vi28);
    return (fbrst >> 11) & 1;
}

/* Starts the first vector unit running its program from a given place. In: `address`, the place.
   Games: Both games.
   Versions: Japanese. */
void vcallmsr_at_address(u32 address) {
    address &= 0xFFFF;
    __asm__ __volatile__("ctc2 %0,$vi27" : : "r"(address));
    __asm__ __volatile__("vcallmsr $vi27");
}

/* Gives the place in its program the first vector unit will run next.
   Games: Both games.
   Versions: Japanese. */
u32 read_low16_VU_control_vi26(void) {
    u32 tpc;

    CFC2(tpc, vi26);
    return tpc & 0xFFFF;
}

/* Starts the second vector unit running its program from a given place. In: `address`, the place.
   Games: Both games.
   Versions: Japanese. */
void sceDevVu1Exec(u32 address) {
    address &= 0xFFFF;
    CTC2(address, vi31);
}

/* Reads the fault settings of VIF0, the unit that unpacks data for the first vector unit.
   Games: Both games.
   Versions: Japanese. */
u32 read_VIF0_ERR(void) {
    return HWREG(0x10003820);
}

/* Reads the fault settings of VIF1, the unit that unpacks drawing data for the second vector unit.
   Games: Both games.
   Versions: Japanese. */
u32 read_VIF1_ERR(void) {
    return HWREG(0x10003C20);
}

/* Saves everything the first vector unit (VU0) is holding: its 32 number registers, its counters and its status
   values. A debugger uses it. In: `context`, where to save it. Out: 1 when saved, 0 when VU0 is running a program.
   Games: Both games.
   Versions: Japanese. */
s32 save_VU0_vector_and_selected_control_context_unless_running_predicate_candidate(Vu0Context *context) {
    u32 value;
    u128 *vf = context->vf;

    /* Step 1. Not while it is running. */
    if (test_VU0_status_nibble_is_one()) {
        return 0;
    }
    /* Step 2. The 32 number registers, 16 bytes each. */
    __asm__ __volatile__(
        "sqc2 vf0,0x0(%0)\n\t"
        "sqc2 vf1,0x10(%0)\n\t"
        "sqc2 vf2,0x20(%0)\n\t"
        "sqc2 vf3,0x30(%0)\n\t"
        "sqc2 vf4,0x40(%0)\n\t"
        "sqc2 vf5,0x50(%0)\n\t"
        "sqc2 vf6,0x60(%0)\n\t"
        "sqc2 vf7,0x70(%0)\n\t"
        "sqc2 vf8,0x80(%0)\n\t"
        "sqc2 vf9,0x90(%0)\n\t"
        "sqc2 vf10,0xA0(%0)\n\t"
        "sqc2 vf11,0xB0(%0)\n\t"
        "sqc2 vf12,0xC0(%0)\n\t"
        "sqc2 vf13,0xD0(%0)\n\t"
        "sqc2 vf14,0xE0(%0)\n\t"
        "sqc2 vf15,0xF0(%0)\n\t"
        "sqc2 vf16,0x100(%0)\n\t"
        "sqc2 vf17,0x110(%0)\n\t"
        "sqc2 vf18,0x120(%0)\n\t"
        "sqc2 vf19,0x130(%0)\n\t"
        "sqc2 vf20,0x140(%0)\n\t"
        "sqc2 vf21,0x150(%0)\n\t"
        "sqc2 vf22,0x160(%0)\n\t"
        "sqc2 vf23,0x170(%0)\n\t"
        "sqc2 vf24,0x180(%0)\n\t"
        "sqc2 vf25,0x190(%0)\n\t"
        "sqc2 vf26,0x1A0(%0)\n\t"
        "sqc2 vf27,0x1B0(%0)\n\t"
        "sqc2 vf28,0x1C0(%0)\n\t"
        "sqc2 vf29,0x1D0(%0)\n\t"
        "sqc2 vf30,0x1E0(%0)\n\t"
        "sqc2 vf31,0x1F0(%0)\n\t"
        : : "r"(vf));
    /* Step 3. The status values and the counter registers, one at a time. */
    CFC2(value, vi16);
    context->status = value;
    CFC2(value, vi17);
    context->mac = value;
    CFC2(value, vi18);
    context->clip = value;
    CFC2(value, vi20);
    context->r = value;
    CFC2(value, vi21);
    context->i = value;
    CFC2(value, vi22);
    context->q = value;
    CFC2(value, vi0);
    context->vi[0] = value;
    CFC2(value, vi1);
    context->vi[1] = value;
    CFC2(value, vi2);
    context->vi[2] = value;
    CFC2(value, vi3);
    context->vi[3] = value;
    CFC2(value, vi4);
    context->vi[4] = value;
    CFC2(value, vi5);
    context->vi[5] = value;
    CFC2(value, vi6);
    context->vi[6] = value;
    CFC2(value, vi7);
    context->vi[7] = value;
    CFC2(value, vi8);
    context->vi[8] = value;
    CFC2(value, vi9);
    context->vi[9] = value;
    CFC2(value, vi10);
    context->vi[10] = value;
    CFC2(value, vi11);
    context->vi[11] = value;
    CFC2(value, vi12);
    context->vi[12] = value;
    CFC2(value, vi13);
    context->vi[13] = value;
    CFC2(value, vi14);
    context->vi[14] = value;
    CFC2(value, vi15);
    context->vi[15] = value;
    return 1;
}

/* Puts back what the save function above stored, so the first vector unit (VU0) is exactly as it was. In: `context`,
   the saved values. Out: 1 when done, 0 when VU0 is running a program.
   Games: Both games.
   Versions: Japanese. */
s32 restore_VU0_vector_and_selected_control_context_unless_running_predicate_candidate(Vu0Context *context) {
    u128 *vf = context->vf;

    if (test_VU0_status_nibble_is_one()) {
        return 0;
    }
    __asm__ __volatile__(
        "lqc2 vf0,0x0(%0)\n\t"
        "lqc2 vf1,0x10(%0)\n\t"
        "lqc2 vf2,0x20(%0)\n\t"
        "lqc2 vf3,0x30(%0)\n\t"
        "lqc2 vf4,0x40(%0)\n\t"
        "lqc2 vf5,0x50(%0)\n\t"
        "lqc2 vf6,0x60(%0)\n\t"
        "lqc2 vf7,0x70(%0)\n\t"
        "lqc2 vf8,0x80(%0)\n\t"
        "lqc2 vf9,0x90(%0)\n\t"
        "lqc2 vf10,0xA0(%0)\n\t"
        "lqc2 vf11,0xB0(%0)\n\t"
        "lqc2 vf12,0xC0(%0)\n\t"
        "lqc2 vf13,0xD0(%0)\n\t"
        "lqc2 vf14,0xE0(%0)\n\t"
        "lqc2 vf15,0xF0(%0)\n\t"
        "lqc2 vf16,0x100(%0)\n\t"
        "lqc2 vf17,0x110(%0)\n\t"
        "lqc2 vf18,0x120(%0)\n\t"
        "lqc2 vf19,0x130(%0)\n\t"
        "lqc2 vf20,0x140(%0)\n\t"
        "lqc2 vf21,0x150(%0)\n\t"
        "lqc2 vf22,0x160(%0)\n\t"
        "lqc2 vf23,0x170(%0)\n\t"
        "lqc2 vf24,0x180(%0)\n\t"
        "lqc2 vf25,0x190(%0)\n\t"
        "lqc2 vf26,0x1A0(%0)\n\t"
        "lqc2 vf27,0x1B0(%0)\n\t"
        "lqc2 vf28,0x1C0(%0)\n\t"
        "lqc2 vf29,0x1D0(%0)\n\t"
        "lqc2 vf30,0x1E0(%0)\n\t"
        "lqc2 vf31,0x1F0(%0)\n\t"
        "lw $2,0x200(%1)\n\t"
        "ctc2.ni $2,$vi16\n\t"
        "lw $2,0x208(%1)\n\t"
        "ctc2.ni $2,$vi18\n\t"
        "lw $2,0x20C(%1)\n\t"
        "ctc2.ni $2,$vi20\n\t"
        "lw $2,0x210(%1)\n\t"
        "ctc2.ni $2,$vi21\n\t"
        "lw $2,0x214(%1)\n\t"
        "ctc2.ni $2,$vi22\n\t"
        "lhu $2,0x218(%1)\n\t"
        "ctc2.ni $2,$vi0\n\t"
        "lhu $2,0x21A(%1)\n\t"
        "ctc2.ni $2,$vi1\n\t"
        "lhu $2,0x21C(%1)\n\t"
        "ctc2.ni $2,$vi2\n\t"
        "lhu $2,0x21E(%1)\n\t"
        "ctc2.ni $2,$vi3\n\t"
        "lhu $2,0x220(%1)\n\t"
        "ctc2.ni $2,$vi4\n\t"
        "lhu $2,0x222(%1)\n\t"
        "ctc2.ni $2,$vi5\n\t"
        "lhu $2,0x224(%1)\n\t"
        "ctc2.ni $2,$vi6\n\t"
        "lhu $2,0x226(%1)\n\t"
        "ctc2.ni $2,$vi7\n\t"
        "lhu $2,0x228(%1)\n\t"
        "ctc2.ni $2,$vi8\n\t"
        "lhu $2,0x22A(%1)\n\t"
        "ctc2.ni $2,$vi9\n\t"
        "lhu $2,0x22C(%1)\n\t"
        "ctc2.ni $2,$vi10\n\t"
        "lhu $2,0x22E(%1)\n\t"
        "ctc2.ni $2,$vi11\n\t"
        "lhu $2,0x230(%1)\n\t"
        "ctc2.ni $2,$vi12\n\t"
        "lhu $2,0x232(%1)\n\t"
        "ctc2.ni $2,$vi13\n\t"
        "lhu $2,0x234(%1)\n\t"
        "ctc2.ni $2,$vi14\n\t"
        "lhu $2,0x236(%1)\n\t"
        "ctc2.ni $2,$vi15\n\t"
        : : "r"(vf), "r"(context) : "$2");
    return 1;
}

/* Writes 16 bytes into the memory of a vector unit, through the co-processor's own registers. In: `address`, which
   16-byte slot; `value`, the bytes.
   Games: Both games.
   Versions: Japanese. */
void sceVu0MemWriteQ(u16 address, QuadPair *value) {
    Quad quad;

    quad.pair = *value;
    __asm__ __volatile__(
        "cfc2.ni $5,$vi1\n\t"
        "qmfc2.ni $3,$vf1\n\t"
        "qmtc2.ni %0,$vf1\n\t"
        "ctc2.ni %1,$vi1\n\t"
        "vsqi.xyzw $vf1,($vi1++)\n\t"
        "ctc2.ni $5,$vi1\n\t"
        "qmtc2.ni $3,$vf1"
        : : "r"(quad.q), "r"(address) : "$3", "$5");
}

/* Reads 16 bytes from the memory of a vector unit (one of the console's two maths co-processors). Only the
   co-processor's own instructions can reach that memory, so the read goes through two of its registers, which are
   saved first and put back after. In: `addr`, which 16-byte slot. Out: the 16 bytes.
   Games: Both games.
   Versions: Japanese. */
QuadPair sceVu0MemReadQ(u16 address) {
    Quad quad;
    register u128 value __asm__("$2"); /* match: the quadword is read into $2 */

    __asm__ __volatile__(
        "cfc2.ni $6,$vi1\n\t"
        "qmfc2.ni $3,$vf1\n\t"
        "ctc2.ni %1,$vi1\n\t"
        "vlqi.xyzw $vf1,($vi1++)\n\t"
        "qmfc2.ni %0,$vf1\n\t"
        "ctc2.ni $6,$vi1\n\t"
        "qmtc2.ni $3,$vf1"
        : "=&r"(value) : "r"(address) : "$3", "$6");
    quad.q = value;
    return quad.pair;
}

/* Tests whether a whole group of points is off the screen, so that a model nobody can see is not drawn. Each point is
   moved by the matrix and tested against the screen's limits.
   In: `minimum`, `maximum`, the limits; `matrix`; `points`, `count`, the points. Out: non-zero when every point is
   outside, 0 as soon as one is inside.
   Games: Both games.
   Versions: Japanese. */
s32 sceVu0ClipAll(f32 *minimum, f32 *maximum, f32 (*matrix)[4], f32 (*points)[4], s32 count) {
    register s32 outside __asm__("$3"); /* match: the clip flags are read into $3 and copied out after */
    s32 result;
    /* Interruptions are off while the co-processor's registers are in use. */
    s32 ie = DIntr();

    __asm__ __volatile__(
        ".set noreorder\n\t"
        "lqc2 vf8,0x0(%4)\n\t"
        "lqc2 vf4,0x0(%3)\n\t"
        "lqc2 vf5,0x10(%3)\n\t"
        "lqc2 vf6,0x20(%3)\n\t"
        "lqc2 vf7,0x30(%3)\n\t"
        "lqc2 vf9,0x0(%1)\n\t"
        "lqc2 vf10,0x0(%2)\n\t"
        "lqc2 vf11,0x0(%1)\n\t"
        "lqc2 vf12,0x0(%2)\n\t"
        "1:\n\t"
        "vmulax.xyzw ACC,vf4,vf8\n\t"
        "vmadday.xyzw ACC,vf5,vf8\n\t"
        "vmaddaz.xyzw ACC,vf6,vf8\n\t"
        "vmaddw.xyzw vf8,vf7,vf8\n\t"
        "vmulw.xyz vf11,vf9,vf8\n\t"
        "vmulw.xyz vf12,vf10,vf8\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "ctc2.ni $0,$vi16\n\t"
        "vsub.xyw vf11,vf8,vf11\n\t"
        "vsub.xyw vf12,vf12,vf8\n\t"
        "vmove.w vf11,vf9\n\t"
        "vmove.w vf12,vf10\n\t"
        "vnop\n\t"
        "addi %4,%4,0x10\n\t"
        "lqc2 vf8,0x0(%4)\n\t"
        "addi %5,%5,-1\n\t"
        "cfc2.ni $3,$vi16\n\t"
        "andi $3,$3,0xc0\n\t"
        "beqz $3,2f\n\t"
        "nop\n\t"
        "bne $0,%5,1b\n\t"
        "nop\n\t"
        "addi $3,$0,1\n\t"
        "2:\n\t"
        ".set reorder\n\t"
        : "=&r"(outside) : "r"(minimum), "r"(maximum), "r"(matrix), "r"(points), "r"(count));
    result = outside;
    if (ie) {
        EIntr();
    }
    return result;
}
