// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001905C0.gcc.c */
/* CRI Sofdec user output (SFUO): the movie library's part for user data, extra data a movie file can carry besides its
   pictures and sound. Its start-up step, its work round and its end check.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_001905C0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

void Sofdec_latch_component_eight_word_four_from_input_flag114C_candidate(void *sfd);
void Sofdec_latch_component_eight_word_zero_from_input_flag1148_candidate(void *sfd);
int sfuo_OutputServer(void *sfd);

/* The start-up step of the movie's user-data output (SFUO: data a movie carries besides its pictures and sound).
   It has nothing to set up, so it is empty. Out: 0 (no error). The movie library calls every part's start-up step
   when it starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001906D0 (the same bytes as this function, under the donor's name)
int SFUO_Init() {
    return 0;
}

/* Does one round of work for a movie's user-data output (SFUO: data a movie carries besides its pictures and sound);
   the movie library runs it each round while a movie plays, through SFUO's table of jobs. Before handing the data out
   it copies one "input ended" mark of the movie's record (4,428 bytes in, 0x114C) into the part's state, and after, a
   second (4,424 bytes in, 0x1148). The two long helper names are our worked-out guesses (not proven yet) for the
   functions that copy those marks.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001906E0 (the same bytes as this function, under the donor's name)
int SFUO_ExecServer(void *sfd) {
    int ret;

    Sofdec_latch_component_eight_word_four_from_input_flag114C_candidate(sfd);
    ret = sfuo_OutputServer(sfd);
    Sofdec_latch_component_eight_word_zero_from_input_flag1148_candidate(sfd);
    return ret;
}

/* Says the user-data output has nothing left to finish: always 1 (yes), as this part keeps nothing back. The movie
   library asks every part this when it checks whether a movie has ended.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001907A8 (the same bytes as this function, under the donor's name)
int sfuo_IsTerm() {
    return 1;
}
