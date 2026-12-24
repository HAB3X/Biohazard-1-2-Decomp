// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifSetFNoDecode.c */
/* NETWK.BIN: libnetcnfif's switch that stops the settings files being decoded. */
extern int _f_no_decode;

/* Sets whether the settings files are read as they are, without unscrambling. Out: 0.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
// src: SYPHON src/lib/func_0027C618.c sceNetcnfifSetFNoDecode
int sceNetcnfifSetFNoDecode(int flag) {
    _f_no_decode = flag;
    return 0;
}
