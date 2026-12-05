/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: outbreak, online front end). */
#include "mh1/types.h"
#include "netwk_front.h"
typedef long long s64;
typedef unsigned long long u64;
extern s32 D_003065F4[];
extern s32 D_008B90EC[];

int func_0059A740();
int func_001B39B0();
int func_001B4350();
int func_001D7B80();
int load_named_assets_pair();
int func_00548020();
int func_005BBB80();
int func_001AE5C0();
int clr_eft_work();
extern s8 D_0062E64A[];
extern s8 D_0062E64B[];
extern s8 D_0062E230[];
extern s8 D_0062EB91[];
extern f32 D_0062EB98[];
extern f32 D_0062EB9C[];

void func_00540240(void) {
    s32 temp_v0;

    func_001B39B0(7);
    func_001B4350(1);
    func_001D7B80(0, 0, 0);
    load_named_assets_pair();
    temp_v0 = func_005489A0();
    if (temp_v0 != 0) {
        func_0059A740(D_003065F4[0] + 0x47640, temp_v0);
        return;
    }
    func_0059A740(0, 0);
}

extern s8 D_0062E64B[], D_0062E230[];
extern u8 D_0023C0BC;
void func_001AE8E0(s32);
s32 func_005489A0(void);
void func_005BE050(s8 *);

void func_005402C0(void) {
    s8 *w = D_0062E230;
    s32 r;

    switch (D_0062E64B[0]) {
    case 0:
        func_001AE8E0(0);
        func_001B39B0(7);
        func_001B4350(1);
        w[0x41B]++;
        break;
    case 1:
        r = func_005489A0();
        if (r != 0) {
            func_0059A740(D_003065F4[0] + 0x47640, r);
        } else {
            func_0059A740(0, 0);
        }
        w[0x41A] = 1;
        w[0x41B] = 0;
        *(s32 *)(w + 0x53C) = 0xE10;
        func_005BE050(w + 0x540);
        D_0023C0BC = 0;
        break;
    }
}

void func_005404B0(void) {
    func_001AE5C0();
    func_00548020();
    clr_eft_work();
    func_005BBB80();
    D_0062E64B[0] = 0;
    D_0062E64A[0] = 5;
    D_008B90EC[0] = 0;
}

void func_0054DBB0(void) {
    if ((D_0062E230[0] != 6) && (D_0062E230[0] == 5)) {
        D_0062EB91[0] = 1;
    }
}

void progress_gauge_advance(void) {
    f32 temp_f1;

    if (D_0062EB9C[0] <= 200.0f) {
        temp_f1 = D_0062EB9C[0] + D_0062EB98[0];
        D_0062EB9C[0] = temp_f1;
        if (!(temp_f1 < 100.0f)) {
            D_0062EB9C[0] = 100.0f;
        }
    }
}

typedef struct ObDlRow {
    f32 f0;
    f32 f1;
    f32 f2;
} ObDlRow;

extern ObDlRow D_005FFEC0[];
extern s8 D_0062E230[], D_0062E23F[], D_0062E240[];
s32 cnLBS_Get_FileDownloadInfo();
void *memset(void *, int, int);
int memcpy();           /* declared this way: the original loads the source before the length */

/* The download list's reply: keeps its rows and the file they describe. */
void func_0054E7A0(NetResult res) {
    u8 count;
    ObDlRow *rows;
    s32 i;

    if (D_0062E230[0] != 6) {
        if (res.val == 0) {
            cnLBS_Get_FileDownloadInfo(&count, &rows);
            for (i = 0; i < count; i++) {
                D_005FFEC0[i] = *rows;
                rows++;
            }
            memset((u8 *)(D_003065F4[0] + 0x15540), 0, 0x2100);
            memcpy((u8 *)(D_003065F4[0] + 0x15540), *(void **)&D_005FFEC0[0].f2, *(s32 *)&D_005FFEC0[0].f0);
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        } else if (res.val == -1) {
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        }
    }
}
