/* FILE 2 ONLY | engine > starting up > task_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/engine/starting_up/task.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's.
   Games: File 2 only.
   Versions: Japanese. */
#include "sce.h"
#include "task.h"
#include "game_setup.h"
#include "engine_starting_up_decls.h"

/* func_001B7A10: gets the game ready to go to File 2's network screens. It puts the task NetTask_ConnectAndRun (in
   NETWK.BIN, overlay 3) in task slot 4 and asks for overlays 3 (NETWK.BIN) and 9 (NETAQ.BIN) ("overlays": program files
   loaded from the disc when needed). The first call, to get_session_mode_byte, has no effect: its answer is thrown
   away. The name is its address; no caller has been found, and no table we have searched lists it.
   Games: File 2 only.
   Versions: Japanese. */
void func_001B7A10(void) {
    get_session_mode_byte();
    replace_resident_callback_slot(D_00594220, 4);
    request_overlays(3, 9);
}
