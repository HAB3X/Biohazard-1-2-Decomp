// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > func_0013B9B0_f2.c */
/* CRI HTCI host files: the extra requests.
   From a matched decomp.me scratch (decomp.me/scratch/W1ey5).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef signed int Sint32;
typedef struct HTS_CI_OBJ *HTS_CI;

Sint32 htci_filesize_lower(HTS_CI handl);
Sint32 htci_filesize_upper(HTS_CI handl);
Sint32 htci_getnumtr_lower(HTS_CI handl);
Sint32 htci_getnumtr_upper(HTS_CI handl);

/* The "anything else" function of the developer's-computer file device. In: `handl`, the file or path; `arg1`, which
   request: 0xC8 and 0xC9 the halves of the 64-bit byte count, 0xCA to 0xCD the halves of a 64-bit file size, 0x12B "do
   you handle 64-bit sizes" (answer 1). Out: the answer, 0 for an unknown request.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME W1ey5.c dvCiOptFn1 (the same bytes as this function, under the donor's name)
Sint32 htCiOptFn1(HTS_CI handl, Sint32 arg1) {
    Sint32 result = 0;

    if (!handl) {
        return 0;
    }

    switch (arg1) {
    case 0xC8:
        result = htci_getnumtr_upper(handl);
        break;
    case 0xC9:
        result = htci_getnumtr_lower(handl);
        break;
    case 0xCA:
        result = htci_filesize_upper(handl);
        break;
    case 0xCB:
        result = htci_filesize_lower(handl);
        break;
    case 0xCC:
        result = htci_filesize_upper(handl);
        break;
    case 0xCD:
        result = htci_filesize_lower(handl);
        break;
    case 0x12B:
        result = 1;
        break;
    }

    return result;
}
