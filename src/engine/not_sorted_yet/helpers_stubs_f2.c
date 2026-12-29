/* FILE 2 ONLY | engine > not sorted yet > helpers_stubs_f2.c */
/* Four small functions of File 2: three empty ones, and one that only passes its call on. */
#include "common.h"

s32 release_effect_movie();

s32 Effect_ReleaseMovieF2(void);
void func_0034A870(void);
void func_0034E2F0(void);
void func_0034E300(void);

/* Effect_ReleaseMovieF2: frees the memory of an effect movie (a short looping movie shown as a moving picture on a
   surface of the scene). It only passes the job to release_effect_movie and gives back its answer. File 2's copy of
   Effect_ReleaseMovie (ingame.c); no code we have calls it by name yet. */
s32 Effect_ReleaseMovieF2(void) {
    return release_effect_movie();
}

/* func_0034A870: does nothing, and nothing in either game calls it or keeps its address: an empty function left in
   the game. It has no job to name it by, so it keeps its number name. */
void func_0034A870(void) {
}

/* func_0034E2F0: does nothing, and nothing in either game calls it or keeps its address: an empty function left in
   the game. It has no job to name it by, so it keeps its number name. */
void func_0034E2F0(void) {
}

/* func_0034E300: does nothing, and nothing in either game calls it or keeps its address: an empty function left in
   the game. It has no job to name it by, so it keeps its number name. */
void func_0034E300(void) {
}
