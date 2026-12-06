/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: access, ASK kana-kanji engine). */
#include "mh1/types.h"
typedef long long s64;
typedef unsigned long long u64;


s32 allocate_base_candidate_from_shared_composition_pool(void) {
    s32 temp_v0;

    temp_v0 = alloc_mem();
    if (temp_v0 != 0) {
        return temp_v0;
    }
    return 0;
}

s32 allocate_temporary_suffix_path_from_shared_composition_pool(void) {
    s32 temp_v0;

    temp_v0 = alloc_mem();
    if (temp_v0 != 0) {
        return temp_v0;
    }
    return 0;
}
