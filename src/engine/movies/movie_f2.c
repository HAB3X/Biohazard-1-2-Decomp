/* FILE 2 ONLY | engine > movies > movie_f2.c */
/* SUBMAIN.BIN, File 2: its own movie starts, as File 1's Movie_PlayGameOver (src/engine/movies/movie.c). */
#include "common.h"
#include "cri.h"
#include "game.h"
#include "collection_f2.h"
#include "game_setup.h"
#include "gamedecl.h"
#include "room_change_decls.h"
#include "engine_movies_decls.h"
#include "engine_not_sorted_yet_decls.h"
#include "engine_sound_decls.h"
#include "engine_movies_f2_decls.h"
#include "movie_f2_decls.h"

/* The player (movie.c's Movie), as far as these use it. */

char D_0035F8C8[] = "PS2ys.sfd";
char D_0035F938[] = "PS2opening.sfd";


/* Plays the game-over movie (PS2youdead.sfd) once, full screen, with its sound (Died.adx).
   File 2 only. */
void play_game_over_movie(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        gOptionsMovieKind[0] = 0;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (gMovie->ply == NULL) {
                return;
            }
        }
        fid = lookup_sound_archive_name(D_0035F890);
        if (fid == -1) {
            Movie_Destroy();
        } else {
            mwPlyEntryAfs(gMovie->ply, 3, fid);
            mwPlySetLpFlg(gMovie->ply, 0);
            mwPlyStartSeamless(gMovie->ply);
            mwPlyReleaseSeamless(gMovie->ply);
        }
        start_named_AFS_member(0, D_0035F8A0);
        pause_ADXT_channel(0);
        set_background_colour(0);
    }
}

/* Plays the continue movie (PS2continue.sfd) once, with its sound (continue.adx).
   File 2 only. */
void play_continue_movie(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        gOptionsMovieKind[0] = 0;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (gMovie->ply == NULL) {
                return;
            }
        }
        fid = lookup_sound_archive_name(D_0035F720);
        if (fid == -1) {
            Movie_Destroy();
        } else {
            mwPlyEntryAfs(gMovie->ply, 3, fid);
            mwPlySetLpFlg(gMovie->ply, 0);
            mwPlyStartSeamless(gMovie->ply);
            mwPlyReleaseSeamless(gMovie->ply);
        }
        start_named_AFS_member(0, D_0035F8B0);
        pause_ADXT_channel(0);
        set_background_colour(0);
    }
}

/* Plays the survivor movie (PS2ys.sfd) once, full size, with its sound (Survive.adx).
   File 2 only. */
void play_survivor_movie(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        gOptionsMovieKind[0] = 2;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x1C0);
            if (gMovie->ply == NULL) {
                return;
            }
        }
        fid = lookup_sound_archive_name(D_0035F8C8);
        if (fid == -1) {
            Movie_Destroy();
        } else {
            mwPlyEntryAfs(gMovie->ply, 3, fid);
            mwPlySetLpFlg(gMovie->ply, 0);
            mwPlyStartSeamless(gMovie->ply);
            mwPlyReleaseSeamless(gMovie->ply);
        }
        start_named_AFS_member(0, D_0035F8E0);
        pause_ADXT_channel(0);
        set_background_colour(0);
    }
}

/* Starts the opening movie (PS2opening.sfd) once, as the menu's movie (kind 2, a 512x368 player), with no loop:
   File 2's title and the collection's first scene play it under their own music.
   File 2 only. */
void Movie_StartOpeningOnce(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        gOptionsMovieKind[0] = 2;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x170);
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        if ((fid = lookup_sound_archive_name(D_0035F938)) == -1) {
            Movie_Destroy();
            return;
        }
        mwPlyEntryAfs(gMovie->ply, 3, fid);
        mwPlySetLpFlg(gMovie->ply, 0);
        mwPlyStartSeamless(gMovie->ply);
    }
}

extern char gMovieFileName[];

