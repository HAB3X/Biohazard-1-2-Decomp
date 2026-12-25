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

/* Chooses which of a movie's sound tracks plays (`channel`, counted from 0): stores it as the decoder's setting 0x1E
   (30, "sound track"). Out: 0; for a decoder record that is not real or not in use, error 0xFF000145 (part 0x00, the
   movie decoder) is recorded and given back. mwPlySetAudioCh passes the game's choice on.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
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

/* Chooses which of a movie's picture tracks plays (`channel`, counted from 0): stores it as the decoder's setting 0x1D
   (29, "picture track"). Out: 0; for a decoder record that is not real or not in use, error 0xFF000146 (part 0x00, the
   movie decoder) is recorded and given back. mwPlySetVideoCh passes the game's choice on.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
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
