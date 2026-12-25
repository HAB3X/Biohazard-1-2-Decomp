/* FILE 1 JP/US ONLY | online > lobby > rooms and floors > member_leave_f1.c */
/* NETWK.BIN (File 1): a player joining or leaving the room the player is in. The member list (four places) takes the
   joiner, or moves up past the leaver; the room's maker then tells the lobby server the room's new member summary
   (one number holding each member's character as a number from 0 to 15, whether the game reads its files from the
   hard disk or the disc, and one more setting not named yet), and the room's
   characters in the 3D lobby come and go. The login (LobbyLogin_RunStep) sets both up as the handlers of the server's
   join and leave events.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release (it has no online play). */
#include "common.h"
#include "netwk_front.h"
#include "collection_f2.h"
#include "online_lobby_menus_decls.h"
#include "shared_decls.h"
#include "cri/string_2.h"
#include "member_leave_f1_decls.h"

#define VIEW ((NetListedView *)gNetFront)
/* the view moved up by i records, so that rec[0] is record i */
#define SHIFTED(i) ((NetListedView *)(gNetFront + (i) * sizeof(NetRoomRec)))

int cnLBS_Get_RoomLeaveUser(char *name);

/* A player asks to join the room the player is in: when a member already plays the same character, the room's maker
   tells the joiner 1 (refused); otherwise it tells them 0, puts them in the first free member place and, with the
   first kind of account, sends the new member summary to the server and brings in the joiner's character in the 3D
   lobby. The server's "a player joins" event runs it; the player sees the new member appear.
   It acts only on the room's own screen: front end screen 13 with the first kind of account (the kind the account
   list chose at the start, 0), screen 4 with the second (1).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Room_TakeJoiner(void) {
    s32 answer[2];
    struct {
        char name[8];
        char handle[20];
        u8 mini[240];
    } joiner;
    struct {
        u8 unused[16];             /* Code note: 16 unused bytes, as the original keeps them. */
        NetMiniData mini;
    } me;
    s32 i;
    u32 roster;
    s16 *id;
    u8 *from;
    NetMiniData *info;
    s32 base;
    NetListedView *at;
    s16 *kind;
    s32 j;

    /* Only on the room's own screen (13 with the first kind of account, 4 with the second). */
    if (D_008B90A3[0] == 0) {
        if (gNetFront[0] != 13) {
            return;
        }
    } else {
        if (gNetFront[0] != 4) {
            return;
        }
    }
    /* The joiner's ID, handle (the name they chose) and details. */
    cnLBS_Get_RoomLeaveUser(joiner.name);
    from = joiner.mini;
    memcpy(&me.mini, from, sizeof(me.mini));
    answer[0] = 0;
    /* A member who plays the same character (compared by id, or by the character it stands for): refuse. */
    for (i = 0, kind = &me.mini.kind, id = &me.mini.id; i < 4; i++) {
        if (SHIFTED(i)->rec[0].name[0] == 0) {
            continue;
        }
        info = (NetMiniData *)SHIFTED(i)->rec[0].info;
        if (*kind != 0) {
            if (info->kind != 0) {
                if (info->id == *id) {
                    goto refuse;
                }
                base = lookup_id_to_byte(info->id);
                if (base == lookup_id_to_byte(*id)) {
                    goto refuse;
                }
            } else {
                base = lookup_id_to_byte(*id);
                if (info->id == base) {
                    goto refuse;
                }
            }
        } else {
            if (info->kind == 0) {
                if (info->id == *id) {
                    goto refuse;
                }
            } else {
                base = lookup_id_to_byte(info->id);
                if (*id == base) {
                    goto refuse;
                }
            }
        }
        continue;
    refuse:
        if (D_0062EB7E[0] != 0) {
            answer[1] = 1;
            cnLBS_Send_ChatBinaryTU(joiner.name, answer, 8, 0);
        }
        return;
    }
    /* The room's maker tells the joiner they may join (0). */
    if (D_0062EB7E[0] != 0) {
        answer[1] = 0;
        cnLBS_Send_ChatBinaryTU(joiner.name, answer, 8, 0);
    }
    roster = D_0062FCF0[0];
    /* Put them in the first free place; their character's number (0 to 15) goes into the member summary, in the
       part for that place. */
    for (j = 0; j < 4; j++) {
        at = SHIFTED(j);
        if (at->rec[0].name[0] == 0) {
            strcpy(at->rec[0].name, joiner.name);
            strcpy(at->rec[0].unk288, joiner.handle);
            info = (NetMiniData *)at->rec[0].info;
            memcpy(info, from, 0xF0);
            roster |= (info->id & 0xF) << (j * 4);
            break;
        }
    }
    /* With the first kind of account: the maker sends the member summary (with the files' source and the setting not
       named yet), and the joiner's character comes into the 3D lobby. */
    if (D_008B90A3[0] == 0) {
        if (D_0062EB7E[0] != 0) {
            roster |= gHardDiskState[0] == 2 ? 0x20000 : 0x10000;
            roster |= D_00306645[0] << 20;
            cnLBS_Set_RoomProperty(roster, 0);
        }
        activate_lobby_avatar_slot(-1, *id, 1);
    }
}