/* Starts the title movie: PS2title1_jpn.sfd, then PS2title2_jpn.sfd five times, without looping.
   File 2 only. */
void play_title_movie(void) {
    s32 first;
    s32 rest;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    gOptionsMovieKind[0] = 2;
    gMovie = &gMovieWork;
    if (gMovie->ply == NULL) {
        create_movie_player(0x200, 0x1C0);
        if (gMovie->ply == NULL) {
            gOptionsMovieKind[0] = 0;
            return;
        }
    }
    first = lookup_sound_archive_name(D_0035F900);
    rest = lookup_sound_archive_name(D_0035BC38);
    if (first == -1 || rest == -1) {
        Movie_Destroy();
        return;
    }
    mwPlyEntryAfs(gMovie->ply, 3, first);
    mwPlyEntryAfs(gMovie->ply, 3, rest);
    mwPlyEntryAfs(gMovie->ply, 3, rest);
    mwPlyEntryAfs(gMovie->ply, 3, rest);
    mwPlyEntryAfs(gMovie->ply, 3, rest);
    mwPlyEntryAfs(gMovie->ply, 3, rest);
    mwPlySetLpFlg(gMovie->ply, 0);
    mwPlyStartSeamless(gMovie->ply);
}

/* Replaces the shown messages before first with two headers (0x1E, then 0x16 with first's speaker) and moves
   those after first up behind them.
   @bug: the copy loop runs one time too many, so it also copies rest[j], which nothing set (the stack's old bytes), to
   the entry after the last moved one. The count is then set to 2, so the moved messages are not counted either.
   File 2 only. */
static void Msg_InsertTwoHeaders(s32 first, s32 n) {
    u8 rest[16][3];
    s32 i;
    s32 j;
    u8 who;

    for (j = 0, i = first + 1; i < n; i++, j++) {
        rest[j][0] = gGame.msgs[i][0];
        rest[j][1] = gGame.msgs[i][1];
        rest[j][2] = gGame.msgs[i][2];
    }
    who = gGame.msgs[first][2];
    gGame.msgs[0][0] = 0x1E;
    gGame.msgs[0][1] = 0;
    gGame.msgs[0][2] = 0;
    gGame.msgs[1][0] = 0x16;
    gGame.msgs[1][1] = 0;
    gGame.msgs[1][2] = who;
    for (i = 0; i < j + 1; i++) {
        gGame.msgs[i + 2][0] = rest[i][0];
        gGame.msgs[i + 2][1] = rest[i][1];
        gGame.msgs[i + 2][2] = rest[i][2];
    }
    gGame.msgCount = 2;
    D_0024B044 = 1;
}

/* The same with a third header: 0x1E, 0x16 (first's speaker) and 0x1E.
   File 2 only. */
static void Msg_InsertThreeHeaders(s32 first, s32 n) {
    u8 rest[16][3];
    s32 i;
    s32 j;
    u8 who;

    for (j = 0, i = first + 1; i < n; i++, j++) {
        rest[j][0] = gGame.msgs[i][0];
        rest[j][1] = gGame.msgs[i][1];
        rest[j][2] = gGame.msgs[i][2];
    }
    who = gGame.msgs[first][2];
    gGame.msgs[0][0] = 0x1E;
    gGame.msgs[0][1] = 0;
    gGame.msgs[0][2] = 0;
    gGame.msgs[1][0] = 0x16;
    gGame.msgs[1][1] = 0;
    gGame.msgs[1][2] = who;
    gGame.msgs[2][0] = 0x1E;
    gGame.msgs[2][1] = 1;
    gGame.msgs[2][2] = 0;
    /* @bug: the same extra copy of the unset rest[j] as in Msg_InsertTwoHeaders, and a count of 3 below that leaves
       the moved messages out. */
    for (i = 0; i < j + 1; i++) {
        gGame.msgs[i + 3][0] = rest[i][0];
        gGame.msgs[i + 3][1] = rest[i][1];
        gGame.msgs[i + 3][2] = rest[i][2];
    }
    D_0024B044 = 0;
    gGame.msgCount = 3;
}

