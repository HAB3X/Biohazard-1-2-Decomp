/* FILE 1 ONLY | game > enemies > thanatos > scripted_steps_f1.c */
/* What Thanatos does in a scene the scenario's script runs, by action (Thanatos_UpdateScripted in thanatos_f1.c).
   Games: File 1 only.
   Versions: Japanese. */
#include "scripted_steps_f1_decls.h"

void (*D_00709210[8])() = {
    func_006D0150, func_006D0360, Enemy_RunActionWithTimer, func_006D3320,
    func_006D3510, func_006D1150, func_006D20F0, Thanatos_SlideToSavedSpot,
};
