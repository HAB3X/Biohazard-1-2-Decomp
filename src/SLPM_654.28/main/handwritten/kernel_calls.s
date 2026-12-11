# Sony's kernel call stubs: each puts a call number in $v1 and executes `syscall`. libkernl ships them in
# assembly; the names are libkernl's (the kernel call numbers match PS2SDK's syscallnr.h).
# Written in assembly in the original program (no C ever existed), so they are kept as assembly here.
# Each function has its own section, placed at its address by tools/build.py like the C functions.

.set noat
.set noreorder

.section .text.thread_exit_syscall_with_embedded_cdvd_callback_registration_entry_candidate, "ax"
.align 2
.globl thread_exit_syscall_with_embedded_cdvd_callback_registration_entry_candidate
.type thread_exit_syscall_with_embedded_cdvd_callback_registration_entry_candidate, @function
thread_exit_syscall_with_embedded_cdvd_callback_registration_entry_candidate:  # 0x00100220
    addiu      $v1, $zero, 0x23
    syscall    0
.size thread_exit_syscall_with_embedded_cdvd_callback_registration_entry_candidate, . - thread_exit_syscall_with_embedded_cdvd_callback_registration_entry_candidate

.section .text._GetGsDxDyOffset, "ax"
.align 2
.globl _GetGsDxDyOffset
.type _GetGsDxDyOffset, @function
_GetGsDxDyOffset:  # 0x00112550
    addiu      $v1, $zero, 0x80
    syscall    0
    jr         $ra
    nop
.size _GetGsDxDyOffset, . - _GetGsDxDyOffset

.section .text.RFU000_FullReset, "ax"
.align 2
.globl RFU000_FullReset
.type RFU000_FullReset, @function
RFU000_FullReset:  # 0x00113F40
    addiu      $v1, $zero, 0x0
    syscall    0
    jr         $ra
    nop
.size RFU000_FullReset, . - RFU000_FullReset

.section .text.ResetEE, "ax"
.align 2
.globl ResetEE
.type ResetEE, @function
ResetEE:  # 0x00113F50
    addiu      $v1, $zero, 0x1
    syscall    0
    jr         $ra
    nop
.size ResetEE, . - ResetEE

.section .text.SetGsCrt, "ax"
.align 2
.globl SetGsCrt
.type SetGsCrt, @function
SetGsCrt:  # 0x00113F60
    addiu      $v1, $zero, 0x2
    syscall    0
    jr         $ra
    nop
.size SetGsCrt, . - SetGsCrt

.section .text.RFU003, "ax"
.align 2
.globl RFU003
.type RFU003, @function
RFU003:  # 0x00113F70
    addiu      $v1, $zero, 0x3
    syscall    0
    jr         $ra
    nop
.size RFU003, . - RFU003

.section .text._Exit, "ax"
.align 2
.globl _Exit
.type _Exit, @function
_Exit:  # 0x00113F80
    addiu      $v1, $zero, 0x4
    syscall    0
    jr         $ra
    nop
.size _Exit, . - _Exit

.section .text.RFU005, "ax"
.align 2
.globl RFU005
.type RFU005, @function
RFU005:  # 0x00113F90
    addiu      $v1, $zero, 0x5
    syscall    0
    jr         $ra
    nop
.size RFU005, . - RFU005

.section .text._LoadExecPS2, "ax"
.align 2
.globl _LoadExecPS2
.type _LoadExecPS2, @function
_LoadExecPS2:  # 0x00113FA0
    addiu      $v1, $zero, 0x6
    syscall    0
    jr         $ra
    nop
.size _LoadExecPS2, . - _LoadExecPS2

.section .text._ExecPS2, "ax"
.align 2
.globl _ExecPS2
.type _ExecPS2, @function
_ExecPS2:  # 0x00113FB0
    addiu      $v1, $zero, 0x7
    syscall    0
    jr         $ra
    nop
.size _ExecPS2, . - _ExecPS2

.section .text.RFU008, "ax"
.align 2
.globl RFU008
.type RFU008, @function
RFU008:  # 0x00113FC0
    addiu      $v1, $zero, 0x8
    syscall    0
    jr         $ra
    nop
.size RFU008, . - RFU008

.section .text.RFU009, "ax"
.align 2
.globl RFU009
.type RFU009, @function
RFU009:  # 0x00113FD0
    addiu      $v1, $zero, 0x9
    syscall    0
    jr         $ra
    nop
.size RFU009, . - RFU009

.section .text.AddSbusIntcHandler, "ax"
.align 2
.globl AddSbusIntcHandler
.type AddSbusIntcHandler, @function
AddSbusIntcHandler:  # 0x00113FE0
    addiu      $v1, $zero, 0xA
    syscall    0
    jr         $ra
    nop
.size AddSbusIntcHandler, . - AddSbusIntcHandler

.section .text.RemoveSbusIntcHandler, "ax"
.align 2
.globl RemoveSbusIntcHandler
.type RemoveSbusIntcHandler, @function
RemoveSbusIntcHandler:  # 0x00113FF0
    addiu      $v1, $zero, 0xB
    syscall    0
    jr         $ra
    nop
.size RemoveSbusIntcHandler, . - RemoveSbusIntcHandler

.section .text.Interrupt2Iop, "ax"
.align 2
.globl Interrupt2Iop
.type Interrupt2Iop, @function
Interrupt2Iop:  # 0x00114000
    addiu      $v1, $zero, 0xC
    syscall    0
    jr         $ra
    nop
.size Interrupt2Iop, . - Interrupt2Iop

.section .text.SetVTLBRefillHandler, "ax"
.align 2
.globl SetVTLBRefillHandler
.type SetVTLBRefillHandler, @function
SetVTLBRefillHandler:  # 0x00114010
    addiu      $v1, $zero, 0xD
    syscall    0
    jr         $ra
    nop
.size SetVTLBRefillHandler, . - SetVTLBRefillHandler

.section .text.SetVCommonHandler, "ax"
.align 2
.globl SetVCommonHandler
.type SetVCommonHandler, @function
SetVCommonHandler:  # 0x00114020
    addiu      $v1, $zero, 0xE
    syscall    0
    jr         $ra
    nop
.size SetVCommonHandler, . - SetVCommonHandler

