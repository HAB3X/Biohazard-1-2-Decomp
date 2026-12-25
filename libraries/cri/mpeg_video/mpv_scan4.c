// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpv_scan4.c */
/* CRI MPV movie decoder: setting up its work area.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c.
   Words used here: a header is the short description in front of each part of a movie (the whole movie, a group of
   pictures, one picture); the picture decoder (MPV) unpacks a movie's pictures.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mpv_ob.h" /* Outbreak's layout */
#include "cri/mps.h"

extern int mpv_default_cond[MPV_COND_MAX];
extern MpvLib mpv_lib;
void mpvlib_AllocLc(void *p, int size);

/* Lays out the picture decoder library's work memory, starting at the first memory place from `work` that is a
   multiple of 64: the decoder records (992 bytes each), then the tables (0x1520 bytes, 5,408), then the shared work
   areas. It also sets the default settings. Runs once at start-up, from MPV_Init. In: `nhn`, how many decoders;
   `work`.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpvlib_InitWork
void mpvlib_InitWork(int nhn, char *work) {
    char *base;
    char *tables;
    char *pool;

    base = (char *)(((int)work + 63) & ~63);
    UTY_MemsetDword(base, 0, (nhn << 8) + 0x800);
    tables = base + nhn * 992; /* 992 bytes a handle */
    pool = tables + 0x1520;
    mpvlib_AllocLc(pool, MPV_POOL_SIZE);
    UTY_MemcpyDword(&mpv_lib, mpv_default_cond, MPV_COND_MAX);
    mpv_lib.tables = tables;
    mpv_lib.pool = (MpvPool *)pool;
    mpv_lib.nhn = nhn;
    mpv_lib.hn = (MpvHn *)base;
}

/* Puts a picture-details record back to the values it has before any header is read: sizes and counts 0, "whole
   frame", the usual colour layout, the three display marks unknown (-1), and two spare values (rsv, not known yet)
   set to 1. Runs from mpvlib_InitHn, when the game makes its movie player.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void mpv_ResetPicInf(M2vPicAtr *inf) {
    inf->horizontal_size = 0;
    inf->vertical_size = 0;
    inf->mb_width = 0;
    inf->mb_height = 0;
    inf->frame_rate_code = 0;
    inf->temporal_reference = 0;
    inf->picture_coding_type = 0;
    inf->drop_frame_flag = 0;
    inf->time_code_hours = 0;
    inf->time_code_minutes = 0;
    inf->time_code_seconds = 0;
    inf->time_code_pictures = 0;
    inf->gsc_count = 0;
    inf->shc_count = 0;
    inf->picture_structure = 3;
    inf->chroma_format = 1;
    inf->progressive_frame = -1;
    inf->top_field_first = -1;
    inf->repeat_first_field = -1;
    inf->rsv[0] = 1;
    inf->rsv[1] = 1;
}
