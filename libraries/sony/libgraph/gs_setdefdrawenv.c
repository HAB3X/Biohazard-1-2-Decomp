// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libgraph > gs_setdefdrawenv.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/gs_setdefdrawenv.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libgraph_5.h"

/* Fills in a default set of drawing settings for a screen of a given size. The game calls it when it sets up the
   screen.
   In: `dp`, the settings to fill; `psm`, the colour format; `w`, `h`, the size; `ztest`, the depth test (0 for none);
   `zpsm`, the depth format. Out: 8, the settings' size in 16-byte units.
   Name: Sony's, from SOCOM II's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/gs_setdefdrawenv.c sceGsSetDefDrawEnv
int sceGsSetDefDrawEnv(sceGsDrawEnv1 *dp, short psm, short w, short h, short ztest, short zpsm) {
	/* Where to draw: the picture's width in 64-dot units and its colour format. */
	dp->frame1addr = SCE_GS_FRAME_1;
	dp->frame1 = SCE_GS_SET_FRAME(0, ((w + 63) >> 6) & 0x3f, psm & 0xf, 0);
	/* The depth buffer (the record of how far away each dot is) goes just after the picture. With no depth test, writing
	   to it is switched off. */
	dp->zbuf1addr = SCE_GS_ZBUF_1;
	if (ztest == 0)
		dp->zbuf1 = SCE_GS_SET_ZBUF(sceGszbufaddr(psm, w, h), zpsm & 0xf, 1);
	else
		dp->zbuf1 = SCE_GS_SET_ZBUF(sceGszbufaddr(psm, w, h), zpsm & 0xf, 0);
	/* The drawing area is centred on the chip's coordinate 2048, and drawing is clipped to the picture's edges. */
	dp->xyoffset1addr = SCE_GS_XYOFFSET_1;
	dp->xyoffset1 = SCE_GS_SET_XYOFFSET((2048 - (u_long)(w >> 1)) << 4, (2048 - (u_long)(h >> 1)) << 4);
	dp->scissor1addr = SCE_GS_SCISSOR_1;
	dp->scissor1 = SCE_GS_SET_SCISSOR(0, w - 1, 0, h - 1);
	/* Standard switches: drawing options come with each shape; a colour sum past the brightest is held at the
	   brightest (clamped) instead of wrapping round to dark. */
	dp->prmodecontaddr = SCE_GS_PRMODECONT;
	dp->prmodecont.AC = 1;
	dp->colclampaddr = SCE_GS_COLCLAMP;
	dp->colclamp.CLAMP = 1;
	/* Dithering (mixing near colours in a fine pattern, so 16-bit colour shows no steps) is on for 16-bit colour
	   only. */
	dp->dtheaddr = SCE_GS_DTHE;
	if (psm & 2)
		dp->dthe.DTHE = 1;
	else
		dp->dthe.DTHE = 0;
	/* The depth test the caller asked for, or "always draw". */
	dp->test1addr = SCE_GS_TEST_1;
	if (ztest)
		dp->test1 = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, ztest & 3);
	else
		dp->test1 = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
#if !Z_PORT	/* the port's GS takes the packet synchronously */
	__asm__ __volatile__("sync.l");
#endif
	return 8;
}
