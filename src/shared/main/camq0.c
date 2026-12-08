/* Demo camera requests.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/cam/camq0.c. */
#include "mh1/types.h"
#include "mh1/game.h"
#include "mh1/quest.h"

void DemoCameraRequest();

/* Outbreak's own: demo camera 0 */
void request_card_confirm_sound(void) {
    DemoCameraRequest(0, 0);
}

/* Requests camera mode 2 on bank 0 after the player returns. */
// src: MH1 0x00225EE0
void PlComebackCameraRequest(void) {
    DemoCameraRequest(2, 0);
}
