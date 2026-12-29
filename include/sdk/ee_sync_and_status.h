/* BOTH GAMES | include > sdk > ee_sync_and_status.h */
/* Three instructions of the PlayStation 2's main processor (the EE) that C has no words for, from the decomps of
   Digital Devil Saga and Shin Megami Tensei III (Megami-Decomps, used with the owner's permission).
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md. */
#ifndef SDK_EE_SYNC_AND_STATUS_H
#define SDK_EE_SYNC_AND_STATUS_H

/* Waits until every write to memory made so far has arrived. */
#define EE_SYNC() __asm__ volatile ("sync")

/* Reads the processor's status register; EE_STATUS_EIE is its "interruptions allowed" bit, which di and ei change. */
#define EE_STATUS_EIE (1U << 16)
#define EE_READ_STATUS(output) __asm__ volatile ("mfc0 %0, $12" : "=r" (output))

#endif
