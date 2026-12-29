/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md. */
/* CRI ADXCRS: the critical section the ADX libraries take around shared state; CRI's adxcrs.c. */
#ifndef DW4_CRI_ADXCRS_H
#define DW4_CRI_ADXCRS_H

#ifdef __cplusplus
extern "C" {
#endif

void ADXCRS_Init(void);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);

#ifdef __cplusplus
}
#endif

#endif