.section .text.SetVInterruptHandler, "ax"
.align 2
.globl SetVInterruptHandler
.type SetVInterruptHandler, @function
SetVInterruptHandler:  # 0x00114030
    addiu      $v1, $zero, 0xF
    syscall    0
    jr         $ra
    nop
.size SetVInterruptHandler, . - SetVInterruptHandler

.section .text.AddIntcHandler, "ax"
.align 2
.globl AddIntcHandler
.type AddIntcHandler, @function
AddIntcHandler:  # 0x00114040
    addiu      $v1, $zero, 0x10
    syscall    0
    jr         $ra
    nop
.size AddIntcHandler, . - AddIntcHandler

.section .text.AddIntcHandler2, "ax"
.align 2
.globl AddIntcHandler2
.type AddIntcHandler2, @function
AddIntcHandler2:  # 0x00114050
    addiu      $v1, $zero, 0x10
    syscall    0
    jr         $ra
    nop
.size AddIntcHandler2, . - AddIntcHandler2

.section .text.RemoveIntcHandler, "ax"
.align 2
.globl RemoveIntcHandler
.type RemoveIntcHandler, @function
RemoveIntcHandler:  # 0x00114060
    addiu      $v1, $zero, 0x11
    syscall    0
    jr         $ra
    nop
.size RemoveIntcHandler, . - RemoveIntcHandler

.section .text.AddDmacHandler, "ax"
.align 2
.globl AddDmacHandler
.type AddDmacHandler, @function
AddDmacHandler:  # 0x00114070
    addiu      $v1, $zero, 0x12
    syscall    0
    jr         $ra
    nop
.size AddDmacHandler, . - AddDmacHandler

.section .text.AddDmacHandler2, "ax"
.align 2
.globl AddDmacHandler2
.type AddDmacHandler2, @function
AddDmacHandler2:  # 0x00114080
    addiu      $v1, $zero, 0x12
    syscall    0
    jr         $ra
    nop
.size AddDmacHandler2, . - AddDmacHandler2

.section .text.RemoveDmacHandler, "ax"
.align 2
.globl RemoveDmacHandler
.type RemoveDmacHandler, @function
RemoveDmacHandler:  # 0x00114090
    addiu      $v1, $zero, 0x13
    syscall    0
    jr         $ra
    nop
.size RemoveDmacHandler, . - RemoveDmacHandler

.section .text._EnableIntc, "ax"
.align 2
.globl _EnableIntc
.type _EnableIntc, @function
_EnableIntc:  # 0x001140A0
    addiu      $v1, $zero, 0x14
    syscall    0
    jr         $ra
    nop
.size _EnableIntc, . - _EnableIntc

.section .text._DisableIntc, "ax"
.align 2
.globl _DisableIntc
.type _DisableIntc, @function
_DisableIntc:  # 0x001140B0
    addiu      $v1, $zero, 0x15
    syscall    0
    jr         $ra
    nop
.size _DisableIntc, . - _DisableIntc

.section .text._EnableDmac, "ax"
.align 2
.globl _EnableDmac
.type _EnableDmac, @function
_EnableDmac:  # 0x001140C0
    addiu      $v1, $zero, 0x16
    syscall    0
    jr         $ra
    nop
.size _EnableDmac, . - _EnableDmac

.section .text._DisableDmac, "ax"
.align 2
.globl _DisableDmac
.type _DisableDmac, @function
_DisableDmac:  # 0x001140D0
    addiu      $v1, $zero, 0x17
    syscall    0
    jr         $ra
    nop
.size _DisableDmac, . - _DisableDmac

.section .text.SetAlarm, "ax"
.align 2
.globl SetAlarm
.type SetAlarm, @function
SetAlarm:  # 0x001140E0
    addiu      $v1, $zero, 0xFC
    syscall    0
    jr         $ra
    nop
.size SetAlarm, . - SetAlarm

.section .text.ReleaseAlarm, "ax"
.align 2
.globl ReleaseAlarm
.type ReleaseAlarm, @function
ReleaseAlarm:  # 0x001140F0
    addiu      $v1, $zero, 0xFD
    syscall    0
    jr         $ra
    nop
.size ReleaseAlarm, . - ReleaseAlarm

.section .text._iEnableIntc, "ax"
.align 2
.globl _iEnableIntc
.type _iEnableIntc, @function
_iEnableIntc:  # 0x00114100
    addiu      $v1, $zero, -0x1A
    syscall    0
    jr         $ra
    nop
.size _iEnableIntc, . - _iEnableIntc

.section .text._iDisableIntc, "ax"
.align 2
.globl _iDisableIntc
.type _iDisableIntc, @function
_iDisableIntc:  # 0x00114110
    addiu      $v1, $zero, -0x1B
    syscall    0
    jr         $ra
    nop
.size _iDisableIntc, . - _iDisableIntc

.section .text._iEnableDmac, "ax"
.align 2
.globl _iEnableDmac
.type _iEnableDmac, @function
_iEnableDmac:  # 0x00114120
    addiu      $v1, $zero, -0x1C
    syscall    0
    jr         $ra
    nop
.size _iEnableDmac, . - _iEnableDmac

.section .text._iDisableDmac, "ax"
.align 2
.globl _iDisableDmac
.type _iDisableDmac, @function
_iDisableDmac:  # 0x00114130
    addiu      $v1, $zero, -0x1D
    syscall    0
    jr         $ra
    nop
.size _iDisableDmac, . - _iDisableDmac

.section .text.iSetAlarm, "ax"
.align 2
.globl iSetAlarm
.type iSetAlarm, @function
iSetAlarm:  # 0x00114140
    addiu      $v1, $zero, -0xFE
    syscall    0
    jr         $ra
    nop
.size iSetAlarm, . - iSetAlarm

.section .text.iReleaseAlarm, "ax"
.align 2
.globl iReleaseAlarm
.type iReleaseAlarm, @function
iReleaseAlarm:  # 0x00114150
    addiu      $v1, $zero, -0xFF
    syscall    0
    jr         $ra
    nop
.size iReleaseAlarm, . - iReleaseAlarm

.section .text.CreateThread, "ax"
.align 2
.globl CreateThread
.type CreateThread, @function
CreateThread:  # 0x00114160
    addiu      $v1, $zero, 0x20
    syscall    0
    jr         $ra
    nop
.size CreateThread, . - CreateThread

