// cc: mwcps2-3.0.3-020716 -O3 -sdatathreshold 0
/* BOTH GAMES | engine > pictures and textures > bm_picture_header.c */
/* From Marvel vs. Capcom 2's decomp (g-guthrie/mvc2-ps2-decomp, used with the author's permission): src/w1910_d.c.
   It compiles to the same bytes as Outbreak's.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "capcom/heap.h"
#include "engine_pictures_and_textures_decls.h"


/* read_bmp_header: reads the front part of a BMP picture file (the common Windows picture type) and notes what the
   loader needs. Runs when a BMP picture already in memory is made into a texture (flCreateTextureFromBMP_mem; the
   start-up's picture cache loads its BMP pictures that way, rescache_alloc_load_variantB).

   In: s, the file's first bytes (a byte is one stored number from 0 to 255), read in pairs; d, the notes to fill
   in. In order:
     1 the file must start with the letters "BM" (the pair 0x4D42); if not, it stops;
     2 it notes the width (note 2) and the height (note 3) in dots;
     3 each dot must take 24 bits (three bytes: one each for red, green and blue); if not, it stops;
     4 it notes 3 bytes a dot (note 6), the bytes in a row (note 4), and for red, green and blue in turn three
       numbers (notes 7 to 15): 8 (its size in bits), where it sits in the dot (16, 8, 0) and 255 (0xFF, its largest
       value); there is no see-through part (notes 16 to 18 are 0).
   When it stops it hands a line to plReport ("This is not BMP image." or "Not support except 24bit."), which keeps
   it and shows it nowhere in the shipped game. Out: 1 when the picture can be used, 0 when not.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
// src: MVC2 src/w1910_d.c func_003F3770
s32 read_bmp_header(s32 *d, u16 *s) {
    s32 w;
    if (s[0] != 0x4D42) {
        plReport(D_00223AF0);
        return 0;
    }
    d[1] = s[9] | (s[10] << 16);
    d[2] = s[11] | (s[12] << 16);
    if (s[14] != 0x18) {
        plReport(D_00223B30);
        return 0;
    }
    d[5] = 3;
    w = d[1];
    d[3] = w * 3;
    d[6] = 8;
    d[7] = 0x10;
    d[8] = 0xFF;
    d[9] = 8;
    d[10] = 8;
    d[11] = 0xFF;
    d[12] = 8;
    d[13] = 0;
    d[14] = 0xFF;
    d[15] = 0;
    d[16] = 0;
    d[17] = 0;
    d[0] = 0;
    return 1;
}
