// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 00323a00.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00323a00.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/criStm.h"
#include "cri/globals_2.h"

extern void *getElemInfPtr(void *a, int b);

/* Reads the number of channels (1 mono, 2 stereo) of one sound track from a movie file's header. Runs as a movie
   starts, when the movie decoder reads the movie file's header (SFHDS_ProcessHdr). In: the header reader's record; the
   track's number; where to put the answer. Out: 1 when read; 0 when the header has no such track or it is not a sound
   track.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy in SFH_AnlyElemChNum_f2.c.
   Versions: Japanese. */
// src: GODHAND src/cod/00323a00.c SFH_AnlyElemChNum
int SFH_AnlyElemChNum(void *a0, int a1, int *a2)  {
    int s0;
    void *s1;
    int r;

    s0 = a1 & 0xFF;
    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    s1 = getElemInfPtr(a0, s0);
    if (!s1)
        return 0;
    /* The track's stream number says its kind: 0xC0 marks a sound track, 0xE0 a picture track. */
    r = chkStmId(s0);
    if (r != 0xC0)
        return 0;
    *a2 = *(unsigned char *)((char *)s1 + 0x1B); /* byte 27 of the track's entry in the header */
    return 1;
}

/* Reads the sampling rate of one sound track from a movie file's header, in sound values a second (for example 44,100).
   Runs as a movie starts, when the movie decoder reads the movie file's header (SFHDS_ProcessHdr). In: the header
   reader's record; the track's number; where to put the answer. Out: 1 when read; 0 when the header has no such track
   or it is not a sound track.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy in SFH_AnlyElemSmpHz_f2.c.
   Versions: Japanese. */
// src: GODHAND src/cod/00323a00.c SFH_AnlyElemSmpHz
int SFH_AnlyElemSmpHz(int a0, int a1, int *a2)  {
    void *s1;
    int s0;
    s0 = a1 & 0xFF;
    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    /* The track's stream number says its kind: 0xC0 marks a sound track, 0xE0 a picture track. */
    if (chkStmId(s0) != 0xC0) {
        return 0;
    }
    *a2 = *(int *)((char *)s1 + 0x1C); /* byte 28 of the track's entry in the header */
    return 1;
}

__attribute__((section(".text.sfmps_CopyElemOutSj")))
int sfmps_CopyElemOutSj(int a0, int (*a1)(int, int), int a2, int a3, int a4, int a5);

/* Reads how one sound track of a movie is packed, from the movie file's header: a number (1 is MPEG sound, the kind
   that comes in layers, see SFH_AnlyElemLayer; what the other numbers stand for is not known yet). Runs as a movie
   starts, when the movie decoder reads the movie file's header (SFHDS_ProcessHdr). In: the header reader's record; the
   track's number; where to put the answer. Out: 1 when read; 0 when the header has no such track or it is not a sound
   track.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 1 also has its own copy in SFH_AnlyElemCodecAud_f1.c.
   Versions: Japanese. */
// src: GODHAND src/cod/00323a00.c SFH_AnlyElemCodecAud
int SFH_AnlyElemCodecAud(int a0, int a1, int *a2)  {
    int s0;
    int s1;
    int v0;
    int v1;

    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (!s1) {
        return 0;
    }
    /* The track's stream number says its kind: 0xC0 marks a sound track, 0xE0 a picture track. */
    v0 = chkStmId(s0);
    v1 = 0xC0;
    if (v0 != v1) {
        return 0;
    }
    v1 = ((unsigned char *)s1)[25];
    *a2 = v1;
    return 1;
}

/* Reads how one picture track of a movie is packed, from the movie file's header: a number (what each number stands for
   is not known yet). Runs as a movie starts, when the movie decoder reads the movie file's header (SFHDS_ProcessHdr).
   In: the header reader's record; the track's number; where to put the answer. Out: 1 when read; 0 when the header has
   no such track or it is not a picture track.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy in SFH_AnlyElemCodecVid_f2.c.
   Versions: Japanese. */
// src: GODHAND src/cod/00323a00.c SFH_AnlyElemCodecVid
int SFH_AnlyElemCodecVid(int a0, int a1, int *a2)  {
    int s0;
    int s1;

    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    /* The track's stream number says its kind: 0xC0 marks a sound track, 0xE0 a picture track. */
    if (chkStmId(s0) != 0xE0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x19); /* byte 25 of the track's entry in the header */
    return 1;
}

/* Reads the picture rate of one picture track from a movie file's header: the header holds a code, and getPicRate turns
   it into pictures a second times 1,000 (29,970 for the TV's 29.97 pictures a second). Runs as a movie starts, when the
   movie decoder reads the movie file's header (SFHDS_ProcessHdr). In: the header reader's record; the track's number;
   where to put the answer. Out: 1 when read; 0 when the header has no such track or it is not a picture track.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 1 also has its own copy in SFH_AnlyElemPicRate_f1.c.
   Versions: Japanese. */
// src: GODHAND src/cod/00323a00.c SFH_AnlyElemPicRate
int SFH_AnlyElemPicRate(int a0, int a1, int *a2)  {
    int s0;
    int s1;

    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    /* The track's stream number says its kind: 0xC0 marks a sound track, 0xE0 a picture track. */
    if (chkStmId(s0) != 0xE0) {
        return 0;
    }
    *a2 = getPicRate(*(unsigned char *)((char *)s1 + 0x1F)); /* byte 31 of the track's entry in the header */
    return 1;
}

/* Reads the data rate of one picture track from a movie file's header, as the header states it (its unit is not known
   yet); 0 when the header leaves it open, which it stores as 0xFFFF, the largest two-byte number. Runs as a movie
   starts, when the movie decoder reads the movie file's header (SFHDS_ProcessHdr). In: the header reader's record; the
   track's number; where to put the answer. Out: 1 when read; 0 when the header has no such track or it is not a picture
   track.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 1 also has its own copy in SFH_AnlyElemBitRate_f1.c.
   Versions: Japanese. */
// src: GODHAND src/cod/00323a00.c SFH_AnlyElemBitRate
int SFH_AnlyElemBitRate(int a0, int a1, int *a2)  {
    void *s1;
    int s0;
    int v1;
    int a0t;
    s0 = a1 & 0xFF;
    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    /* The track's stream number says its kind: 0xC0 marks a sound track, 0xE0 a picture track. */
    if (chkStmId(s0) != 0xE0) {
        return 0;
    }
    v1 = (unsigned short)(*(unsigned short *)((char *)s1 + 0x1A)); /* byte 26 of the track's entry in the header */
    /* A stored 0xFFFF (the largest two-byte number) is the header's "left open": it gives 0. */
    a0t = v1 ^ 0xFFFF;
    v1 = a0t ? v1 : 0;
    *a2 = v1;
    return 1;
}
