/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > menu_sounds.c */
/* The online lobby's menu sounds. Each function plays one of the four menu sounds every menu shares (sound set 0).
   Several do the same thing under different names; the lobby's code calls each from its own places. Part of
   NETWK.BIN, the program the disc loads for the online lobby.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/lbnet_proto.h"
#include "engine_sound_decls.h"


/* request_net_menu_sound_2a: plays menu sound 2, the "cursor moved" sound. The network settings list plays it when
   the player moves its cursor (Yn_NetcnfMenuMove).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void request_net_menu_sound_2a(void) {
    request_bank_zero_sound_event_two();
}

/* request_net_menu_sound_2b: plays menu sound 2, the "cursor moved" sound (the same as request_net_menu_sound_2a:
   the lobby's code has two copies under two names, each called from its own places). The network settings screens
   play it when their cursor moves (Yn_NetcnfMenuMove, run_settings_screens).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void request_net_menu_sound_2b(void) {
    request_bank_zero_sound_event_two();
}

/* request_net_menu_sound_0a: plays menu sound 0, the "chosen" sound. The network settings screens play it when the
   player picks an entry (offer_stored_settings, Yn_NetcnfMenuMove, run_settings_screens).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void request_net_menu_sound_0a(void) {
    request_bank_zero_sound_event_zero();
}

/* request_network_menu_sound_event_three: plays menu sound 3, the "not allowed" sound (the item menu plays it when
   the player picks something they cannot do).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void request_network_menu_sound_event_three(void) {
    request_bank_zero_sound_event_three();
}

/* request_network_menu_sound_event_one: plays menu sound 1, the "back" sound (a menu closes or a step is undone).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void request_network_menu_sound_event_one(void) {
    request_bank_zero_sound_event_one();
}

/* eft26_e: plays menu sound 0, the "chosen" sound (the same as request_net_menu_sound_0a). The name is Capcom's own
   and is not explained. The network settings screens play it when the player picks an entry, from the same places as
   request_net_menu_sound_0a.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void eft26_e(void) {
    request_bank_zero_sound_event_zero();
}

/* skip_net_frontend_audio_init: does nothing. An empty function the network settings screens still call when they
   open: by its name it once set the screens' sound up, and that work was taken out before the game shipped.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void skip_net_frontend_audio_init(void) {
}
