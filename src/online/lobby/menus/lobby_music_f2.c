/* FILE 2 ONLY | online > lobby > menus > lobby_music_f2.c */
/* NETWK.BIN, File 2: starts the lobby's music (File 1 has no twin; it starts it elsewhere). The front end's setup
   (cnf_work_f2.c) calls it once the network work is cleared.
   Games: File 2 only.
   Versions: Japanese. */
#include "cri.h"
#include "sce.h"
#include "object.h"

#define LOBBY_MUSIC 10      /* the music id the lobby plays */

/* Lobby_PlayMusic: starts the online lobby's background music (tune 10, on music channel 0). If it is already
   playing, it carries on without a restart.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Lobby_PlayMusic(void) {
    request_stream_or_prior_transition(0, LOBBY_MUSIC, 0);
}
