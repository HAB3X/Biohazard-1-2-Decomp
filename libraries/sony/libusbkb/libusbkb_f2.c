// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libusbkb > libusbkb_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libusbkb.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "sdk/libusbkb.h"

typedef unsigned int u_int;

/* Chooses whether a keyboard's keys come back as raw key numbers (0) or as characters (1). The game's keyboard set-up
   at start-up asks for raw numbers and turns them into letters itself. In: `no`, which keyboard; `type`. Out: 0, -11
   for no such keyboard, -12 for a bad type. File 2 has this copy as well as func_00197FE0.c's.
   Name: from Monster Hunter's symbol table.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libusbkb.c sceUsbKbSetCodeType
int sceUsbKbSetCodeType(int no, u_int type)  {
	if (no >= USBKB.max)
		return -11;
	if (type >= 2)
		return -12;
	USBKB.dev[no].codetype = type;
	return 0;
}
