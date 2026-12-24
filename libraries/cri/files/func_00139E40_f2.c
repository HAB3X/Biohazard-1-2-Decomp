// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > func_00139E40_f2.c */
/* CRI DVCI disc files: the extra requests.
   From a matched decomp.me scratch (decomp.me/scratch/W1ey5).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define dvci_filesize_lower func_00139E28

typedef signed int Sint32;
typedef struct DVG_CI_OBJ *DVG_CI;

Sint32 dvci_filesize_lower(DVG_CI handl);
Sint32 dvci_filesize_upper(DVG_CI handl);
Sint32 dvci_getnumtr_lower(DVG_CI handl);
Sint32 dvci_getnumtr_upper(DVG_CI handl);

/* The game disc device's "anything else" function. In: `obj`, the file or path; `code`, which request: the halves of
   the 64-bit byte count, the halves of a 64-bit file size, or "do you handle 64-bit sizes" (answer 1). Out: the
   answer, 0 for an unknown request or no `obj`.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME W1ey5.c dvCiOptFn1
Sint32 dvCiOptFn1(DVG_CI handl, Sint32 arg1) {
    Sint32 result = 0;

    if (!handl) {
        return 0;
    }

    switch (arg1) {
    case 0xC8:
        result = dvci_getnumtr_upper(handl);
        break;
    case 0xC9:
        result = dvci_getnumtr_lower(handl);
        break;
    case 0xCA:
        result = dvci_filesize_upper(handl);
        break;
    case 0xCB:
        result = dvci_filesize_lower(handl);
        break;
    case 0xCC:
        result = dvci_filesize_upper(handl);
        break;
    case 0xCD:
        result = dvci_filesize_lower(handl);
        break;
    case 0x12B:
        result = 1;
        break;
    }

    return result;
}
