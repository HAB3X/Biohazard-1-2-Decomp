/* FILE 2 ONLY | online > lobby > accounts and records > online_results_and_rankings_short_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in
   src/online/lobby/accounts_and_records/online_results_and_rankings_short.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's.
   Games: File 2 only.
   Versions: Japanese. */
/* NETWK.BIN: short functions of the online results and rankings. */
#include "capcom/types_4.h"
#include "netwk_f2_screens.h"
#include "online_lobby_decls.h"
#include "lobby_accounts_and_records_f2_decls.h"
#include "results_and_rankings_short_f2_decls.h"

/* Request callbacks: gNetFront is the screen (6 ignores late answers), gNetFrontAwaitedRequest the request awaited. */

/* advance_download_sub_step: called when the lobby server has answered a file download request: moves the download
   on to its next part. Like all six functions here, it does nothing on lobby screen 6, which ignores late answers.
   Games: File 2 only.
   Versions: Japanese. */
void advance_download_sub_step(void) {
    if (gNetFront[0] != 6) {
        D_006354A2[0] += 1;
    }
}

/* func_005AA770: called when the server answers request 0xC: if that is the answer the screen was waiting for, the
   screen moves on a step.
   Games: File 2 only.
   Versions: Japanese. */
void func_005AA770(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xc)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* func_005AA7C0: the same for request 0xE.
   Games: File 2 only.
   Versions: Japanese. */
void func_005AA7C0(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xe)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* advance_lobby_sub_step: called when the server answers: moves the screen's inner step on.
   Games: File 2 only.
   Versions: Japanese. */
void advance_lobby_sub_step(void) {
    if (gNetFront[0] != 6) {
        gNetFrontSubStep[0] += 1;
    }
}

/* func_005D2EA0: the same as func_005AA770 (request 0xC), used by another screen.
   Games: File 2 only.
   Versions: Japanese. */
void func_005D2EA0(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xc)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* func_005D2EF0: the same as func_005AA7C0 (request 0xE), used by another screen.
   Games: File 2 only.
   Versions: Japanese. */
void func_005D2EF0(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xe)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}
