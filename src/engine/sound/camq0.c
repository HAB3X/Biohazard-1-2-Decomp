/* BOTH GAMES | engine > sound > camq0.c */
/* Two small calls that play the menu's confirm and cursor sounds (request_card_confirm_sound, Sound_PlayCursor). Their
   code compiles to the same bytes as two of Monster Hunter's camera requests, but neither touches a camera.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/cam/camq0.c. */
#include "capcom/types_4.h"
#include "engine_sound_decls.h"


/* request_card_confirm_sound: plays the menu's "chosen" sound (sound 0 of sound set 0). The memory card screens use
   it when a button is accepted.
   Name: from a fan's label list. */
void request_card_confirm_sound(void) {
    play_bank_sound_default(0, 0);
}

/* Sound_PlayCursor: plays the menu's "cursor moved" sound (sound 2 of sound set 0). The memory card screens use it
   when the cursor moves. */
// src: MH1 0x00225EE0
void Sound_PlayCursor(void) {
    play_bank_sound_default(2, 0);
}
