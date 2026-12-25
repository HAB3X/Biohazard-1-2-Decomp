// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > files > 00334038_f2.c */
/* CRI HTCI host files: whether a file is being read.
   From God Hand's decomp (god-hand-decomp, MIT): src/cod/00334038.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef struct HtCiFile {
    signed char used;       /* 0x00 */
    signed char cached;     /* 0x01 */
    signed char state;      /* 0x02 */
    char pad3[0x2D];
} HtCiFile;                 /* 0x30 bytes */

extern HtCiFile htg_ci_obj[13];

/* Says whether any open file on the developer's computer is being read right now (a file's state 2 is "being read").
   Out: 1 when one is. htCiReqRd asks it before it starts a read.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: GODHAND src/cod/00334038.c htci_is_exec_hn
int htci_is_exec_hn(void) {
    HtCiFile *file = htg_ci_obj;
    int i;

    for (i = 0; i < 13; i++) {
        if (file->used == 1 && file->state == 2) {
            return 1;
        }
        file++;
    }
    return 0;
}