.section .text.DeleteThread, "ax"
.align 2
.globl DeleteThread
.type DeleteThread, @function
DeleteThread:  # 0x00114170
    addiu      $v1, $zero, 0x21
    syscall    0
    jr         $ra
    nop
.size DeleteThread, . - DeleteThread

.section .text.StartThread, "ax"
.align 2
.globl StartThread
.type StartThread, @function
StartThread:  # 0x00114180
    addiu      $v1, $zero, 0x22
    syscall    0
    jr         $ra
    nop
.size StartThread, . - StartThread

.section .text.ExitThread, "ax"
.align 2
.globl ExitThread
.type ExitThread, @function
ExitThread:  # 0x00114190
    addiu      $v1, $zero, 0x23
    syscall    0
    jr         $ra
    nop
.size ExitThread, . - ExitThread

.section .text.ExitDeleteThread, "ax"
.align 2
.globl ExitDeleteThread
.type ExitDeleteThread, @function
ExitDeleteThread:  # 0x001141A0
    addiu      $v1, $zero, 0x24
    syscall    0
    jr         $ra
    nop
.size ExitDeleteThread, . - ExitDeleteThread

.section .text.TerminateThread, "ax"
.align 2
.globl TerminateThread
.type TerminateThread, @function
TerminateThread:  # 0x001141B0
    addiu      $v1, $zero, 0x25
    syscall    0
    jr         $ra
    nop
.size TerminateThread, . - TerminateThread

.section .text.iTerminateThread, "ax"
.align 2
.globl iTerminateThread
.type iTerminateThread, @function
iTerminateThread:  # 0x001141C0
    addiu      $v1, $zero, -0x26
    syscall    0
    jr         $ra
    nop
.size iTerminateThread, . - iTerminateThread

.section .text.DisableDispatchThread, "ax"
.align 2
.globl DisableDispatchThread
.type DisableDispatchThread, @function
DisableDispatchThread:  # 0x001141D0
    addiu      $v1, $zero, 0x27
    syscall    0
    jr         $ra
    nop
.size DisableDispatchThread, . - DisableDispatchThread

.section .text.EnableDispatchThread, "ax"
.align 2
.globl EnableDispatchThread
.type EnableDispatchThread, @function
EnableDispatchThread:  # 0x001141E0
    addiu      $v1, $zero, 0x28
    syscall    0
    jr         $ra
    nop
.size EnableDispatchThread, . - EnableDispatchThread

.section .text.ChangeThreadPriority, "ax"
.align 2
.globl ChangeThreadPriority
.type ChangeThreadPriority, @function
ChangeThreadPriority:  # 0x001141F0
    addiu      $v1, $zero, 0x29
    syscall    0
    jr         $ra
    nop
.size ChangeThreadPriority, . - ChangeThreadPriority

.section .text.iChangeThreadPriority, "ax"
.align 2
.globl iChangeThreadPriority
.type iChangeThreadPriority, @function
iChangeThreadPriority:  # 0x00114200
    addiu      $v1, $zero, -0x2A
    syscall    0
    jr         $ra
    nop
.size iChangeThreadPriority, . - iChangeThreadPriority

.section .text.RotateThreadReadyQueue, "ax"
.align 2
.globl RotateThreadReadyQueue
.type RotateThreadReadyQueue, @function
RotateThreadReadyQueue:  # 0x00114210
    addiu      $v1, $zero, 0x2B
    syscall    0
    jr         $ra
    nop
.size RotateThreadReadyQueue, . - RotateThreadReadyQueue

.section .text.iRotateThreadReadyQueue, "ax"
.align 2
.globl iRotateThreadReadyQueue
.type iRotateThreadReadyQueue, @function
iRotateThreadReadyQueue:  # 0x00114220
    addiu      $v1, $zero, -0x2C
    syscall    0
    jr         $ra
    nop
.size iRotateThreadReadyQueue, . - iRotateThreadReadyQueue

.section .text.ReleaseWaitThread, "ax"
.align 2
.globl ReleaseWaitThread
.type ReleaseWaitThread, @function
ReleaseWaitThread:  # 0x00114230
    addiu      $v1, $zero, 0x2D
    syscall    0
    jr         $ra
    nop
.size ReleaseWaitThread, . - ReleaseWaitThread

.section .text.iReleaseWaitThread, "ax"
.align 2
.globl iReleaseWaitThread
.type iReleaseWaitThread, @function
iReleaseWaitThread:  # 0x00114240
    addiu      $v1, $zero, -0x2E
    syscall    0
    jr         $ra
    nop
.size iReleaseWaitThread, . - iReleaseWaitThread

.section .text.GetThreadId, "ax"
.align 2
.globl GetThreadId
.type GetThreadId, @function
GetThreadId:  # 0x00114250
    addiu      $v1, $zero, 0x2F
    syscall    0
    jr         $ra
    nop
.size GetThreadId, . - GetThreadId

.section .text.ReferThreadStatus, "ax"
.align 2
.globl ReferThreadStatus
.type ReferThreadStatus, @function
ReferThreadStatus:  # 0x00114260
    addiu      $v1, $zero, 0x30
    syscall    0
    jr         $ra
    nop
.size ReferThreadStatus, . - ReferThreadStatus

.section .text.iReferThreadStatus, "ax"
.align 2
.globl iReferThreadStatus
.type iReferThreadStatus, @function
iReferThreadStatus:  # 0x00114270
    addiu      $v1, $zero, -0x31
    syscall    0
    jr         $ra
    nop
.size iReferThreadStatus, . - iReferThreadStatus

.section .text.SleepThread, "ax"
.align 2
.globl SleepThread
.type SleepThread, @function
SleepThread:  # 0x00114280
    addiu      $v1, $zero, 0x32
    syscall    0
    jr         $ra
    nop
.size SleepThread, . - SleepThread

.section .text.WakeupThread, "ax"
.align 2
.globl WakeupThread
.type WakeupThread, @function
WakeupThread:  # 0x00114290
    addiu      $v1, $zero, 0x33
    syscall    0
    jr         $ra
    nop
.size WakeupThread, . - WakeupThread

.section .text.iWakeupThread, "ax"
.align 2
.globl iWakeupThread
.type iWakeupThread, @function
iWakeupThread:  # 0x001142A0
    addiu      $v1, $zero, -0x34
    syscall    0
    jr         $ra
    nop
