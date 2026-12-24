// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfdrec_f2.c */
/* CRI Sofdec seeking: the record a seek uses.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define SFD_EntrySeek func_00174368
#define SFD_IsHeadAnalyEnd func_00174480
#define SFD_IsSeekAble func_00174808
#define SFD_SetByteRate func_00174D10
#define SFD_SetFileSize func_00174C18
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfsee_IsHeadAnalyEnd(SfdRec *record, int *running);
void sfsee_IsSeekAble(SfdRec *record, int *ready);
int sfsee_UpdateEByteRate(SfdPly *hn);

/* Gives a decoder the jump record (the notes a game supplies so that a movie can be started from any time, not only
   its beginning). Out: 0. An invalid decoder record is an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFD_EntrySeek
int SFD_EntrySeek(void *sfd, SfdRec *rec) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000151);
    }
    h->see.rec = rec;
    return 0;
}

/* Says, through `running`, whether the reading of the movie's header and rates has finished. Out: 0. An invalid
   decoder record is an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFD_IsHeadAnalyEnd
int SFD_IsHeadAnalyEnd(SfdPly *hn, int *running) {
    *running = 0;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000154);
    }
    sfsee_IsHeadAnalyEnd(hn->see.rec, running);
    return 0;
}

/* Says, through `ready`, whether the movie can be started from any time yet. Out: 0. An invalid decoder record is an
   error.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFD_IsSeekAble
int SFD_IsSeekAble(SfdPly *hn, int *ready) {
    *ready = 0;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000155);
    }
    sfsee_IsSeekAble(hn->see.rec, ready);
    return 0;
}

/* Stores the movie's file size in the jump record, and works out again the rate used for jumping. Out: 0. An invalid
   decoder record is an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFD_SetFileSize
int SFD_SetFileSize(void *sfd, int value) {
    SfdPly *hn = sfd;
    SfdRec *record;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000159);
    }
    record = hn->see.rec;
    if (record == 0) {
        return 0;
    }
    record->fsize = value;
    sfsee_UpdateEByteRate(hn);
    return 0;
}

/* Stores the movie's data rate, as the game knows it, in the jump record, and works out again the rate used for
   jumping. Out: 0. An invalid decoder record is an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFD_SetByteRate
int SFD_SetByteRate(void *sfd, int value) {
    SfdPly *hn = sfd;
    SfdRec *record;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF00015B);
    }
    record = hn->see.rec;
    if (record == 0) {
        return 0;
    }
    record->byterate = value;
    sfsee_UpdateEByteRate(hn);
    return 0;
}