/* 1 while a game is being played (gOptions.inGame).
   File 2 only. */
static inline s32 IsInGame(void) {
    return gOptions.inGame != 0;
}

/* File 2's Movie_PlayMessageMovies: queues the movie of every shown message (D_0035F730 names it from the
   message's three bytes) in the movie player and starts them; in a game, in scenario 6, a message 0x16 or 0x17
   without a number is first replaced (Msg_InsertTwoHeaders, Msg_InsertThreeHeaders).
   File 2 only. */
/* match: the two replacing functions are static: only then does the compiler keep the file number in a2 from the
   call that finds it. */
void Movie_PlayMessageMoviesF2(void) {
    u8 number;
    s32 i;
    u8 text;
    s32 queued;
    s32 fid;
    s32 resumed;
    u8 speaker;
    s32 replaced;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    resumed = 0;
    if (gOptions.inGame != 0 && gOptionsMovieKind[0] == 2) {
        resumed = 1;
        gOptionsMovieKind[0] = 1;
    }
    gMovie = &gMovieWork;
    if (gMovie->ply == NULL) {
        create_movie_player(0x200, 0x140);
        if (gMovie->ply == NULL) {
            return;
        }
    }
    if (resumed) {
        return;
    }
    gMovie->unk91 = 1;
    queued = 0;
    replaced = 0;
again:
    if (!(IsInGame() ^ 1)) {
        for (i = 0; i < gGame.msgCount; i++) {
            text = gGame.msgs[i][0];
            number = gGame.msgs[i][1];
            speaker = gGame.msgs[i][2];
            if (!replaced && gOptionsScenario[0] == 6) {
                if (text == 0x16 && number == 0) {
                    Msg_InsertTwoHeaders(i, gGame.msgCount);
                    replaced = 1;
                    goto again;
                }
                if (text == 0x17 && number == 0) {
                    Msg_InsertThreeHeaders(i, gGame.msgCount);
                    replaced = 1;
                    goto again;
                }
            }
            sprintf(gMovieFileName, D_0035F730, text, number, speaker);
            fid = get_stage_list_value(gMovieFileName);
            if (fid != -1) {
                D_00249690 = fid;
                mwPlyEntryAfs(gMovie->ply, 2, fid);
                queued++;
            }
        }
        if (queued == 0) {
            Movie_Destroy();
            return;
        }
    }
    mwPlySetLpFlg(gMovie->ply, 0);
    mwPlyStartSeamless(gMovie->ply);
    mwPlyReleaseSeamless(gMovie->ply);
    gMovie->unk91 = 0;
    set_background_colour(0);
}

/* Plays an ending movie once, full size: n picks PS2end02NN.sfd by number (9 after D_0024B044 is set), 0 the
   default PS2ending.sfd.
   File 2 only. */
void play_ending_movie(s32 n) {
    char path[256];
    s32 fid;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    gOptionsMovieKind[0] = 2;
    gMovie = &gMovieWork;
    if (gMovie->ply == NULL) {
        create_movie_player(0x200, 0x1C0);
        if (gMovie->ply == NULL) {
            gOptionsMovieKind[0] = 0;
            return;
        }
    }
    if (n != 0 && D_0024B044 != 0) {
        n = 9;
    }
    if (n != 0) {
        sprintf(path, D_0035F860, D_0035F878, n - 1);
        fid = lookup_sound_archive_name(path);
    } else {
        fid = lookup_sound_archive_name(D_0035F880);
    }
    if (fid == -1) {
        Movie_Destroy();
    } else {
        mwPlyEntryAfs(gMovie->ply, 3, fid);
    }
    mwPlySetLpFlg(gMovie->ply, 0);
    mwPlyStartSeamless(gMovie->ply);
    mwPlyReleaseSeamless(gMovie->ply);
    gMovie->unk91 = 0;
    set_background_colour(0);
    if (n != 0) {
        D_0024B044 = 0;
    }
}
