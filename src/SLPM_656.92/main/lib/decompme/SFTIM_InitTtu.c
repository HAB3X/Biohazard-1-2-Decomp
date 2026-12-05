// cc: ee-gcc2.96 -O2 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/C28TO): C28TO.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define SFTIM_InitTcode SFTIM_UpdateItime

typedef signed int     s32;

typedef unsigned int undefined4;

typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ undefined4 field_0x4;
    /* 0x8  */ undefined4 field_0x8;
    /* 0xC  */ undefined4 field_0xC;
    /* 0x10 */ undefined4 field_0x10;
    /* 0x14 */ undefined4 field_0x14;
    /* 0x18 */ undefined4 field_0x18;
} SfdTimeCode;

typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ SfdTimeCode time_code;
    /* 0x20 */ undefined4 field_0x20;
    /* 0x24 */ undefined4 field_0x24;
} SfdTtu;

void SFTIM_InitTcode(SfdTimeCode* tcode);

// src: DECOMPME C28TO.c SFTIM_InitTtu
void SFTIM_InitTtu(SfdTtu* ttu, s32 arg1)  {
    ttu->field_0x0 = 0;
    SFTIM_InitTcode(&ttu->time_code);
    ttu->field_0x20 = arg1;
    ttu->field_0x24 = 1;
}
