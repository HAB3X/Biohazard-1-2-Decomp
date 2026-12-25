// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > my_read.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BCA38.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "libgcc/types_7.h"
#include "sdk/libnetcnfif.h"
extern int sceMc2ReadFile(int socket, int name, int buf, int offset, int size);


/* The "read from a file" step the network settings driver uses for memory cards: reads through the library's card
   connection. In: `unused0` and `unused1`, the driver's file details, not used here; `name`, the file; `buf`,
   where the bytes go; `offset`, where in the file to start; `size`, how many bytes. Out: the read's result.
   No C code calls it by name: the card service runs it through its step record (sce_callback, callD).
   Name: from Syphon Filter's decomp.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_002BCA38.c my_read
int my_read(int unused0, int unused1, int name, int buf, int offset, int size) {
    return sceMc2ReadFile(netcnfif_card_socket, name, buf, offset, size);
}
