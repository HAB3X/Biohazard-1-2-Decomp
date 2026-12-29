// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001905C0.gcc.c */
/* CRI Sofdec user output (SFUO): the movie library's part for user data, extra data a movie file can carry besides its
   pictures and sound. Its start-up step, its work round and its end check.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_001905C0.gcc.c.
   The words these comments use are explained in libraries/README.md. */

void sfuo_ChkTermFlg(void *sfd);
void sfuo_ChkPrepFlg(void *sfd);
int sfuo_OutputServer(void *sfd);

/* The start-up step of the movie's user-data output (SFUO: data a movie carries besides its pictures and sound).
   It has nothing to set up, so it is empty. Out: 0 (no error). The movie library calls every part's start-up step
   when it starts.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001906D0 (the same bytes as this function, under the donor's name)
int SFUO_Init() {
    return 0;
}

/* Does one round of work for a movie's user-data output (SFUO: data a movie carries besides its pictures and sound):
   marks the part as ended when its input has ended, hands the data out, and marks the part as ready when its input is
   ready. The movie library runs it each round while a movie plays, through SFUO's table of jobs.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001906E0 (the same bytes as this function, under the donor's name)
int SFUO_ExecServer(void *sfd) {
    int ret;

    sfuo_ChkTermFlg(sfd);
    ret = sfuo_OutputServer(sfd);
    sfuo_ChkPrepFlg(sfd);
    return ret;
}

/* Says the user-data output has nothing left to finish: always 1 (yes), as this part keeps nothing back. The movie
   library asks every part this when it checks whether a movie has ended.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001907A8 (the same bytes as this function, under the donor's name)
int sfuo_IsTerm() {
    return 1;
}
