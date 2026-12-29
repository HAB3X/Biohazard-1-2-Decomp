// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > htCiSetFileSystem64.c */
/* CRI HTCI (files on the developer's computer): the switch for big files.
   Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md. */
#include "cri/cri_srd.h"
#include "cri/htci.h"

/* Passes the switch for big files (files over 2 gigabytes, whose positions need numbers in two parts) on to the disc
   reader (SRD_SetFilesystem64). In: `sw`, 1 to turn it on. The sound library's
   set-up for the developer's computer (ADXPS2_SetupHostFs) calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
void htCiSetFileSystem64(int sw) {
    SRD_SetFilesystem64(sw);
}
