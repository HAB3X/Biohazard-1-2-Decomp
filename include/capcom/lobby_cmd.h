#ifndef LOBBY_CMD_H
#define LOBBY_CMD_H
#include "netwk_ver.h"

/* The commands the client sends the lobby server. Each is a row of the command tables: gLobbyCmdHi/Lo give its code on
 * the wire, gLobbyCmdKind whether the client sends or receives it, gLobbyCmdFlag whether it is a request, an answer or
 * a notice. SetSendCommand takes the row. File 2's tables have extra rows, so most rows differ between the games.
 * Each name is its sender's, a Capcom name from Monster Hunter's symbols: LOBBY_CMD_ROOM_REST_TIME is what
 * __cnet_SendReq_RoomRestTime sends. The plaza, lobby and room forms of a command share one sender, which takes the
 * level (0 plaza, 1 lobby, 2 room). Each comment gives the code on the wire, the kind of message and what it asks or
 * tells, and the sender when its name differs.
 * Both games. */
#define LOBBY_CMD_LINE_CHECK               0x01                /* 6001 answer to the server's line check */
#define LOBBY_CMD_LOGOUT                   0x02                /* 6002 request: logging out */
#define LOBBY_CMD_SHUT_DOWN                0x04                /* 6006 request: closing the connection */
#define LOBBY_CMD_ECHO                     0x0A                /* 600E request: echo packet */
#define LOBBY_CMD_CONNECTION_PAIR          0x0D                /* 6101 answer to the connection pair */
#define LOBBY_CMD_TELEPHONE_NUMBER         0x0F                /* 6102 answer to the telephone number */
#define LOBBY_CMD_FIRST_DATA               0x11                /* 6103 answer to the first data */
#define LOBBY_CMD_WARNING_MESSAGE          0x14                /* 6105 answer to a warning message the server showed */
#define LOBBY_CMD_USER_ID                  0x16                /* 6132 request: the user's id */
#define LOBBY_CMD_MATCH_RECORD             0x19                /* 6138 answer to the record (Lbs_AnswerMatchRecord) */
#define LOBBY_CMD_LOGIN_FINISH             0x1A                /* 6141 notice: login finished */
#define LOBBY_CMD_TOP_INFORMATION          0x1F                /* 614C request: the top page's news */
#define LOBBY_CMD_MINI_DATA_REGIST         0x21                /* 6190 request: registers the short player data */
#define LOBBY_CMD_PERSONAL_RECORD          BY_GAME(0x25, 0x29) /* 6145 request: the player's personal record */
#define LOBBY_CMD_APPOINT_JUMP             BY_GAME(0x2D, 0x31) /* 6209 request: jumps to a plaza, lobby and room */
#define LOBBY_CMD_PLAZA_ENTRY              BY_GAME(0x2F, 0x33) /* 6207 request: enters a plaza */
#define LOBBY_CMD_PLAZA_COUNT              BY_GAME(0x31, 0x35) /* 6203 request: the number of plazas */
#define LOBBY_CMD_PLAZA_NAME               BY_GAME(0x33, 0x37) /* 6204 request: a plaza's name */
#define LOBBY_CMD_PLAZA_JOIN_USER          BY_GAME(0x35, 0x39) /* 6205 request: how many players are in a plaza */
#define LOBBY_CMD_PLAZA_STATUS             BY_GAME(0x38, 0x3C) /* 6206 request: a plaza's status */
#define LOBBY_CMD_PLAZA_EXPLAIN            BY_GAME(0x3B, 0x3F) /* 620A request: a plaza's description */
#define LOBBY_CMD_PLAZA_EXIT               BY_GAME(0x3E, 0x42) /* 6306 request: leaves the plaza */
#define LOBBY_CMD_LOBBY_ENTRY              BY_GAME(0x41, 0x45) /* 6305 request: enters a lobby */
#define LOBBY_CMD_LOBBY_EXIT               BY_GAME(0x43, 0x47) /* 6408 request: leaves the lobby */
#define LOBBY_CMD_LOBBY_COUNT              BY_GAME(0x45, 0x49) /* 6301 request: the number of lobbies */
#define LOBBY_CMD_LOBBY_NAME               BY_GAME(0x47, 0x4B) /* 6302 request: a lobby's name */
#define LOBBY_CMD_LOBBY_JOIN_USER          BY_GAME(0x49, 0x4D) /* 6303 request: how many players are in a lobby */
#define LOBBY_CMD_LOBBY_STATUS             BY_GAME(0x4C, 0x50) /* 6304 request: a lobby's status */
#define LOBBY_CMD_LOBBY_EXPLAIN            BY_GAME(0x4F, 0x53) /* 6308 request: a lobby's description */
#define LOBBY_CMD_ROOM_CREATE              BY_GAME(0x52, 0x56) /* 6407 request: makes a room */
#define LOBBY_CMD_ROOM_NAME_PERMISSION     BY_GAME(0x54, 0x58) /* 6601 request: may the room's name change */
#define LOBBY_CMD_ROOM_PASSWORD_PERMISSION BY_GAME(0x56, 0x5A) /* 6602 request: may the room's password change */
#define LOBBY_CMD_NUM_OF_RULE              BY_GAME(0x58, 0x5C) /* 6603 request: how many rules a room has */
#define LOBBY_CMD_RULE_LIST_HEAD_WORD      BY_GAME(0x5A, 0x5E) /* 6604 request: a rule's caption */
#define LOBBY_CMD_RULE_EDITABLE            BY_GAME(0x5C, 0x60) /* 6605 request: whether a rule may be changed */
#define LOBBY_CMD_RULE_LIST_NOW            BY_GAME(0x5E, 0x62) /* 6606 request: a rule's current choice */
#define LOBBY_CMD_RULE_NUM_OF_CHOICE       BY_GAME(0x60, 0x64) /* 6607 request: how many choices a rule has */
#define LOBBY_CMD_RULE_CHOICE_NAME         BY_GAME(0x62, 0x66) /* 6608 request: the name of one choice of a rule */
#define LOBBY_CMD_RULE_CONTROL             BY_GAME(0x64, 0x68) /* 660E request: the rule control values */
#define LOBBY_CMD_ROOM_SET_NAME            BY_GAME(0x66, 0x6A) /* 6609 request: sets the room's name */
#define LOBBY_CMD_ROOM_SET_PASSWORD        BY_GAME(0x68, 0x6C) /* 660A request: sets the room's password */
#define LOBBY_CMD_ROOM_SET_RULE            BY_GAME(0x6A, 0x6E) /* 660B request: sets one of the room's rules */
#define LOBBY_CMD_ROOM_SET_FINISH          BY_GAME(0x6C, 0x70) /* 660C request: the room's settings are done */
#define LOBBY_CMD_ROOM_ENTRY               BY_GAME(0x6E, 0x72) /* 6406 request: enters a room */
#define LOBBY_CMD_ROOM_EXIT                BY_GAME(0x70, 0x74) /* 6501 request: leaves the room */
#define LOBBY_CMD_ROOM_COUNT               BY_GAME(0x76, 0x7A) /* 6401 request: the number of rooms */
#define LOBBY_CMD_ROOM_NAME                BY_GAME(0x78, 0x7C) /* 6402 request: a room's name */
#define LOBBY_CMD_ROOM_JOIN_USER           BY_GAME(0x7B, 0x7F) /* 6403 request: how many players are in a room */
#define LOBBY_CMD_ROOM_STATUS              BY_GAME(0x7E, 0x82) /* 6404 request: a room's status */
#define LOBBY_CMD_ROOM_PASSWORD_INFO       BY_GAME(0x81, 0x85) /* 6405 request: whether a room has a password */
#define LOBBY_CMD_ROOM_REST_TIME           BY_GAME(0x84, 0x88) /* 6409 request: how much time a room has left */
#define LOBBY_CMD_ROOM_MEMBER              BY_GAME(0x86, 0x8A) /* 640A request: who is in a room */
#define LOBBY_CMD_ROOM_JOIN_INFO           BY_GAME(0x88, 0x8C) /* 640B request: how full a room is */
#define LOBBY_CMD_ROOM_EXPLAIN             BY_GAME(0x8B, 0x8F) /* 640D request: a room's description */
#define LOBBY_CMD_SET_ROOM_PROPERTY        BY_GAME(0x91, 0x95) /* 6509 request: sets the room's properties */
#define LOBBY_CMD_ROOM_PROPERTY            BY_GAME(0x93, 0x97) /* 650A request: a room's properties */
#define LOBBY_CMD_MATCH_ENTRY              BY_GAME(0x96, 0x9A) /* 6504 request: enters the game from the room */
#define LOBBY_CMD_MATCH_ENTRY_USER         BY_GAME(0x98, 0x9C) /* 6412 request: the players entered for the game */
#define LOBBY_CMD_MATCH_START              BY_GAME(0x9C, 0xA0) /* 6508 notice: the game starts (cnLBS_MatchStart) */
#define LOBBY_CMD_MATCH_JOIN               BY_GAME(0x9E, 0xA2) /* 6911 request: joins the game */
#define LOBBY_CMD_MATCH_PL_SIDE            BY_GAME(0xA0, 0xA4) /* 6912 request: the player's side */
#define LOBBY_CMD_MATCH_GAME_RULE          BY_GAME(0xA2, 0xA6) /* 6914 request: the game's rules */
#define LOBBY_CMD_MATCH_OPPONENT_INFO      BY_GAME(0xA4, 0xA8) /* 6913 request: the other players' details */
#define LOBBY_CMD_MATCH_OPPONENT_STATUS    BY_GAME(0xA6, 0xAA) /* 6917 request: the other players' status */
#define LOBBY_CMD_MATCH_REJECTION          BY_GAME(0xA8, 0xAC) /* 6918 notice: the game is refused */
#define LOBBY_CMD_MATCH_BATTLE_CODE        BY_GAME(0xA9, 0xAD) /* 6915 request: the game's code */
#define LOBBY_CMD_MATCH_MCS_IP_ADDR        BY_GAME(0xAB, 0xAF) /* 6916 request: the game server's address */
#define LOBBY_CMD_PERSONAL_DATA_CHANGE     BY_GAME(0xAD, 0xB1) /* 6181 request: starts changing the personal data */
#define LOBBY_CMD_PERSONAL_DATA_NAME       BY_GAME(0xAF, 0xB3) /* 6182 notice: the personal data's name */
#define LOBBY_CMD_PERSONAL_DATA_ZIP        BY_GAME(0xB0, 0xB4) /* 6183 notice: the post code */
#define LOBBY_CMD_PERSONAL_DATA_ADDRESS    BY_GAME(0xB1, 0xB5) /* 6184 notice: the address */
#define LOBBY_CMD_PERSONAL_DATA_TELEPHONE  BY_GAME(0xB2, 0xB6) /* 6185 notice: the telephone number */
#define LOBBY_CMD_PERSONAL_DATA_AGE        BY_GAME(0xB3, 0xB7) /* 6186 notice: the age */
#define LOBBY_CMD_PERSONAL_DATA_MAIL_ADDRESS BY_GAME(0xB4, 0xB8) /* 6187 notice: the mail address */
#define LOBBY_CMD_PERSONAL_DATA_REGISTED   BY_GAME(0xB5, 0xB9) /* 6188 request: the personal data is done */
#define LOBBY_CMD_PATCH_LINE_CHECK         BY_GAME(0xBD, 0xC1) /* 6124 answer to line check while patching */
#define LOBBY_CMD_PATCH_FINISH             BY_GAME(0xBF, 0xC3) /* 6125 answer to patching done */
#define LOBBY_CMD_HTTP_GET                 BY_GAME(0xC7, 0xCB) /* 6801 request: an lbs:// page (http_test_13) */
#define LOBBY_CMD_HTTP_POST                BY_GAME(0xC8, 0xCC) /* 6802 request: the same with a form (http_test_13) */
#define LOBBY_CMD_DL_LIST                  BY_GAME(0xCA, 0xCE) /* 6881 request: files to fetch (Lbs_RequestFileList) */
#define LOBBY_CMD_DL_DATA                  BY_GAME(0xCC, 0xD0) /* 6882 request: part of a file to download */
#define LOBBY_CMD_ANNEX_ENTRY              BY_GAME(0xD3, 0xD8) /* 6210 request: enters the annex */
#define LOBBY_CMD_ANNEX_EXIT               BY_GAME(0xD5, 0xDA) /* 6211 request: leaves the annex */
#define LOBBY_CMD_ANNEX_JOIN_USER          BY_GAME(0xD7, 0xDC) /* 6212 request: how many players are in the annex */
#define LOBBY_CMD_ANNEX_MEMBER             BY_GAME(0xDA, 0xDF) /* 6213 request: who is in the annex */
#define LOBBY_CMD_CHAT_MESSAGE             BY_GAME(0xDE, 0xE3) /* 6701 notice: a chat line */
#define LOBBY_CMD_SEARCH_USER              BY_GAME(0xE0, 0xE5) /* 6703 request: finds a player */
#define LOBBY_CMD_SEND_MAIL                BY_GAME(0xE6, 0xED) /* 6704 request: sends a short mail */
#define LOBBY_CMD_ADMIN_MESSAGE            BY_GAME(0xEA, 0xF1) /* 6706 answer to a notice (cnLBS_AnswerAdminMessage) */
#define LOBBY_CMD_CHAT_BINARY_TU           BY_GAME(0xF0, 0xF7) /* 670D request: a binary chat message to one player */

#ifdef VERSION_F2
/* File 2 only. */
#define LOBBY_CMD_61A0                     0x23                /* 61A0 request: unknown, one byte (func_00557670) */
#define LOBBY_CMD_61A1                     0x25                /* 61A1 request: meaning unknown: no data */
#define LOBBY_CMD_USER_SEARCH_BY_ID        0xE7                /* 6707 request: a player by id */
#endif

#endif /* LOBBY_CMD_H */
