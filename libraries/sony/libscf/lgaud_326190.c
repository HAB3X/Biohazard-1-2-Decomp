// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libscf > lgaud_326190.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with
   the author's permission): src/lib/lgaud/lgaud_326190.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef struct {
    unsigned char b[8];
} ScfBytes8;

extern ScfBytes8 gConfig;

/* Sets the values that the settings functions here report on a developer's test console ("T10K" in the name: Sony's
   DTL-T10000), which has no settings screen of its own. In: `p`, the eight settings bytes (libscf_f2.c's
   sceScfT10kConfig: time zone, screen shape, date order, language, digital sound, summer time, clock).
   No C file in the tree calls it.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326190.c sceScfSetT10kConfig
void sceScfSetT10kConfig(ScfBytes8 *p) {
    gConfig = *p;
}
