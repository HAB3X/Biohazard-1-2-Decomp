// cc: ee-gcc2.96 -O2 -G0 -g3
/* BOTH GAMES | libraries > cri > system > UTY_GetTmr.c */
/* CRI's utilities (UTY): reading the timer.
   From a matched decomp.me scratch (decomp.me/scratch/3taxY). The variable names are the scratch's; each asm label
   gives the name the symbol lists have for that address. (The lists call the pointer at 0x00258680 utytmr_main; the
   scratch calls it utytmr_ptr and gives utytmr_main to the timer it points to.)
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef unsigned short Uint16;
typedef int Sint32;
typedef unsigned int Uint32;
typedef long Sint64;

typedef struct {
    Sint64 current;
    Uint16 count;
} Timer;

extern Sint32 utytmr_ch __asm__("D_00258658");
extern volatile Uint32 utytmr_lock __asm__("D_00258684");
extern volatile Timer utytmr_main __asm__("D_00258660");
extern volatile Timer utytmr_sub __asm__("D_00258670");
extern volatile Timer *volatile utytmr_ptr __asm__("utytmr_main");
extern volatile Uint32 *utytmr_t_count[] __asm__("D_00223210");

/* Reads CRI's running clock: one of the console's hardware counters (chips that count up on their own at a fixed speed;
   this one holds numbers up to 65,535), widened so it never wraps. Each time the counter is seen to have gone back to
   the start, 65,536 is added. Out: the count; 0 when no counter is in use.
   Name: CRI's, from Monster Hunter's symbol list. The movie player times its work with it while a movie plays
   (sfply_ExecOne, sfmpv_DecodeFrm).
   Games: Both games.
   Versions: Japanese. */
// src: DECOMPME 3taxY.c UTY_GetTmr
Sint64 UTY_GetTmr(void) {
    Sint64 tmr;
    Uint16 count;

    if (utytmr_ch == -1) {
        return 0;
    }

    tmr = 0;
    /* Count this call in. A call that arrives while another is half-way through (from an interruption) is told apart
       by the count. */
    utytmr_lock++;
    if (utytmr_lock == 1) {
        /* The ordinary case: work on a spare copy, read the counter, add 65,536 if it wrapped, and store the new
           state. */
        utytmr_sub = utytmr_main;
        utytmr_ptr = &utytmr_sub;
        count = *utytmr_t_count[utytmr_ch] & 0xFFFF;
        if (count < utytmr_main.count) {
            utytmr_main.current += 0x10000;
        }
        utytmr_main.count = count;
        tmr = count + utytmr_main.current;
        utytmr_ptr = &utytmr_main;
    /* A call inside another: read the counter against the state the outer call is using, without storing anything. */
    } else {
        count = *utytmr_t_count[utytmr_ch] & 0xFFFF;
        tmr = count + utytmr_ptr->current;
        if (count < utytmr_ptr->count) {
            tmr += 0x10000;
        }
    }
    utytmr_lock--;
    return tmr;
}
