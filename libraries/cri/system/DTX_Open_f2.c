// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > system > DTX_Open_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/pnKT1): pnKT1.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define NULL ((void *)0)

typedef unsigned int Uint32;
typedef int Sint32;

/* one data exchange channel between the EE and the IOP */
typedef struct {
    Sint32 unk0[0x44 / 4];
} DTX_OBJ;

typedef DTX_OBJ *DTX;

extern DTX_OBJ dtx_clnt[8];

/* Gives the message link with a given number. (A message link passes small blocks of commands and answers between the
   two processors.) In: `id`, 0 to 7. Out: the link, or 0 for a number out of range.
   Name: CRI's, from Monster Hunter's symbol list. No code calls it by name.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME pnKT1.c DTX_Open
DTX DTX_Open(Sint32 id)  {
    if ((Uint32)id >= 8) {
        return NULL;
    }
    return &dtx_clnt[id];
}
