/* GAME.BIN (File 1 only): the first phase bodies of the phase dispatchers (sixth pass) */

#include "common.h"
#include "thing.h"

extern Vec3 D_006FE4A8;
extern u8 D_006E0751[];
extern u8 D_0030659C[];

void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void spawn_scaled_effect_from_signed_halfword_pair_table_candidate(f32 scale, Vec3 *pos, s32 a);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);

typedef struct {
    u8 pad[0xBAD];
    u8 kind;
} KindView;

void func_006A5360(Thing *t) {
    KindView *k = (KindView *)t;
    Vec3 v;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        t->visible = 1;
        v = D_006FE4A8;
        func_003404F0(&v, &v, (Vec3 *)&t->pos[0]);
        spawn_scaled_effect_from_signed_halfword_pair_table_candidate(1.0f, &v, 0);
        if ((s32)k->kind > 0) {
            FIELD(t, u8, 0x115) &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, k->kind, 1);
            t->unkE = D_006E0751[k->kind << 5];
            if (D_0030659C[0] != 0) {
                t->unkE = t->unkE / 2;
            }
        } else {
            t->unkE = 0;
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            t->act[0] = 3;
            t->act[3] = 0;
            t->act[2] = 0;
            t->act[1] = 0;
            FIELD(t, u8, 0x115) |= 1;
        }
        break;
    }
}