/* A player left the room the player is in: takes them off the member list, moving the ones below up a place. With the
   first kind of account the room's maker then sends the new member summary to the server, and the leaver's character
   leaves the 3D lobby. The server's "a player leaves" event runs it; the player sees the member go. Like
   Room_TakeJoiner it acts only on the room's own screen (13 with the first kind of account, 4 with the second).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Room_RemoveLeaver(void) {
    struct {
        u8 unused[16];             /* Code note: 16 unused bytes, as the original keeps them. */
        char name[272];
    } leaver;
    s32 who;
    NetListedView *from;
    s32 i;
    u32 roster;
    u8 *info;
    s32 j;
    NetListedView *to;
    NetListedView *at;

    if (D_008B90A3[0] == 0) {
        if (gNetFront[0] != 13) {
            return;
        }
    } else if (gNetFront[0] != 4) {
        return;
    }
    cnLBS_Get_RoomLeaveUser(leaver.name);
    /* Find the leaver and clear their place. */
    for (i = 0; i < 4; i++) {
        at = SHIFTED(i);
        if (strcmp(at->rec[0].name, leaver.name) == 0) {
            info = at->rec[0].info;
            who = ((NetMiniData *)info)->id;
            memset(at->rec[0].name, 0, 8);
            memset(at->rec[0].unk288, 0, 0x10);
            memset(info, 0, 0xF0);
            break;
        }
    }
    /* @bug: when the leaver is not among the four members, the search ends past the last place: nothing moves up,
       the fourth member is still cleared below, and clear_lobby_avatar is given a character that was never set. */
    /* The last pass copies the record after the fourth (the picked room) into the fourth; it is cleared just below,
       so that read changes nothing. */
    for (j = i + 1; i < 4; i++, j++) {
        from = SHIFTED(j);
        to = SHIFTED(i);
        strcpy(to->rec[0].name, from->rec[0].name);
        strcpy(to->rec[0].unk288, from->rec[0].unk288);
        memcpy(to->rec[0].info, from->rec[0].info, 0xF0);
    }
    /* The last place is now free. */
    memset(VIEW->rec[3].name, 0, 8);
    memset(VIEW->rec[3].unk288, 0, 0x10);
    memset(VIEW->rec[3].info, 0, 0xF0);
    roster = 0;
    /* With the first kind of account: the maker sends the member summary again; the leaver's character goes. */
    if (D_008B90A3[0] == 0) {
        if (D_0062EB7E[0] != 0) {
            for (i = 0; i < 4; i++) {
                if (VIEW->rec[i].name[0] != 0) {
                    roster |= (((NetMiniData *)VIEW->rec[i].info)->id & 0xF) << (i * 4);
                }
            }
            roster |= gHardDiskState[0] == 2 ? 0x20000 : 0x10000;
            roster |= D_00306645[0] << 20;
            cnLBS_Set_RoomProperty(roster, 0);
        }
        clear_lobby_avatar(-1, who);
    }
}
