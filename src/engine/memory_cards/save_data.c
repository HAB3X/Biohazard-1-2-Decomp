/* BOTH GAMES | engine > memory cards > save_data.c */
/* The save image: the block of data written to the memory card as File 1's save, and how it is built, scrambled and
   read back. The image is a heading (when it was saved, the options) and three sections: the game records (scores, what
   has been unlocked), the suspended game (a scenario saved part way, to carry on later) and the update patch (fixes the
   game downloaded online). build_save_image makes one and scramble_save_image protects it with a check sum (a total of
   its contents, which shows when a save has been damaged); unscramble_and_read_save_image puts a loaded one back.

   File 2's profile code (own4_f2.c) uses the same scrambling.

   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "options.h"
#include "cri.h"
#include "sce.h"
#include "mcjob.h"
#include "sdk/libcdvd_3.h"
#include "src/engine/memory_cards/card_jobs.h"
#include "src/engine/memory_cards/save_work.h"
#ifdef VERSION_F1_PAL
#define GAME_RECORDS_SIZE 0x241C
#else
#define GAME_RECORDS_SIZE 0x4234
#endif
#ifdef VERSION_F2_PAL
#define SAVE_HALFWORDS 0x123D
#else
#define SAVE_HALFWORDS 130652
#endif

/* When a save was made, as pack_card_timestamp writes it into the save's heading. */
typedef struct {
    u8 weekday;
    u8 second;
    u8 minute;
    u8 hour;
    u8 day;
    u8 month;
    u16 year;
} SaveTime;

#ifdef VERSION_F1_US
extern u8 gSuspendedGameUnk1B[];    /* saved with the suspended game */
extern char gVersionStamp[];           /* name of the patch set in use */
#endif

void scramble_save_image(u16 *s);

s32 unscramble_save_image(u16 *s);
#if defined(VERSION_F1_US) || defined(VERSION_F2_US)
#define SAVE_MAGIC 0x5963
#elif defined(VERSION_F2_PAL)
#define SAVE_MAGIC 0x2164
#else
#define SAVE_MAGIC 0x6756
#endif

/* Turns a number the console's clock gives in BCD (each half of the byte is one decimal digit: 0x59 is 59) into a plain
   number.
   Called when the save's time is stamped from the console's clock.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 BcdToDec(u8 x) {
    return (x >> 4 & 0xF) * 10 + (x & 0xF);
}

/* Writes when the save is made into its heading: the console's clock (or, when the clock cannot be read, the time the
   card was opened), turned to local time: year, month, day, hour, minute, second and the day of the week.
   build_save_image runs it each time the game saves.
   Name: worked out from what it does (first given by a fan's label list).

   @bug: the weekday formula needs January and February counted as months 13 and 14 of the year before; they aren't, so
   their weekdays come out wrong.

   Games: File 1 only.
   Versions: Japanese. */
void pack_card_timestamp(SaveTime *t) {
    sceCdCLOCK clk;

    /* No clock: use the time the card was opened. */
    if (sceCdReadClock(&clk) == 0) {
        memcpy(&clk, &gCardOpenClock, 8);
    }
    sceScfGetLocalTimefromRTC(&clk);
    t->year = BcdToDec(clk.year) + 2000;
    t->month = BcdToDec(clk.month);
    t->day = BcdToDec(clk.day);
    t->hour = BcdToDec(clk.hour);
    t->minute = BcdToDec(clk.minute);
    t->second = BcdToDec(clk.second);
    /* The day of the week (0 to 6), from a calendar formula. */
    t->weekday = (t->day + (t->year + t->year / 4 - t->year / 100 + t->year / 400 + (t->month * 13 + 8) / 5)) % 7;
}

