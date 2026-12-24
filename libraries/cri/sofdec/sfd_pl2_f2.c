// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_pl2_f2.c */
/* CRI Sofdec library: the audio and video channel to play.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_pl2.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef struct SfdHandle SfdHandle;

int SFLIB_CheckHn(SfdHandle *handle);
int SFLIB_SetErr(SfdHandle *handle, int code);
void SFSET_SetCond(SfdHandle *handle, int condition, int value);

/* Chooses which of a movie's sound tracks plays. Out: 0, or an error for an invalid decoder record.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_pl2.c fn_12_2AD10 (the same bytes as this function, under the donor's name)
int SFD_SetAudioCh(SfdHandle *handle, int channel) {
    if (SFLIB_CheckHn(handle) != 0) {
        return SFLIB_SetErr(0, 0xFF000145);
    }
    SFSET_SetCond(handle, 0x1E, channel);
    return 0;
}

/* Chooses which of a movie's picture tracks plays. Out: 0, or an error for an invalid decoder record.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_pl2.c fn_12_2ACA8 (the same bytes as this function, under the donor's name)
int SFD_SetVideoCh(SfdHandle *handle, int channel) {
    if (SFLIB_CheckHn(handle) != 0) {
        return SFLIB_SetErr(0, 0xFF000146);
    }
    SFSET_SetCond(handle, 0x1D, channel);
    return 0;
}
