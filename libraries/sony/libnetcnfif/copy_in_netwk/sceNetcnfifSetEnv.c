// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifSetEnv.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027CFE8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
typedef struct { char pad[0x24]; int serve; char pad2[0x18]; } RpcCd;
typedef struct { int x0; int x4; int x8; int xC; char name[0x100]; char name2[0x100]; char name3[0x100]; } McArg;
extern RpcCd D_006B9780;
extern McArg buf;
extern int _f_no_decode;
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(RpcCd *, McArg *, int);

/* Asks the network settings driver to make the loaded settings the ones the network uses, so the console can go online
   with them. Out: the request's result.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_0027CFE8.c sceNetcnfifSetEnv
int sceNetcnfifSetEnv(int x) {
    sceNetcnfifInit();
    buf.x8 = x;
    buf.x4 = _f_no_decode;
    return sce_call_rpc(&D_006B9780, &buf, 0x67);
}
