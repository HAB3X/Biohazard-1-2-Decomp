#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

/* An actor's creation message as received from the network. */
typedef struct ActorMsg {
    u8 act[4]; /* 0x00 */
    s16 unk4[2]; /* 0x04 */
    s16 unk8; /* 0x08 */
    s16 unkA; /* 0x0A */
    u8 unkC; /* 0x0C */
} ActorMsg;

extern u8 D_0071A004[];
extern u8 D_0071A008[];
extern u8 D_0071A00B[];
extern u8 D_0071A00C[];
extern u8 D_00760607[];
extern u8 D_00760609[];
extern u8 D_0076060A[];
extern u32 D_0048AD90[];
ActorF2 *func_006EFE00(NetRecord *rec);

/* Copies the actor's position as integers, its 0x92 rotation and its 0x540 value into a network record, and bytes of the actor into the shared globals D_0071A004 and following. */
void func_006EF040(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    rec->unk1C = a->unk540;
    *(s16 *)D_0071A004 = a->unk540;
    *(u8 *)D_0071A006 = a->unk148;
    D_00760607[0] = a->unk149;
    D_0071A008[0] = a->unk14A;
    D_00760609[0] = a->unk14B;
    D_0076060A[0] = a->unk141;
    D_0071A00C[0] = a->unk13E;
    D_0071A00B[0] = a->unkB37;
}

/* Same record copy as func_006EF040, for another kind. */
void func_006EE470(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    rec->unk1C = a->unk540;
    *(s16 *)D_0071A004 = a->unk540;
    *(u8 *)D_0071A006 = a->unk148;
    D_00760607[0] = a->unk149;
    D_0071A008[0] = a->unk14A;
    D_00760609[0] = a->unk14B;
    D_0076060A[0] = a->unk141;
    D_0071A00C[0] = a->unk13E;
    D_0071A00B[0] = a->unkB37;
}

/* When the screen is in 0x15 to 0x17 and the current page's bit is set in D_0048AD90, hides the actor and puts it in action 1; on screen 0xA page 0x20 with D_3B31D5 equal to 3 it only hides it. */
void func_00653F50(ActorF2 *a) {
    s32 area = *(u16 *)0x3137BA;
    u32 id;
    u32 word;

    if (area >= 0x15 && area < 0x18) {
        id = *(u16 *)0x3137BC;
        word = D_0048AD90[(s32)id >> 5];
        if (word & (1 << (id & 0x1F))) {
            a->visible = 0;
            a->unk115 |= 1;
            a->act[0] = 1;
            a->act[3] = 0;
            a->act[2] = 0;
            a->act[1] = 0;
        }
    } else if (area == 0xA && *(u16 *)0x3137BC == 0x20 && *(u8 *)0x3B31D5 == 3) {
        a->visible = 0;
    }
}

/* Creates the actor for a network message, copies the record values and the message's four action bytes and two words into it, and returns it (NULL when none is free). */
ActorF2 *func_006EBD20(NetRecord *rec, ActorMsg *msg) {
    ActorF2 *a;
    u16 i;

    rec->unkC = msg->unk8;
    rec->unk1C = msg->unkA;
    rec->unk45 = msg->unkC;
    a = func_006EFE00(rec);
    if (a == NULL) {
        return NULL;
    }
    a->rot[1] = msg->unk8;
    a->unk540 = msg->unkA;
    for (i = 0; i < 4; i++) {
        a->act[i] = msg->act[i];
    }
    for (i = 0; i < 2; i++) {
        (&a->unkC)[i] = msg->unk4[i];
    }
    return a;
}
