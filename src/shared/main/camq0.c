/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/cam/camq0.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/types.h"
#include "mh1/game.h"
#include "mh1/quest.h"

extern u8 quest_clear_camera_tbl[];

void DemoCameraRequest();

void QuestClearCameraRequest(void);

void RedDragonEscapeCamera(void *e);

void F_DragonEscapeCamera(u8 *e);

void PlayerDieCameraRequest(void);


/* Outbreak's own: demo camera 0 */
void func_001C3BB0(void) {
    DemoCameraRequest(0, 0);
}

// src: MH1 0x00225EE0
void PlComebackCameraRequest(void) {
    DemoCameraRequest(2, 0);
}

void PilebunkerCameraRequest(void);
