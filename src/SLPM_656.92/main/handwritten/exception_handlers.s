# Exception, interrupt and kernel-side routines: they use the registers reserved for the kernel ($k0/$k1)
# or return from an exception (`eret`), which C cannot express.
# Written in assembly in the original program (no C ever existed), so they are kept as assembly here.
# Each function has its own section, placed at its address by tools/build.py like the C functions.

.set noat
.set noreorder

.section .text.func_0011D040, "ax"
.align 2
.globl func_0011D040
.type func_0011D040, @function
func_0011D040:  # 0x0011CFC0
    lui        $k0, %hi(D_00241BC0)
    addiu      $k0, $k0, %lo(D_00241BC0)
    sq         $at, 0x10($k0)
    sq         $v0, 0x20($k0)
    sq         $v1, 0x30($k0)
    sq         $a0, 0x40($k0)
    sq         $a1, 0x50($k0)
    sq         $a2, 0x60($k0)
    sq         $a3, 0x70($k0)
    sq         $t0, 0x80($k0)
    sq         $t1, 0x90($k0)
    sq         $t2, 0xA0($k0)
    sq         $t3, 0xB0($k0)
    sq         $t4, 0xC0($k0)
    sq         $t5, 0xD0($k0)
    sq         $t6, 0xE0($k0)
    sq         $t7, 0xF0($k0)
    sq         $s0, 0x100($k0)
    sq         $s1, 0x110($k0)
    sq         $s2, 0x120($k0)
    sq         $s3, 0x130($k0)
    sq         $s4, 0x140($k0)
    sq         $s5, 0x150($k0)
    sq         $s6, 0x160($k0)
    sq         $s7, 0x170($k0)
    sq         $t8, 0x180($k0)
    sq         $t9, 0x190($k0)
    sq         $gp, 0x1C0($k0)
    sq         $sp, 0x1D0($k0)
    sq         $fp, 0x1E0($k0)
    sq         $ra, 0x1F0($k0)
    mfhi       $v0
    lui        $at, %hi(D_00241DC0)
    sd         $v0, %lo(D_00241DC0)($at)
    mfhi1      $v0
    lui        $at, %hi(D_00241DC8)
    sd         $v0, %lo(D_00241DC8)($at)
    mflo       $v0
    lui        $at, %hi(D_00241DD0)
    sd         $v0, %lo(D_00241DD0)($at)
    mflo1      $v0
    lui        $at, %hi(D_00241DD8)
    sd         $v0, %lo(D_00241DD8)($at)
    mfsa       $v0
    lui        $at, %hi(D_00241DE0)
    sd         $v0, %lo(D_00241DE0)($at)
    mfc0       $a0, $12
    mfc0       $a1, $13
    mfc0       $a2, $14
    mfc0       $a3, $8
    lui        $t0, %hi(D_00241BC0)
    addiu      $t0, $t0, %lo(D_00241BC0)
    lui        $at, %hi(D_00241DE8)
    sw         $a2, %lo(D_00241DE8)($at)
    lui        $at, %hi(D_0011D140)
    addiu      $at, $at, %lo(D_0011D140)
    mtc0       $at, $14
    sync.p
    mfc0       $at, $12
    addiu      $v0, $zero, -0x2
    and        $at, $at, $v0
    mtc0       $at, $12
    sync.p
    eret
.size func_0011D040, . - func_0011D040

