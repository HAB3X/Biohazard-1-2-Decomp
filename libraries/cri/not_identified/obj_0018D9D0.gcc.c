// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0018D9D0.gcc.c */
/* CRI Sofdec timing (SFTIM): the step of one handle at the vertical blank.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0018D9D0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

int SFSET_GetCond(void *sfd, int index);
void sftim_CntupHnVbIn(void *sfd);
int sftim_UpdateTime(void *sfd);

/* Runs once on every TV refresh (60 a second) for a movie, from SFTIM_VbIn: counts the refresh and, when the movie's
   setting 71 is 1, brings its playing time up to date. (A movie decoder keeps a numbered list of settings; what CRI
   calls number 71 is not known yet.) Out: sftim_UpdateTime's answer, or the setting's value when it is not 1.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_0018D9D0.gcc.c func_0018D9D0 (the same bytes as this function, under the donor's name)
int sftim_HnVbIn(void *sfd) {
    int cond;

    sftim_CntupHnVbIn(sfd);
    cond = SFSET_GetCond(sfd, 71);
    if (cond == 1) {
        return sftim_UpdateTime(sfd);
    }
    return cond;
}
