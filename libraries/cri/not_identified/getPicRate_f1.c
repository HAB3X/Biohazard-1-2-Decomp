// cc: ee-gcc2.96 -O2 -g2
/* FILE 1 ONLY | libraries > cri > not identified > getPicRate_f1.c */
/* CRI Sofdec movies: the picture rate codes of a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/3LhVc).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

typedef int Sint32;

/* Turns a movie's frame-rate code (1 to 8) into pictures a second times 1,000: 23,976, 24,000, 25,000, 29,970, 30,000,
   50,000, 59,940 or 60,000. Any other code gives 0. Runs when the movie decoder reads a movie file's header, before the
   movie plays (SFH_AnlyElemPicRate).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DECOMPME 3LhVc.c getPicRate
Sint32 getPicRate(Sint32 pic_rate_type) {
    switch (pic_rate_type) {
    case 1:
        return 23976;
    case 2:
        return 24000;
    case 3:
        return 25000;
    case 4:
        return 29970;
    case 5:
        return 30000;
    case 6:
        return 50000;
    case 7:
        return 59940;
    case 8:
        return 60000;
    default:
        return 0;
    }
}
