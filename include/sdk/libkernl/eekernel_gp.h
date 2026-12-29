/* Declarations for Sony's PlayStation 2 libraries: the names, record layouts and function lists that the code in
   libraries/sony shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md. */
/* eekernel_gp.h - Sony eekernel.h's GetGp(), SetGp() and ExitHandler(), its exact text (SDK 3.0.3 eekernel.h).
 * Kept apart from eekernel.h so its asm statements sit in one small header of their own. */
#ifndef DW4_EEKERNEL_GP_H
#define DW4_EEKERNEL_GP_H

extern __inline__ void *GetGp(void);
extern __inline__ void *GetGp(void)
{
        void *gp;
        __asm__ volatile (
                "move           %0, $28\n"
                : "=r"(gp)
                :
                : "memory"
        );
        return(gp);
}
extern __inline__ void *SetGp(void *newgp);
extern __inline__ void *SetGp(void *newgp)
{
        void *oldgp;
        __asm__ volatile (
                "move           %0, $28\n"
                "move           $28, %1\n"
                : "=&r"(oldgp)
                : "r"(newgp)
                : "memory"
        );
        return(oldgp);
}

/* The last step of an interrupt handler: lets other interruptions in again. */
#define	ExitHandler()		__asm__ volatile("sync.l; ei")

#endif