.section .text.D_0011D140, "ax"
.align 2
.globl D_0011D140
.type D_0011D140, @function
D_0011D140:  # 0x0011D0C0
    lui        $at, %hi(_kTLBRefillHandler)
    lw         $at, %lo(_kTLBRefillHandler)($at)
    lui        $sp, %hi(D_00241BC0)
    jalr       $at
    addiu     $sp, $sp, %lo(D_00241BC0)
    addiu      $v1, $zero, -0x54
    syscall    0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mfc0       $at, $12
    addiu      $k0, $zero, -0x1C
    and        $at, $at, $k0
    mtc0       $at, $12
    sync.p
    lui        $v0, %hi(D_00241DE8)
    lw         $v0, %lo(D_00241DE8)($v0)
    mtc0       $v0, $14
    sync.p
    lui        $v0, %hi(D_00241DC0)
    ld         $v0, %lo(D_00241DC0)($v0)
    mthi       $v0
    lui        $v0, %hi(D_00241DC8)
    ld         $v0, %lo(D_00241DC8)($v0)
    mthi1      $v0
    lui        $v0, %hi(D_00241DD0)
    ld         $v0, %lo(D_00241DD0)($v0)
    mtlo       $v0
    lui        $v0, %hi(D_00241DD8)
    ld         $v0, %lo(D_00241DD8)($v0)
    mtlo1      $v0
    lui        $v0, %hi(D_00241DE0)
    ld         $v0, %lo(D_00241DE0)($v0)
    mtsa       $v0
    sync.p
    lui        $k0, %hi(D_00241BC0)
    addiu      $k0, $k0, %lo(D_00241BC0)
    lq         $at, 0x10($k0)
    lq         $v0, 0x20($k0)
    lq         $v1, 0x30($k0)
    lq         $a0, 0x40($k0)
    lq         $a1, 0x50($k0)
    lq         $a2, 0x60($k0)
    lq         $a3, 0x70($k0)
    lq         $t0, 0x80($k0)
    lq         $t1, 0x90($k0)
    lq         $t2, 0xA0($k0)
    lq         $t3, 0xB0($k0)
    lq         $t4, 0xC0($k0)
    lq         $t5, 0xD0($k0)
    lq         $t6, 0xE0($k0)
    lq         $t7, 0xF0($k0)
    lq         $s0, 0x100($k0)
    lq         $s1, 0x110($k0)
    lq         $s2, 0x120($k0)
    lq         $s3, 0x130($k0)
    lq         $s4, 0x140($k0)
    lq         $s5, 0x150($k0)
    lq         $s6, 0x160($k0)
    lq         $s7, 0x170($k0)
    lq         $t8, 0x180($k0)
    lq         $t9, 0x190($k0)
    lq         $gp, 0x1C0($k0)
    lq         $sp, 0x1D0($k0)
    lq         $fp, 0x1E0($k0)
    lq         $ra, 0x1F0($k0)
    mfc0       $k0, $12
    ori        $k0, $k0, 0x13
    mtc0       $k0, $12
    sync.p
    eret
.size D_0011D140, . - D_0011D140

.section .text.D_0011D280, "ax"
.align 2
.globl D_0011D280
.type D_0011D280, @function
D_0011D280:  # 0x0011D200
    lui        $k0, %hi(D_00241BC0)
    addiu      $k0, $k0, %lo(D_00241BC0)
    sq         $at, 0x10($k0)
    sq         $v0, 0x20($k0)
    sq         $v1, 0x30($k0)
    sq         $a0, 0x40($k0)
    sq         $a1, 0x50($k0)
    sq         $a2, 0x60($k0)
    sq         $a3, 0x70($k0)
    sq         $t0, 0x80($k0)
    sq         $t1, 0x90($k0)
    sq         $t2, 0xA0($k0)
    sq         $t3, 0xB0($k0)
    sq         $t4, 0xC0($k0)
    sq         $t5, 0xD0($k0)
    sq         $t6, 0xE0($k0)
    sq         $t7, 0xF0($k0)
    sq         $s0, 0x100($k0)
    sq         $s1, 0x110($k0)
    sq         $s2, 0x120($k0)
    sq         $s3, 0x130($k0)
    sq         $s4, 0x140($k0)
    sq         $s5, 0x150($k0)
    sq         $s6, 0x160($k0)
    sq         $s7, 0x170($k0)
    sq         $t8, 0x180($k0)
    sq         $t9, 0x190($k0)
    sq         $gp, 0x1C0($k0)
    sq         $sp, 0x1D0($k0)
    sq         $fp, 0x1E0($k0)
    sq         $ra, 0x1F0($k0)
    mfhi       $v0
    lui        $at, %hi(D_00241DC0)
    sd         $v0, %lo(D_00241DC0)($at)
    mfhi1      $v0
    lui        $at, %hi(D_00241DC8)
    sd         $v0, %lo(D_00241DC8)($at)
    mflo       $v0
    lui        $at, %hi(D_00241DD0)
    sd         $v0, %lo(D_00241DD0)($at)
    mflo1      $v0
    lui        $at, %hi(D_00241DD8)
    sd         $v0, %lo(D_00241DD8)($at)
    mfsa       $v0
    lui        $at, %hi(D_00241DE0)
    sd         $v0, %lo(D_00241DE0)($at)
    mfc0       $a0, $12
    mfc0       $a1, $13
    mfc0       $a2, $14
    mfc0       $a3, $8
    mfc0       $t0, $23
    lui        $t1, %hi(D_00241BC0)
    addiu      $t1, $t1, %lo(D_00241BC0)
    lui        $at, %hi(D_0011D37C)
    addiu      $at, $at, %lo(D_0011D37C)
    mtc0       $at, $14
    sync.p
    mfc0       $at, $12
    addiu      $v0, $zero, -0x2
    and        $at, $at, $v0
    mtc0       $at, $12
    sync.p
    eret
.size D_0011D280, . - D_0011D280
