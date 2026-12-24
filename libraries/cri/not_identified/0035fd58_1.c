// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > 0035fd58_1.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0035fd58.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */


/* Gets the brightness setting of a movie's picture conversion (SFX, the part of the movie player that turns decoded
   pictures into what the screen shows): it hands the conversion's own part, held at entry 12 of its record, to
   SFXA_GetLumiPrm. The other three values (CRI's header: the low and high brightness and the mode) pass on untouched in their
   places, as the original does. In: `a0`, the record.
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/0035fd58.c Forward36CC80_35FD58 (God Hand's name for the same code)
int SFX_GetALumiPrm(int *a0) { return SFXA_GetLumiPrm(a0[0xC]); }
