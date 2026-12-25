// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > 0035fd58_1.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0035fd58.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */


/* Gets the brightness setting of a movie's picture conversion (SFX, the part of the movie player that turns decoded
   pictures into what the screen shows): it hands the conversion's see-through part (SFXA), kept in place 12 of its
   record, to SFXA_GetLumiPrm. Runs when the game's movie player reads the brightness keys back
   (mwPlyFxGetLumiPrm). The C here takes only the record, but the caller hands three more values, the places for the
   answers (the low and high brightness and a mode); this code never touches them, so they reach SFXA_GetLumiPrm
   unchanged, and SFXA_GetLumiPrm writes the answers there. In: `a0`, the record.
   Name: from Monster Hunter's symbol table (CRI's own name); God Hand's decomp calls the same code
   Forward36CC80_35FD58.
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/0035fd58.c Forward36CC80_35FD58 (God Hand's name for the same code)
int SFX_GetALumiPrm(int *a0) { return SFXA_GetLumiPrm(a0[0xC]); }
