// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001419B0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00141A28 SSL_want
#define func_00141A48 X509_STORE_CTX_get_current_cert
#define func_00141A68 SSL_state
#define func_00141A78 SSL_get_app_data_cb
int func_001419B0();

int func_00141A18();

int func_00141A20();


// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A28
int func_00141A28(p0) char *p0; {
    return *(int *)(p0 + 24);
}

int func_00141A30();

int func_00141A38();

int func_00141A40();


// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A48
int func_00141A48(p0) char *p0; {
    return *(int *)(p0 + 40);
}

int func_00141A50();


// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A68
int func_00141A68(p0) char *p0; {
    return *(int *)(p0 + 48);
}

int func_00141A70();


// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A78
int func_00141A78(p0) char *p0; {
    return *(int *)(p0 + 204);
}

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
