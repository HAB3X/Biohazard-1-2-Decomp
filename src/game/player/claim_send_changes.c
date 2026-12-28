// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > claim_send_changes.c */
/* How the players' machines tell each other who runs whom.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "claim_send_changes.h"

/* Once a frame: keeps the room marks in step with the other players' machines. Online it first runs the update of
   each mark no machine owns (Mark_Update); a new mark waits one frame first. Then it sends the queued short messages
   about the marks (each 5 bytes: the mark and four numbers; message 0xA). Online it last works out each mark's owner
   again and sends the marks whose owner changed, as (mark, new owner) pairs; a mark left with no owner has its timers
   started again here (initialize_scene_record_request). Called by GamePhase_PlayMessage and Game_UpdateFrame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Claim_SendChanges(void) {
    s32 j;
    Mark *m;
    s32 up;
    u8 now;
    MarkQueue *q = (MarkQueue *)D_0070F8B0;
    u8 *src;
    Mark *mark;
    MarkChangeMsg msg;
    s32 i;
    u8 *p;
    u8 *body;

    up = is_session_up();
    if (up) {
        for (m = q->marks, j = 0; j < 64; j++, m++) {
            if (m->used != 0) {
                /* a new mark waits one frame; after that, a mark with no owner runs its own update here */
                if (m->unk2 == 0) {
                    m->unk2 = 1;
                    continue;
                }
                if (m->owner == 0xFF) {
                    Mark_Update(m);
                }
            }
        }
    }
    /* match: the message is filled through byte pointers set in the loop. */
    for (src = q->msg[0]; q->n != 0; q->n--, src += 5) {
        p = (u8 *)&msg;
        body = (u8 *)&msg.data[0];
        p[0] = 0;
        p[1] = 9;
        p[3] = 0;
        p[2] = gGame.playerNo | 0x80;
        memcpy(body, src, 5);
        Session_SendMessage(0xA, &msg, 0, 4);
    }
    if (up != 0) {
        p = (u8 *)q + q->changes * 2 + 0xC;
        if ((u32)(q->changes * 2 + 4) <= 0x140) {
            for (mark = q->marks, i = 0; i < 64; i++, mark++) {
                if (mark->used != 0) {
                    now = derive_actor_registry_owner(mark);
                    if (mark->owner != now) {
                        mark->owner = now;
                        p[0] = i;
                        p[1] = now;
                        p += 2;
                        q->changes++;
                        if (now == 0xFF) {
                            /* nobody runs it now: start its timers again on this machine */
                            initialize_scene_record_request((Character *)mark);
                        }
                    }
                }
            }
            if (q->changes > 0) {
                MarkChangeMsg *all = (MarkChangeMsg *)q->msg[0];

                all->type = 1;
                all->len = q->changes * 2 + 4;
                all->unk3 = 0;
                all->idx = 0xFF;
                Session_SendMessage(0xA, all, 0, 4);
            }
        }
    }
}
