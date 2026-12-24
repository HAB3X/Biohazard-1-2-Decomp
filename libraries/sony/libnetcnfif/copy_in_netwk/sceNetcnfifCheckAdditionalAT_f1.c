// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifCheckAdditionalAT_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027CE58.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese; the USA release also has it. */
void Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
typedef struct { char pad[0x24]; int serve; char pad2[0x18]; } RpcCd;
typedef struct { int x0; int x4; int x8; int xC; char name[0x400]; } McArg;
extern RpcCd D_006B9780;
extern McArg buf;
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(RpcCd *, McArg *, int);

/* Asks the network settings driver (a helper program on the console's second processor, the IOP) to run request 9: it
   checks the extra dialling commands ("AT" commands, the text a modem is sent) in `name`. The driver is first made
   ready if it is not. In: `name`, the path the request works on. Out: the driver's answer.
   Games: File 1 only.
   Versions: Japanese; the USA release also has it. */
// src: SYPHON src/lib/func_0027CE58.c sceNetcnfifCheckAdditionalAT
int sceNetcnfifCheckAdditionalAT(const char *name) {
    McArg *p;
    sceNetcnfifInit();
    p = &buf;
    Libc_Strcpy__as_strcpy(p->name, name);
    return sce_call_rpc(&D_006B9780, p, 9);
}