/* Copies the options (16 bytes) and the autosave switch into the save's heading; the suspended game marker is cleared
   until write_suspended_game_to_save sets it.
   Runs each time the game saves to the memory card (build_save_image).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void fill_save_header(u8 *p) {
    memcpy(p + 8, gSavedOptions, 0x10);
    p[0x18] = gAutosaveOn[0];
    p[0x19] = 0;
#ifdef VERSION_F1_US
    p[0x1B] = 0;
#endif
}

/* Clears the first 64 KB (65,536 bytes) of the save's sections and copies the game records (16,948 bytes) to their
   start.
   Runs each time the game saves to the memory card.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void reset_save_image(u8 *b) {
#ifdef VERSION_F1_PAL
    memset(b, 0, sizeof(b));   /* original bug: the size of the pointer, not of the sections */
#else
    memset(b, 0, 0x10000);
#endif
    memcpy(b, gSystemSave, GAME_RECORDS_SIZE);
}

/* Copies the suspended game (28,672 bytes), the start-up details that go with it (48 bytes) and whether there is one
   into the save. Its section is cleared first.
   Runs each time the game saves to the memory card.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void write_suspended_game_to_save(u8 *head, u8 *b) {
    head[0x19] = gHasSuspendedGame[0];
#ifdef VERSION_F1_US
    head[0x1B] = gSuspendedGameUnk1B[0];
#endif
    memset(b + 0x10000, 0, 0x1FBC0);
    memcpy(b + 0x10000, gSuspendedGame, 0x7000);
#ifndef VERSION_F1_US
    memcpy(b + 0x17000, &gBootInfo, 0x30);
#endif
}

/* Copies the update patch (32 KB) and its heading (64 bytes) into the save.
   Runs each time the game saves to the memory card.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void write_update_patch_to_save(u8 *b) {
    memcpy(b + 0x2FBC0, gUpdatePatch, 0x8000);
    memcpy(b + 0x37BC0, gUpdatePatchInfo, 0x40);
}

/* Builds the whole save in buf1: the time it was saved, the options, the game records, the suspended game and the
   update patch, then scrambles it with its check sum. Runs each time File 1 saves (the save screens, the automatic save
   and the rewrite after a load).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void build_save_image(SaveScreenWork *w) {
    u8 *image = (u8 *)w->buf1;
    u8 *a = image + 8;
    u8 *b = image + 0x108;

    pack_card_timestamp((SaveTime *)a);
    fill_save_header(a);
    reset_save_image(b);
    write_suspended_game_to_save(a, b);
    write_update_patch_to_save(b);
    scramble_save_image((u16 *)image);
}

/* Puts the saved options back and applies them, with the autosave switch and whether the save has a suspended game.
   Runs when a save is loaded from the memory card.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void read_options_from_save(u8 *a) {
    memcpy(gSavedOptions, a + 8, 0x10);
    apply_saved_options();
    gAutosaveOn[0] = ((s8 *)a)[0x18];
    gHasSuspendedGame[0] = ((s8 *)a)[0x19];
#ifdef VERSION_F1_US
    gSuspendedGameUnk1B[0] = ((s8 *)a)[0x1B];
#endif
}

/* Puts the saved game records (16,948 bytes) back.
   Runs when a save is loaded from the memory card.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void read_game_records_from_save(u8 *b) {
    memcpy(gSystemSave, b, GAME_RECORDS_SIZE);
}

/* Puts the saved suspended game and its start-up details back, and marks whether one was loaded.
   Runs when a save is loaded from the memory card.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void read_suspended_game_from_save(u8 *b) {
    memcpy(gSuspendedGame, b + 0x10000, 0x7000);
#ifndef VERSION_F1_US
    memcpy(&gBootInfo, b + 0x17000, 0x30);
    gLoadedSuspendedGame[0] = gHasSuspendedGame[0];
#endif
}

/* Puts the saved update patch and its heading back.
   Runs when a save is loaded from the memory card.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void read_update_patch_from_save(u8 *b) {
#ifdef VERSION_F1_US
    s32 i;
    u8 *info;

#endif
    memcpy(gUpdatePatch, b + 0x2FBC0, 0x8000);
    memcpy(gUpdatePatchInfo, b + 0x37BC0, 0x40);
#ifdef VERSION_F1_US
    /* the patch's build becomes the one in use; the loop tests the first letter every time */
    for (i = 0, info = gUpdatePatchInfo; i < 8; i++) {
        if (*info != 0) {
            break;
        }
    }
    if (i != 8) {
        strncpy(gVersionStamp, (char *)info, 8);
    }
