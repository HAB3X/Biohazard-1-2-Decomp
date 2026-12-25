// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libgraph > gs_resetpath.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/gs_resetpath.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/eetypes_2.h"	/* u_char ... u_long, and the one 128-bit type */

#define VIF1_FBRST	((volatile u_int *)0x10003C10)
#define VIF1_ERR	((volatile u_int *)0x10003C20)
#define VIF1_FIFO	((volatile u_long128 *)0x10005000)
#define GIF_CTRL	((volatile u_int *)0x10003000)

/* Resets the whole route that drawing data takes to the graphics chip, throwing away anything half-sent. The game
   calls it once at start-up so drawing begins from a clean state.
   Name: Sony's, from SOCOM II's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/gs_resetpath.c sceGsResetPath
void sceGsResetPath(void) {
	/* Eight start-up orders for VIF1, kept in the game's data: 0x01000404 unpack 4 pieces, write 4; 0x20000000 with 0,
	   no write mask; 0x05000000 plain unpacking; 0x06000000 let the third drawing route through; 0x03000000,
	   0x02000000 and 0x04000000 set VU1's work places (base, offset, top) to 0. */
	extern u_int init_vif_regs[8] __asm__("D_001EC200");

	/* Step 1. Reset the first stage of the route (VIF1) and set how it treats faults. */
	*VIF1_FBRST = 1;
	*VIF1_ERR = 2;
#if Z_PORT
	z_ee_vu1_reset();	/* FBRST's bit 9 through vi28: the platform's VU1 */
#else
	/* Step 2. Reset the second vector unit (VU1), the small maths processor that prepares shapes. Its reset switch
	   can only be reached with special processor steps, so they are written out here by hand. */
	__asm__ __volatile__(
		"sync\n"
		"cfc2 %0, $vi28\n"
		"ori %0, %0, 0x200\n"
		"ctc2 %0, $vi28\n"
		"sync.p"
		: : "r" (0));
#endif
	/* Step 3. Feed the first stage a short list of start-up settings. */
	*VIF1_FIFO = *(u_long128 *)&init_vif_regs[0];
	*VIF1_FIFO = *(u_long128 *)&init_vif_regs[4];
	/* Step 4. Reset the last stage, the GIF: the graphics chip's way in, which hands it the data. */
	*GIF_CTRL = 1;
}
