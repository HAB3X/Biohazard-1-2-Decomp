/* BOTH GAMES | engine > text > sjis_to_jis.c */
/* Japanese letters: turning the number a letter is stored as (Shift JIS) into the number the font files use (JIS).
   font.c calls it for every Japanese letter it draws. From Monster Hunter 2's decomp (mh2-decomp, CC0):
   src/sub_main/font.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/common_9.h"
#include "capcom/font.h"

/* Font_SjisToJis: finds a Japanese letter's place in the font.

   What it is for. The game's text stores each Japanese letter as a two-part number in a scheme called Shift JIS. The
   font's pictures are laid out as a grid of 94 rows by 94 columns, the JIS scheme. This turns the first number into
   the second, so the right picture is drawn. The player sees nothing of it but the right letter.
   When the game runs it: for every Japanese letter drawn.
   In: sjis, the letter's Shift JIS number: two bytes (numbers from 0 to 255), the first part in the upper one and
   the second part in the lower one (sjis is first part times 256 plus second part).
   Out: the letter's JIS number, packed the same way: its row in the upper byte and its column in the lower, each
   counted from 33 (0x21).

   How Shift JIS packs the grid: the first part (0x81 to 0x9F, or 0xE0 to 0xEF) names a pair of rows. The second part
   names the column and says which row of the pair: 0x40 to 0x9E is the first row, 0x9F to 0xFC the second.

   lead and trail are second copies of the two parts, kept as extra-large whole numbers (MWCC_LONG); they change no
   result.
   match: the original compiler did part of the sum with 64-bit numbers; those copies make it do so again.
   Name: from Monster Hunter 2's decomp.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002E7B80
s32 Font_SjisToJis(u32 sjis) {
    s32 jisHigh = (sjis >> 8) & 0xFF;       /* the first part; becomes the row */
    MWCC_LONG lead = (sjis >> 8) & 0xFF;    /* the first part again, as a 64-bit number */
    u32 jisLow = sjis & 0xFF;               /* the second part; becomes the column */
    MWCC_LONG trail;

    /* Number the row pairs from 0. First parts 0x81 (129) to 0x9F are pairs 0 to 30; first parts 0xE0 (224) to 0xEF
       carry on from pair 31 (224 - 193 = 31). */
    if (jisHigh >= 129 && jisHigh < 160) {
        jisHigh -= 129;
    } else if (jisHigh >= 224 && jisHigh < 240) {
        jisHigh = lead - 193;
    }
    trail = jisLow;
    /* Two rows to a pair: the pair's first row is twice the pair's number. */
    jisHigh <<= 1;
    /* The column. Second parts 0x40 (64) to 0x7E are columns 0 to 62 of the first row. 0x7F is never used, so 0x80
       (128) to 0x9E carry on from column 63. From 0x9F (159) on, the letter is in the pair's second row, columns from
       0 again. */
    if (trail >= 64 && trail < 127) {
        jisLow -= 64;
    } else if (trail >= 128 && trail < 159) {
        jisLow = trail - 65;
    } else if (trail >= 159 && trail < 253) {
        jisLow -= 159;
        jisHigh++;
    }
    /* JIS counts rows and columns from 0x21, not 0. The row goes in the high byte with 1 + 0x20 added; the column in
       the low byte with 0x21 added (8225 is 0x2021). */
    return (((MWCC_LONG)(u32)jisHigh + 1) << 8) + (MWCC_LONG)jisLow + 8225;
}
