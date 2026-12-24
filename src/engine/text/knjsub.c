// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2
/* BOTH GAMES | engine > text > knjsub.c */
/* Character code conversion for drawing text, used by both games: sjis2jis_nec turns a Shift JIS code into the JIS
   code of the NEC arrangement, and ascii2sjis_sce turns an ASCII or half-width katakana character into the Shift
   JIS code that Sony's font has. font.c calls both. From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp,
   used with the author's permission): src/anniversary/sf33rd/Source/PS2/mc/knjsub.c. These functions compile to
   the same bytes as Outbreak's. Their names stay as the donor has them; a #define maps the table names to the ones
   the assembly uses.
   Games: Both games.
   Versions: Japanese. */
#define kata1 D_00216C40
#define kata2 D_00216C50
#include "capcom/knjsub.h"
#include "knjsub_work.h"


/* sjis2jis_nec: finds a Japanese letter's place in the font. The game's text stores each Japanese letter as a
   two-byte number in the Shift JIS scheme; the font is laid out in rows and columns by the JIS scheme. In: code, the
   Shift JIS number. Out: the JIS number, row in the high byte and column in the low byte. (Font_SjisToJis in
   sjis_to_jis.c does the same job for another font; its comment explains the two schemes.)
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/sf33rd/Source/PS2/mc/knjsub.c sjis2jis_nec
u32 sjis2jis_nec(u32 code) {
    u16 hib;
    u16 lob;

    u32 hibOffset;

    hib = (code >> 8) & 0xFF;
    lob = code & 0xFF;

    if (hib < 0xA0) {
        hibOffset = 0x71;
    } else {
        hibOffset = 0xB1;
    }

    hib -= hibOffset;
    hib = hib * 2 + 1;

    if (lob > 0x7F) {
        lob -= 1;
    }

    if (lob >= 0x9E) {
        lob -= 0x7D;
        hib += 1;
    } else {
        lob -= 0x1F;
    }

    return (hib << 8) | lob;
}




/* ascii2sjis_sce: finds the wide (Japanese-width) form of a one-byte character in Sony's font. In: data, the
   character. Control codes and the space give the wide space (0x8140). English letters, digits and signs give their
   wide forms. The one-byte katakana letters (0xA1 to 0xDF) are looked up in two tables; three of them (the
   long-vowel mark and the two voicing marks) have codes of their own. Out: the Shift JIS number of the wide form.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/sf33rd/Source/PS2/mc/knjsub.c ascii2sjis_sce
u32 ascii2sjis_sce(u8 data) {
    // Maps control characters and space to full-width space
    if (data < 0x21) {
        return 0x8140;
    }

    // Maps printable ASCII chars
    if (data < 0x7F) {
        return data + 0x7FFF + 0x6D7F;
    }

    if (data < 0xA1) {
        return 0x8140;
    }

    if (data < 0xA6) {
        return kata1[data - 0xA1] + 0x7FFF + 0x6E01;
    }

    if (data == 0xB0) {
        return 0xEEBA;
    }

    if (data == 0xDE) {
        return 0xEEAA;
    }

    if (data == 0xDF) {
        return 0xEEA9;
    }

    return kata2[data - 0xA6] + 0x7FFF + 0x6F01;
}





