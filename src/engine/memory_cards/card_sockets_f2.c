// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | engine > memory cards > card_sockets_f2.c */
/* Opening the memory cards at start-up (MemcardInit): File 2's form of File 1's card_sockets_f1.c.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "sce.h"
#include "mcjob.h"
#include "engine_memory_cards_f2_decls.h"
#include "card_sockets_f2_decls.h"

s32 func_00180848(s32 mode);    /* File 2's own copy of sceMc2Init (libraries/sony/libmc2/run6_lib_mc2_f2.c), so it
                                   keeps the library's address name */

/* MemcardInit: gets the memory card slots ready when the game starts.

   What the player sees: nothing; afterwards the game can check, load and save on the memory card. When the game runs
   it: once, while starting up (init_boot_task). It wipes the memory card code's notes, starts Sony's memory card
   library (trying until it starts; func_00180848 is this game's own copy of the library's start function), opens a line
   to each slot the game uses (only one: the count of slots is set to 1), and reads the console's clock so saves can be
   dated.

   File 1's form is in card_sockets_f1.c; File 2 also clears the first slot's line before it starts.
   Name: from Monster Hunter 1's symbols (as File 1's form).
   Games: File 2 only.
   Versions: Japanese. */
void MemcardInit(void) {
    sceMc2SocketParam p;
    s32 i;
    McJob *mc = &MemcardWork;

    /* Wipe the notes and the first slot's line, use one slot, and start the library, trying until it starts. */
    memset(mc, 0, sizeof(McJob));
    gCardSockets[0] = 0;
    MemcardWork.ports = 1;
    while (func_00180848(0) < 0) {
    }
    /* Open a line to each slot used. Sony's card library takes three numbers: a setting (2; what it picks is not
       known yet), the port (i + 2: the library counts the first memory card slot as 2) and the place on a multitap
       (0, none; a multitap is an adapter that puts several cards in one slot). */
    for (i = 0; i < mc->ports; i++) {
        p.flag = 2;
        p.port = i + 2;
        p.slot = 0;
        gCardSockets[i] = sceMc2CreateSocket(&p, gCardSocketBufsF2[i]);
    }
    /* Read the console's clock, for dating saves. */
    sceCdReadClock(gCardOpenClock);
}
