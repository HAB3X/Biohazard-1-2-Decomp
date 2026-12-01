/* Small functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: access, ASK kana-kanji engine). */
#include "mh1/types.h"
typedef long long s64;
typedef unsigned long long u64;

extern s32 D_0023C110;
extern s32 D_0023C10C;
extern s64 gAskRom[];
extern s32 D_0068C9F8[];

s32 kwin_length(void) {
    return 0x48;
}

s32 func_0059A740(s32 arg0, s32 arg1) {
    D_0023C110 = arg0;
    D_0023C10C = arg1;
    return 1;
}

s32 FAskRom_Open(void) {
    gAskRom[0] = (s64) D_0023C10C;
    D_0068C9F8[0] = D_0023C110;
    return 1;
}
