// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0018D9D0.gcc.c */
/* CRI Sofdec timing (SFTIM): the step of one handle at the vertical blank.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0018D9D0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_0018D208 SFSET_GetCond
#define func_0018D9D0 sftim_HnVbIn
#define func_0018DA20 sftim_CntupHnVbIn
#define func_0018E5A8 sftim_UpdateTime

int func_0018D208(void *sfd, int index);
void func_0018DA20(void *sfd);
int func_0018E5A8(void *sfd);

/* Runs once on every screen refresh for a movie: counts the refresh and, when the movie's setting 71 is on, brings its
   playing time up to date.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_0018D9D0.gcc.c func_0018D9D0
int func_0018D9D0(void *sfd) {
    int cond;

    func_0018DA20(sfd);
    cond = func_0018D208(sfd, 71);
    if (cond == 1) {
        return func_0018E5A8(sfd);
    }
    return cond;
}
