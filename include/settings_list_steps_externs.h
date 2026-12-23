/* BOTH GAMES | include > settings_list_steps_externs.h */
#ifndef SETTINGS_LIST_STEPS_EXTERNS_H
#define SETTINGS_LIST_STEPS_EXTERNS_H

#include "common.h"
#include "ctrl.h"

/* The menus' pad as the struct it is. Most files read it as `s32 gMenuPad[]` (save_work.h); this one needs the
   struct: read through the array, 3.0b38 keeps the first read of `pressed` after a byte store to the settings work,
   where the original reads it again. */
extern Ctrl gMenuPad;

void yn_mc_set_current(u8 *mc, s32 slot);
s32 Yn_McGmfileCheck(u8 *mc);
s32 Yn_McFormat(u8 *mc);

#endif
