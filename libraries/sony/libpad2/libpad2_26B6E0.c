// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B6E0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B6E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_004FBB88 pad2_info
typedef struct {
    int valid;
    int nbits;
    int byte;
    int shift;
} Field_b6e0;

typedef struct {
    char hdr[0x14];
    Field_b6e0 f[50]; /* sizeof == 0x334 */
} Dev_b6e0;

extern Dev_b6e0 D_004FBB88[];


/* Picks one button's value out of the data scePad2Read returned.
   In: `dev`, the connection; `data`, the data; `idx`, which button. Out: for a plain button 1 when pressed and 0 when
   not; for a pressure-sensitive button or a stick its value from 0 to 255; -1 when the controller has no such button.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B6E0.c scePad2GetButtonInfo
int scePad2GetButtonInfo(int dev, unsigned char *data, int idx) {
    Field_b6e0 e = D_004FBB88[dev].f[idx];
    unsigned char v;

    /* The controller has this button. */
    if (e.valid != 0) {
        switch (e.nbits) {
        /* A plain button takes one bit. The controller sends 0 for "pressed", so the answer is flipped. */
        case 1:
            if ((data[e.byte] >> e.shift) & 1) return 0;
            return 1;
        /* A pressure button or stick takes eight bits, which may straddle two bytes. */
        case 8:
            v = data[e.byte] >> e.shift;
            if (e.shift != 0) {
                e.byte++;
                v |= data[e.byte] << (8 - e.shift);
            }
            return v;
        default:
            return -1;
        }
    }
    return -1;
}
