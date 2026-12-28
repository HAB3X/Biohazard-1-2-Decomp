// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > claim_send_changes.c */
/* How the players' machines tell each other which machine runs each NPC and enemy set.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "claim_send_changes.h"

/* The message number of everything about the room marks. */
#define MSG_MARKS 0xA

/* Once a frame: keeps the room marks (one for each player, NPC and enemy set in the game) in step with the other
   players' machines. Online it first runs the update of each mark no machine owns (Mark_Update); a new mark waits one
   frame first. Then it sends the queued news of single marks. Online it last works out each mark's owner again and
   sends the marks whose owner changed; a mark left with no owner has its timers started again on this machine. Called
   by GamePhase_PlayMessage and Game_UpdateFrame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Mark_SendChanges(void) {
    s32 j;
    Mark *m;
    s32 up;
    u8 now;
    MarkQueue *q = (MarkQueue *)D_0070F8B0;
    u8 *news;
    Mark *mark;
    MarkNewsMsg msg;
    s32 i;
    u8 *p;
    u8 *body;

    up = is_session_up();
    if (up) {
        for (m = q->marks, j = 0; j < 64; j++, m++) {
            if (m->used != 0) {
                if (m->waited == 0) {
                    m->waited = 1;
                    continue;
                }
                if (m->owner == 0xFF) {
                    Mark_Update(m);
                }
            }
        }
    }
    /* match: one byte pointer fills this message and then the list of changes, and the text has a pointer of its own.
       With msg's members the two addresses are worked out late (2 instructions fewer); with a typed pointer for each
       job, the list's pointer gets another register (7 differ). */
    for (news = q->msg[0]; q->n != 0; q->n--, news += sizeof(q->msg[0])) {
        p = (u8 *)&msg;
        body = (u8 *)&msg.news[0];
        p[0] = 0;               /* header.kind */
        p[1] = sizeof(msg);     /* header.len */
        p[3] = 0;               /* header.unk3 */
        p[2] = gGame.playerNo | 0x80; /* header.sender */
        memcpy(body, news, sizeof(msg.news));
        Session_SendMessage(MSG_MARKS, &msg, 0, 4);
    }
    if (up != 0) {
        p = (u8 *)&q->ownerChanges[q->changes];
        if ((u32)(q->changes * sizeof(MarkOwnerChange) + sizeof(MarkMsgHeader)) <= sizeof(q->msg)) {
            for (mark = q->marks, i = 0; i < 64; i++, mark++) {
                if (mark->used != 0) {
                    now = Mark_FindOwner(mark);
                    if (mark->owner != now) {
                        mark->owner = now;
                        p[0] = i;   /* mark */
                        p[1] = now; /* owner */
                        p += sizeof(MarkOwnerChange);
                        q->changes++;
                        if (now == 0xFF) {
                            Mark_RestartTimers(mark);
                        }
                    }
                }
            }
            if (q->changes > 0) {
                MarkMsgHeader *all = &q->header;

                all->kind = 1;
                all->len = q->changes * sizeof(MarkOwnerChange) + sizeof(MarkMsgHeader);
                all->unk3 = 0;
                all->sender = 0xFF;
                Session_SendMessage(MSG_MARKS, all, 0, 4);
            }
        }
    }
}
