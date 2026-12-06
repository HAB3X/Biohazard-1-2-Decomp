// cc: ee-gcc2.96 -O2 -G0
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00323a00.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define D_003D9F74 htci_execserver_enter_flg
#define D_003D9FE0 htg_ci_obj
#define htCiExecHndl htci_update_handle_from_request_state
#include "godhand/criStm.h"
#include "godhand/globals.h"

extern char D_003D9FE0[];

extern void htCiExecHndl(char *a0);

// src: GODHAND src/cod/00323a00.c htCiExecServer
void htCiExecServer(void)  {
    int s2;
    char *s0;
    int s1;
    if (SVM_TestAndSet(&D_003D9F74) != 0) {
        s2 = 1;
        s0 = D_003D9FE0;
        s1 = 0xC;
        do {
            if (*s0 == s2) {
                htCiExecHndl(s0);
            }
            s1--;
            s0 += 0x30;
        } while (s1 >= 0);
        D_003D9F74 = 0;
    }
}
