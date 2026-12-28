// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifSetFNoDecode.c */
/* NETWK.BIN: libnetcnfif's switch that stops the settings files being decoded.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* 1: the settings file is read as it is, without unscrambling it. */
int _f_no_decode = 0;

/* Sets whether settings files are read as they are, without unscrambling. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_0027C618.c sceNetcnfifSetFNoDecode
int sceNetcnfifSetFNoDecode(int flag) {
    _f_no_decode = flag;
    return 0;
}
