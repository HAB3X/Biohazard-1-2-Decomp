// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_001804F0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_0053F078 sfmps_short_writes
#define D_006410A0 sfmps_libwork
#define func_0016C9E8 MPS_Init
#define func_00180180 sfd_ReportError
#define func_00180518 SFMEM_AddRead
#define func_00180640 SFMPS_Init
void func_00180180();


// src: DMC3 src/lib/cri/misc/obj_001804F0.gcc.c func_00180518
void func_00180518(p0) int p0; {
    func_00180180(p0, 0xff000501);
}

void func_00180538();

int func_00180558();

extern char D_0053F078[];

extern char D_006410A0[];

int func_0016C9E8();

int scePad2GetSide() __asm__("sfmps_ChkFatal");
int scePad2GetSide();


// src: DMC3 src/lib/cri/misc/obj_001804F0.gcc.c func_00180640
int func_00180640() {
    int v0;
    int v1;
    int tmp0;
    tmp0 = scePad2GetSide();
    if (tmp0 != 0) {
        for (;;) {
        }
    } else {
        v1 = func_0016C9E8(8, D_006410A0);
        if (v1 != 0) {
            func_00180180(0, 0xff000d01);
            return;
        } else {
            *(int *)D_0053F078 = 0;
            return v1;
        }
    }
}


// src: DMC3 src/lib/cri/misc/obj_001804F0.gcc.c scePad2GetSide
int scePad2GetSide() {
    return 0;
}

void func_001806F0();

void func_001806D8();
