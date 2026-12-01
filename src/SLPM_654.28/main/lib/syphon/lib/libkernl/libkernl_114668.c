// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libkernl/libkernl_114668.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00486258 _bind
#define D_004E6000 cd
#define D_004E6040 rdata
#define D_004E6080 sdata

extern int D_00486258;
extern char D_004E6000[];
extern int D_004E6040[];
extern int D_004E6080[];
extern int sceSifCallRpc(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize, void *endf, void *endp);
unsigned int sceSifQueryMemSize(void);

unsigned int sceSifQueryMaxFreeMemSize(void);

unsigned int sceSifQueryTotalFreeMemSize(void);

unsigned int sceSifQueryBlockTopAddress(int a0);


/* merge_units: end func_001147B8 */

/* merge_units: begin func_00114838 */
// src: SYPHON src/lib/libkernl/libkernl_114668.c sceSifQueryBlockSize
unsigned int sceSifQueryBlockSize(int a0) {
    if (D_00486258 < 0) return 0;
    D_004E6080[0] = a0;
    if (sceSifCallRpc(D_004E6000, 9, 0, D_004E6080, 4, D_004E6040, 4, 0, 0) < 0) return 0xFFFFFFFF;
    return D_004E6040[0];
}

typedef struct { char pad[0x24]; int serve; char pad2[0x18]; } RpcCd;
typedef struct { char c[4]; } Name4;
extern RpcCd D_004E63C0;
extern int D_004E61C0[];
extern Name4 D_004E63E8;
extern unsigned int D_00486260[1];
extern int sceSifBindRpc(RpcCd*,unsigned int,int);
#if 0 /* merge_units */
extern int sceSifCallRpc(void*,int,int,void*,int,void*,int,void*,void*);
#endif /* merge_units */
#define sceSifCallRpc(a0, a1, a2, a3, a4, a5, a6, a7, a8) (sceSifCallRpc((a0), (a1), (a2), (a3), (a4), (a5), (a6), (a7), (a8))) /* merge_units */

int _lf_bind(void);
#undef sceSifCallRpc /* merge_units */

extern int Libc_Memcmp(const char *, const char *, int);
#if 0 /* merge_units */
extern char D_004E63E8[];
#endif /* merge_units */
#define D_004E63E8 ((char*)&D_004E63E8) /* merge_units */

extern char D_0048618C[];
extern char D_00498B70[];
extern char *D_00486264;
int _lf_version(void);
#undef D_004E63E8 /* merge_units */

