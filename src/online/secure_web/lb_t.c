/* FILE 1 JP/US + FILE 2 ONLY | online > secure web > lb_t.c */
/* NETHTTP.BIN: the size of the CA certificate built into the overlay.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_t.c. */

/* the donor's name for it */
#define CA_size_list D_0023B8F8

extern int CA_size_list[2];

#ifdef NON_MATCHING /* get_CA_size: 2 instructions for 9: the game stores the index 0 on the stack and reads it back;
   only a volatile local gave that, and nothing shows the original had one. Also tried optimisation levels 0 to 2 and a
   one-element array. */
/* Returns the first entry of the CA size list.
   File 1 JP/US + File 2 only. */
// src: MH1 0x005D9530
int get_CA_size(void) {
    int i = 0;

    return CA_size_list[i];
}
#endif