.size iWakeupThread, . - iWakeupThread

.section .text.CancelWakeupThread, "ax"
.align 2
.globl CancelWakeupThread
.type CancelWakeupThread, @function
CancelWakeupThread:  # 0x001142B0
    addiu      $v1, $zero, 0x35
    syscall    0
    jr         $ra
    nop
.size CancelWakeupThread, . - CancelWakeupThread

.section .text.iCancelWakeupThread, "ax"
.align 2
.globl iCancelWakeupThread
.type iCancelWakeupThread, @function
iCancelWakeupThread:  # 0x001142C0
    addiu      $v1, $zero, -0x36
    syscall    0
    jr         $ra
    nop
.size iCancelWakeupThread, . - iCancelWakeupThread

.section .text.SuspendThread, "ax"
.align 2
.globl SuspendThread
.type SuspendThread, @function
SuspendThread:  # 0x001142D0
    addiu      $v1, $zero, 0x37
    syscall    0
    jr         $ra
    nop
.size SuspendThread, . - SuspendThread

.section .text.iSuspendThread, "ax"
.align 2
.globl iSuspendThread
.type iSuspendThread, @function
iSuspendThread:  # 0x001142E0
    addiu      $v1, $zero, -0x38
    syscall    0
    jr         $ra
    nop
.size iSuspendThread, . - iSuspendThread

.section .text.ResumeThread, "ax"
.align 2
.globl ResumeThread
.type ResumeThread, @function
ResumeThread:  # 0x001142F0
    addiu      $v1, $zero, 0x39
    syscall    0
    jr         $ra
    nop
.size ResumeThread, . - ResumeThread

.section .text.iResumeThread, "ax"
.align 2
.globl iResumeThread
.type iResumeThread, @function
iResumeThread:  # 0x00114300
    addiu      $v1, $zero, -0x3A
    syscall    0
    jr         $ra
    nop
.size iResumeThread, . - iResumeThread

.section .text.JoinThread, "ax"
.align 2
.globl JoinThread
.type JoinThread, @function
JoinThread:  # 0x00114310
    addiu      $v1, $zero, 0x3B
    syscall    0
    jr         $ra
    nop
.size JoinThread, . - JoinThread

.section .text.RFU060, "ax"
.align 2
.globl RFU060
.type RFU060, @function
RFU060:  # 0x00114320
    addiu      $v1, $zero, 0x3C
    syscall    0
    jr         $ra
    nop
.size RFU060, . - RFU060

.section .text.RFU061, "ax"
.align 2
.globl RFU061
.type RFU061, @function
RFU061:  # 0x00114330
    addiu      $v1, $zero, 0x3D
    syscall    0
    jr         $ra
    nop
.size RFU061, . - RFU061

.section .text.EndOfHeap, "ax"
.align 2
.globl EndOfHeap
.type EndOfHeap, @function
EndOfHeap:  # 0x00114340
    addiu      $v1, $zero, 0x3E
    syscall    0
    jr         $ra
    nop
.size EndOfHeap, . - EndOfHeap

.section .text.RFU063, "ax"
.align 2
.globl RFU063
.type RFU063, @function
RFU063:  # 0x00114350
    addiu      $v1, $zero, 0x3F
    syscall    0
    jr         $ra
    nop
.size RFU063, . - RFU063

.section .text.CreateSema, "ax"
.align 2
.globl CreateSema
.type CreateSema, @function
CreateSema:  # 0x00114360
    addiu      $v1, $zero, 0x40
    syscall    0
    jr         $ra
    nop
.size CreateSema, . - CreateSema

.section .text.DeleteSema, "ax"
.align 2
.globl DeleteSema
.type DeleteSema, @function
DeleteSema:  # 0x00114370
    addiu      $v1, $zero, 0x41
    syscall    0
    jr         $ra
    nop
.size DeleteSema, . - DeleteSema

.section .text.SignalSema, "ax"
.align 2
.globl SignalSema
.type SignalSema, @function
SignalSema:  # 0x00114380
    addiu      $v1, $zero, 0x42
    syscall    0
    jr         $ra
    nop
.size SignalSema, . - SignalSema

.section .text.iSignalSema, "ax"
.align 2
.globl iSignalSema
.type iSignalSema, @function
iSignalSema:  # 0x00114390
    addiu      $v1, $zero, -0x43
    syscall    0
    jr         $ra
    nop
.size iSignalSema, . - iSignalSema

.section .text.WaitSema, "ax"
.align 2
.globl WaitSema
.type WaitSema, @function
WaitSema:  # 0x001143A0
    addiu      $v1, $zero, 0x44
    syscall    0
    jr         $ra
    nop
.size WaitSema, . - WaitSema

.section .text.PollSema, "ax"
.align 2
.globl PollSema
.type PollSema, @function
PollSema:  # 0x001143B0
    addiu      $v1, $zero, 0x45
    syscall    0
    jr         $ra
    nop
.size PollSema, . - PollSema

.section .text.iPollSema, "ax"
.align 2
.globl iPollSema
.type iPollSema, @function
iPollSema:  # 0x001143C0
    addiu      $v1, $zero, -0x46
    syscall    0
    jr         $ra
    nop
.size iPollSema, . - iPollSema

.section .text.ReferSemaStatus, "ax"
.align 2
.globl ReferSemaStatus
.type ReferSemaStatus, @function
ReferSemaStatus:  # 0x001143D0
    addiu      $v1, $zero, 0x47
    syscall    0
    jr         $ra
    nop
.size ReferSemaStatus, . - ReferSemaStatus

.section .text.iReferSemaStatus, "ax"
.align 2
.globl iReferSemaStatus
.type iReferSemaStatus, @function
iReferSemaStatus:  # 0x001143E0
    addiu      $v1, $zero, -0x48
    syscall    0
    jr         $ra
    nop
.size iReferSemaStatus, . - iReferSemaStatus

.section .text.RFU073, "ax"
.align 2
.globl RFU073
.type RFU073, @function
RFU073:  # 0x001143F0
    addiu      $v1, $zero, 0x49
    syscall    0
    jr         $ra
    nop
.size RFU073, . - RFU073

