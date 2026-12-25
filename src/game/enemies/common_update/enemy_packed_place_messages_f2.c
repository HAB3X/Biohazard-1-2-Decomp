/* FILE 2 ONLY | game > enemies > common update > enemy_packed_place_messages_f2.c */
/* File 2's online messages that carry an enemy's position packed into bits: messages 34, 50, 53, 78 and 79.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "thing.h"
#include "enemy_update.h"
#include "shared_decls.h"
#include "route_packet.h"

extern u8 D_0071A004[];
extern s16 D_0071A008[];
u8 *decode_int_xyz(s32 *out, u8 *src, s32 mode, u8 *flag);
u8 *Enemy_FindActiveOfSet(u8 *a);

/* Message 34, write: puts the enemy's action, step and the two numbers after them (act[0] to act[3]: the action, the
   step inside it, the piece of that step and a fourth value its type uses), its heading and its place in the message.
   The place is packed (squeezed into fewer bytes) by encode_float_xyz.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteActionPlaceMsg34(ActorF2 *a) {
    u16 i;
    s8 end;

    for (i = 0; i < 4; i++) {
        gNetMsg[i + 4] = a->act[i];
    }
    D_0071A008[0] = a->rot[1];
    end = 0;
    encode_float_xyz(a->pos, D_00760610, 0, &end);
}

/* Message 50, apply: gives the set and its enemy the hidden step the message carries (the step it waits in while
   hiding, plus one; 0 when it is not hiding). Answers the enemy, or none when it is not in this room.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 *Enemy_ApplyNumberByteMsg50(u8 *a, u8 *b) {
    u8 *r;

    a[0x2A] = b[1];
    r = Enemy_FindActiveOfSet(a);
    if (r == NULL) {
        return NULL;
    }
    r[0xC48] = b[1];
    return r;
}

/* Message 53, write: puts the enemy's position in its set, and in the message squeezed into fewer bytes by
   encode_float_xyz (a packed position).
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WritePlaceMsg53(ActorF2 *a, NetRecord *rec) {
    s8 end;

    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    end = 0;
    encode_float_xyz(a->pos, D_0071A004, 0, &end);
}

/* Message 78, apply: gives a set the place (a packed position), health, dead mark and last route point of the
   message.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplySetHealthMsg78(NetRecord *rec, u8 *src) {
    s32 pos[3];
    u8 flag = 0;

    decode_int_xyz(pos, src, 0, &flag);
    rec->posX = pos[0];
    rec->posY = pos[1];
    rec->posZ = pos[2];
    rec->unk1C = *(s16 *)(src + 8);
    rec->unk45 = src[0xA];
    rec->unk40 = src[7];
    return NULL;
}

/* Message 79, apply: gives a set the place (a packed position), hidden step and last route point of the message.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplySetBytesMsg79(NetRecord *rec, u8 *src) {
    s32 pos[3];
    u8 flag = 0;

    decode_int_xyz(pos, src, 0, &flag);
    rec->posX = pos[0];
    rec->posY = pos[1];
    rec->posZ = pos[2];
    rec->unk2A = src[7];
    rec->unk40 = src[8];
    return NULL;
}
