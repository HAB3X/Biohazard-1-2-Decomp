// cc: ee-gcc2.96 -O2 -G0
/* From Persona 4's decompilation (Raikaru/Persona4-Decompilation, used with the owner's permission): src/sce/rofs_state_8a80.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define DAT_00743c34 D_001F1F40
#define DAT_00743c38 D_001F1F44
#define func_004f8aa0 func_001241A0
extern unsigned int DAT_00743c34[];
extern unsigned int DAT_00743c38[];

unsigned int func_004f8a80(void);

unsigned int func_004f8a88(unsigned int first, unsigned int second);

// src: P4 src/sce/rofs_state_8a80.c func_004f8aa0
unsigned int func_004f8aa0(unsigned int value) {
    void (*callback)(unsigned int, unsigned int) =
        (void (*)(unsigned int, unsigned int))DAT_00743c34[0];
    if (callback != 0)
        callback(DAT_00743c38[0], value);
    return 0;
}
