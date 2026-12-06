/* GAME.BIN, File 2 only: functions that File 1 has once, in src/shared/game/setup.c, and File 2 has again at other addresses
   under its own names (same code, other data addresses and offsets). */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
typedef struct {
    s8 index;           /* 0x00 */
    u8 unk1;
    u8 type;            /* 0x02 */
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    s32 unk8;
    s32 unkC;
    f32 pos[3];         /* 0x10 */
    s16 hp;             /* 0x1C */
    s16 hpMax;          /* 0x1E */
    u8 unk20;
    u8 unk21;
    u8 room;            /* 0x22 */
    u8 unk23[3];
    u8 unk26;           /* 0x26 */
    s8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F[10];       /* 0x2F */
    s8 unk39;
    s8 unk3A;
    u8 unk3B;
    s16 unk3C;          /* 0x3C */
    u8 unk3E[2];
    s8 unk40;           /* 0x40 */
    u8 unk41;
    s8 unk42;           /* 0x42 */
    u8 unk43;
    u8 unk44;
    s8 unk45;
    u8 unk46;
    u8 unk47;
    u8 unk48[6];        /* 0x48 */
    u8 unk4E[6];        /* 0x4E */
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57[3];        /* 0x57 */
    u8 unk5A;
    u8 unk5B;
    u8 unk5C;
    u8 unk5D;
    u8 unk5E[2];
} EnemySlot;            /* 0x60 */
extern EnemySlot D_0071A030[0x100];
void resolve_emd_route_selector_into_signed_record_route_index_candidate(EnemySlot *s);
u32 strlen(const char *s);
void route_six_byte_type_six_two_argument_message(u8 i, s8 v);

void set_first_matching_record2e_and_emit_actor_index_notification_candidate_0057D660(u8 group, u8 sub, s8 v);

/* The enemy of group (its number sub in it): unk2E = v, told on. */
void set_first_matching_record2e_and_emit_actor_index_notification_candidate_0057D660(u8 group, u8 sub, s8 v) {
    s16 i;
    EnemySlot *s = D_0071A030;

    for (i = 0; i < D_0048BF60.unkBE; i++, s++) {
        if (s->unk4 == group && s->unk2D == sub) {
            s->unk2E = v;
            route_six_byte_type_six_two_argument_message(i, v);
            return;
        }
    }
}
