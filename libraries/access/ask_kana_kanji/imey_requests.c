/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imey_requests.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the function that carries out each request, by the
   request's number. api_none stands where a number has none. The functions' names are from Monster Hunter's decomp
   (mh1-xbox, MIT licence: LICENSES/borrowed-mh1.txt); the list itself was read from the games' data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "common.h"

#ifdef VERSION_F2
#define api_none softkbd_stub_minus_one
#endif

int api_Rstrconv();
int api_allfix();
int api_backbunsetu();
int api_dicclose();
int api_dicopen();
int api_henkan();
int api_khhenkan();
int api_khlong();
int api_khshort();
int api_moveblk();
int api_movekh();
int api_nextbunsetu();
int api_none();
int api_select();
int api_touroku();
int apis_dicname();

int (*D_005E8360[63])() = {
    api_none, api_none, api_none, api_none,
    api_none, api_none, api_none, api_none,
    api_none, api_none, api_none, api_none,
    api_none, api_none, api_Rstrconv, api_Rstrconv,
    api_none, api_none, api_henkan, api_movekh,
    api_movekh, api_moveblk, api_moveblk, api_allfix,
    api_select, api_none, api_none, api_dicopen,
    api_dicclose, api_touroku, api_touroku, apis_dicname,
    api_khlong, api_khshort, api_backbunsetu, api_nextbunsetu,
    api_khhenkan, api_khhenkan, api_khhenkan, api_khhenkan,
    api_khhenkan, api_khhenkan, api_khhenkan, api_khhenkan,
    api_none, api_none, api_none, api_none,
    api_none, api_none, api_none, api_none,
    api_none, api_none, api_none, api_none,
    api_none, api_none, api_none, api_none,
    api_none, api_none, api_none,
};
