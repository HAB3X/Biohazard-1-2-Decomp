// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdusr_scan2.c */
/* CRI Sofdec audio output: its ended flag and its set-up for a handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdusr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* The symbol lists still name SFTRN_SetTermFlg and SFAOAP_Create by an address (File 2) or a long made-up name; these
   lines let the code use CRI's names. */
#ifdef VERSION_F2
#define SFTRN_SetTermFlg func_00177920
#else
#define SFTRN_SetTermFlg Sofdec_set_component_cached_status_word_four_candidate
#endif
#define SFAOAP_Create Sofdec_publish_audio_child_interface_pointer_under_property6_candidate
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfaoap_InitInf(SfdAoap *iface);

/* Marks the sound-output stage (stage 7) as finished once its input area has had its last data.
   Runs over and over while a movie plays (sfaoap_OutputServer); once it is marked, the movie can end.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in sfdusr_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c sfaoap_ChkTermFlg
void sfaoap_ChkTermFlg(SfdPly *h) {
    if (SFTRN_GetTermFlg(h, 7) != 1 && SFBUF_GetTermFlg(h, h->trn[7].bufIn) == 1) {
        SFTRN_SetTermFlg(h, 7, 1);
    }
}

/* Makes the sound-output stage (stage 7): points it at its record inside the decoder, when setting 6 ("has sound") is
   on. Out: 0.
   Runs when the game sets up a movie player, through step 3 ("Create") of stage 7's table of steps.
   Name: CRI's, from Digimon World 4's decomp. It sits at place 3, "Create", in the sound output's table of steps, where
   every other stage's table has its own Create.
   Games: Both games.
   Versions: Japanese. */
int SFAOAP_Create(SfdPly *h) {
    if (SFSET_GetCond(h, 6) == 0) {
        return 0;
    }
    h->trn[7].hn.aoap = &h->aoap;
    sfaoap_InitInf(&h->aoap);
    return 0;
}
