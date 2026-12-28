/* FILE 1 ONLY | game > not sorted yet > lift_menu_f1.c */
/* The menu of a lift with six stops (File 1). */

#include "common.h"
#include "effect.h"
#include "lift_menu_f1_decls.h"

/* The lift menu: it takes our player into the lift's zone (reaction 41), dims the models of the rooms not unlocked
   (player flags 0x10 to 0x15), shows message 0xE until a button or 31 frames, then lets up and down pick one of the
   other unlocked rooms or cancel. Picking one sends the zone there (setting player flag args[2]); cancelling puts
   the player back at the zone's spot, sets event flag args[1] and ends when the player is done.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_RunLiftMenu(LiftMenuJob *j) {
    DrawObjFull *p = &gPlayers[gGamePlayerNo[0]];
    s32 i;
    s32 k;
    s32 n;
    s32 old;
    char *s;
    char *d;
    char *lines[1];
    char buf[0x5C];
    u8 *z;

    D_0048C019[0] = 7;
    switch (j->step) {
    case 0:
        for (i = 0; i < 6; i++) {
            if (gOptionsRoom[0] == D_006D5390[i].room) {
                break;
            }
        }
        close_status_menu();
        z = (u8 *)Zone_FindKind1ById(D_006D5390[i].proxyId);
        set_actor_xyz_and_clear_delta(p, (Vec3 *)(z + 0x4C));
        Actor_QueueReaction(p, 0x29);
        Camera_ForceRoomCamera(D_23A7B8[j->args[0]], 0xFFFE);
        j->step = 1;
        j->next = 3;
        j->cursor = 0;
        j->count = 0;
        j->unk3 = 8;
        Room_ResetModelStyles();
        for (i = 0; i < 6; i++) {
            if (LIFT_FLAG(i + 0x10)) {
                if (gOptionsRoom[0] != D_006D5390[i].room) {
                    j->rooms[j->count] = i;
                    j->count++;
                }
            } else {
                set_remapped_model_slot_style_word(i + D_006D5390[j->args[0]].model, 0xFF808080);
            }
        }
    case 1:
        create_text_message_unless_suppressed(0, 0x50, 0x17C, 1, 0x18, get_interaction_prompt_string(0xE));
        j->cursor++;
        if (!(gMenuPadHeld[0] & 0xF) || j->cursor > 30) {
            j->step = j->next = 3;
            j->cursor = 0;
        }
        break;
    case 3:
        create_text_message_unless_suppressed(0, 0x50, 0x17C, 1, 0x18, get_interaction_prompt_string(0xE));
        old = j->cursor;
        if (gMenuPadRepeat[0] & 4) {
            j->cursor = old - 1;
        }
        if (gMenuPadRepeat[0] & 8) {
            j->cursor++;
        }
        if (j->cursor != old) {
            play_bank_sound_default(0xB, 0);
        }
        j->cursor = j->cursor < 0 ? 0 : (j->cursor > j->count ? j->count : j->cursor);
        if (D_0048C020[0] & 0x20) {
            if (j->cursor == j->count) {
                j->step = j->next = 5;
            } else {
                j->step = j->next = 4;
            }
        } else if (D_0048C020[0] & 0x10) {
            j->step = j->next = 5;
        }
        d = buf;
        sprintf(d, D_00709640);
        strlen(d);
        for (i = 0; i < j->count + 1; i++) {
            if (i == j->count) {
                s = get_interaction_prompt_string(0x15);
            } else {
                s = get_interaction_prompt_string(j->rooms[i] + 0xF);
            }
            n = strlen(s);
            for (k = 0; k < n; k++) {
                *d++ = *s++;
                if (j->cursor == i && k == 2) {
                    d[-1] = '1';
                }
            }
        }
        *d = 0;
        lines[0] = buf;
        Prompt_DrawLines(lines, 1, 1, 0x50, 0x198);
        return;
    case 4:
        for (i = 0; i < 6; i++) {
            if (gOptionsRoom[0] == D_006D5390[i].room) {
                break;
            }
        }
        z = (u8 *)Zone_FindKind1ById(D_006D5390[i].proxyId);
        *(s32 *)(z + 0x44) = D_006D5390[j->rooms[j->cursor]].room;
        *(s32 *)(z + 0x48) = D_006D5390[j->rooms[j->cursor]].proxyId;
        *(DrawObjFull **)(z + 0x34) = p;
        z[0x3E] = z[0x31];
        PlayerFlag_Put(j->args[2], 1, j->player);
        Zone_RunKindCallback(z);
        request_bank2_sound_remapped(NULL, 0x87);
        j->step = j->next = 7;
        break;
    case 5:
        for (i = 0; i < 6; i++) {
            if (gOptionsRoom[0] == D_006D5390[i].room) {
                break;
            }
        }
        z = (u8 *)Zone_FindKind1ById(D_006D5390[i].proxyId);
        p->rot[1] = p->standHeading = *(s32 *)(z + 0x58);
        *(Vec3 *)p->standPos = *(Vec3 *)(z + 0x4C);
        p->walkOn = (f32)*(u32 *)(z + 0x70);
        p->unkAEA = 0;
        Actor_QueueReaction(p, 0x1D);
        Char_ClearTransientCommand(p);
        gForcedCameraTime[0] = 0;
        EvFlag_Set(j->args[1]);
        j->step = j->next = 6;
        break;
    case 6:
        if (p->act[0] != 1 || p->act[1] != 0x61) {
            Job_Clear(j);
        }
        break;
    case 7:
        break;
    case 8:
        j->step = 2;
        j->unk3 = 8;
        break;
    case 2:
        j->step = j->next;
        if (j->next == 3) {
            Camera_ForceRoomCamera(D_23A7B8[j->args[0]], 0xFFFE);
            Room_ResetModelStyles();
            for (i = 0; i < 6; i++) {
                if (!LIFT_FLAG(i + 0x10)) {
                    set_remapped_model_slot_style_word(i + D_006D5390[j->args[0]].model, 0xFF808080);
                }
            }
        }
        if (j->next != 6) {
            Actor_QueueReaction(p, 0x29);
        }
        break;
    }
}
