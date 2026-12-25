// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | engine > memory cards > card_sockets_f1.c */
/* Opening the memory cards at start-up (MemcardInit): a libmc2 socket for each port, then reads the clock.
   Games: File 1 only.
   Versions: Japanese. */
#include "sce.h"
#include "mcjob.h"
#include "engine_memory_cards_f1_decls.h"
#include "card_sockets_f1_decls.h"

/* MemcardInit: gets the memory card slots ready when the game starts.

   What the player sees: nothing; afterwards the game can check, load and save on the memory card. When the game runs
   it: once, while starting up (init_boot_task). It wipes the memory card code's notes, starts Sony's memory card
   library (trying until it starts), opens a line to each slot the game uses (only one: the count of slots is set to 1),
   and reads the console's clock so saves can be dated.

   File 2's form is in card_sockets_f2.c.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese. */
void MemcardInit(void) {
    sceMc2SocketParam p;
    s32 i;
    McJob *mc = &MemcardWork;

    /* Wipe the notes, use one slot, and start the library, trying until it starts. */
    memset(mc, 0, sizeof(McJob));
    MemcardWork.ports = 1;
    while (sceMc2Init(0) < 0) {
    }
    /* Open a line to each slot used. Sony's card library takes three numbers: a setting (2; what it picks is not
       known yet), the port (i + 2: the library counts the first memory card slot as 2) and the place on a multitap
       (0, none; a multitap is an adapter that puts several cards in one slot). */
    for (i = 0; i < mc->ports; i++) {
        p.flag = 2;
        p.port = i + 2;
        p.slot = 0;
        gCardSockets[i] = sceMc2CreateSocket(&p, gCardSocketBufs[i]);
    }
    /* Read the console's clock, for dating saves. */
    sceCdReadClock(gCardOpenClock);
}
