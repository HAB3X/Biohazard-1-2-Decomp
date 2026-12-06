// cc: mwcps2-3.0b52-030722 -O3,p -fl divbyzerocheck -inline depth=8
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/game/unsorted/unit_00418390.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0010D580 sceIpuSync
int htCiGetSctLen(int, int *);

int func_001B0FD0(char *, int, int);

int func_00418520(char *p, char *s, int f);

void func_00130950(char *, char *, int);

void func_00418B50(char *p);

void func_001B1110();

int func_00418980(int p0);

void func_00418A90();

void func_00418AB0();

void func_0010D580();


// src: DMC3 src/game/unsorted/unit_00418390.c func_00418AE0
int peek_effect_movie_control_byte_then_consume_eight_ipu_bits() {
    int tmp0;
    *(int *)0x10002000 = 0x40000000;
    func_0010D580(0, 0);
    tmp0 = (((unsigned int)*(int *)0x10002000 >> 24) & 255);
    func_0010D580(0, 0);
    *(int *)0x10002000 = 0x40000008;
    func_0010D580(0, 0);
    return tmp0;
}

void func_00418C40(char *p0, int p1);
