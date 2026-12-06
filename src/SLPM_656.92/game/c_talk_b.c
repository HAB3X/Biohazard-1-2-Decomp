#include "common.h"
#include "game.h"
#include "object.h"
#include "ctrl.h"
#include "options.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0[0xA8];
    u16 unkA8;          /* 0xA8: (the speech playing on channel 0) its unk60 */
    u16 unkAA;          /* 0xAA: (channel 1) */
    u8 unkAC[0xB4 - 0xAC];
    DrawObjFull *unkB4; /* 0xB4: the last to talk to us */
    DrawObjFull *unkB8; /* 0xB8 */
    u8 unkBC[0xC4 - 0xBC];
    s32 unkC4[8];       /* 0xC4: per kind */
    s32 unkE4[0x20];    /* 0xE4 */
    u8 unk164[4];
    u32 said[0x10];     /* 0x168: a bit per talk entry: said this frame */
    s32 since[0x200];   /* 0x1A8: per talk entry, frames it has been said for */
} TalkWork;
extern DrawObjFull D_00476DD0[];
extern TalkWork D_007194C0;
s32 func_00694270(DrawObjFull *p, DrawObjFull *o);
s32 Talk_AnswerLast(DrawObjFull *p);

s32 Talk_AnswerLast(DrawObjFull *p) {
    if (p->type == 0) {
        if (p->kind == D_0048BF60.unk1D) {
            if (func_00694270(p, D_007194C0.unkB4) != 0) {
                return 1;
            }
        } else if (func_00694270(p, &D_00476DD0[D_0048BF60.unk1D]) != 0) {
            return 1;
        }
    } else {
        if (func_00694270(p, D_007194C0.unkB8) != 0) {
            return 1;
        }
        if (func_00694270(p, D_007194C0.unkB4) != 0) {
            return 1;
        }
    }
    return 0;
}