.section .text.SetOsdConfigParam, "ax"
.align 2
.globl SetOsdConfigParam
.type SetOsdConfigParam, @function
SetOsdConfigParam:  # 0x00114400
    addiu      $v1, $zero, 0x4A
    syscall    0
    jr         $ra
    nop
.size SetOsdConfigParam, . - SetOsdConfigParam

.section .text.GetOsdConfigParam, "ax"
.align 2
.globl GetOsdConfigParam
.type GetOsdConfigParam, @function
GetOsdConfigParam:  # 0x00114410
    addiu      $v1, $zero, 0x4B
    syscall    0
    jr         $ra
    nop
.size GetOsdConfigParam, . - GetOsdConfigParam

.section .text.GetGsHParam, "ax"
.align 2
.globl GetGsHParam
.type GetGsHParam, @function
GetGsHParam:  # 0x00114420
    addiu      $v1, $zero, 0x4C
    syscall    0
    jr         $ra
    nop
.size GetGsHParam, . - GetGsHParam

.section .text.GetGsVParam, "ax"
.align 2
.globl GetGsVParam
.type GetGsVParam, @function
GetGsVParam:  # 0x00114430
    addiu      $v1, $zero, 0x4D
    syscall    0
    jr         $ra
    nop
.size GetGsVParam, . - GetGsVParam

.section .text.SetGsHParam, "ax"
.align 2
.globl SetGsHParam
.type SetGsHParam, @function
SetGsHParam:  # 0x00114440
    addiu      $v1, $zero, 0x4E
    syscall    0
    jr         $ra
    nop
.size SetGsHParam, . - SetGsHParam

.section .text.SetGsVParam, "ax"
.align 2
.globl SetGsVParam
.type SetGsVParam, @function
SetGsVParam:  # 0x00114450
    addiu      $v1, $zero, 0x4F
    syscall    0
    jr         $ra
    nop
.size SetGsVParam, . - SetGsVParam

.section .text.RFU080_CreateEventFlag, "ax"
.align 2
.globl RFU080_CreateEventFlag
.type RFU080_CreateEventFlag, @function
RFU080_CreateEventFlag:  # 0x00114460
    addiu      $v1, $zero, 0x50
    syscall    0
    jr         $ra
    nop
.size RFU080_CreateEventFlag, . - RFU080_CreateEventFlag

.section .text.RFU081_DeleteEventFlag, "ax"
.align 2
.globl RFU081_DeleteEventFlag
.type RFU081_DeleteEventFlag, @function
RFU081_DeleteEventFlag:  # 0x00114470
    addiu      $v1, $zero, 0x51
    syscall    0
    jr         $ra
    nop
.size RFU081_DeleteEventFlag, . - RFU081_DeleteEventFlag

.section .text.RFU082_SetEventFlag, "ax"
.align 2
.globl RFU082_SetEventFlag
.type RFU082_SetEventFlag, @function
RFU082_SetEventFlag:  # 0x00114480
    addiu      $v1, $zero, 0x52
    syscall    0
    jr         $ra
    nop
.size RFU082_SetEventFlag, . - RFU082_SetEventFlag

.section .text.RFU083_iSetEventFlag, "ax"
.align 2
.globl RFU083_iSetEventFlag
.type RFU083_iSetEventFlag, @function
RFU083_iSetEventFlag:  # 0x00114490
    addiu      $v1, $zero, -0x53
    syscall    0
    jr         $ra
    nop
.size RFU083_iSetEventFlag, . - RFU083_iSetEventFlag

.section .text.RFU084_ClearEventFlag, "ax"
.align 2
.globl RFU084_ClearEventFlag
.type RFU084_ClearEventFlag, @function
RFU084_ClearEventFlag:  # 0x001144A0
    addiu      $v1, $zero, 0x54
    syscall    0
    jr         $ra
    nop
.size RFU084_ClearEventFlag, . - RFU084_ClearEventFlag

.section .text.RFU085_iClearEventFlag, "ax"
.align 2
.globl RFU085_iClearEventFlag
.type RFU085_iClearEventFlag, @function
RFU085_iClearEventFlag:  # 0x001144B0
    addiu      $v1, $zero, -0x55
    syscall    0
    jr         $ra
    nop
.size RFU085_iClearEventFlag, . - RFU085_iClearEventFlag

.section .text.RFU086_WaitEvnetFlag, "ax"
.align 2
.globl RFU086_WaitEvnetFlag
.type RFU086_WaitEvnetFlag, @function
RFU086_WaitEvnetFlag:  # 0x001144C0
    addiu      $v1, $zero, 0x56
    syscall    0
    jr         $ra
    nop
.size RFU086_WaitEvnetFlag, . - RFU086_WaitEvnetFlag

.section .text.RFU087_PollEvnetFlag, "ax"
.align 2
.globl RFU087_PollEvnetFlag
.type RFU087_PollEvnetFlag, @function
RFU087_PollEvnetFlag:  # 0x001144D0
    addiu      $v1, $zero, 0x57
    syscall    0
    jr         $ra
    nop
.size RFU087_PollEvnetFlag, . - RFU087_PollEvnetFlag

.section .text.RFU088_iPollEvnetFlag, "ax"
.align 2
.globl RFU088_iPollEvnetFlag
.type RFU088_iPollEvnetFlag, @function
RFU088_iPollEvnetFlag:  # 0x001144E0
    addiu      $v1, $zero, -0x58
    syscall    0
    jr         $ra
    nop
.size RFU088_iPollEvnetFlag, . - RFU088_iPollEvnetFlag

.section .text.RFU089_ReferEventFlagStatus, "ax"
.align 2
.globl RFU089_ReferEventFlagStatus
.type RFU089_ReferEventFlagStatus, @function
RFU089_ReferEventFlagStatus:  # 0x001144F0
    addiu      $v1, $zero, 0x59
    syscall    0
    jr         $ra
    nop
.size RFU089_ReferEventFlagStatus, . - RFU089_ReferEventFlagStatus

.section .text.RFU090_iReferEventFlagStatus, "ax"
.align 2
.globl RFU090_iReferEventFlagStatus
.type RFU090_iReferEventFlagStatus, @function
RFU090_iReferEventFlagStatus:  # 0x00114500
    addiu      $v1, $zero, -0x5A
    syscall    0
    jr         $ra
    nop
.size RFU090_iReferEventFlagStatus, . - RFU090_iReferEventFlagStatus

