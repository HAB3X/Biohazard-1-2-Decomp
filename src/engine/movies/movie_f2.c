/* FILE 2 ONLY | engine > movies > movie_f2.c */
/* SUBMAIN.BIN, File 2: its own movie starts, as File 1's Movie_PlayGameOver (src/engine/movies/movie.c). Movies are
   Sofdec files (.sfd, CRI's movie format) played by CRI's movie player (the mwPly functions) from the disc's archive;
   the sounds are .adx files (CRI's sound format). The player is 512 by 320 pixels (512 by 448 for the endings). Nothing
   plays when feature 0xE is switched off (disabled_feature_query_zero).
   Games: File 2 only.
   Versions: Japanese. */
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
#ifdef VERSION_F2_PAL
extern u8 gOptionsPictureRate[];    /* 1: the player chose the 60 Hz picture */
extern u8 gOptionsLanguage[];
extern u8 D_0034363F[];
extern s32 D_007C4FE8;
extern s32 gRestartFrames;
extern char gMovieFileName[];
s32 is_overlay_loaded(s32 n, s32 a);
#endif

/* The player (movie.c's Movie), as far as these use it. */

char D_0035F8C8[] = "PS2ys.sfd";
char D_0035F938[] = "PS2opening.sfd";

/* Plays the game-over movie (PS2youdead.sfd) once, with its sound (Died.adx). It uses movie kind 0, the in-game
   kind: a 512 by 320 player with the smaller memory and the slower read rate (1.5 million bits a second). Like every
   movie but the small one it is still drawn across the whole width of the screen. Nothing in the C calls it yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void play_game_over_movie(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
#ifdef VERSION_F2_PAL
        gOptionsMovieKind[0] = 2;
#else
        gOptionsMovieKind[0] = 0;
#endif
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (gMovie->ply == NULL) {
                return;
            }
        }
#ifdef VERSION_F2_PAL    /* one film per language */
        sprintf(gMovieFileName, D_0035F890, gOptionsLanguage[0]);
        fid = lookup_sound_archive_name(gMovieFileName);
#else
        fid = lookup_sound_archive_name(D_0035F890);
#endif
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

/* Plays the continue movie (PS2continue.sfd) once, with its sound (continue.adx). Nothing in the C calls it yet. Name:
   worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void play_continue_movie(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
#ifdef VERSION_F2_PAL
        gOptionsMovieKind[0] = 2;
#else
        gOptionsMovieKind[0] = 0;
#endif
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (gMovie->ply == NULL) {
                return;
            }
        }
#ifdef VERSION_F2_PAL    /* one film per language */
        sprintf(gMovieFileName, D_0035F720, gOptionsLanguage[0]);
        fid = lookup_sound_archive_name(gMovieFileName);
#else
        fid = lookup_sound_archive_name(D_0035F720);
#endif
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

/* Plays the survivor movie (PS2ys.sfd) once, full size, with its sound (Survive.adx). Nothing in the C calls it yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void play_survivor_movie(void) {
    s32 fid;
#ifdef VERSION_F2_PAL
    char name[48];
#endif

    if (disabled_feature_query_zero(0xE) == 0) {
        gOptionsMovieKind[0] = 2;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x1C0);
            if (gMovie->ply == NULL) {
                return;
            }
        }
#ifdef VERSION_F2_PAL    /* one film per language */
        sprintf(name, D_0035F8C8, gOptionsLanguage[0]);
        fid = lookup_sound_archive_name(name);
#else
        fid = lookup_sound_archive_name(D_0035F8C8);
#endif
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

/* Starts the opening movie (PS2opening.sfd) once, as the menu's movie (kind 2, a 512 by 368 player), with no loop. The
   title screen and the Collection's movie list run it. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Starts the title movie: PS2title1_jpn.sfd, then PS2title2_jpn.sfd five times, one after another, without looping.
   Nothing in the C calls it yet. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Puts two header messages (text 30, 0x1E, then text 22, 0x16, with first's speaker; what the two texts say is not
   in the code) in front of the shown messages and moves those after first up behind them, for the movies of
   scenario 6 (End of the Road). It also sets D_0024B044, which makes the next ending movie ending 9
   (play_ending_movie). Movie_PlayMessageMoviesF2 runs it. Name: worked out from what it does.

   @bug: the copy loop runs one time too many, so it also copies rest[j], which nothing set (the stack's old bytes), to
   the entry after the last moved one. The count is then set to 2, so the moved messages are not counted either.

   Games: File 2 only.
   Versions: Japanese. */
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

/* The same with a third header: text 30 (0x1E), text 22 (0x16, first's speaker) and text 30 with number 1. It also
   clears D_0024B044, so the next ending movie is the one its number gives (play_ending_movie).
   Movie_PlayMessageMoviesF2 runs it. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Answers 1 while a game is being played (gOptions.inGame), else 0. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 IsInGame(void) {
    return gOptions.inGame != 0;
}

/* File 2's Movie_PlayMessageMovies: queues the movie of every shown message and starts them one after another; you
   see the story movie. Each movie's file name is made from the message's three bytes (text, number, speaker) by the
   name pattern in D_0035F730, and get_stage_list_value finds its file number in the scenario's list (despite its
   name, that function looks up a name in the current scenario's list). In a game in scenario 6 (End of the Road), a
   message 22 or 23 (0x16, 0x17) without a number is first replaced (Msg_InsertTwoHeaders, Msg_InsertThreeHeaders).
   The Collection's movie list runs it (start_recorded_scene). Name: worked out from what it does.

   Code note: the two replacing functions are static, so the program comes out the same as the original.

   Games: File 2 only.
   Versions: Japanese. */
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
    /* In a game with the menu's movie up (kind 2), only switch it back to kind 1 and leave. */
    resumed = 0;
    if (gOptions.inGame != 0 && gOptionsMovieKind[0] == 2) {
        resumed = 1;
        gOptionsMovieKind[0] = 1;
    }
    gMovie = &gMovieWork;
    if (gMovie->ply == NULL) {
#ifdef VERSION_F2_PAL
        create_movie_player(0x180, 0xF0);
#else
        create_movie_player(0x200, 0x140);
#endif
        if (gMovie->ply == NULL) {
            return;
        }
    }
#ifdef VERSION_F2_PAL
    if (resumed) {
        goto end;
    }
#else
    if (resumed) {
        return;
    }
#endif
    gMovie->unk91 = 1;
    queued = 0;
    replaced = 0;
/* Each shown message: in scenario 6, replace the first 0x16 or 0x17 without a number once and start over; queue the
   movie its name finds. */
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
    /* Start what was queued, without looping. */
    mwPlySetLpFlg(gMovie->ply, 0);
    mwPlyStartSeamless(gMovie->ply);
    mwPlyReleaseSeamless(gMovie->ply);
    gMovie->unk91 = 0;
    set_background_colour(0);
#ifdef VERSION_F2_PAL
end:
    if (is_overlay_loaded(2, 0) && gOptionsPictureRate[0] == 1 && D_0034363F[0] == 4 && D_007C4FE8 == 0) {
        D_007C4FE8 = 1;
    }
    gRestartFrames = 1;
#endif
}

/* Plays an ending movie once, full size (512 by 448 pixels); you see the scenario's ending. n picks PS2end02<n - 1>.sfd
   by number, 0 the default PS2ending.sfd. When D_0024B044 is on (Msg_InsertTwoHeaders turns it on during End of the
   Road's message movies), any n but 0 becomes 9, ending file PS2end028.sfd, and the switch is turned off again. File
   2's ending code runs it (Ending_Start in helpers_own1_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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
