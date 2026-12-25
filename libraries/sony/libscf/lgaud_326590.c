// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libscf > lgaud_326590.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/lgaud/lgaud_326590.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef struct { char days[12]; } MonthTable;

/* The console clock's reading (the same layout as libscf_f2.c's sceCdCLOCK): two-digit year, month 1-12, day 1-31. */
typedef struct {
    unsigned char stat;   /* 0: the clock's status */
    unsigned char second; /* 1 */
    unsigned char minute; /* 2 */
    unsigned char hour;   /* 3: 0 to 23 */
    unsigned char pad;    /* 4 */
    unsigned char day;    /* 5 */
    unsigned char month;  /* 6 */
    unsigned char year;   /* 7: 0 to 99 */
} ScfClock;

/* How many days each month has, January to December (12 bytes; February 28). */
extern const unsigned int D_002323B8[4];

/* Moves a date on by one day, rolling into the next month and year when needed. The clock functions use it when a
   time change runs past midnight. In: `d`, the date, changed in place.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_3264D8.c adddate (its leap-year test written as subdate's, `% 4`)
void adddate(ScfClock* d)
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

/* Moves a date back by one day, rolling into the previous month and year when needed. The clock functions use it
   when a time change runs back past midnight. In: `d`, the date, changed in place.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326590.c subdate
void subdate(ScfClock* d)  {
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

/* Moves a date and time on by one hour; past midnight the date moves on too. In: `t`, changed in place.
   Called by AdjustTime.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326590.c addhour
void addhour(ScfClock* t)  {
    if (++t->hour == 24) {
        t->hour = 0;
        adddate(t);
    }
}

/* Moves a date and time back by one hour; before midnight the date moves back too. In: `t`, changed in place.
   Called by AdjustTime.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326590.c subhour
void subhour(ScfClock* t)
{
    if (t->hour == 0) {
        t->hour = 23;
        subdate(t);
    } else {
        t->hour--;
    }
}
