// cc: ee-gcc2.96 -O2 -G0
/* netdnas: small pieces around the DNAS library's socket and IOP code. */

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define D_00754870 f2_D_00740670
#define D_007548F4 D_007548F4
#define D_007548F8 f2_D_007406F8
#define D_007548FC f2_D_007406FC
#define D_00754900 f2_D_00740700
#define D_00754908 D_00754908
#define D_00754910 D_00754910
#define D_0078BB18 f2_D_00761918
#define func_006C9628 f2_func_006B8D60
#define func_006CA340 func_006CA340
#define func_006CA3B8 func_006CA3B8
#define func_006FD900 func_006FD900
#define func_006FDD58 func_006ED490
#define func_007338B0 f2_func_0071F7F0
#endif

#include "pes6/types.h"

extern s32 func_006C9628(s32 a);
extern s32 func_007338B0(s32 a);
extern s32 sceSifRebootIop(const char *img);
extern s32 D_00754870;
extern s32 D_0078BB18;
extern s32 D_00754900;
extern s32 D_007548F4;
extern s32 D_007548FC;
extern s32 DeleteSema(s32 id);
extern s32 PollSema(s32 id);
extern s32 sceNetGlueAbort(s32 fd);
extern s32 sceNetGlueAbortResolver(s32 id);
extern s32 D_00754908;
extern s32 D_00754910;
extern s32 D_007548F8;
extern s32 func_006CA340(void);
extern void func_006CA3B8(void);
extern void func_006FDD58(s32 a);
extern void func_006FD900(s32 a);
extern s32 sceNetGlueShutdown(s32 fd, s32 how);

void func_006CD690(void) {
}

void func_006C9900(void) {
    D_00754870--;
    if (D_00754870 == 0) DeleteSema(D_0078BB18);
}

s32 func_006CB818(void) {
    s32 r;
    if (PollSema(D_00754900) < 0) r = sceNetGlueAbort(D_007548F4);
    else r = sceNetGlueAbortResolver(D_007548FC);
    return r;
}

s32 func_006CB5F8(void) {
    s32 t = func_006CA340();
    if (D_00754908 != 0) {
        if (D_00754910 != 0) {
            func_006FDD58(D_00754910);
            func_006FD900(D_00754910);
            D_00754910 = 0;
        }
    }
    if (D_007548F4 >= 0) {
        sceNetGlueShutdown(D_007548F4, 0);
        D_007548F4 = -1;
    }
    D_007548F8 = 0;
    if (t >= 0) func_006CA3B8();
    return 0;
}

s32 func_00732FA8(const char *img) {
    s32 r = 0;
    if (func_006C9628((s32)img) >= 0) {
        if (func_007338B0((s32)img) == 1) r = sceSifRebootIop(img);
        func_006C9900();
    }
    return r;
}

void func_00713388(s32 *a) {
    a[10] = 1;
}
