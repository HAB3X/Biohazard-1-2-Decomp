// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001419B0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00141A20 ADXB_GetBlkLen
#define func_00141A28 ADXB_GetTotalNumSmpl
#define func_00141A30 ADXB_GetCof
#define func_00141A38 ADXB_GetLpInsNsmpl
#define func_00141A40 ADXB_GetNumLoop
#define func_00141A48 ADXB_GetLpStartPos
#define func_00141A50 ADXB_GetLpStartOfst
#define func_00141A68 ADXB_GetLpEndPos
#define func_00141A70 ADXB_GetLpEndOfst
int func_001419B0();

int func_00141A18();


// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A20
int func_00141A20(p0) char *p0; {
    return *(signed char *)(p0 + 15);
}


// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A28
int func_00141A28(p0) char *p0; {
    return *(int *)(p0 + 24);
}


// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A30
int func_00141A30(p0) char *p0; {
    return *(short *)(p0 + 28);
}


// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A38
int func_00141A38(p0) char *p0; {
    return *(int *)(p0 + 32);
}


// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A40
int func_00141A40(p0) char *p0; {
    return *(short *)(p0 + 36);
}


// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A48
int func_00141A48(p0) char *p0; {
    return *(int *)(p0 + 40);
}


// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A50
int func_00141A50(p0) char *p0; {
    int v0;
    v0 = 0;
    if (p0 != 0) {
        v0 = *(int *)(p0 + 44);
    }
    return v0;
}


// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A68
int func_00141A68(p0) char *p0; {
    return *(int *)(p0 + 48);
}


// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A70
int func_00141A70(p0) char *p0; {
    return *(int *)(p0 + 52);
}

int func_00141A78();

int func_00141A80();

int func_00141A88();

int func_00141A98();

void func_001524C8();

void func_00152518();

void func_00141AE0();

extern char D_005194EC[];

extern char D_005194EE[];

extern char D_005194F0[];

int func_0012B400();

void SJX_Init();

void func_00141B88();