.section .text.RFU091, "ax"
.align 2
.globl RFU091
.type RFU091, @function
RFU091:  # 0x00114510
    addiu      $v1, $zero, 0x5B
    syscall    0
    jr         $ra
    nop
.size RFU091, . - RFU091

.section .text.EnableIntcHandler, "ax"
.align 2
.globl EnableIntcHandler
.type EnableIntcHandler, @function
EnableIntcHandler:  # 0x00114520
    addiu      $v1, $zero, 0x5C
    syscall    0
    jr         $ra
    nop
.size EnableIntcHandler, . - EnableIntcHandler

.section .text.iEnableIntcHandler, "ax"
.align 2
.globl iEnableIntcHandler
.type iEnableIntcHandler, @function
iEnableIntcHandler:  # 0x00114530
    addiu      $v1, $zero, -0x5C
    syscall    0
    jr         $ra
    nop
.size iEnableIntcHandler, . - iEnableIntcHandler

.section .text.DisableIntcHandler, "ax"
.align 2
.globl DisableIntcHandler
.type DisableIntcHandler, @function
DisableIntcHandler:  # 0x00114540
    addiu      $v1, $zero, 0x5D
    syscall    0
    jr         $ra
    nop
.size DisableIntcHandler, . - DisableIntcHandler

.section .text.iDisableIntcHandler, "ax"
.align 2
.globl iDisableIntcHandler
.type iDisableIntcHandler, @function
iDisableIntcHandler:  # 0x00114550
    addiu      $v1, $zero, -0x5D
    syscall    0
    jr         $ra
    nop
.size iDisableIntcHandler, . - iDisableIntcHandler

.section .text.EnableDmacHandler, "ax"
.align 2
.globl EnableDmacHandler
.type EnableDmacHandler, @function
EnableDmacHandler:  # 0x00114560
    addiu      $v1, $zero, 0x5E
    syscall    0
    jr         $ra
    nop
.size EnableDmacHandler, . - EnableDmacHandler

.section .text.iEnableDmacHandler, "ax"
.align 2
.globl iEnableDmacHandler
.type iEnableDmacHandler, @function
iEnableDmacHandler:  # 0x00114570
    addiu      $v1, $zero, -0x5E
    syscall    0
    jr         $ra
    nop
.size iEnableDmacHandler, . - iEnableDmacHandler

.section .text.DisableDmacHandler, "ax"
.align 2
.globl DisableDmacHandler
.type DisableDmacHandler, @function
DisableDmacHandler:  # 0x00114580
    addiu      $v1, $zero, 0x5F
    syscall    0
    jr         $ra
    nop
.size DisableDmacHandler, . - DisableDmacHandler

.section .text.iDisableDmacHandler, "ax"
.align 2
.globl iDisableDmacHandler
.type iDisableDmacHandler, @function
iDisableDmacHandler:  # 0x00114590
    addiu      $v1, $zero, -0x5F
    syscall    0
    jr         $ra
    nop
.size iDisableDmacHandler, . - iDisableDmacHandler

.section .text.KSeg0, "ax"
.align 2
.globl KSeg0
.type KSeg0, @function
KSeg0:  # 0x001145A0
    addiu      $v1, $zero, 0x60
    syscall    0
    jr         $ra
    nop
.size KSeg0, . - KSeg0

.section .text.EnableCache, "ax"
.align 2
.globl EnableCache
.type EnableCache, @function
EnableCache:  # 0x001145B0
    addiu      $v1, $zero, 0x61
    syscall    0
    jr         $ra
    nop
.size EnableCache, . - EnableCache

.section .text.DisableCache, "ax"
.align 2
.globl DisableCache
.type DisableCache, @function
DisableCache:  # 0x001145C0
    addiu      $v1, $zero, 0x62
    syscall    0
    jr         $ra
    nop
.size DisableCache, . - DisableCache

.section .text.GetCop0, "ax"
.align 2
.globl GetCop0
.type GetCop0, @function
GetCop0:  # 0x001145D0
    addiu      $v1, $zero, 0x63
    syscall    0
    jr         $ra
    nop
.size GetCop0, . - GetCop0

.section .text.FlushCache, "ax"
.align 2
.globl FlushCache
.type FlushCache, @function
FlushCache:  # 0x001145E0
    addiu      $v1, $zero, 0x64
    syscall    0
    jr         $ra
    nop
.size FlushCache, . - FlushCache

.section .text.CpuConfig, "ax"
.align 2
.globl CpuConfig
.type CpuConfig, @function
CpuConfig:  # 0x001145F0
    addiu      $v1, $zero, 0x66
    syscall    0
    jr         $ra
    nop
.size CpuConfig, . - CpuConfig

.section .text.iGetCop0, "ax"
.align 2
.globl iGetCop0
.type iGetCop0, @function
iGetCop0:  # 0x00114600
    addiu      $v1, $zero, -0x67
    syscall    0
    jr         $ra
    nop
.size iGetCop0, . - iGetCop0

.section .text.iFlushCache, "ax"
.align 2
.globl iFlushCache
.type iFlushCache, @function
iFlushCache:  # 0x00114610
    addiu      $v1, $zero, -0x68
    syscall    0
    jr         $ra
    nop
.size iFlushCache, . - iFlushCache

.section .text.iCpuConfig, "ax"
.align 2
.globl iCpuConfig
.type iCpuConfig, @function
iCpuConfig:  # 0x00114620
    addiu      $v1, $zero, -0x6A
    syscall    0
    jr         $ra
    nop
.size iCpuConfig, . - iCpuConfig

.section .text.sceSifStopDma, "ax"
.align 2
.globl sceSifStopDma
.type sceSifStopDma, @function
sceSifStopDma:  # 0x00114630
    addiu      $v1, $zero, 0x6B
    syscall    0
    jr         $ra
    nop
.size sceSifStopDma, . - sceSifStopDma

.section .text.SetCPUTimerHandler, "ax"
.align 2
.globl SetCPUTimerHandler
.type SetCPUTimerHandler, @function
SetCPUTimerHandler:  # 0x00114640
    addiu      $v1, $zero, 0x6C
    syscall    0
    jr         $ra
    nop
.size SetCPUTimerHandler, . - SetCPUTimerHandler

