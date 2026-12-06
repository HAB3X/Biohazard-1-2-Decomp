/* NETWK.BIN, File 1: handlers of the lobby's pushed events: a received message and a room member leaving
   (File 2's lobby_events.c has the same handlers with other data). */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"

extern s8 D_0062E230[];
extern s32 D_003065F4[];
extern char D_0063194C[], D_00631954[];
extern u8 D_00631968[];

void cnLBS_Get_RoomLeaveUser(char *);
void cnLBS_Get_RecvMessage(char *, char *, char *);
int find_first_fixed_width_name_in_bounded_56_byte_rows(void *, s32, char *);
int strcmp(const char *, const char *);
char *strcpy(char *, const char *);
char *strncpy(char *, const char *, unsigned int);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);

/* a received message as cnLBS_Get_RecvMessage fills it */
typedef struct {
    char id[8];                     /* 0x00 */
    char name[0x14];                /* 0x08 */
    char text[0x80];                /* 0x1C */
} F1Recv; /* 0x9C */

/* the front-end work: the log of received messages starts at 0x984, 0x9D bytes each */
typedef struct { u8 b[0x9D]; } F1Line;
typedef struct { u8 pad[0x984]; F1Line line[9]; } F1Work;

extern u8 D_008B5440[];
extern char D_0062EBB5[], D_0062EBBD[], D_0062EBD1[];
extern s8 D_0062EBB1[], D_0062EBB2[], D_0062EBB3[], D_0062EBB4[];
extern u8 D_0062EBB0[];

/* A received message from someone not in the list D_008B5440: moves the kept lines down and puts it first. */
void func_0054DA20(NetResult res) {
    F1Recv m;
    s32 j;
    s32 i;

    memset(&m, 0, sizeof(m));
    cnLBS_Get_RecvMessage(m.id, m.name, m.text);
    if (find_first_fixed_width_name_in_bounded_56_byte_rows(D_008B5440, 0x1E, m.id) == -1) {
        for (j = 6, i = 7; i > 0; i--, j--) {
            ((F1Work *)D_0062E230)->line[i] = ((F1Work *)D_0062E230)->line[j];
        }
        strncpy(D_0062EBB5, m.id, 8);
        strncpy(D_0062EBBD, m.name, 0x10);
        strncpy(D_0062EBD1, m.text, 0x80);
        D_0062EBB4[0] = 1;
        D_0062EBB2[0] = -0x20;
        D_0062EBB1[0] = 1;
        D_0062EBB3[0] = 1;
        D_0062EBB0[0]++;
        if (D_0062EBB0[0] > 8) {
            D_0062EBB0[0] = 8;
        }
    }
}

/* the front-end work seen from room i * 0x3A8 on: one of the four rooms it lists */
typedef struct {
    u8 unk0[0x2C24];
    char id[8];                     /* 0x2C24 */
    char name[0x14];                /* 0x2C2C */
    u8 data[0xF0];                  /* 0x2C40 */
} F1RoomAt;
#define F1_ROOM(i) ((F1RoomAt *)(D_0062E230 + (i) * 0x3A8))

/* A member leaving the room (screen 0xE): removes it from the room's member list and from the 0x820-byte records at
   0xD8588 of the data D_003065F4 points to, closing the gap. */
void func_0054E9D0(NetResult res) {
    char id[0x110];
    s32 i;
    s32 j;
    u8 *p;
    u8 *q;

    if (D_0062E230[0] == 0xE) {
        cnLBS_Get_RoomLeaveUser(id);
        for (i = 0; i < 4; i++) {
            F1RoomAt *r = F1_ROOM(i);

            if (strcmp(r->id, id) == 0) {
                memset(r->id, 0, 8);
                memset(r->name, 0, 0x10);
                memset(r->data, 0, 0xF0);
                break;
            }
        }
        for (j = i + 1; i < 4; i++, j++) {
            F1RoomAt *from = F1_ROOM(j);
            F1RoomAt *to = F1_ROOM(i);

            strcpy(to->id, from->id);
            strcpy(to->name, from->name);
            memcpy(to->data, from->data, 0xF0);
        }
        memset(D_0063194C, 0, 8);
        memset(D_00631954, 0, 0x10);
        memset(D_00631968, 0, 0xF0);
        p = (u8 *)(D_003065F4[0] + 0xD8588);
        for (i = 0; i < 4; i++, p += 0x820) {
            if (strcmp((char *)p + 4, id) == 0) {
                memset(p, 0, 0x820);
                break;
            }
        }
        q = p + 0x820;
        for (j = i + 1; i < 4; i++, j++, p += 0x820, q += 0x820) {
            memcpy(p, q, 0x820);
        }
        memset((u8 *)(D_003065F4[0] + 0xD8588) + 0x1860, 0, 0x820);
    }
}
