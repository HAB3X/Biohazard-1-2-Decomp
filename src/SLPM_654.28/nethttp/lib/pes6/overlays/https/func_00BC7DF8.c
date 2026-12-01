// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7DF8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC7DF8 ssl23_num_ciphers
#define func_00BCA088 ssl2_num_ciphers
#define func_00BCC148 ssl3_num_ciphers

extern int func_00BCA088(void);
extern int func_00BCC148(void);


// src: PES6 src/overlays/https/func_00BC7DF8.c func_00BC7DF8
int func_00BC7DF8() {
    return func_00BCC148() + func_00BCA088();
}
