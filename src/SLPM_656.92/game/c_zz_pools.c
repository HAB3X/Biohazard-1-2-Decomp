// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"


extern Obj250L D_003CE5B0[0xA8];
extern Obj250L D_003E67E0;
extern Obj250L *D_0023BDC8;
extern Obj250L *D_0023BDC4;
extern Obj250L *D_0023BDD0[2];
extern Obj250L *D_0023BDD8[2];
void func_006201F0(u8 list);
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_006201F0(u8 list);
void func_006200C0(void);
s32 positive_dot_after_transform_predicate_candidate(f32 *p, f32 *q, f32 *n);

void func_006200C0(void) {
    s32 i;
    Obj250L *p;
    u8 *q;

    D_0023BDC8 = D_003CE5B0;
    D_0023BDC4 = &D_003E67E0;
    for (i = 0; i < 0xA8; i++) {
        p = &D_003CE5B0[i];
        memset(p, 0, sizeof(Obj250L));
        if (i + 1 != 0xA8) {
            p->prev = &D_003CE5B0[i + 1];
        }
    }
    for (i = 1; i >= 0; i--) {
        D_0023BDD8[i] = NULL;
        D_0023BDD0[i] = NULL;
        D_0023BDCC[i] = 0;
    }
    D_0023BDC0 = 0xA8;
    func_006201F0(0);
    func_006201F0(1);
    q = FIELD(&D_00306590, u8 *, 0x90);
    D_0023BDBC = 0x100;
    for (i = 0; i < 0xA8; i++) {
        *q = 0;
        q += 0x70;
    }
}

s32 positive_dot_after_transform_predicate_candidate(f32 *p, f32 *q, f32 *n) {
    f32 w[4];

    func_00340410(w, p, q);
    return flvecInnerProduct(w, n) > 0.0f;
}
