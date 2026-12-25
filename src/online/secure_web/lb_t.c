/* FILE 1 JP/US + FILE 2 ONLY | online > secure web > lb_t.c */
/* NETHTTP.BIN: the size of the CA certificate built into the overlay.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_t.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */

/* Monster Hunter 1's decomp's name for the list of certificate sizes; D_0023B8F8 is its address name in our lists. */
#define CA_size_list D_0023B8F8

extern int CA_size_list[2];

/* get_CA_size: gives the size of the security certificate built into the game. Secure web pages (https) are checked
   against it. Out: the size in bytes, the first entry of the list CA_size_list. Runs once, when the browser starts its
   fetching (HttpTaskInitialize calls it).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005D9530
int get_CA_size(void) {
    int i = 0;

    /* The size of the first certificate in the list (entry 0).
       Code note: the original program writes the 0 to memory and reads it back before using it. This odd way of
       writing the 0 makes our program do the same; how the original's code was written is not known. */
    return CA_size_list[*(int *)&i];
}
