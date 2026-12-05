// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RCOM's time on the PS2: the clock of the disc drive, and the conversion to seconds since 1970. */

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

extern const unsigned short __mon_yday[2][13];

/* days before each month, [leap year][month] */

/* The days of the year before day mday (from 0) of month mon, plus mday. */
int get_yday(int year, int mon, int mday) {
    return __mon_yday[year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)][mon] + mday;
}

long mktime(const struct PsTm *tm);

int sceCdReadClock(unsigned char *clock);

int func_007040F8(unsigned char *bcd);

/* The disc drive's clock as seconds since 1970, or -1. */
long sceGetTime(void) {
    unsigned char clock[8];
    struct PsTm tm;

    if (!sceCdReadClock(clock) || clock[0] != 0) {
        return -1;
    }
    tm.tm_year = func_007040F8(&clock[7]) + 100;
    tm.tm_mon = func_007040F8(&clock[6]) - 1;
    tm.tm_mday = func_007040F8(&clock[5]);
    tm.tm_hour = func_007040F8(&clock[3]);
    tm.tm_min = func_007040F8(&clock[2]);
    tm.tm_sec = func_007040F8(&clock[1]);
    tm.tm_yday = get_yday(tm.tm_year + 1900, tm.tm_mon, tm.tm_mday);
    return mktime(&tm);
}

extern int date_timer;

/* The alarm that ends a wait for the clock. */
int handler(int id, int scheduled, int actual, int *expired) {
    *expired = 1;
    date_timer = -1;
    return 0;
}
