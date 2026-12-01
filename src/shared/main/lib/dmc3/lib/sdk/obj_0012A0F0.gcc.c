// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0012A0F0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_0026DDC4 _impure_ptr
#define D_01DFC7EC errno
#define func_0010E3E0 sbrk
#define func_001265F0 fflush
#define func_0012A6F0 lflush
#define func_0012A8A8 _sbrk_r
#define func_0012A970 Newlib_FopenR
#define func_0012AB80 fopen
void func_001265F0();


// src: DMC3 src/lib/sdk/obj_0012A0F0.gcc.c func_0012A6F0
int func_0012A6F0(p0) char *p0; {
    if ((*(unsigned short *)(p0 + 12) & 9) == 9) {
        func_001265F0();
        return;
    } else {
        return 0;
    }
}

extern char D_01DFC7EC[];

int func_0010E3E0();


// src: DMC3 src/lib/sdk/obj_0012A0F0.gcc.c func_0012A8A8
int func_0012A8A8(p0, p1) int p0; int p1; {
    char *v0;
    char *v1;
    int v2;
    int v3;
    v0 = (char *)p0;
    v1 = D_01DFC7EC;
    *(int *)(v1 + 0) = 0;
    v2 = func_0010E3E0(p1);
    if (v2 == -1) {
        v3 = *(int *)(v1 + 0);
        if (v3 != 0) {
            *(int *)(v0 + 0) = v3;
        }
    }
    return v2;
}

extern char D_0026DDC4[];

void func_0012A9F0();

void func_0012AB60();

void func_0012A970();


// src: DMC3 src/lib/sdk/obj_0012A0F0.gcc.c func_0012AB80
void func_0012AB80(p0, p1) int p0; int p1; {
    func_0012A970(*(int *)D_0026DDC4, p0, p1);
}

void func_0012A900();

void func_0012ABA8();

void func_0012AAC8();

void func_0012ABC8();
