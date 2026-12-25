// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libgraph > gs_setdefclear.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/gs_setdefclear.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libgraph_5.h"

/* Fills in a ready-made "wipe the screen" drawing command: one filled rectangle in a given colour and depth. The game
   sends one at the start of every frame.
   In: `cp`, the command to fill; `ztest`, the depth test to go back to afterwards; `x`, `y`, `w`, `h`, the area; `r`,
   `g`, `b`, `a`, the colour; `z`, the depth. Out: 6, the command's size in 16-byte units. The depth test is the
   chip's check of each dot's distance, so nearer shapes hide farther ones.
   Name: Sony's, from SOCOM II's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/gs_setdefclear.c sceGsSetDefClear
int sceGsSetDefClear(sceGsClear *cp, short ztest, short x, short y, short w, short h,
		     u_char r, u_char g, u_char b, u_char a, u_int z) {
	/* Step 1. Switch the depth test to "always draw", so the wipe covers everything. */
	cp->testaaddr = SCE_GS_TEST_1;
	cp->testa = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
	/* Step 2. One flat rectangle in the given colour, from the area's top-left corner to its bottom-right. Positions are
	   in sixteenths of a dot. */
	cp->prim = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0, 0, 0);
	cp->primaddr = SCE_GS_PRIM;
	cp->rgbaqaddr = SCE_GS_RGBAQ;
	cp->rgbaq = SCE_GS_SET_RGBAQ(r, g, b, a, 0x3f800000);
	cp->xyz2a = SCE_GS_SET_XYZ(x << 4, y << 4, z);
	cp->xyz2aaddr = SCE_GS_XYZ2;
	cp->xyz2baddr = SCE_GS_XYZ2;
	cp->xyz2b = SCE_GS_SET_XYZ((x + w) << 4, (y + h) << 4, z);
	/* Step 3. Put the depth test back to the caller's setting. */
	cp->testbaddr = SCE_GS_TEST_1;
	if (ztest)
		cp->testb = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, ztest & 3);
	else
		cp->testb = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
#if !Z_PORT	/* the port's GS takes the packet synchronously */
	__asm__ __volatile__("sync.l");
#endif
	return 6;
}
