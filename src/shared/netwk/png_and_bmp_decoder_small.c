/* Small functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: capcom, PNG and BMP decoder). */
#include "mh1/types.h"
typedef long long s64;
typedef unsigned long long u64;

int _zlib_calloc();
void pool_free();

// src: MH1-SYM lobby 0x005ED6E0
void zcalloc(void) {
    _zlib_calloc();
}

void zcfree(void) {
    pool_free();
}
