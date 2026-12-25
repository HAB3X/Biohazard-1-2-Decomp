// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifGetResult.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027C548.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* The request area (include/sdk/libnetcnfif.h's NetcnfifRequest) as a block of bytes: copied whole, byte for byte. */
typedef struct { unsigned char b[0x310]; } BlkC548;
extern BlkC548 buf;


/* Copies out the answer to the last request made of the network settings driver: the whole 0x310-byte (784-byte)
   request area, where the driver writes its answer. In: `dst`, where to put it. Out: 0.
   Called by load_netcnf_modules, yn_netcnf_get_num, yn_netcnf_get_list, yn_netcnf_magicno_check_sub and others.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_0027C548.c sceNetcnfifGetResult
int sceNetcnfifGetResult(BlkC548 *dst) {
    *dst = buf;
    return 0;
}