.section .text.SetCPUTimer, "ax"
.align 2
.globl SetCPUTimer
.type SetCPUTimer, @function
SetCPUTimer:  # 0x00114650
    addiu      $v1, $zero, 0x6D
    syscall    0
    jr         $ra
    nop
.size SetCPUTimer, . - SetCPUTimer

.section .text.SetOsdConfigParam2, "ax"
.align 2
.globl SetOsdConfigParam2
.type SetOsdConfigParam2, @function
SetOsdConfigParam2:  # 0x00114660
    addiu      $v1, $zero, 0x6E
    syscall    0
    jr         $ra
    nop
.size SetOsdConfigParam2, . - SetOsdConfigParam2

.section .text.GetOsdConfigParam2, "ax"
.align 2
.globl GetOsdConfigParam2
.type GetOsdConfigParam2, @function
GetOsdConfigParam2:  # 0x00114670
    addiu      $v1, $zero, 0x6F
    syscall    0
    jr         $ra
    nop
.size GetOsdConfigParam2, . - GetOsdConfigParam2

.section .text.GsGetIMR, "ax"
.align 2
.globl GsGetIMR
.type GsGetIMR, @function
GsGetIMR:  # 0x00114680
    addiu      $v1, $zero, 0x70
    syscall    0
    jr         $ra
    nop
.size GsGetIMR, . - GsGetIMR

.section .text.iGsGetIMR, "ax"
.align 2
.globl iGsGetIMR
.type iGsGetIMR, @function
iGsGetIMR:  # 0x00114690
    addiu      $v1, $zero, -0x70
    syscall    0
    jr         $ra
    nop
.size iGsGetIMR, . - iGsGetIMR

.section .text.GsPutIMR, "ax"
.align 2
.globl GsPutIMR
.type GsPutIMR, @function
GsPutIMR:  # 0x001146A0
    addiu      $v1, $zero, 0x71
    syscall    0
    jr         $ra
    nop
.size GsPutIMR, . - GsPutIMR

.section .text.iGsPutIMR, "ax"
.align 2
.globl iGsPutIMR
.type iGsPutIMR, @function
iGsPutIMR:  # 0x001146B0
    addiu      $v1, $zero, -0x71
    syscall    0
    jr         $ra
    nop
.size iGsPutIMR, . - iGsPutIMR

.section .text.SetPgifHandler, "ax"
.align 2
.globl SetPgifHandler
.type SetPgifHandler, @function
SetPgifHandler:  # 0x001146C0
    addiu      $v1, $zero, 0x72
    syscall    0
    jr         $ra
    nop
.size SetPgifHandler, . - SetPgifHandler

.section .text.SetVSyncFlag, "ax"
.align 2
.globl SetVSyncFlag
.type SetVSyncFlag, @function
SetVSyncFlag:  # 0x001146D0
    addiu      $v1, $zero, 0x73
    syscall    0
    jr         $ra
    nop
.size SetVSyncFlag, . - SetVSyncFlag

.section .text.RFU116, "ax"
.align 2
.globl RFU116
.type RFU116, @function
RFU116:  # 0x001146E0
    addiu      $v1, $zero, 0x74
    syscall    0
    jr         $ra
    nop
.size RFU116, . - RFU116

.section .text._print, "ax"
.align 2
.globl _print
.type _print, @function
_print:  # 0x001146F0
    addiu      $v1, $zero, 0x75
    syscall    0
    jr         $ra
    nop
.size _print, . - _print

.section .text.sceSifDmaStat, "ax"
.align 2
.globl sceSifDmaStat
.type sceSifDmaStat, @function
sceSifDmaStat:  # 0x00114700
    addiu      $v1, $zero, 0x76
    syscall    0
    jr         $ra
    nop
.size sceSifDmaStat, . - sceSifDmaStat

.section .text.isceSifDmaStat, "ax"
.align 2
.globl isceSifDmaStat
.type isceSifDmaStat, @function
isceSifDmaStat:  # 0x00114710
    addiu      $v1, $zero, -0x76
    syscall    0
    jr         $ra
    nop
.size isceSifDmaStat, . - isceSifDmaStat

.section .text.sceSifSetDma, "ax"
.align 2
.globl sceSifSetDma
.type sceSifSetDma, @function
sceSifSetDma:  # 0x00114720
    addiu      $v1, $zero, 0x77
    syscall    0
    jr         $ra
    nop
.size sceSifSetDma, . - sceSifSetDma

.section .text.isceSifSetDma, "ax"
.align 2
.globl isceSifSetDma
.type isceSifSetDma, @function
isceSifSetDma:  # 0x00114730
    addiu      $v1, $zero, -0x77
    syscall    0
    jr         $ra
    nop
.size isceSifSetDma, . - isceSifSetDma

.section .text.sceSifSetDChain, "ax"
.align 2
.globl sceSifSetDChain
.type sceSifSetDChain, @function
sceSifSetDChain:  # 0x00114740
    addiu      $v1, $zero, 0x78
    syscall    0
    jr         $ra
    nop
.size sceSifSetDChain, . - sceSifSetDChain

.section .text.isceSifSetDChain, "ax"
.align 2
.globl isceSifSetDChain
.type isceSifSetDChain, @function
isceSifSetDChain:  # 0x00114750
    addiu      $v1, $zero, -0x78
    syscall    0
    jr         $ra
    nop
.size isceSifSetDChain, . - isceSifSetDChain

.section .text.sceSifSetReg, "ax"
.align 2
.globl sceSifSetReg
.type sceSifSetReg, @function
sceSifSetReg:  # 0x00114760
    addiu      $v1, $zero, 0x79
    syscall    0
    jr         $ra
    nop
.size sceSifSetReg, . - sceSifSetReg

.section .text.sceSifGetReg, "ax"
.align 2
.globl sceSifGetReg
.type sceSifGetReg, @function
sceSifGetReg:  # 0x00114770
    addiu      $v1, $zero, 0x7A
    syscall    0
    jr         $ra
    nop
.size sceSifGetReg, . - sceSifGetReg

.section .text._ExecOSD, "ax"
.align 2
.globl _ExecOSD
.type _ExecOSD, @function
_ExecOSD:  # 0x00114780
    addiu      $v1, $zero, 0x7B
    syscall    0
    jr         $ra
    nop
.size _ExecOSD, . - _ExecOSD

