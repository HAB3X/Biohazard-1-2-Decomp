// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 1 JP/US ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifCheckAdditionalAT_2_f1.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_0027CE58.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese; the USA release also has it. */
void Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
typedef struct { char pad[0x24]; int serve; char pad2[0x18]; } RpcCd;
typedef struct { int x0; int x4; int x8; int xC; char name[0x400]; } McArg;
extern RpcCd D_006B9780;
extern McArg buf;
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(RpcCd *, McArg *, int);

/* sceNetcnfifCheckCapacity in Outbreak: checks the space for a network settings file (request 8). */
// src: SYPHON src/lib/func_0027CE58.c sceNetcnfifCheckAdditionalAT (with another RPC number)
int sceNetcnfifCheckAdditionalAT(const char *name) __asm__("sceNetcnfifCheckCapacity");

/* Asks the network settings driver (a helper program on the console's second processor, the IOP) to run request 8: it
   checks there is room for a network settings file at `name`. The driver is first made ready if it is not. Sony's name
   for it is sceNetcnfifCheckCapacity (the __asm__ label above gives the game that name); the code keeps the donor's
   name. In: `name`, the path the request works on. Out: the driver's answer.
   Games: File 1 only.
   Versions: Japanese; the USA release also has it. */
// src: SYPHON src/lib/func_0027CE58.c sceNetcnfifCheckAdditionalAT (with another RPC number)
int sceNetcnfifCheckAdditionalAT(const char *name) {
    McArg *p;
    sceNetcnfifInit();
    p = &buf;
    Libc_Strcpy__as_strcpy(p->name, name);
    return sce_call_rpc(&D_006B9780, p, 8);  /* request 8 (the donor's copy sends 9) */
}
