// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > lsc_ini.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/lsc_ini.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/structs_2.h"
#include "cri/lsc_2.h"
#include "cri/lsc_crs.h"
#include "cri/lsc_err.h"
#include "cri/lsc_ini.h"
#include "cri/cri_xpts.h"
#include "cri/string_5.h"

extern Char8* volatile lsc_build;

extern Sint32 lsc_init_cnt;

LSC_OBJ lsc_obj[LSC_MAX_OBJ] = {0};

void lsc_EntrySvrInt();

void lsc_DeleteSvrInt();

/* Starts the file queues. The first call clears all the records and the error function; every call is counted.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/lsc_ini.c LSC_Init
void LSC_Init()  {
    Sint32 lock;

    lsc_build;
    LSC_LockCrs(&lock);

    if (lsc_init_cnt == 0) {
        memset(lsc_obj, 0, sizeof(lsc_obj));
        lsc_EntrySvrInt();
        LSC_EntryErrFunc(NULL, NULL);
    }

    lsc_init_cnt += 1;
    LSC_UnlockCrs(&lock);
}

/* Counts one user of the file queues out. The last one frees every queue still in use and clears the records.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/lsc_ini.c LSC_Finish
void LSC_Finish()  {
    Sint32 temp_v0;
    Sint32 var_s1;
    LSC lsc;
    Sint32 i;

    if (--lsc_init_cnt == 0) {
        for (i = 0; i < LSC_MAX_OBJ; i++) {
            lsc = &lsc_obj[i];

            if (lsc->used == 1) {
                LSC_Destroy(lsc);
            }
        }

        memset(lsc_obj, 0, sizeof(lsc_obj));
        lsc_DeleteSvrInt();
        LSC_EntryErrFunc(NULL, NULL);
    }
}