.section .text.Deci2Call, "ax"
.align 2
.globl Deci2Call
.type Deci2Call, @function
Deci2Call:  # 0x00114790
    addiu      $v1, $zero, 0x7C
    syscall    0
    jr         $ra
    nop
.size Deci2Call, . - Deci2Call

.section .text.PSMode, "ax"
.align 2
.globl PSMode
.type PSMode, @function
PSMode:  # 0x001147A0
    addiu      $v1, $zero, 0x7D
    syscall    0
    jr         $ra
    nop
.size PSMode, . - PSMode

.section .text.MachineType, "ax"
.align 2
.globl MachineType
.type MachineType, @function
MachineType:  # 0x001147B0
    addiu      $v1, $zero, 0x7E
    syscall    0
    jr         $ra
    nop
.size MachineType, . - MachineType

.section .text.GetMemorySize, "ax"
.align 2
.globl GetMemorySize
.type GetMemorySize, @function
GetMemorySize:  # 0x001147C0
    addiu      $v1, $zero, 0x7F
    syscall    0
    jr         $ra
    nop
.size GetMemorySize, . - GetMemorySize

.section .text._InitTLB, "ax"
.align 2
.globl _InitTLB
.type _InitTLB, @function
_InitTLB:  # 0x001147D0
    addiu      $v1, $zero, 0x82
    syscall    0
    jr         $ra
    nop
.size _InitTLB, . - _InitTLB

.section .text.Copy_kernel_wrapper_candidate_0011CBE0, "ax"
.align 2
.globl Copy_kernel_wrapper_candidate_0011CBE0
.type Copy_kernel_wrapper_candidate_0011CBE0, @function
Copy_kernel_wrapper_candidate_0011CBE0:  # 0x0011CBE0
    addiu      $v1, $zero, 0x5A
    syscall    0
    jr         $ra
    nop
.size Copy_kernel_wrapper_candidate_0011CBE0, . - Copy_kernel_wrapper_candidate_0011CBE0

.section .text.Copy_kernel_wrapper_candidate_0011D468, "ax"
.align 2
.globl Copy_kernel_wrapper_candidate_0011D468
.type Copy_kernel_wrapper_candidate_0011D468, @function
Copy_kernel_wrapper_candidate_0011D468:  # 0x0011D468
    addiu      $v1, $zero, 0x5A
    syscall    0
    jr         $ra
    nop
.size Copy_kernel_wrapper_candidate_0011D468, . - Copy_kernel_wrapper_candidate_0011D468

.section .text.FindAddress, "ax"
.align 2
.globl FindAddress
.type FindAddress, @function
FindAddress:  # 0x0011D4F0
    addiu      $v1, $zero, 0x83
    syscall    0
    jr         $ra
    nop
.size FindAddress, . - FindAddress

.section .text.SetSyscall_kernel_wrapper_candidate_0011D638, "ax"
.align 2
.globl SetSyscall_kernel_wrapper_candidate_0011D638
.type SetSyscall_kernel_wrapper_candidate_0011D638, @function
SetSyscall_kernel_wrapper_candidate_0011D638:  # 0x0011D638
    addiu      $v1, $zero, 0x74
    syscall    0
    jr         $ra
    nop
.size SetSyscall_kernel_wrapper_candidate_0011D638, . - SetSyscall_kernel_wrapper_candidate_0011D638

.section .text.setup_void_3, "ax"
.align 2
.globl setup_void_3
.type setup_void_3, @function
setup_void_3:  # 0x0011D6A0
    addiu      $v1, $zero, 0x74
    syscall    0
    jr         $ra
    nop
.size setup_void_3, . - setup_void_3

.section .text.Copy_void_3, "ax"
.align 2
.globl Copy_void_3
.type Copy_void_3, @function
Copy_void_3:  # 0x0011D6B0
    addiu      $v1, $zero, 0x5A
    syscall    0
    jr         $ra
    nop
.size Copy_void_3, . - Copy_void_3

.section .text.GetEntryAddress_void_2, "ax"
.align 2
.globl GetEntryAddress_void_2
.type GetEntryAddress_void_2, @function
GetEntryAddress_void_2:  # 0x0011D6F8
    addiu      $v1, $zero, 0x5B
    syscall    0
    jr         $ra
    nop
.size GetEntryAddress_void_2, . - GetEntryAddress_void_2

.section .text.Copy_kernel_wrapper_candidate_0011D820, "ax"
.align 2
.globl Copy_kernel_wrapper_candidate_0011D820
.type Copy_kernel_wrapper_candidate_0011D820, @function
Copy_kernel_wrapper_candidate_0011D820:  # 0x0011D820
    addiu      $v1, $zero, 0x5A
    syscall    0
    jr         $ra
    nop
.size Copy_kernel_wrapper_candidate_0011D820, . - Copy_kernel_wrapper_candidate_0011D820

.section .text.SetSyscall_kernel_wrapper_candidate_0011D860, "ax"
.align 2
.globl SetSyscall_kernel_wrapper_candidate_0011D860
.type SetSyscall_kernel_wrapper_candidate_0011D860, @function
SetSyscall_kernel_wrapper_candidate_0011D860:  # 0x0011D860
    addiu      $v1, $zero, 0x74
    syscall    0
    jr         $ra
    nop
.size SetSyscall_kernel_wrapper_candidate_0011D860, . - SetSyscall_kernel_wrapper_candidate_0011D860

.section .text.setup_void_5, "ax"
.align 2
.globl setup_void_5
.type setup_void_5, @function
setup_void_5:  # 0x0011DAC0
    addiu      $v1, $zero, 0x74
    syscall    0
    jr         $ra
    nop
.size setup_void_5, . - setup_void_5

.section .text.Copy_void_5, "ax"
.align 2
.globl Copy_void_5
.type Copy_void_5, @function
Copy_void_5:  # 0x0011DAD0
    addiu      $v1, $zero, 0x5A
    syscall    0
    jr         $ra
    nop
.size Copy_void_5, . - Copy_void_5

.section .text.GetEntryAddress_void_3, "ax"
.align 2
.globl GetEntryAddress_void_3
.type GetEntryAddress_void_3, @function
GetEntryAddress_void_3:  # 0x0011DB18
    addiu      $v1, $zero, 0x5B
    syscall    0
    jr         $ra
    nop
.size GetEntryAddress_void_3, . - GetEntryAddress_void_3
