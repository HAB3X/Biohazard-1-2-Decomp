// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "vu0.h"
#include "gamedecl.h"

void func_00340630(const f32 *a, const f32 *b, const f32 *p, f32 *out);

s32 NormalClipFace(const f32 *p, const f32 *v, const f32 *n) {
    f32 c[4];

    func_343630(v, v + 3, p, c);
    if (flvecInnerProduct(c, n) < 0.0f) {
        return 0;
    }
    func_343630(v + 3, v + 6, p, c);
    if (flvecInnerProduct(c, n) < 0.0f) {
        return 0;
    }
    func_343630(v + 6, v, p, c);
    return (flvecInnerProduct(c, n) < 0.0f) ^ 1;
}
