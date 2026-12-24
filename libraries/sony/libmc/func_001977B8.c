// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc > func_001977B8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_001977B8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_00197530 convertfrombcd
#define func_00197598 converttobcd
#define func_00197760 addhour
#define func_00197790 subhour
#define func_001977B8 AdjustTime

extern struct Time { unsigned char h, d, min; };
void func_00197530(struct Time *);
void func_00197760(struct Time *);
void func_00197790(struct Time *);
void func_00197598(struct Time *);


/* Adds a number of minutes, which may be negative, to a clock reading, carrying into the hours and the date. In: `t`,
   the reading, changed in place; `d`, the minutes.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libmc/func_001977B8.c func_001977B8
void func_001977B8(struct Time *t, int d) {
    int m;
    /* Step 1. Turn the reading's parts into ordinary numbers. */
    func_00197530(t);
    /* Step 2. Add the minutes. While the total is 60 or more, move on an hour; while it is below 0, move back an hour. */
    m = t->min + d;
    if (m >= 0) {
        while (m >= 60) {
            func_00197760(t);
            m -= 60;
        }
    } else {
        while (m < 0) {
            m += 60;
            func_00197790(t);
        }
    }
    /* Step 3. Store the minutes and turn the parts back into the clock's coded form. */
    t->min = m;
    func_00197598(t);
}
