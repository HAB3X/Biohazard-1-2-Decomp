/* FILE 2 ONLY | online > connection > saved_options_copy_f2.c */
/* File 2 only: copying the 16 saved option bytes. Only not_sorted_yet/own2_f2.c calls it, so it may not belong with the
   online code; it sits here because of its address.
   Games: File 2 only.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "netwk_lobby_screens.h"
#include "online_connection_f2_decls.h"

/* copy_saved_option_bytes: copies the player's 16 saved option settings (one byte each) to where the caller wants them,
   as File 2 builds the block it saves to the memory card (fill_and_sign_save_image, write_and_sign_save_part). Which
   setting each byte holds is not known yet. In: dst, the place to copy to.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void copy_saved_option_bytes(void *dst) {
    memcpy(dst, gSavedOptions, 0x10);
}
