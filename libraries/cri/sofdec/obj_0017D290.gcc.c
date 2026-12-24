// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > obj_0017D290.gcc.c */
/* CRI Sofdec buffers (SFBUF): the data that can be read from a ring.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0017D290.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define SFX_GetMaxAlpha SFBUF_RingGetRead
#define SFXSUD_Init sfbuf_RingGetSub

struct SfdBufStat;

int SFXSUD_Init(void *sfd, int index, struct SfdBufStat *stat, int line);

/* Says where the data waiting in one of a movie decoder's ring areas lies, as up to two pieces. The name here does
   not fit what the code does; it is kept until the right one is proven.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_0017D290.gcc.c SFX_GetMaxAlpha
int SFX_GetMaxAlpha(void *sfd, int index, struct SfdBufStat *stat) {
    return SFXSUD_Init(sfd, index, stat, 1);
}
