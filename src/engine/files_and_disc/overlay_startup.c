// cc: mwcps2-3.0b52-030722 -O4,p -str readonly
/* BOTH GAMES | engine > files and disc > overlay_startup.c */
/* Starting a program part that has just been loaded from the disc. The game is too big to be in memory at once, so
   parts of it ("overlays", such as the lobby or the game proper) are loaded when needed. The compiler's maker,
   Metrowerks, supplies the code that gets a loaded part ready to run.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "collection_f2.h"
#include "capcom/sif_2.h"

/* The header of an overlay image (MWo3). */
typedef struct {
    u8 unk0[0x14];
    u32 bssSize;        /* 0x14 */
    void *ctorStart;    /* 0x18: the static initialisers */
    void *ctorEnd;      /* 0x1C */
} MWo3Header;

void __initialize_cpp_rts(void *start, void *end, s32 unused0, s32 unused1);

/* MWo3_Init: gets a program part that has just been loaded ready to run. MWo3 is the name of the file kind the
   compiler's tools (Metrowerks) make for such parts. The game runs it each time a part arrives from the disc. In:
   image, where it was loaded; size, how many bytes came from the disc. The part's front (its "header") says how much
   working memory it wants after those bytes; that memory is filled with zeros. Then the part's own start-up functions
   are run (the jobs its code asks to have done before anything else, listed in the header). FlushCache makes the
   processor forget its remembered copy of that memory, so it runs the new code and not what was there before.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void MWo3_Init(void *image, s32 size) {
    u8 *p;
    MWo3Header *h;
    u32 bss;

    /* The header, and how much working memory it asks for. */
    h = image;
    p = image;
    bss = h->bssSize;
    FlushCache(2);
    /* Fill that memory, just after the loaded bytes, with zeros. */
    if (bss != 0) {
        p += size;
        memset(p, 0, bss);
    }
    /* Run the part's start-up functions. */
    __initialize_cpp_rts(h->ctorStart, h->ctorEnd, 0, 0);
}
