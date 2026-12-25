/* BOTH GAMES | engine > sound > camq0.c */
/* Two small sound calls. Their names are Monster Hunter's camera requests, which compile to the same bytes, but
   here neither touches a camera: play_bank_sound_default (sebank.c) plays sound id of a bank, and
   Sound_PlayCursor plays the cursor sound.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/cam/camq0.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "engine_sound_decls.h"


/* request_card_confirm_sound: plays the menu's "chosen" sound (sound 0 of sound set 0). The memory card screens use
   it when a button is accepted.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_card_confirm_sound(void) {
    play_bank_sound_default(0, 0);
}

/* Sound_PlayCursor: plays the menu's "cursor moved" sound (sound 2 of sound set 0). The memory card screens use it
   when the cursor moves.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00225EE0
void Sound_PlayCursor(void) {
    play_bank_sound_default(2, 0);
}
