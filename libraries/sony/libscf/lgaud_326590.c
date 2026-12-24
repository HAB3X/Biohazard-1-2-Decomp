// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libscf > lgaud_326590.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/lgaud/lgaud_326590.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef struct { char days[12]; } MonthTable;

typedef struct { char pad[5]; unsigned char day; unsigned char month; unsigned char year; } Date;

extern const unsigned int D_002323B8[4];

/* Moves a date on by one day, rolling into the next month and year when needed. In: `d`, the date, changed in place.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_3264D8.c adddate (with `% 4` for the leap-year test, as subdate below)
void adddate(Date* d)
{
    /* Take a copy of the days-in-each-month table, and give February 29 days when the two-digit year divides by 4. */
    MonthTable t = (*(MonthTable*)D_002323B8);
    d->day++;
    if (d->year % 4 == 0) {
        t.days[1] = 29;
    }
    /* Past the month's last day: first of the next month. Past December: January of the next year (99 rolls to 00). */
    if (t.days[d->month - 1] < d->day) {
        d->day = 1;
        d->month++;
        if (d->month == 13) {
            if (d->year == 99) d->year = 0;
            else d->year++;
            d->month = 1;
        }
    }
}

/* Moves a date back by one day, rolling into the previous month and year when needed. In: `d`, the date, changed in
   place.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326590.c subdate
void subdate(Date* d)  {
    /* Take a copy of the days-in-each-month table, and give February 29 days when the two-digit year divides by 4. */
    MonthTable t = (*(MonthTable*)D_002323B8);
    d->day--;
    if (d->year % 4 == 0) {
        t.days[1] = 29;
    }
    /* Before the first: last day of the month before. Before January: December of the year before (00 rolls to 99). */
    if (d->day == 0) {
        d->month--;
        if (d->month == 0) {
            if (d->year == 0) d->year = 99;
            else d->year--;
            d->month = 12;
        }
        d->day = t.days[d->month - 1];
    }
}

typedef struct { unsigned char a, b, min, hour; } T326638;

#define adddate(a0) (adddate((Date *)(a0)))

/* Moves a date and time on by one hour; past midnight the date moves on too. In: `t`, changed in place.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326590.c addhour
void addhour(T326638* t)  {
    if (++t->hour == 24) {
        t->hour = 0;
        adddate(t);
    }
}

typedef struct { unsigned char a, b, min, hour; } T326668;

#if 0 /* merge_units */

extern void subdate(T326668* t);

#endif /* merge_units */
#define subdate(a0) (subdate((Date *)(a0))) /* merge_units */
#undef subdate /* merge_units */

typedef struct { unsigned char a, b, min, d; } T326690;

#if 0 /* merge_units */

extern void addhour(T326690* t);

#endif /* merge_units */
#define addhour(a0) (addhour((T326638 *)(a0))) /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef addhour /* merge_units */
#undef subhour /* merge_units */

/* Moves a date and time back by one hour; before midnight the date moves back too. In: `t`, changed in place.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326590.c subhour
void subhour(T326668* t)
{
    if (t->hour == 0) {
        t->hour = 23;
        subdate(t);
    } else {
        t->hour--;
    }
}
