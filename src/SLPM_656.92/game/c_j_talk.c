#include "common.h"
#include "game.h"
#include "object.h"
#include "ctrl.h"
#include "options.h"
#include "gamedecl.h"

typedef struct {
    s16 id;             /* 0x0: (negative: none) */
    s8 kind;            /* 0x2 */
    s8 unk3;            /* 0x3: 0 once only, 1 once to each player */
    u8 unk4[4];         /* 0x4: (talk) four conditions of 8 bytes from here (TalkCond_Check) */
    s16 unk8;           /* 0x8 */
    s16 unkA;           /* 0xA */
    u16 replies[4];     /* 0xC: (as a reply set) the entries that answer it */
    u8 unk14[0x24 - 0x14];
    s8 ops[3];          /* 0x24: how each condition joins the ones before (0 and, 1 or, -1 not at all) */
    u8 unk27;
    s8 res[4];          /* 0x28: the conditions' results */
    s32 unk2C;          /* 0x2C: (unk3 1) the players it was said to */
} TalkEntry;
typedef struct {
    u8 who;
    u8 pad[0x10FF];
} TalkWhoView;
extern TalkWhoView D_47BD33[];
extern s16 D_0071956A[];
TalkEntry *func_00692990(s32 who, s32 i, s32 alt);
s32 read_selected_active_spk_metadata_priority_or_default_99_candidate(DrawObjFull *p);
TalkEntry *func_00692990(s32 who, s32 i, s32 alt);
s32 read_selected_active_spk_metadata_priority_or_default_99_candidate(DrawObjFull *p);

s32 read_selected_active_spk_metadata_priority_or_default_99_candidate(DrawObjFull *p) {
    TalkEntry *e;
    u8 me;
    s32 n;

    if (p->type == 0) {
        me = D_0048BF60.unk1D;
        if (p->kind != me) {
            return 0x63;
        }
    } else {
        return 0x63;
    }
    n = D_0071956A[0];
    if (n == 0) {
        return 0x63;
    }
    e = func_00692990(D_47BD33[me].who, (s16)n - 1, 1);
    if (e == NULL) {
        return 0x63;
    }
    return e->unkA;
}
