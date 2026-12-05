/* GAME.BIN: starting a streamed sound at a volume. Monster Hunter's sound code compiles to the same bytes.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/sys/adxs03.c. */

void str_play_sub(int ch, int file, int vol, int pause);

/* Plays file on stream ch at vol, not paused. */
// src: MH1 0x001009B0
void str_play_vol(int ch, int file, int vol) {
    str_play_sub(ch, file, vol, 0);
}