#endif
}

/* Reads a save loaded into buf2: unscrambles it and checks its check sum, then puts each section back (options, game
   records, suspended game, update patch). Answers 0, or -1 when it is not a good save (nothing is put back). Runs when
   File 1 loads its save (the memory card check at start-up and the load screens).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 unscramble_and_read_save_image(SaveScreenWork *w) {
    u8 *buf = (u8 *)w->buf2;
    u8 *a = buf + 8;
    u8 *b = buf + 0x108;

    if (unscramble_save_image((u16 *)buf) < 0) {
        return -1;
    }
    read_options_from_save(a);
    read_game_records_from_save(b);
    read_suspended_game_from_save(b);
    read_update_patch_from_save(b);
    return 0;
}

/* Throws the suspended game away when the save screen was opened from the start-up card check or the title menus (modes
   0 and 1); from the other screens (modes 2 to 4) it is kept. The save screens run it before saving.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void clear_suspended_game_from_menus(SaveScreenWork *w) {
    switch (w->mode) {
    case 0:
    case 1:
        gHasSuspendedGame[0] = 0;
        memset(gSuspendedGame, 0, 0x7000);
#ifndef VERSION_F1_US
        memset(&gBootInfo, 0, 0x30);
#endif
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
}

/* Scrambles the save so it cannot be read or changed by hand: writes the heading (the mark 0x6756, the key, the check
   sum of the plain contents), then changes each of the 130,652 two-byte words (261,304 bytes) with a key that moves on
   after every word (key times 0xB0, remainder by 0xFF53). The key starts as a random number.
   Runs each time the game saves to the memory card.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void scramble_save_image(u16 *s) {
    s32 i;
    u16 key = random_number(1);
#ifdef VERSION_F2_PAL
    u16 *sum;
#else
    u16 *sum = s + 2;
#endif

#ifdef VERSION_F2_PAL
    *s++ = SAVE_MAGIC;
    *s++ = key;
    sum = s;
    *s++ = 0;
    *s++ = 0;
#else

    /* The heading: the mark that says it is a save, the key, and the check sum (counted below). */
    s[0] = SAVE_MAGIC;
    s[1] = key;
    s[2] = 0;
    s[3] = 0;
    s += 4;
#endif
    /* Add each word to the check sum, then scramble it; the key moves on (a 0 key becomes 1). */
    for (i = 0; i < SAVE_HALFWORDS; i++) {
        *sum += *s;
        *s ^= key;
        s++;
        if (key == 0) {
            key = 1;
        }
        key = key * 0xB0 % 0xFF53;
    }
}

/* Undoes scramble_save_image and checks the result. Answers 0 when the save is good, -1 when it lacks the mark 0x6756
   (not a save), -2 when the check sum is wrong (a damaged save).
   Runs when a save is loaded from the memory card.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 unscramble_save_image(u16 *s) {
    u16 key;
    s32 i;
    u16 sum;
    u16 total;

    /* No mark: not a save. */
    if (s[0] != SAVE_MAGIC) {
        return -1;
    }
#ifdef VERSION_F2_PAL
    s++;
    key = *s++;
#else
    key = s[1];
#endif
    total = 0;
#ifdef VERSION_F2_PAL
    sum = *s++;
    s++;
#else
    sum = s[2];
    s += 4;
#endif
    /* Unscramble each word with the same moving key and add it up. */
    for (i = 0; i < SAVE_HALFWORDS; i++) {
        *s ^= key;
        total += *s;
        s++;
        if (key == 0) {
            key = 1;
        }
        key = key * 0xB0 % 0xFF53;
    }
    /* The total must equal the check sum the save was written with. */
    if (sum != total) {
        return -2;
    }
    return 0;
}

