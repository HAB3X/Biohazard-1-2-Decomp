/* FILE 2 ONLY | offline mode > stubs_f2.c */
/* Two empty functions of File 2 (no File 1 twin in this file).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"

void Partner_DoNothingF2(void);
void func_007EDE80(void);

/* Partner_DoNothingF2: does nothing. It is the first entry (number 0, "no action") of the offline
   partners' list of actions (D_00839460, single_ptr_tables_f2.c), the same place File 1's
   single_actor_idle_action_noop has, so a partner with no action to do calls it and nothing happens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Partner_DoNothingF2(void) {
}

/* func_007EDE80: does nothing, and nothing in the code calls it or keeps its address: an empty function left in
   the game. It has no job to name it by, so it keeps its number name.
   Games: File 2 only.
   Versions: Japanese. */
void func_007EDE80(void) {
}
