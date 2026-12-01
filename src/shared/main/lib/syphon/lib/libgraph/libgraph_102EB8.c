// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_102EB8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

typedef struct { char pad[6]; short x6; } GsInfo2EB8;
extern GsInfo2EB8 *sceGsGetGParam(void);


// src: SYPHON src/lib/libgraph/libgraph_102EB8.c sceGsPutDispEnv
void sceGsPutDispEnv(unsigned long *db) {
    if (sceGsGetGParam()->x6 == 1) {
        *(volatile unsigned long *)0x12000000 = db[0];
        *(volatile unsigned long *)0x12000070 = db[2];
        *(volatile unsigned long *)0x12000080 = db[3];
        *(volatile unsigned long *)0x120000C0 = db[4];
    } else {
        *(volatile unsigned long *)0x12000000 = db[0];
        *(volatile unsigned long *)0x12000020 = db[1];
        *(volatile unsigned long *)0x12000090 = db[2];
        *(volatile unsigned long *)0x120000A0 = db[3];
        *(volatile unsigned long *)0x120000E0 = db[4];
    }
}

#if 0 /* merge_units */
extern unsigned long long *sceGsGetGParam(void);
#endif /* merge_units */
#define sceGsGetGParam() ((unsigned long long *)sceGsGetGParam()) /* merge_units */


// src: SYPHON src/lib/libgraph/libgraph_102EB8.c sceGszbufaddr
int sceGszbufaddr(short mode, short width, short height) {
    unsigned long long *p=sceGsGetGParam();
    int x=(width+63)/64;
    int y;
    short count;
    if(mode&2)y=(height+63)/64;
    else y=(height+31)/32;
    if((*p&0x0000FFFF0000FFFFULL)==1) count=x*y;
    else count=x*y*2;
    return count;
}
#undef sceGsGetGParam /* merge_units */

typedef unsigned long u_long ;

typedef struct { u_long AC:1; u_long pad01:63; } sceGsPrmodecont;
typedef struct { u_long CLAMP:1; u_long pad01:63; } sceGsColclamp;
typedef struct { u_long DTHE:1; u_long pad01:63; } sceGsDthe;

typedef struct {
    u_long frame1;
    u_long frame1addr;
    u_long zbuf1;
    u_long zbuf1addr;
    u_long xyoffset1;
    u_long xyoffset1addr;
    u_long scissor1;
    u_long scissor1addr;
    sceGsPrmodecont prmodecont;
    u_long prmodecontaddr;
    sceGsColclamp colclamp;
    u_long colclampaddr;
    sceGsDthe dthe;
    u_long dtheaddr;
    u_long test1;
    u_long test1addr;
} sceGsDrawEnv1;

#define SCE_GS_SET_FRAME(fbp, fbw, psm, fbmsk) \
    ((u_long)(fbp) | ((u_long)(fbw) << 16) | ((u_long)(psm) << 24) | ((u_long)(fbmsk) << 32))
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) \
    ((u_long)(zbp) | ((u_long)(psm) << 24) | ((u_long)(zmsk) << 32))
#define SCE_GS_SET_XYOFFSET(ofx, ofy) ((u_long)(ofx) | ((u_long)(ofy) << 32))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1) \
    ((u_long)(scax0) | ((u_long)(scax1) << 16) | ((u_long)(scay0) << 32) | ((u_long)(scay1) << 48))
#define SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst) \
    ((u_long)(ate) | ((u_long)(atst) << 1) | ((u_long)(aref) << 4) | \
     ((u_long)(afail) << 12) | ((u_long)(date) << 14) | ((u_long)(datm) << 15) | \
     ((u_long)(zte) << 16) | ((u_long)(ztst) << 17))

#if 0 /* merge_units */
extern short sceGszbufaddr(short psm, short w, short h);
#endif /* merge_units */
#define sceGszbufaddr(a0, a1, a2) ((short)sceGszbufaddr((a0), (a1), (a2))) /* merge_units */

int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm);
#undef sceGszbufaddr /* merge_units */

