/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: access, ASK kana-kanji engine). */
#include "mh1/types.h"
typedef long long s64;
typedef unsigned long long u64;


s32 alloc_base_from_comp_pool(void) {
    s32 temp_v0;

    temp_v0 = alloc_mem();
    if (temp_v0 != 0) {
        return temp_v0;
    }
    return 0;
}

s32 alloc_temp_suffix_path(void) {
    s32 temp_v0;

    temp_v0 = alloc_mem();
    if (temp_v0 != 0) {
        return temp_v0;
    }
    return 0;
}
