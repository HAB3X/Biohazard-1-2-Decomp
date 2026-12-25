// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libvu0 > run6_lib_devvu.c */
/* Sony's libdev and libvu0 calls that reach the VU and VIF registers. The save, restore, memory and clip-flag
   routines follow Bokura no Kazoku's decomp (conor-sometimes/bokura-no-kazoku-decomp, used with the author's
   permission): src/Dk271AF8.cpp.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Words used below. The PlayStation 2 has two vector units (VU0 and VU1), maths co-processors that work on four
   numbers at once. VU0 keeps numbered "slots": 32 number slots (vf0 to vf31, four numbers each), 16 small whole-number
   slots (vi0 to vi15) and control slots from vi16 on. Two control slots matter here: the "switch word" (vi28), one
   word whose on/off positions are switches for both units (reset, force-stop, and the "D" and "T" debugging stops),
   and the "status word" (vi29), whose positions say what each unit is doing. Names with a dollar sign ($2, $3...)
   are the main processor's own working slots. "Interruptions" are hardware signals that break into the program's
   work; the code holds them off while it borrows VU0's slots. Code notes are for programmers. */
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

s32 is_VU0_running(void);

/* Says whether the first vector unit (VU0, a maths co-processor) is in the middle of a program. Its status word has
   four marks for VU0: running, stopped at a "D" mark, stopped at a "T" mark, and forced to stop. The answer is yes
   only when "running" is on and none of the three stop marks are. Out: 1 when it is running, 0 otherwise.
   Called by save_VU0_state, restore_VU0_state.
   Name: worked out from what it does (Shadow of Rome's symbol list calls the same code sceDevVu0CheckBusy).
   Games: Both games.
   Versions: Japanese. */
s32 is_VU0_running(void) {
    u32 status;

    CFC2(status, vi29);
    return (status & 0xF) == 1;
}

/* Resets the first vector unit (VU0, a maths co-processor), stopping whatever it was doing. It turns on VU0's reset
   switch in the switch word both vector units share.
   Runs once at start-up, while the game sets up its graphics (init_boot_graphics_and_image calls it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void sceDevVu0Reset(void) {
    u32 fbrst;

    CFC2(fbrst, vi28);
    fbrst |= 0x2;
    CTC2(fbrst, vi28);
}

/* Resets the second vector unit (VU1, the co-processor that prepares 3D shapes for drawing), stopping whatever it was
   doing. It turns on VU1's reset switch in the switch word both vector units share.
   Runs once at start-up, while the game sets up its graphics (init_boot_graphics_and_image calls it).
   Name: Sony's, from Syphon Filter's decomp.
   Games: Both games.
   Versions: Japanese. */
void sceDevVu1Reset(void) {
    u32 fbrst;

    CFC2(fbrst, vi28);
    fbrst |= 0x200;
    CTC2(fbrst, vi28);
}

/* Says whether the first vector unit's "D" debugging stop is switched on. A VU program can carry "D" and "T" marks on
   its instructions; with the matching stop switched on, VU0 halts there so a debugger can look. The D switch is one
   on/off position in the switch word. Out: 1 when on, 0 when off.
   No C file in the tree calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 sceDevVu0GetDBit(void) {
    u32 fbrst;

    CFC2(fbrst, vi28);
    return (fbrst >> 2) & 1;
}

/* Says whether the first vector unit's "T" debugging stop is switched on (see the D stop above). The T switch is
   another position in the switch word. Out: 1 when on, 0 when off.
   No C file in the tree calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 sceDevVu0GetTBit(void) {
    u32 fbrst;

    CFC2(fbrst, vi28);
    return (fbrst >> 3) & 1;
}

/* Says whether the second vector unit's "D" debugging stop is switched on (see VU0's above). VU1's D switch is
   another position in the same switch word. Out: 1 when on, 0 when off.
   No C file in the tree calls it.
   Name: Sony's, from Shadow of Rome's symbol list.
   Games: Both games.
   Versions: Japanese. */
u32 sceDevVu1GetDBit(void) {
    u32 fbrst;

    CFC2(fbrst, vi28);
    return (fbrst >> 10) & 1;
}

/* Says whether the second vector unit's "T" debugging stop is switched on. VU1's T switch is another position in
   the same switch word. Out: 1 when on, 0 when off.
   No C file in the tree calls it.
   Name: Sony's, from Shadow of Rome's symbol list.
   Games: Both games.
   Versions: Japanese. */
u32 sceDevVu1GetTBit(void) {
    u32 fbrst;

    CFC2(fbrst, vi28);
    return (fbrst >> 11) & 1;
}

