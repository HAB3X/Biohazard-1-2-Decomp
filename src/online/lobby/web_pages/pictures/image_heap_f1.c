/* FILE 1 JP/US ONLY | online > lobby > web pages > pictures > image_heap_f1.c */
/* NETWK.BIN: empties the heap pictures are unpacked in. File 1's own; those that both games share are in
   src/.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/image_decode.c.
   Games: File 1 JP/US only.
   Versions: Japanese. */

#include "capcom/common_9.h"
#include "online_lobby_web_pages_pictures_decls.h"


/* _png_free_all: throws away every picture the lobby's web pages have unpacked. The pictures share one block of
   memory (a "heap"); setting the block up again empties it. The game does this when a page is left.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 JP/US only.
   Versions: Japanese. */
// src: MH2 0x007513E0
// src: MH1-SYM lobby 0x005ED940
void _png_free_all(void) {
    Img_InitHeap();
}
