# The program's start code (`_start`): it runs before any C, sets up the registers and the stack and calls
# the C start-up. Sony's SDK ships it in assembly (crt0).
# Written in assembly in the original program (no C ever existed), so they are kept as assembly here.
# Each function has its own section, placed at its address by tools/build.py like the C functions.

.set noat
.set noreorder

.section .text._start, "ax"
.align 2
.globl _start
.type _start, @function
_start:  # 0x00100008
    padduw     $at, $zero, $zero
    padduw     $v0, $zero, $zero
    padduw     $v1, $zero, $zero
    padduw     $a0, $zero, $zero
    padduw     $a1, $zero, $zero
    padduw     $a2, $zero, $zero
    padduw     $a3, $zero, $zero
    padduw     $t0, $zero, $zero
    padduw     $t1, $zero, $zero
    padduw     $t2, $zero, $zero
    padduw     $t3, $zero, $zero
    padduw     $t4, $zero, $zero
    padduw     $t5, $zero, $zero
    padduw     $t6, $zero, $zero
    padduw     $t7, $zero, $zero
    padduw     $s0, $zero, $zero
    padduw     $s1, $zero, $zero
    padduw     $s2, $zero, $zero
    padduw     $s3, $zero, $zero
    padduw     $s4, $zero, $zero
    padduw     $s5, $zero, $zero
    padduw     $s6, $zero, $zero
    padduw     $s7, $zero, $zero
    padduw     $t8, $zero, $zero
    padduw     $t9, $zero, $zero
    padduw     $gp, $zero, $zero
    padduw     $sp, $zero, $zero
    padduw     $fp, $zero, $zero
    padduw     $ra, $zero, $zero
    mthi       $zero
    mthi1      $zero
    mtlo       $zero
    mtlo1      $zero
    mtsah      $zero, 0x0
    mtc1       $zero, $f0
    mtc1       $zero, $f1
    mtc1       $zero, $f2
    mtc1       $zero, $f3
    mtc1       $zero, $f4
    mtc1       $zero, $f5
    mtc1       $zero, $f6
    mtc1       $zero, $f7
    mtc1       $zero, $f8
    mtc1       $zero, $f9
    mtc1       $zero, $f10
    mtc1       $zero, $f11
    mtc1       $zero, $f12
    mtc1       $zero, $f13
    mtc1       $zero, $f14
    mtc1       $zero, $f15
    mtc1       $zero, $f16
    mtc1       $zero, $f17
    mtc1       $zero, $f18
    mtc1       $zero, $f19
    mtc1       $zero, $f20
    mtc1       $zero, $f21
    mtc1       $zero, $f22
    mtc1       $zero, $f23
    mtc1       $zero, $f24
    mtc1       $zero, $f25
    mtc1       $zero, $f26
    mtc1       $zero, $f27
    mtc1       $zero, $f28
    mtc1       $zero, $f29
    mtc1       $zero, $f30
    mtc1       $zero, $f31
    adda.s     $f0, $f1
    sync.p
    ctc1       $zero, $31
    lui        $v0, %hi(adxt)
    lui        $v1, %hi(D_008B9180)
    addiu      $v0, $v0, %lo(adxt)
    addiu      $v1, $v1, %lo(D_008B9180)
.size _start, . - _start
