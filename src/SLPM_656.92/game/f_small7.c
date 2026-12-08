#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

/* A position message as received from the network. */
typedef struct PosMsg {
    s16 pos[3]; /* 0x00 */
    u8 pad06[2];
    s16 unk8; /* 0x08 */
    s16 unkA; /* 0x0A */
    u8 unkC; /* 0x0C */
    u8 unkD; /* 0x0D */
} PosMsg;

/* A position message with byte values, as received from the network. */
typedef struct PosMsg2 {
    s16 pos[3]; /* 0x00 */
    u8 pad06[2];
    s16 unk8; /* 0x08 */
    u8 unkA; /* 0x0A */
    u8 unkB; /* 0x0B */
    u8 unkC; /* 0x0C */
    u8 unkD; /* 0x0D */
} PosMsg2;

extern s16 D_0071A004[];
extern s16 D_0071A008[];
extern s16 D_0071A00C[];
extern s16 D_0071A00E[];
extern u8 D_0071A00F[];
extern u8 D_00760610[];
extern u8 D_00760611[];
ActorF2 *func_006EFE00(NetRecord *rec);

/* Copies the actor's position as integers, its 0x92 rotation and other values into a network record and into the shared words at D_0071A004 to D_0071A00E. */
void func_006EF5F0(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_0071A00E[0] = a->unk12;
    D_00760610[0] = a->act[1];
    D_00760611[0] = a->unkD0A;
}

/* Same record copy as func_006EF5F0, for another kind. */
void func_006EE020(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_0071A00E[0] = a->unkE;
    D_00760610[0] = a->act[0];
    D_00760611[0] = a->act[1];
}

/* Creates the actor for a position message, copies the message's position, rotation and byte values into it and puts it in action 2; returns it (NULL when none is free). */
ActorF2 *func_006EF6B0(NetRecord *rec, PosMsg *msg) {
    ActorF2 *a;

    rec->unk10 = msg->pos[0];
    rec->unk14 = msg->pos[1];
    rec->unk18 = msg->pos[2];
    rec->unkC = msg->unk8;
    a = func_006EFE00(rec);
    if (a == NULL) {
        return NULL;
    }
    a->pos[0] = msg->pos[0];
    a->pos[1] = msg->pos[1];
    a->pos[2] = msg->pos[2];
    a->rot[1] = msg->unk8;
    a->unk12 = msg->unkA;
    a->unkD0A = msg->unkD;
    a->act[0] = 2;
    a->act[1] = msg->unkC;
    a->act[2] = 0;
    a->act[3] = 0;
    return a;
}

/* Copies the actor's position as integers, its 0x92 rotation and 0x540 value into a network record and the shared words at D_0071A004 to D_0071A00F. */
void func_006EF330(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    rec->unk1C = a->unk540;
    *(u8 *)D_0071A00E = a->act[0];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_0071A00F[0] = a->unkAD0;
}

/* Creates the actor for a position message with byte values and copies the message into it; returns it (NULL when none is free). */
ActorF2 *func_006EAC90(NetRecord *rec, PosMsg2 *msg) {
    ActorF2 *a;

    rec->unkC = msg->unk8;
    rec->unk10 = msg->pos[0];
    rec->unk14 = msg->pos[1];
    rec->unk18 = msg->pos[2];
    a = func_006EFE00(rec);
    if (a == NULL) {
        return NULL;
    }
    a->pos[0] = msg->pos[0];
    a->pos[1] = msg->pos[1];
    a->pos[2] = msg->pos[2];
    a->rot[1] = msg->unk8;
    a->unkD39 = msg->unkA;
    a->unkD3D = msg->unkB;
    a->unkC43 = msg->unkC;
    /* match: this kind keeps a byte at 0xD3E; the member is the angle pair of another kind */
    *(u8 *)&a->unkD3E = msg->unkD;
    return a;
}

/* Copies the actor's position as integers, its 0x92 rotation and its kind bytes into a network record and the shared words at D_0071A004 to D_00760611. */
void func_006EABC0(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    *(u8 *)D_0071A00E = a->unkD39;
    D_0071A00F[0] = a->unkD3D;
    D_00760610[0] = a->unkC43;
    /* match: this kind keeps a byte at 0xD3E; the member is the angle pair of another kind */
    D_00760611[0] = *(u8 *)&a->unkD3E;
}
