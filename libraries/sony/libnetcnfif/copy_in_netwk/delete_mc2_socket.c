// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > delete_mc2_socket.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BC910.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "sdk/libnetcnfif.h"
extern int sceMc2DeleteSocket(int);
extern void initialize_mc2_socket(void);

/* Drops one user of the settings library's memory card connection, and closes it when nobody is left. my_close calls
   it when the network settings driver (Sony's helper program that reads and writes the player's connection settings)
   is done with a settings file. Out: 0.
   Name: from Syphon Filter's decomp.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_002BC910.c delete_mc2_socket
int delete_mc2_socket(void) {
    netcnfif_card_link.users--;
    /* Last user gone: close the connection if the library opened it itself (a port is set; one the game had open stays
       open), and clear the record. */
    if (netcnfif_card_link.users <= 0) {
        if (netcnfif_card_link.port != -1) {
            sceMc2DeleteSocket(netcnfif_card_link.socket);
        }
        initialize_mc2_socket();
    }
    return 0;
}
