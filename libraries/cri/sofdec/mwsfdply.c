// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfdply.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdply.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/mwply_2.h"

extern int ADXF_GetFnameRangeEx(int partition, int file, char *filename, int *offset, int *length, int *end_position);
extern SJ *mwPlyGetInputSj(MwsPlayer *player);

void MWSFPLY_ReqStartAfs(MwsPlayer *player, int partition, int file);

/* mwPlyStartAfs */
extern char D_00220EA8[];

/* Starts playing a movie held in an AFS archive (one of the disc's big files that hold many smaller ones). In: the
   player; the archive's number; the movie's number in it. An invalid player is reported as an error. Movie_PlayDemo
   calls it to play a demo movie, the one that runs when the title screen is left alone.
   Name: CRI's, from Capcom Fighting Evolution's symbol list. */
// src: FZERO src/rel/movie_module/mwsfdply.c fn_12_38E24 (the same bytes as this function, under the donor's name)
void mwPlyStartAfs(MwsPlayer *player, int partition, int file) {
    /* Check the player is in use. */
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error(D_00220EA8 /* "E1122638: mwPlyStartAfs: handle is invalid." */);
        return;
    }
    /* Start the player reading from its own input pipe (mwPlyGetInputSj: its queue of bytes from the disc), through
       its table of functions; then ask for the file. */
    player->interface->start_sj(player, mwPlyGetInputSj(player));
    MWSFPLY_ReqStartAfs(player, partition, file);
    player->start_requested = 1;
}

extern char D_00220F00[];

/* Finds where a movie lies in an AFS archive (one of the disc's big files that hold many smaller ones) and notes it in
   the player, with a request to start; the file is opened at the player's next regular job. A failed look-up is
   reported. mwPlyStartAfs calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: FZERO src/rel/movie_module/mwsfdply.c mwsfply_RecordAfs (the same bytes as this function, under the donor's name)
void MWSFPLY_ReqStartAfs(MwsPlayer *player, int partition, int file) {
    int length;
    int end_position;
    int offset;

    /* The archive's file name, and the movie's place and length in it. */
    if (ADXF_GetFnameRangeEx(partition, file, player->filename, &offset, &length, &end_position) == 0) {
        player->file_offset = offset;
        player->file_length = length;
        player->file_end_position = end_position;
        player->start_requested = 1;
    } else {
        MWSFSVM_Error(D_00220F00 /* "E211151: ADXF_GetFnameRangeEx() faild." */);
    }
}
