// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifCheckAdditionalAT_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027CE58.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese; the USA release also has it. */
#define D_00504080 D_006B9780
#define D_005040C0 buf
void Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
typedef struct { char pad[0x24]; int serve; char pad2[0x18]; } RpcCd;
typedef struct { int x0; int x4; int x8; int xC; char name[0x400]; } McArg;
extern RpcCd D_00504080;
extern McArg D_005040C0;
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(RpcCd *, McArg *, int);

/* Sends the network settings driver a request that carries one name. Several small senders share this name; the number
   at the end of each copy's last line is the request it sends (7 deletes all saved settings, 8 and 9 check a modem's
   extra dialling commands). In: `name`. Out: the request's result.
   Games: File 1 only.
   Versions: Japanese; the USA release also has it. */
// src: SYPHON src/lib/func_0027CE58.c sceNetcnfifCheckAdditionalAT
int sceNetcnfifCheckAdditionalAT(const char *name) {
    McArg *p;
    sceNetcnfifInit();
    p = &D_005040C0;
    Libc_Strcpy__as_strcpy(p->name, name);
    return sce_call_rpc(&D_00504080, p, 9);
}
