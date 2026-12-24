// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > usbkb_3.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/usbkb_3.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef struct { char pad[0x14]; int f14; int f18; int f1c; char pad2[0x18]; } E223278;

extern E223278* D_00322784;

/* Sets how a held key repeats on one keyboard. In: `i`, which keyboard; `a`, how long before the first repeat; `b`,
   the gap between repeats (both counted in TV pictures). Out: 0, -11 or -12 for a negative time.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_3.c sceUsbKbSetRepeat
int sceUsbKbSetRepeat(int i, int a, int b)  {
    E223278* e;
    int off;
    if (a < 0) return -11;
    if (b < 0) return -12;
    off = i * sizeof(E223278);
    e = (E223278*)(off + (int)D_00322784);
    e->f1c = b;
    e->f18 = a;
    e->f14 = 0;
    return 0;
}
