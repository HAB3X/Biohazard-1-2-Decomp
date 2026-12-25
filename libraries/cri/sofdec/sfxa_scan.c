// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxa_scan.c */
/* CRI SFX, alpha part (SFXA): its work and a handle's start values.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxa.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

typedef struct SfxaLib {
    int nhn;
    int maxhn;
    SfxaHn hn[8];
} SfxaLib;

extern SfxaLib sfxa_lib;

/* Clears the see-through part's shared record, with room for 8 see-through records.
   Name: CRI's, from Monster Hunter's symbol list. Runs once, when the see-through part starts (SFXA_Init).
   Games: Both games; File 2 also has its own copy in sfxalp_InitLibWork_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c sfxalp_InitLibWork
void sfxalp_InitLibWork(void) {
    memset(&sfxa_lib, 0, sizeof(SfxaLib));
    sfxa_lib.maxhn = 8;
}

/* Finds a free see-through record. Out: the record, or 0.
   Code note: the record's in-use word is read as `volatile` (fetched from memory every time), as the movie player's own
   records are; only that rebuilds the original program, and God Hand's and Digimon World 4's decomps needed the same.
   Name: CRI's, from Monster Hunter's symbol list. Runs when a movie opens and a see-through record is taken
   (SFXA_Create).
   Games: Both games; File 2 also has its own copy in sfxa_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c sfxalp_SearchFreeHn
SfxaHn *sfxalp_SearchFreeHn(void) {
    int maxhn = sfxa_lib.maxhn;
    SfxaHn *tbl = sfxa_lib.hn;
    SfxaHn *hn;
    int i;

    for (i = 0; i < maxhn; i++) {
        hn = &tbl[i];
        if (hn->used == 0) {
            return (SfxaHn *)hn;
        }
    }
    return 0;
}

/* Gives a see-through record its starting settings: the ordinary way round, brightness limits 31 and 100 (brightness
   runs from 0 to 255), table still to be built.
   Name: CRI's, from Monster Hunter's symbol list. Runs when a movie opens and a see-through record is taken
   (SFXA_Create).
   Games: Both games.
   Versions: Japanese. */
void sfxalp_InitHn(SfxaHn *hn) {
    SfxaPrm *prm = &hn->prm;

    prm->mode = 0;
    prm->lo = 31;
    prm->hi = 100;
    hn->changed = 1;
}
