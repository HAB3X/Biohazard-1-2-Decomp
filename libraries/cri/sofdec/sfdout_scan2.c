// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdout_scan2.c */
/* CRI Sofdec video output element: the ended mark and the calls with nothing to do.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdout.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* likely: SFTRN_SetTermFlg (high; DW4's code) */
#define SFTRN_SetTermFlg Sofdec_set_component_cached_status_word_four_candidate
#ifdef VERSION_F2   /* File 2's names for these */
#define Sofdec_set_component_cached_status_word_four_candidate func_00177920
#endif
#include "cri/sfdply_ob.h" /* Outbreak's layout */

#define SFOUT_SLOT 6

int sfvom_IsTerm(SfdPly *hn);

/* The picture-output stage's "start up": nothing to do. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c SFVOM_Init
int SFVOM_Init(void) {
    return 0;
}

/* The picture-output stage's "shut down": nothing to do. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c SFVOM_Finish
int SFVOM_Finish(void) {
    return 0;
}

/* Marks the picture-output stage as ended once its input area has had its last data and the last picture's time has
   passed.
   Games: Both games; File 2 also has its own copy in sfdout_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c sfvom_ChkTermFlg
void sfvom_ChkTermFlg(SfdPly *hn) {
    if (SFTRN_GetTermFlg(hn, SFOUT_SLOT) != 1 && SFBUF_GetTermFlg(hn, hn->trn[SFOUT_SLOT].bufIn) == 1
        && sfvom_IsTerm(hn) != 0) {
        SFTRN_SetTermFlg(hn, SFOUT_SLOT, 1);
    }
}

/* The picture-output stage's "free": nothing to do. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c SFVOM_Destroy
int SFVOM_Destroy(void) {
    return 0;
}

/* The picture-output stage's "pause": nothing to do. Out: 0.
   Games: Both games; File 2 also has its own copy in sfd_vom_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c SFVOM_Pause
int SFVOM_Pause(void) {
    return 0;
}
