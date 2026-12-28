// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > not sorted yet > code_entry_digits_f1.c */
/* Entering the digits of a four-digit code lock (File 1). */

#include "common.h"
#include "gamedecl.h"
#include "code_entry_digits_f1_decls.h"
#include "ctrl_bits.h"
#include "ctrl.h"

/* One frame of entering the code: any arrow press plays the click (sound 0xB); up and down change the digit under the
   cursor (0 to `max`, wrapping round), left and right move the cursor, the confirm button goes on to the check with
   sound 0xC and the cancel button goes to `cancelStep`. Then it draws the code line again and shows message `msg`.
   Task_RunCodeEntry calls it. CodeEntry_EditDigitsAndWriteGlyphs is its twin for the other kind of code line.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void CodeEntry_EditDigitsAndRedrawLine(DigitEntry *j, s32 max, s32 cancelStep, s32 msg) {
    if (gMenuPadRepeat[0] & 0xF) {
        play_bank_sound_default(0xB, 0);
    }
    if (gMenuPadRepeat[0] & 1) {
        j->digit[j->cursor] = (s16)max <= j->digit[j->cursor] ? 0 : j->digit[j->cursor] + 1;
    } else if (gMenuPadRepeat[0] & 2) {
        j->digit[j->cursor] = 0 >= j->digit[j->cursor] ? (s16)max : j->digit[j->cursor] - 1;
    } else if (gMenuPad.pressed & CTRL_LEFT) {
        j->cursor = 0 >= j->cursor ? 0 : j->cursor - 1;
    } else if (gMenuPad.pressed & CTRL_RIGHT) {
        j->cursor = j->cursor >= 3 ? 3 : j->cursor + 1;
    } else if (D_0048C020[0] & CTRL_CONFIRM) {
        j->step++;
        play_bank_sound_default(0xC, 0);
        return;
    } else if (D_0048C020[0] & 0x10) {
        j->step = cancelStep;
    }
    CodeEntry_RedrawLine(j);
    Prompt_ShowMessage(msg, 1);
    Prompt_DrawLines(D_0070E2A4, 1, 1, 0x50, 0x198);
}
