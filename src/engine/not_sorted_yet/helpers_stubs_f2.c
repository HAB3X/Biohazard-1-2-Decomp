/* FILE 2 ONLY | engine > not sorted yet > helpers_stubs_f2.c */
/* File 2's small functions: empty ones, ones returning a constant, ones that only
   pass their arguments on to another function, and global getters and setters.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"

s32 release_effect_movie();

s32 Effect_ReleaseMovieF2(void);
void func_0034A870(void);
void func_0034E2F0(void);
void func_0034E300(void);

/* Effect_ReleaseMovieF2: frees the memory of a movie that was shown as a special effect. It only passes the job to
   release_effect_movie and gives back its answer.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Effect_ReleaseMovieF2(void) {
    return release_effect_movie();
}

/* func_0034A870: does nothing, and nothing in either game calls it or keeps its address: an empty function left in
   the game. It has no job to name it by, so it keeps its number name.
   Games: File 2 only.
   Versions: Japanese. */
void func_0034A870(void) {
}

/* func_0034E2F0: does nothing, and nothing in either game calls it or keeps its address: an empty function left in
   the game. It has no job to name it by, so it keeps its number name.
   Games: File 2 only.
   Versions: Japanese. */
void func_0034E2F0(void) {
}

/* func_0034E300: does nothing, and nothing in either game calls it or keeps its address: an empty function left in
   the game. It has no job to name it by, so it keeps its number name.
   Games: File 2 only.
   Versions: Japanese. */
void func_0034E300(void) {
}
