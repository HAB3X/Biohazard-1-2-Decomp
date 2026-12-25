// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ps2_clock.c */
/* NETHTTP.BIN: RCOM's time on the PS2: the clock of the disc drive, and the conversion to seconds since 1970.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* The members of the C library's struct tm the conversion uses. */
struct PsTm {
    /* 0x00 */ int tm_sec;
    /* 0x04 */ int tm_min;
    /* 0x08 */ int tm_hour;
    /* 0x0C */ int tm_mday;
    /* 0x10 */ int tm_mon;
    /* 0x14 */ int tm_year; /* since 1900 */
    /* 0x18 */ int tm_yday;
};

/* days before each month, [leap year][month] */
extern const unsigned short __mon_yday[2][13];

/* Works out the day of the year for a year, month (0 to 11) and day of the month (1 to 31), minding leap years. It
   adds the day of the month to the days before that month, so it counts from 1 (1 January is 1); mktime takes 1 off
   itself.
   Name: worked out from what it does. Used by the game's secure (HTTPS) online link and the DNAS check (Sony's
   online disc check); called by sceGetTime.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int get_yday(int year, int mon, int mday) {
    return __mon_yday[year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)][mon] + mday;
}

long mktime(const struct PsTm *tm);

long ydhms_tm_diff(int year, int yday, int hour, int min, int sec, const struct PsTm *tm);

int sceCdReadClock(unsigned char *clock);

int decode_packed_bcd_byte(unsigned char *bcd);

/* Reads the console's clock and gives it as seconds since the start of 1970. Out: the seconds, or -1 when the clock
   cannot be read.
   Name: worked out from what it does. Used by the game's secure (HTTPS) online link and the DNAS check (Sony's
   online disc check); called by md_ctrl and time_mi_time.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
long sceGetTime(void) {
    unsigned char clock[8];
    struct PsTm tm;

    /* The drive's clock gives 8 bytes: a status (0 is fine), then seconds, minutes, hours, a spare byte, day,
       month and year, each as two decimal digits. */
    if (!sceCdReadClock(clock) || clock[0] != 0) {
        return -1;
    }
    /* The C library counts years from 1900 and months from 0: the clock's year 05 is 2005, so +100; its month 1
       (January) becomes 0. */
    tm.tm_year = decode_packed_bcd_byte(&clock[7]) + 100;
    tm.tm_mon = decode_packed_bcd_byte(&clock[6]) - 1;
    tm.tm_mday = decode_packed_bcd_byte(&clock[5]);
    tm.tm_hour = decode_packed_bcd_byte(&clock[3]);
    tm.tm_min = decode_packed_bcd_byte(&clock[2]);
    tm.tm_sec = decode_packed_bcd_byte(&clock[1]);
    tm.tm_yday = get_yday(tm.tm_year + 1900, tm.tm_mon, tm.tm_mday);
    return mktime(&tm);
}

extern int date_timer;

/* Turns a date and time given in parts into seconds since the start of 1970. Months outside 0 to 11 carry into the
   year; seconds are held to 0 to 59.
   Name: the C library's standard name (the GNU C library's mktime.c has the same code). Used by the game's secure
   (HTTPS) online link and the DNAS check (Sony's online disc check); called by sceGetTime.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
long mktime(const struct PsTm *tm) {
    struct PsTm epoch;
    int sec = tm->tm_sec;
    int min = tm->tm_min;
    int hour = tm->tm_hour;
    int mday = tm->tm_mday;
    int mon = tm->tm_mon;
    int year = tm->tm_year;
    int rest = mon % 12;
    int negative = rest < 0;
    int requested; /* the year, since 1900, with whole years of months moved into it */
    int month;
    int full;
    int yday;

    month = negative * 12 + rest;
    requested = year + (mon / 12 - negative);
    full = requested + 1900;
    yday = __mon_yday[full % 4 == 0 && (full % 100 != 0 || full % 400 == 0)][month] + mday - 1;
    if (sec < 0) {
        sec = 0;
    }
    if (sec > 59) {
        sec = 59;
    }
    epoch.tm_sec = 0;
    epoch.tm_min = 0;
    epoch.tm_hour = 0;
    epoch.tm_year = 70;
    epoch.tm_yday = 0;
    return ydhms_tm_diff(requested, yday, hour, min, sec, &epoch);
}

/* Counts the seconds between two moments: one given as year, day of the year, hour, minute and second, the other as
   a time record. Out: the seconds; 1 when no record is given.
   Name: from the GNU C library's mktime.c, which has the same helper. Used by the game's secure (HTTPS) online link
   and the DNAS check (Sony's online disc check); called by mktime.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
long ydhms_tm_diff(int year, int yday, int hour, int min, int sec, const struct PsTm *tm) {
    int to_fours, from_fours, to_hundreds, from_hundreds;

    if (tm == 0) {
        return 1;
    }
    /* Count the leap days between the two years. Years are stored counted from 1900, so 1900 is added back
       (1900 >> 2 is the 475 fours of years before 1900); a year not yet past its own leap day takes 1 off. Every
       25 fours is a hundred years (no leap day), every 4 hundreds a leap day again. */
    to_fours = (year >> 2) + (1900 >> 2) - !(year & 3);
    from_fours = (tm->tm_year >> 2) + (1900 >> 2) - !(tm->tm_year & 3);
    to_hundreds = to_fours / 25 - (to_fours % 25 < 0);
    from_hundreds = from_fours / 25 - (from_fours % 25 < 0);
    {
        int to_cycles = to_hundreds >> 2;
        int from_cycles = from_hundreds >> 2;
        int leap_days = (to_fours - from_fours) - (to_hundreds - from_hundreds) + (to_cycles - from_cycles);
        long years = year - (long)tm->tm_year;
        long days = 365 * years + leap_days + (yday - tm->tm_yday);
        long hours = 24 * days + (hour - tm->tm_hour);
        long minutes = 60 * hours + (min - tm->tm_min);

        return 60 * minutes + (sec - tm->tm_sec);
    }
}

/* The alarm that ends a wait for the clock: sets the "time is up" mark.
   Name: worked out from what it does. Used by the game's secure (HTTPS) online link; sceHTTPLibGetTime passes it on
   to be called.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int handler(int id, int scheduled, int actual, int *expired) {
    *expired = 1;
    date_timer = -1;
    return 0;
}
