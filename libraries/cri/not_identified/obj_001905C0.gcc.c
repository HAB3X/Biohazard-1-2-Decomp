// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001905C0.gcc.c */
/* CRI Sofdec user output (SFUO): start-up and the server step.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_001905C0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_001906D0 SFUO_Init
#define func_001906E0 SFUO_ExecServer
#define func_001907A8 sfuo_IsTerm
#define func_00190838 sfuo_OutputServer

void Sofdec_latch_component_eight_word_four_from_input_flag114C_candidate(void *sfd);
void Sofdec_latch_component_eight_word_zero_from_input_flag1148_candidate(void *sfd);
int func_00190838(void *sfd);

/* Does nothing. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001906D0
int func_001906D0() {
    return 0;
}

/* Does one round of work for a movie's user-data output: notes its "input ended" flags before and after handing the
   data out.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001906E0
int func_001906E0(void *sfd) {
    int ret;

    Sofdec_latch_component_eight_word_four_from_input_flag114C_candidate(sfd);
    ret = func_00190838(sfd);
    Sofdec_latch_component_eight_word_zero_from_input_flag1148_candidate(sfd);
    return ret;
}

/* Says the user-data output has nothing left to finish: always 1.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001907A8
int func_001907A8() {
    return 1;
}
