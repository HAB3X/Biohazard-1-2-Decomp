// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 0035fc88.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0035fc88.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/sfxlib.h"
typedef struct {
    char pad0[0x14];
    SjTagRec rec; /* 0x14 */
    char pad20[4];
    SfxZmvTagState *sfxz;       /* 0x24 */
} TagHn;
extern Sint8 D_002230B8[];
extern Sint8 D_002230C0[];


/* Gives the picture converter a picture's extra tagged information (named pieces of data a movie can carry with a
   picture). It looks inside for the depth-movie piece, between the tag names "SFXZ" and "SFXINFE" (D_002230B8 and
   D_002230C0), and hands that piece, or nothing, to the depth helper (SFXZ_SetTagInf). Last it marks the record as
   holding tag information (SJ_TAG_SET). Runs while a movie plays, as each picture's tag information is read
   (mwsftag_GetSFXinfFromAinf).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/0035fc88.c SFX_SetTagInf
void SFX_SetTagInf(TagHn *hn, Sint8 *data, Sint32 len) {
    SjTagRec *rec = &hn->rec;
    SjChunk ck;
    SjChunk tag;
    SfxZmvTagState *sfxz;

    rec->ck.data = data;
    rec->ck.len = len;
    sfxz = hn->sfxz;
    ck.data = data;
    ck.len = len;
    if (SJ_SearchTag(&ck, D_002230B8, D_002230C0, &tag) == 0)
        SFXZ_SetTagInf(sfxz, 0, 0);
    else
        SFXZ_SetTagInf(sfxz, tag.data, tag.len);
    rec->set = SJ_TAG_SET;
}
