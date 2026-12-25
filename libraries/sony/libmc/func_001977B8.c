// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc > func_001977B8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_001977B8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern struct Time { unsigned char h, d, min; };
void convertfrombcd(struct Time *);
void addhour(struct Time *);
void subhour(struct Time *);
void converttobcd(struct Time *);


/* Adds a number of minutes, which may be negative, to a clock reading, carrying into the hours and the date. In: `t`,
   the reading, changed in place; `d`, the minutes.
   Name: Sony's, from Monster Hunter's symbol list. sceScfGetLocalTimefromRTC and sceScfGetGMTfromRTC call it.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libmc/AdjustTime.c AdjustTime
void AdjustTime(struct Time *t, int d) {
    int m;
    /* Step 1. Turn the reading's parts into ordinary numbers. */
    convertfrombcd(t);
    /* Step 2. Add the minutes. While the total is 60 or more, move on an hour; while it is below 0, move back an hour. */
    m = t->min + d;
    if (m >= 0) {
        while (m >= 60) {
            addhour(t);
            m -= 60;
        }
    } else {
        while (m < 0) {
            m += 60;
            subhour(t);
        }
    }
    /* Step 3. Store the minutes and turn the parts back into the clock's coded form. */
    t->min = m;
    converttobcd(t);
}