/* Starts the first vector unit running its program from a given place. The place goes in VU0's "start place" slot
   (only numbers 0 to 65,535 count), then a VU0 instruction made for this starts VU0 from the place held there.
   In: `address`, the place.
   Called by resume_VU0_on_status_1_to_3.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void sceDevVu0Exec(u32 address) {
    address &= 0xFFFF;
    __asm__ __volatile__("ctc2 %0,$vi27" : : "r"(address));
    __asm__ __volatile__("vcallmsr $vi27");
}

/* Gives the place in its program the first vector unit will run next, read from its "next place" slot (a number from
   0 to 65,535).
   Called by resume_VU0_on_status_1_to_3.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 sceDevVu0GetTpc(void) {
    u32 tpc;

    CFC2(tpc, vi26);
    return tpc & 0xFFFF;
}

/* Starts the second vector unit running its program from a given place. Writing the place (0 to 65,535) into VU1's
   "start place" slot starts VU1 there. In: `address`, the place.
   Called by resume_VU1_on_status_1_to_3.
   Name: Sony's, from Shadow of Rome's symbol list.
   Games: Both games.
   Versions: Japanese. */
void sceDevVu1Exec(u32 address) {
    address &= 0xFFFF;
    CTC2(address, vi31);
}

/* Reads the fault settings of VIF0, the unit that unpacks data for the first vector unit. 0x10003820 is VIF0's
   fault-settings word in the console's hardware addresses.
   No C file in the tree calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u32 read_VIF0_ERR(void) {
    return HWREG(0x10003820);
}

/* Reads the fault settings of VIF1, the unit that unpacks drawing data for the second vector unit. 0x10003C20 is
   VIF1's fault-settings word.
   No C file in the tree calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u32 read_VIF1_ERR(void) {
    return HWREG(0x10003C20);
}

/* Saves what the first vector unit (VU0) is holding: its 32 number slots (four numbers each), its 16 small
   whole-number slots (used as counters) and six control values (its status, its "sign and zero" marks, its
   "off-screen" marks and three single-number slots). It is for a debugger; no C or asm code in the game calls it.
   In: `context`, where to save it (568 bytes). Out: 1 when saved, 0 when VU0 is running a program.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 save_VU0_state(Vu0Context *context) {
    u32 value;
    u128 *vf = context->vf;

    /* Step 1. Not while it is running. */
    if (is_VU0_running()) {
        return 0;
    }
    /* Step 2. The 32 number slots, 16 bytes each, one after another. */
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
    /* Step 3. The control values and the 16 counters, one at a time. */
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

/* Puts back what the save function above stored. All of it goes back except the "sign and zero" marks, which the
   save stores but this never writes, so VU0 keeps its present marks.
   In: `context`, the saved values. Out: 1 when done, 0 when VU0 is running a program.
   Steps: load the 32 number slots back, 16 bytes each; put back the control values that follow them (512 bytes into
   the record), passing over the saved marks; put back the 16 counters, 2 bytes each.
   It is for a debugger; no C or asm code in the game calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 restore_VU0_state(Vu0Context *context) {
    u128 *vf = context->vf;

    /* Not while it is running. */
    if (is_VU0_running()) {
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

/* Writes 16 bytes into the memory of the first vector unit. Only VU0's own instructions reach that memory, so the
   write goes through two of its slots, vi1 and vf1, which are saved first and put back after.
   In: `address`, which 16-byte slot; `value`, the bytes.
   Steps: save the two borrowed slots; put the bytes and the place in them; have VU0 store the bytes at that place;
   put the two slots back.
   Called by sceDevVu1PutCnd, which no C or asm code in the game calls.
   Name: from Pro Evolution Soccer 6's decomp.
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

/* Reads 16 bytes from the memory of the first vector unit. Only VU0's own instructions reach that memory, so the read
   goes through two of its slots, vi1 and vf1, which are saved first and put back after.
   In: `address`, which 16-byte slot. Out: the 16 bytes.
   Steps: save the two borrowed slots; put the place in one; have VU0 load the 16 bytes from that place into the
   other; copy them into the answer; put the two slots back.
   Called by read_VU_resume_address (which resume_VU1_on_status_1_to_3 uses) and sceDevVu1GetCnd.
   Name: from Pro Evolution Soccer 6's decomp.
   Games: Both games.
   Versions: Japanese. */
QuadPair sceVu0MemReadQ(u16 address) {
    Quad quad;
    /* Code note: the answer is kept in one of the main processor's working slots ($2); only this spelling rebuilds
       the original. */
    register u128 value __asm__("$2");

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
   In: `minimum`, `maximum`, the limits; `matrix`; `points`, `count`, the points. Out: 1 when every point is outside,
   0 as soon as one is inside.
   Steps: (1) load the first point, the matrix's four rows and the two limits; (2) move the point by the matrix;
   (3) scale both limits by the moved point's fourth number, its depth, so far-off points get wider limits, as a
   picture in perspective needs; (4) clear VU0's result marks, then take the lower limit from the point and the point
   from the upper limit, across, up-down and depth; any result at zero or below sets a mark; (5) if no mark is set,
   this point is inside: answer 0 at once; otherwise step on to the next point. After the last point the answer
   is 1.
   No C or asm code in the game calls it.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
s32 sceVu0ClipAll(f32 *minimum, f32 *maximum, f32 (*matrix)[4], f32 (*points)[4], s32 count) {
    /* Code note: the marks are read into one of the main processor's working slots ($3) and copied out after; only
       this spelling rebuilds the original. */
    register s32 outside __asm__("$3");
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
