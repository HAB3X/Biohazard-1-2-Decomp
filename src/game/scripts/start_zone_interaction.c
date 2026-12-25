// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > scripts > start_zone_interaction.c */
/* What a zone asks of the character that steps into it: where to stand and which way to face, the flags it sets, and
   the action it then starts.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "start_zone_interaction.h"
#include "enums/actor_type.h"

/* Sets an event flag (mode 1) or a player flag for the player who touched it (mode 2).
   Written this way so it rebuilds the original exactly; the game plays the same. match: a macro: the original reads
   the zone's id again at each call. */
#define PUT_ZONE_FLAG(mode, id)                 \
    switch (mode) {                             \
    case 1:                                     \
        EvFlag_PutAsOurs(id, 1);                \
        break;                                  \
    case 2:                                     \
        if (is_session_offline() == 1) {        \
            PlayerFlag_Put(id, 1, o->kind);     \
        } else {                                \
            PlayerFlag_Put(id, 1, 0);           \
        }                                       \
        break;                                  \
    }

/* Starts what an action zone (a trigger zone of kind 7; this is the kind 7 entry of the zones' table of functions,
   D_006D6D00) asks of the player who touches it. You see your character take a set spot, face the thing and start
   the action. The zone's own action number (c->kind below) picks what happens:
   - 3 and 4: start a job (a short task that runs each frame) with the zone's numbers; nothing more.
   - 2 and 34: a place in front of the zone to stand, used only when the player already faces the zone.
   - 13, 14, 26, 27, 31, 33: a place to stand and a way to face, beside the zone's model (13, 14 and 33 also set the
     door action, 0x13 or 0x2E, and flags, so these are doors; 34 sets flags too).
   - 1, 5 to 12, 15, 16: nothing to set.
   - any other number: nothing at all (it returns at once).
   Every number that does not stop early then queues the number as the player's reaction (the move the player
   plays next). Which thing each other number is in the game (a ladder, a switch, a box) has not been checked.
   Flags: mode 1 an event flag, mode 2 a flag of the player who touched it (player 0 online).
   Name: worked out from what it does.
   How the games differ: in File 2, kinds 13 and 14 first check a condition on the character.
   Games: Both games.
   Versions: Japanese. */
void Zone_StartInteractionForCharacter(ProxyCmd *c) {
    f32 offset[3];
    f32 facing[3];
    f32 zonePos[3];
    f32 spot[3];
    f32 mat[16];
    Vec3 forward = gZoneFacingForward;
    DrawObjFull *o = c->actor;
    s32 who;
    s32 slot;
    s32 row;

    /* only players; offline each player has its own jobs, online only player 0 */
    if (o->type != ACTOR_TYPE_PLAYER) {
        return;
    }
    if (is_session_offline() == 1) {
        who = o->kind;
    } else {
        who = 0;
    }
    /* the zone's turn and the position of its model */
    Mtx_SetAngles(0, c->yaw, 0, (Mat44 *)mat);
    flmatGetTrans(zonePos, &D_00470090.partMtx[c->pose].m[0][0]);
    switch (c->kind) {
    case 2:
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        flvecApplyMat33(offset, &gZoneKind2Offsets[(u8)o->motionGroup].x, mat);
        Vec3_Add(spot, zonePos, offset);
        flvecNormalize(offset);
        Mtx_SetAngles(0, o->rot[1], 0, (Mat44 *)mat);
        flvecApplyMat33(facing, &forward.x, mat);
        if (flvecInnerProduct(offset, facing) <= 0.0f) {
            flvecCopy(o->standPos, spot);
            break;
        }
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: with a `return`
           here the original's compiled tests come out in another shape, so the code jumps to the end instead. */
        goto end;
    case 3:
        slot = c->id1;
        memset(&gJobs[who][slot], 0, sizeof(Job));
        install_job(slot, 4, gZoneKind3Jobs[0], o->kind);
        gJobs[who][slot].args[0] = c->mode1;
        gJobs[who][slot].args[1] = (s32)c;
        goto end;
    case 4:
        slot = c->id1;
        memset(&gJobs[who][slot], 0, sizeof(Job));
        install_job(slot, 3, gZoneInteractionJob[0], o->kind);
        gJobs[who][slot].args[0] = c->mode1;
        gJobs[who][slot].args[1] = (s32)c;
        goto end;
    case 14:
#ifdef VERSION_F2
        if (!Script_CheckCharacterCondition(o, (CheckRec *)&c->mode1)) {
            goto end;
        }
#endif
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        o->doorAction = 0x13;
        flvecApplyMat33(offset, &gZoneKind14Offset.x, mat);
        Vec3_Add(o->standPos, zonePos, offset);
        PUT_ZONE_FLAG(c->mode1, c->id1);
        PUT_ZONE_FLAG(c->mode2, c->id2);
        break;
    case 13:
#ifdef VERSION_F2
        if (!Script_CheckCharacterCondition(o, (CheckRec *)&c->mode1)) {
            goto end;
        }
#endif
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        o->doorAction = 0x13;
        flvecApplyMat33(offset, &gZoneKind13Offset.x, mat);
        Vec3_Add(o->standPos, zonePos, offset);
        PUT_ZONE_FLAG(c->mode1, c->id1);
        PUT_ZONE_FLAG(c->mode2, c->id2);
        break;
    case 15:
    case 16:
    case 1:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    case 26:
    case 27:
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        row = (u8)o->motionGroup;
        row += (c->kind - 26) * 2;
        flvecApplyMat33(offset, &gZoneKind26Offsets[row].x, &D_00470090.partMtx[c->pose].m[0][0]);
        Vec3_Add(o->standPos, zonePos, offset);
        break;
    case 31:
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        flvecApplyMat33(offset, &gZoneKind31Offset.x, &D_00470090.partMtx[c->pose].m[0][0]);
        Vec3_Add(o->standPos, zonePos, offset);
        break;
    case 33:
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        o->doorAction = 0x2E;
        flmatGetTrans(zonePos, &D_00470090.partMtx[c->pose].m[0][0]);
        flvecApplyMat33(offset, &gDoorStandOffsets[c->matrix].x, &D_00470090.partMtx[c->pose].m[0][0]);
        Vec3_Add(o->standPos, zonePos, offset);
        PUT_ZONE_FLAG(c->mode1, c->id1);
        PUT_ZONE_FLAG(c->mode2, c->id2);
        break;
    case 34:
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        flvecApplyMat33(offset, &gZoneKind34Offset.x, &D_00470090.partMtx[c->pose].m[0][0]);
        Vec3_Add(spot, zonePos, offset);
        flvecNormalize(offset);
        Mtx_SetAngles(0, o->rot[1], 0, (Mat44 *)mat);
        flvecApplyMat33(facing, &forward.x, mat);
        if (flvecInnerProduct(offset, facing) <= 0.0f) {
            flvecCopy(o->standPos, spot);
            PUT_ZONE_FLAG(c->mode1, c->id1);
            PUT_ZONE_FLAG(c->mode2, c->id2);
            break;
        }
        goto end;
    default:
        return;
    }
    Actor_QueueReaction(o, (u8)c->kind);
end:;
}
